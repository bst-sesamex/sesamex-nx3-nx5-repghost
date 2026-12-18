#include "image_process.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <numeric>

namespace {

inline float get_scale(const bsnn_tensor_attr& attr, int ch) {
    if (attr.quant == nullptr || attr.quant->channel_count <= 0) {
        return 1.0f;
    }
    int idx = (ch >= 0 && ch < attr.quant->channel_count) ? ch : 0;
    return attr.quant->quant_infos[idx].scale;
}

inline float read_elem_as_float(const void* base, bsnn_tensor_dtype dtype, size_t elem_idx) {
    switch (dtype) {
        case BSNN_TENSOR_INT8:
            return static_cast<float>(static_cast<const int8_t*>(base)[elem_idx]);
        case BSNN_TENSOR_INT16:
            return static_cast<float>(static_cast<const int16_t*>(base)[elem_idx]);
        case BSNN_TENSOR_UINT8:
            return static_cast<float>(static_cast<const uint8_t*>(base)[elem_idx]);
        case BSNN_TENSOR_UINT16:
            return static_cast<float>(static_cast<const uint16_t*>(base)[elem_idx]);
        case BSNN_TENSOR_FP32:
            return static_cast<const float*>(base)[elem_idx];
        default:
            return static_cast<float>(static_cast<const int8_t*>(base)[elem_idx]);
    }
}

}  // namespace

void preprocess_repghost_cls(const cv::Mat& src, cv::Mat& dst,
                             int target_w, int target_h, double crop_pct) {
    if (src.cols == target_w && src.rows == target_h) {
        dst = src;
        return;
    }

    int h = src.rows;
    int w = src.cols;
    int scale_size = static_cast<int>(std::floor(std::max(target_w, target_h) / crop_pct));
    int nw = 0;
    int nh = 0;
    if (w < h) {
        nw = scale_size;
        nh = static_cast<int>(std::round(static_cast<double>(h) * scale_size / w));
    } else {
        nh = scale_size;
        nw = static_cast<int>(std::round(static_cast<double>(w) * scale_size / h));
    }

    cv::Mat resized;
    cv::resize(src, resized, cv::Size(nw, nh), 0.0, 0.0, cv::INTER_CUBIC);

    int left = std::max(0, (nw - target_w) / 2);
    int top = std::max(0, (nh - target_h) / 2);
    int cw = std::min(target_w, nw - left);
    int ch = std::min(target_h, nh - top);
    cv::Mat cropped = resized(cv::Rect(left, top, cw, ch));
    if (cw != target_w || ch != target_h) {
        cv::resize(cropped, dst, cv::Size(target_w, target_h), 0.0, 0.0, cv::INTER_CUBIC);
    } else {
        dst = cropped.clone();
    }
}

bool pack_rgb_to_bsnn_input(const cv::Mat& rgb_img, const bsnn_tensor_attr& in_attr, void* dst_buf) {
    if (rgb_img.empty() || dst_buf == nullptr) return false;
    const int w = static_cast<int>(in_attr.dims[0]);
    const int h = static_cast<int>(in_attr.dims[1]);
    const int c = static_cast<int>(in_attr.dims[2]);
    if (c != 3 || rgb_img.cols != w || rgb_img.rows != h || rgb_img.channels() != 3) {
        std::cerr << "pack_rgb_to_bsnn_input: shape mismatch img=(" << rgb_img.cols << "x"
                  << rgb_img.rows << "x" << rgb_img.channels() << ") attr=(" << w << "x" << h
                  << "x" << c << ")" << std::endl;
        return false;
    }

    const int pitch_w = std::max(w, static_cast<int>(in_attr.pitches[0]));
    const int pitch_h = std::max(h, static_cast<int>(in_attr.pitches[1]));
    const size_t required_bytes = static_cast<size_t>(c) * pitch_h * pitch_w;
    if (required_bytes > in_attr.size) {
        std::cerr << "pack_rgb_to_bsnn_input: required " << required_bytes
                  << " > attr.size " << in_attr.size << std::endl;
        return false;
    }

    cv::Mat cont = rgb_img.isContinuous() ? rgb_img : rgb_img.clone();
    const uint8_t* src = cont.data;
    uint8_t* dst = static_cast<uint8_t*>(dst_buf);
    uint8_t* plane0 = dst;
    uint8_t* plane1 = dst + static_cast<size_t>(pitch_h) * pitch_w;
    uint8_t* plane2 = dst + static_cast<size_t>(2) * pitch_h * pitch_w;

    for (int y = 0; y < h; ++y) {
        const uint8_t* row_src = src + static_cast<size_t>(y) * w * 3;
        uint8_t* r0 = plane0 + static_cast<size_t>(y) * pitch_w;
        uint8_t* r1 = plane1 + static_cast<size_t>(y) * pitch_w;
        uint8_t* r2 = plane2 + static_cast<size_t>(y) * pitch_w;
        for (int x = 0; x < w; ++x) {
            r0[x] = row_src[3 * x + 0];
            r1[x] = row_src[3 * x + 1];
            r2[x] = row_src[3 * x + 2];
        }
    }
    return true;
}

void repghost_cls_postprocess(const bsnn_tensor_attr& out_attr, const void* out_data,
                              std::vector<ClsResult>& topk, int k) {
    topk.clear();
    if (out_data == nullptr) return;

    int num_classes = static_cast<int>(out_attr.dims[0]);
    if (num_classes <= 0) return;

    std::vector<float> logits(num_classes);
    float max_v = -1e30f;
    for (int i = 0; i < num_classes; ++i) {
        float v = read_elem_as_float(out_data, out_attr.dtype, static_cast<size_t>(i)) *
                  get_scale(out_attr, i);
        logits[i] = v;
        if (v > max_v) max_v = v;
    }

    std::vector<float> probs(num_classes);
    double exp_sum = 0.0;
    for (int i = 0; i < num_classes; ++i) {
        probs[i] = std::exp(logits[i] - max_v);
        exp_sum += probs[i];
    }
    if (exp_sum > 0.0) {
        for (int i = 0; i < num_classes; ++i) {
            probs[i] = static_cast<float>(probs[i] / exp_sum);
        }
    }

    std::vector<int> idx(num_classes);
    std::iota(idx.begin(), idx.end(), 0);
    int top_n = std::min(k, num_classes);
    std::partial_sort(idx.begin(), idx.begin() + top_n, idx.end(),
                      [&logits](int a, int b) { return logits[a] > logits[b]; });

    topk.reserve(top_n);
    for (int i = 0; i < top_n; ++i) {
        int cid = idx[i];
        topk.push_back(ClsResult{cid, probs[cid], logits[cid]});
    }
}

void draw_cls_result(cv::Mat& img, const std::vector<ClsResult>& topk) {
    int y = 28;
    for (size_t i = 0; i < topk.size() && i < 5; ++i) {
        char buf[96];
        std::snprintf(buf, sizeof(buf), "Top%zu: class=%d prob=%.4f (logit=%.2f)",
                      i + 1, topk[i].class_id, topk[i].prob, topk[i].logit);
        cv::putText(img, buf, cv::Point(12, y), cv::FONT_HERSHEY_SIMPLEX, 0.55,
                    cv::Scalar(0, 0, 0), 3, cv::LINE_AA);
        cv::putText(img, buf, cv::Point(12, y), cv::FONT_HERSHEY_SIMPLEX, 0.55,
                    cv::Scalar(0, 255, 0), 1, cv::LINE_AA);
        y += 24;
    }
}
