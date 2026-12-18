#ifndef REPGHOST_IMAGE_PROCESS_H_
#define REPGHOST_IMAGE_PROCESS_H_

#include <opencv2/opencv.hpp>
#include <vector>
#include "bsnn.h"

struct ClsResult {
    int class_id = -1;
    float prob = 0.0f;
    float logit = 0.0f;
};

// Standard ImageNet/timm classification preprocessing:
// Resize shorter edge to floor(target / crop_pct) (e.g. 256 for 224 @ 0.875) using bicubic,
// then center-crop to target_w x target_h.
void preprocess_repghost_cls(const cv::Mat& src, cv::Mat& dst,
                             int target_w = 224, int target_h = 224,
                             double crop_pct = 0.875);

// Pack an RGB HWC uint8 cv::Mat into a BSNN RGB888P (WHD) buffer respecting pitches.
bool pack_rgb_to_bsnn_input(const cv::Mat& rgb_img, const bsnn_tensor_attr& in_attr, void* dst_buf);

// Classification Top-K postprocessing with dequantization + numerically stable softmax.
void repghost_cls_postprocess(const bsnn_tensor_attr& out_attr, const void* out_data,
                              std::vector<ClsResult>& topk, int k = 5);

// Draw Top-K predictions onto an image.
void draw_cls_result(cv::Mat& img, const std::vector<ClsResult>& topk);

#endif  // REPGHOST_IMAGE_PROCESS_H_
