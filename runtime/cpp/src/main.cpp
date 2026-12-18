/*******************************************************************************
 * RepGhost BSNNRT (libbsnnrt) C++ classification inference & benchmark demo
 * Target platform: Black Sesame C1200
 *******************************************************************************/

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

#include <opencv2/opencv.hpp>

#include "bsnn_model_load.h"
#include "image_process.h"

namespace {

class MonotonicTimer {
public:
    MonotonicTimer() : begin_(std::chrono::steady_clock::now()) {}
    void reset() { begin_ = std::chrono::steady_clock::now(); }
    double elapsed_ms() const {
        auto us = std::chrono::duration_cast<std::chrono::microseconds>(
                      std::chrono::steady_clock::now() - begin_)
                      .count();
        return static_cast<double>(us) / 1000.0;
    }

private:
    std::chrono::steady_clock::time_point begin_;
};

struct RunTiming {
    double preprocess_ms = 0.0;
    double npu_ms = 0.0;
    double postprocess_ms = 0.0;
    double e2e_ms = 0.0;
    int top1_cls = -1;
    float top1_prob = 0.0f;
};

struct Stats {
    double mean = 0.0;
    double median = 0.0;
    double min_v = 0.0;
    double max_v = 0.0;
};

Stats compute_stats(std::vector<double> vals) {
    Stats st;
    if (vals.empty()) return st;
    std::sort(vals.begin(), vals.end());
    st.min_v = vals.front();
    st.max_v = vals.back();
    size_t n = vals.size();
    st.median = (n % 2 == 1) ? vals[n / 2] : 0.5 * (vals[n / 2 - 1] + vals[n / 2]);
    st.mean = std::accumulate(vals.begin(), vals.end(), 0.0) / static_cast<double>(n);
    return st;
}

void print_usage(const char* prog) {
    std::cout << "Usage: " << prog << " [options]\n"
              << "Options:\n"
              << "  -i <path>            Input image path (default: ./bus.jpg)\n"
              << "  -m <dir_or_meta>     Model directory or .meta path (default: ./model)\n"
              << "  -o <path|none>       Output annotated image path (default: none)\n"
              << "  -k <K>               Top-K predictions to output (default: 5)\n"
              << "  -w, --warmup <W>     Warmup iterations before timing (default: 10)\n"
              << "  -n, --num-runs <N>   Timed iterations (default: 50)\n"
              << "  -q, --quiet          Suppress per-run verbose output\n"
              << "  -v, --verbose        Show per-run breakdown\n"
              << "  -h, --help           Show this help\n";
}

}  // namespace

int main(int argc, char* argv[]) {
    std::string in_image_path = "./bus.jpg";
    std::string model_path = "./model";
    std::string out_image_path = "";
    int topk_n = 5;
    int warmup_runs = 10;
    int num_runs = 50;
    bool quiet = false;
    bool verbose = false;

    for (int i = 1; i < argc; ++i) {
        if (std::strcmp(argv[i], "-i") == 0 && i + 1 < argc) {
            in_image_path = argv[++i];
        } else if (std::strcmp(argv[i], "-m") == 0 && i + 1 < argc) {
            model_path = argv[++i];
        } else if (std::strcmp(argv[i], "-o") == 0 && i + 1 < argc) {
            out_image_path = argv[++i];
            if (out_image_path == "none" || out_image_path == "NONE") out_image_path.clear();
        } else if (std::strcmp(argv[i], "-k") == 0 && i + 1 < argc) {
            topk_n = std::max(1, std::atoi(argv[++i]));
        } else if ((std::strcmp(argv[i], "-w") == 0 || std::strcmp(argv[i], "--warmup") == 0) &&
                   i + 1 < argc) {
            warmup_runs = std::max(0, std::atoi(argv[++i]));
        } else if ((std::strcmp(argv[i], "-n") == 0 || std::strcmp(argv[i], "--num-runs") == 0) &&
                   i + 1 < argc) {
            num_runs = std::max(1, std::atoi(argv[++i]));
        } else if (std::strcmp(argv[i], "-q") == 0 || std::strcmp(argv[i], "--quiet") == 0) {
            quiet = true;
        } else if (std::strcmp(argv[i], "-v") == 0 || std::strcmp(argv[i], "--verbose") == 0) {
            verbose = true;
            quiet = false;
        } else if (std::strcmp(argv[i], "-h") == 0 || std::strcmp(argv[i], "--help") == 0) {
            print_usage(argv[0]);
            return 0;
        }
    }

    BSNN_MODEL model(model_path, quiet);
    if (!model.model_init_succ_) {
        std::cerr << "Error: Failed to initialize model: " << model_path << std::endl;
        return -1;
    }

    cv::Mat orig_img = cv::imread(in_image_path);
    if (orig_img.empty()) {
        std::cerr << "Error: Failed to load image: " << in_image_path << std::endl;
        return -1;
    }

    const bsnn_tensor_attr& in_attr = model.InputAttrs()[0];
    const bsnn_tensor_attr& out_attr = model.OutputAttrs()[0];
    const int model_w = static_cast<int>(in_attr.dims[0]);
    const int model_h = static_cast<int>(in_attr.dims[1]);

    auto execute_once = [&](RunTiming& rt, std::vector<ClsResult>& topk) -> bool {
        MonotonicTimer t;
        cv::Mat prep_bgr;

        // 1. ImageNet spatial preprocess + WHD planar BGR packing
        //    (C1200 hardware Prep engine converts BGR -> RGB and applies mean/scale on-chip)
        t.reset();
        preprocess_repghost_cls(orig_img, prep_bgr, model_w, model_h, 0.875);
        if (!pack_rgb_to_bsnn_input(prep_bgr, in_attr, model.InputData(0))) {
            return false;
        }
        rt.preprocess_ms = t.elapsed_ms();

        // 2. NPU inference (sync_to_device + run + wait + sync_from_device)
        t.reset();
        if (!model.RunPrepared()) {
            return false;
        }
        rt.npu_ms = t.elapsed_ms();

        // 3. Softmax + Top-K postprocess
        t.reset();
        repghost_cls_postprocess(out_attr, model.OutputData(0), topk, topk_n);
        rt.postprocess_ms = t.elapsed_ms();
        rt.e2e_ms = rt.preprocess_ms + rt.npu_ms + rt.postprocess_ms;
        if (!topk.empty()) {
            rt.top1_cls = topk[0].class_id;
            rt.top1_prob = topk[0].prob;
        }
        return true;
    };

    std::vector<ClsResult> last_topk;
    for (int w = 0; w < warmup_runs; ++w) {
        RunTiming dummy;
        if (!execute_once(dummy, last_topk)) {
            std::cerr << "Error: Warmup run " << (w + 1) << " failed" << std::endl;
            return -1;
        }
    }

    std::vector<double> v_prep, v_npu, v_post, v_e2e;
    v_prep.reserve(num_runs);
    v_npu.reserve(num_runs);
    v_post.reserve(num_runs);
    v_e2e.reserve(num_runs);

    for (int r = 0; r < num_runs; ++r) {
        RunTiming rt;
        if (!execute_once(rt, last_topk)) {
            std::cerr << "Error: Timed run " << (r + 1) << " failed" << std::endl;
            return -1;
        }
        v_prep.push_back(rt.preprocess_ms);
        v_npu.push_back(rt.npu_ms);
        v_post.push_back(rt.postprocess_ms);
        v_e2e.push_back(rt.e2e_ms);
        if (verbose) {
            std::printf("[Run %d/%d] prep=%.3f ms | npu=%.3f ms (%.2f FPS) | post=%.3f ms | e2e=%.3f ms | top1=%d(%.4f)\n",
                        r + 1, num_runs, rt.preprocess_ms, rt.npu_ms,
                        rt.npu_ms > 0.0 ? 1000.0 / rt.npu_ms : 0.0,
                        rt.postprocess_ms, rt.e2e_ms, rt.top1_cls, rt.top1_prob);
        }
    }

    if (!quiet) {
        std::cout << "-> Top-" << last_topk.size() << " predictions:" << std::endl;
        for (size_t i = 0; i < last_topk.size(); ++i) {
            std::printf("   [%zu] class_id=%d  prob=%.4f  logit=%.3f\n",
                        i, last_topk[i].class_id, last_topk[i].prob, last_topk[i].logit);
        }
    }

    if (!out_image_path.empty()) {
        cv::Mat vis = orig_img.clone();
        draw_cls_result(vis, last_topk);
        cv::imwrite(out_image_path, vis);
        if (!quiet) std::cout << "-> Saved visualization to: " << out_image_path << std::endl;
    }

    Stats s_prep = compute_stats(v_prep);
    Stats s_npu = compute_stats(v_npu);
    Stats s_post = compute_stats(v_post);
    Stats s_e2e = compute_stats(v_e2e);

    double npu_fps_mean = s_npu.mean > 0.0 ? 1000.0 / s_npu.mean : 0.0;
    double npu_fps_med = s_npu.median > 0.0 ? 1000.0 / s_npu.median : 0.0;
    double e2e_fps_mean = s_e2e.mean > 0.0 ? 1000.0 / s_e2e.mean : 0.0;
    double e2e_fps_med = s_e2e.median > 0.0 ? 1000.0 / s_e2e.median : 0.0;

    int top1_cls = last_topk.empty() ? -1 : last_topk[0].class_id;
    float top1_prob = last_topk.empty() ? 0.0f : last_topk[0].prob;

    std::printf("BENCH_SUMMARY warmup=%d runs=%d "
                "prep_mean_ms=%.3f npu_mean_ms=%.3f npu_med_ms=%.3f npu_min_ms=%.3f npu_max_ms=%.3f "
                "npu_fps_mean=%.2f npu_fps_med=%.2f "
                "post_mean_ms=%.3f e2e_mean_ms=%.3f e2e_med_ms=%.3f e2e_fps_mean=%.2f e2e_fps_med=%.2f "
                "top1_cls=%d top1_prob=%.4f\n",
                warmup_runs, num_runs,
                s_prep.mean, s_npu.mean, s_npu.median, s_npu.min_v, s_npu.max_v,
                npu_fps_mean, npu_fps_med,
                s_post.mean, s_e2e.mean, s_e2e.median, e2e_fps_mean, e2e_fps_med,
                top1_cls, top1_prob);
    std::printf("SUCCESS\n");
    return 0;
}
