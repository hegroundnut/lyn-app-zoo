#include <math.h>
#include <stdio.h>
#include <sys/stat.h>
#include <algorithm>
#include <cstdint>
#include <fstream>
#include <vector>
#include "face_post_process.h"
#include "typeConv.hpp"
#ifdef LYNXI_PLUGIN
#include "lyn_plugin_dev.h"
#endif

struct RetinafaceConfig
{
  int num_anchor;
  int base_size;
  std::vector<int> strides;
  std::vector<float> ratios;
  std::vector<std::vector<float>> scales;
  // give class name back to user
};

static RetinafaceConfig default_retinaface_config = {
    2, 16, {32, 16, 8}, {1.f}, {{32.f, 16.f}, {8.f, 4.f}, {2.f, 1.f}}};

static inline float half2float(int16_t ib)
{
  const int sig[2] = {1, -1};
  const float result = 5.96046e-08;

  int16_t s, e, m;
  s = (ib >> 15) & 0x1;
  e = (ib >> 10) & 0x1f;
  m = ib & 0x3ff;

  // added by puyang.wang@lynxi.com
  {
    if (0 == e)
      return sig[s] * m * result;
    else
    {
      union
      {
        unsigned int u32;
        float f32;
      } ou;

      e = (0x1f == e) ? 0xff : (e - 15 + 127);
      ou.u32 = (s << 31) | (e << 23) | (m << 13);
      return ou.f32;
    }
  }
}

static inline int16_t float2half(float value)
{
  int16_t ob;
  //            uint16 s,e,m;
  int16_t s, m;
  int e; // modified by puyang.wang@lynxi。修正接近于0的值不能正确转换的bug。
  // int16_t expBitNum = 5;
  // int16_t baseBitNum = 15 - expBitNum;
  int maxExp = 32;    // pow(2,expBitNum);
  int maxBase = 1024; // pow(2,baseBitNum);
  int biasExp = 15;   // maxExp/2 - 1;
  s = value < 0;
  double thd2;
  // thd1 = (maxBase-1)*1.0/maxBase * pow(2,(1 - biasExp));
  thd2 = 1.0 / maxBase * pow(2, (1 - biasExp));
  double x;
  bool inf_flag = 0;
  x = s ? -value : value;
  x = (x > 65504) ? 65504 : x;
  int16_t indA;
  indA = x < thd2 / 2;
  // indB = x > thd2/2;
  if (indA)
  {
    e = 0;
    m = 0;
    s = 0;
  }
  // if (indB)
  else // float为Nan转为half
  {
    union
    {
      float xl;
      unsigned int u32;
    } ou;
    ou.xl = log2(x);

    if (((ou.u32 >> 23) & 0xff) == 0xff) // float为inf转为half
    {
      e = maxExp - 1;
      if ((ou.u32 & 0x7fffff) == 0)
        inf_flag = 1;
      else
      {
        inf_flag = 0;
        s = (ou.u32 >> 31);
      }
    }
    else
    {
      e = biasExp + floor(ou.xl);
    }

    if (e > (maxExp - 1))
      printf("[double2uint16]Error: out of e range\n");
  }
  int16_t ind1, ind2;
  ind1 = e <= 0;
  ind2 = e > 0;
  if (ind1)
  {
    e = 0;
    m = round(x * pow(2, (biasExp - 1)) * maxBase);
  }
  if (ind2)
  {
    if (31 == e)
    {
      if (inf_flag)
        m = 0;
      else
        m = 1;
    }
    else
    {
      double xr;
      xr = x / pow(2, (e - biasExp)) - 1;
      m = round(xr * maxBase);
    }
  }

  ob = (s & 0x1) << 15 | (((e & 0x1f) << 10) + m);
  return ob;
}

static inline float intersection_area(const FaceDetectBox &a,
                                      const FaceDetectBox &b)
{
  if (a.xmin > b.xmax || a.xmax < b.xmin || a.ymin > b.ymax ||
      a.ymax < b.ymin)
  {
    // no intersection
    return 0.f;
  }

  float inter_width = std::min(a.xmax, b.xmax) - std::max(a.xmin, b.xmin);
  float inter_height = std::min(a.ymax, b.ymax) - std::max(a.ymin, b.ymin);

  return inter_width * inter_height;
}

static inline void qsort_descent_inplace(std::vector<FaceDetectBox> &datas,
                                         int left, int right)
{
  int i = left;
  int j = right;
  float p = datas[(left + right) / 2].score;

  while (i <= j)
  {
    while (datas[i].score > p)
      i++;

    while (datas[j].score < p)
      j--;

    if (i <= j)
    {
      // swap
      std::swap(datas[i], datas[j]);

      i++;
      j--;
    }
  }

  if (left < j)
    qsort_descent_inplace(datas, left, j);

  if (i < right)
    qsort_descent_inplace(datas, i, right);
}

static void qsort_descent_inplace(std::vector<FaceDetectBox> &datas)
{
  if (datas.empty())
    return;

  qsort_descent_inplace(datas, 0, static_cast<int>(datas.size() - 1));
}

static void nms_sorted_bboxes(const std::vector<FaceDetectBox> &bboxes,
                              std::vector<size_t> &picked,
                              float nms_threshold)
{
  picked.clear();

  const size_t n = bboxes.size();

  for (size_t i = 0; i < n; i++)
  {
    const FaceDetectBox &a = bboxes[i];

    int keep = 1;
    for (int j = 0; j < (int)picked.size(); j++)
    {
      const FaceDetectBox &b = bboxes[picked[j]];

      // intersection over union
      float inter_area = intersection_area(a, b);
      float union_area = a.area + b.area - inter_area;
      // LOG_PLUGIN_E("union_area: %.2f   %.2f\n", union_area, inter_area);
      //             float IoU = inter_area / union_area
      if (inter_area / union_area > nms_threshold)
        keep = 0;
    }

    if (keep)
      picked.push_back(i);
  }
}

// copy from src/layer/proposal.cpp
static std::vector<std::vector<float>> generate_anchors(
    int base_size, const std::vector<float> &ratios,
    const std::vector<float> &scales)
{
  int num_ratio = ratios.size();
  int num_scale = scales.size();

  std::vector<std::vector<float>> anchors(num_ratio * num_scale,
                                          std::vector<float>(4));

  const float cx = base_size * 0.5f;
  const float cy = base_size * 0.5f;

  for (int i = 0; i < num_ratio; i++)
  {
    float ar = ratios[i];

    int r_w = round(base_size / sqrt(ar));
    int r_h = round(r_w * ar); // round(base_size * sqrt(ar));

    for (int j = 0; j < num_scale; j++)
    {
      float scale = scales[j];

      float rs_w = r_w * scale;
      float rs_h = r_h * scale;

      float *anchor = anchors[i * num_scale + j].data();

      anchor[0] = cx - rs_w * 0.5f;
      anchor[1] = cy - rs_h * 0.5f;
      anchor[2] = cx + rs_w * 0.5f;
      anchor[3] = cy + rs_h * 0.5f;
    }
  }

  return anchors;
}

// static void generate_proposals(const std::vector<std::vector<float>>&
// anchors, int feat_stride, const int16_t *score_blob,
//                                const int16_t *bbox_blob,
//                                const int16_t *landmark_blob,
//                                int16_t prob_threshold,
//                                std::vector<FaceDetectBox> &faceobjects, int
//                                w, int h)
static void generate_proposals(const std::vector<std::vector<float>> &anchors,
                               int feat_stride, const int16_t *score_blob,
                               const int16_t *bbox_blob,
                               const int16_t *landmark_blob, int16_t fp16_th,
                               std::vector<FaceDetectBox> &faceobjects, int w,
                               int h)
{
  // LOG_PLUGIN_E("feature map: %d   %d\n", w, h);
  int shift = w * h;
  // generate face proposal from bbox deltas and shifted anchors
  const int num_anchors = anchors.size();
  // LOG_PLUGIN_E("num anchors: %d\n", num_anchors);
  for (int q = 0; q < num_anchors; q++)
  {
    const float *anchor = anchors[q].data();

    const int16_t *score = score_blob + (q + num_anchors) * shift;
    const int16_t *bbox = bbox_blob + (q * 4) * shift;
    const int16_t *landmark = landmark_blob + (q * 10) * shift;

    // shifted anchor
    float anchor_y = anchor[1];

    float anchor_w = anchor[2] - anchor[0];
    float anchor_h = anchor[3] - anchor[1];

    for (int i = 0; i < h; i++)
    {
      float anchor_x = anchor[0];

      for (int j = 0; j < w; j++)
      {
        int index = i * w + j;

        int16_t prob = score[index];

        if (prob >= fp16_th)
        {
          // LOG_PLUGIN_E("score[%d] = %.5f\n", index, prob);
          // apply center size
          float dx = half2float(bbox[index]);
          float dy = half2float(bbox[index + shift]);
          float dw = half2float(bbox[index + shift * 2]);
          float dh = half2float(bbox[index + shift * 3]);

          float cx = anchor_x + anchor_w * 0.5f;
          float cy = anchor_y + anchor_h * 0.5f;

          float pb_cx = cx + anchor_w * dx;
          float pb_cy = cy + anchor_h * dy;

          float pb_w = anchor_w * exp(dw);
          float pb_h = anchor_h * exp(dh);

          float x0 = pb_cx - pb_w * 0.5f;
          float y0 = pb_cy - pb_h * 0.5f;
          float x1 = pb_cx + pb_w * 0.5f;
          float y1 = pb_cy + pb_h * 0.5f;

          FaceDetectBox obj;
          obj.xmin = x0;
          obj.ymin = y0;
          obj.xmax = x1;
          obj.ymax = y1;
          obj.area = (y1 - y0) * (x1 - x0);
          // obj.landmarks.num_point = 5;
          obj.landmark[0] = cx + (anchor_w + 1) * half2float(landmark[index]);
          obj.landmark[1] =
              cy + (anchor_h + 1) * half2float(landmark[index + shift]);
          obj.landmark[2] =
              cx + (anchor_w + 1) * half2float(landmark[index + shift * 2]);
          obj.landmark[3] =
              cy + (anchor_h + 1) * half2float(landmark[index + shift * 3]);
          obj.landmark[4] =
              cx + (anchor_w + 1) * half2float(landmark[index + shift * 4]);
          obj.landmark[5] =
              cy + (anchor_h + 1) * half2float(landmark[index + shift * 5]);
          obj.landmark[6] =
              cx + (anchor_w + 1) * half2float(landmark[index + shift * 6]);
          obj.landmark[7] =
              cy + (anchor_h + 1) * half2float(landmark[index + shift * 7]);
          obj.landmark[8] =
              cx + (anchor_w + 1) * half2float(landmark[index + shift * 8]);
          obj.landmark[9] =
              cy + (anchor_h + 1) * half2float(landmark[index + shift * 9]);

          obj.score = half2float(prob);
          obj.id = 0;

          faceobjects.push_back(obj);
        }

        anchor_x += feat_stride;
      }

      anchor_y += feat_stride;
    }
  }
}

// [800, 1] box score
// [800, 4] box xywh
// [800, 10] landmark pred
void decode_tensor(std::vector<FaceDetectBox> &dets, const int feat_stride,
                   const int16_t *score_tensor, const int16_t *bbox_tensor,
                   const int16_t *landmark_tensor, int16_t fp16_th,
                   const FacePostProcessInfo_t *post_info, int grid_h,
                   int grid_w, const int layer_id)
{
  auto anchors = generate_anchors(default_retinaface_config.base_size,
                                  default_retinaface_config.ratios,
                                  default_retinaface_config.scales[layer_id]);

  std::vector<FaceDetectBox> strideObjs;
  generate_proposals(anchors, feat_stride, score_tensor, bbox_tensor,
                     landmark_tensor, fp16_th, strideObjs, grid_w, grid_h);

  dets.insert(dets.end(), strideObjs.begin(), strideObjs.end());
}

int lynFacePostProcess(FacePostProcessInfo_t *post_info)
{
  int16_t *output_tensor = nullptr;
  FaceDetectInfo *detectInfo = nullptr;
#ifdef LYNXI_PLUGIN
  output_tensor = (int16_t *)lynPluginGetVirtAddr(post_info->output_tensor);
  if (output_tensor == nullptr)
  {
    LOG_PLUGIN_E("get output tensor addr error\n");
    return -1;
  }

  detectInfo = (FaceDetectInfo *)lynPluginGetVirtAddr(post_info->detectInfo);
  if (detectInfo == nullptr)
  {
    LOG_PLUGIN_E("get detectInfo addr error\n");
    return -1;
  }
#else
  output_tensor = (int16_t *)post_info->output_tensor;
  detectInfo = post_info->detectInfo;
#endif
  int layer0_grid_h = post_info->height / default_retinaface_config.strides[0];
  int layer0_grid_w = post_info->width / default_retinaface_config.strides[0];

  int16_t *score_tensor0 = (int16_t *)output_tensor;
  int16_t *bbox_tensor0 =
      score_tensor0 + (layer0_grid_h * layer0_grid_w * 2 *
                       default_retinaface_config.num_anchor);
  int16_t *landmark_tensor0 =
      bbox_tensor0 + (layer0_grid_h * layer0_grid_w * 4 *
                      default_retinaface_config.num_anchor);

  int layer1_grid_h = post_info->height / default_retinaface_config.strides[1];
  int layer1_grid_w = post_info->width / default_retinaface_config.strides[1];
  int16_t *score_tensor1 =
      landmark_tensor0 + (layer0_grid_h * layer0_grid_w * 10 *
                          default_retinaface_config.num_anchor);
  int16_t *bbox_tensor1 =
      score_tensor1 + (layer1_grid_h * layer1_grid_w * 2 *
                       default_retinaface_config.num_anchor);
  int16_t *landmark_tensor1 =
      bbox_tensor1 + (layer1_grid_h * layer1_grid_w * 4 *
                      default_retinaface_config.num_anchor);

  int layer2_grid_h = post_info->height / default_retinaface_config.strides[2];
  int layer2_grid_w = post_info->width / default_retinaface_config.strides[2];
  int16_t *score_tensor2 =
      landmark_tensor1 + (layer1_grid_h * layer1_grid_w * 10 *
                          default_retinaface_config.num_anchor);
  int16_t *bbox_tensor2 =
      score_tensor2 + (layer2_grid_h * layer2_grid_w * 2 *
                       default_retinaface_config.num_anchor);
  int16_t *landmark_tensor2 =
      bbox_tensor2 + (layer2_grid_h * layer2_grid_w * 4 *
                      default_retinaface_config.num_anchor);

  float resize_scale;
  if (post_info->ori_height > post_info->ori_width)
  {
    resize_scale = (float)post_info->height / post_info->ori_height;
  }
  else
  {
    resize_scale = (float)post_info->width / post_info->ori_width;
  }

  std::vector<FaceDetectBox> dets;

  int16_t box_score_threshold = float2half(post_info->score_threshold);
  // stride 8
  decode_tensor(dets, 32, score_tensor0, bbox_tensor0, landmark_tensor0,
                box_score_threshold, post_info, layer0_grid_h, layer0_grid_w,
                0);

  // stride 16
  decode_tensor(dets, 16, score_tensor1, bbox_tensor1, landmark_tensor1,
                box_score_threshold, post_info, layer1_grid_h, layer1_grid_w,
                1);

  // stride 32
  decode_tensor(dets, 8, score_tensor2, bbox_tensor2, landmark_tensor2,
                box_score_threshold, post_info, layer2_grid_h, layer2_grid_w,
                2);

  // global sort inplace
  qsort_descent_inplace(dets);

  // apply nms
  std::vector<size_t> picked;
  nms_sorted_bboxes(dets, picked, post_info->nms_threshold);

  detectInfo->boxesNum = std::min((int)picked.size(), BOX_MAX_NUM);

  for (int i = 0; i < detectInfo->boxesNum; i++)
  {
    int index = picked[i];

    // clip to image size
    float x0 = dets[index].xmin;
    float y0 = dets[index].ymin;
    float x1 = dets[index].xmax;
    float y1 = dets[index].ymax;

    x0 = std::max(std::min(x0, (float)post_info->width - 1), 0.f);
    y0 = std::max(std::min(y0, (float)post_info->height - 1), 0.f);
    x1 = std::max(std::min(x1, (float)post_info->width - 1), 0.f);
    y1 = std::max(std::min(y1, (float)post_info->height - 1), 0.f);

    detectInfo->boxes[i].xmin = x0 / resize_scale;
    detectInfo->boxes[i].ymin = y0 / resize_scale;
    detectInfo->boxes[i].xmax = x1 / resize_scale;
    detectInfo->boxes[i].ymax = y1 / resize_scale;

    if (static_cast<int>(detectInfo->boxes[i].xmax) > post_info->ori_width - 1)
      detectInfo->boxes[i].xmax = post_info->ori_width - 1;
    if (static_cast<int>(detectInfo->boxes[i].xmin) < 0)
      detectInfo->boxes[i].xmin = 0;
    if (static_cast<int>(detectInfo->boxes[i].ymax) > post_info->ori_height - 1)
      detectInfo->boxes[i].ymax = post_info->ori_height - 1;
    if (static_cast<int>(detectInfo->boxes[i].ymin) < 0)
      detectInfo->boxes[i].ymin = 0;

    int num = sizeof(dets[index].landmark) / sizeof(float) / 2;
    for (int j = 0; j < num; j++)
    {
      detectInfo->boxes[i].landmark[2 * j + 0] =
          dets[index].landmark[2 * j + 0] / resize_scale;
      detectInfo->boxes[i].landmark[2 * j + 1] =
          dets[index].landmark[2 * j + 1] / resize_scale;
    }

    detectInfo->boxes[i].score = dets[index].score;
    detectInfo->boxes[i].id = dets[index].id;
  }

  return 0;
}