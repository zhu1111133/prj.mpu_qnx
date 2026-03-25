#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#include <iostream>
#pragma GCC diagnostic pop
#include <opencv2/opencv.hpp>
#include <string>
#include <vector>

#include "base/algorithm.h"
#include "base/perception_common.h"
#include "bpu_dnn.h"
#include "yuv_draw_rect.h"

#include "hobot/dnn/hb_dnn.h"
#include "hobot/hb_ucp.h"
#include "hobot/hb_ucp_sys.h"

#define vio_test_pr_fmt(fmt)                                                   \
  "[SCENARIO BPU DNN]:[%s][%d]" fmt, __func__, __LINE__

using namespace std;
using namespace cv;

#define ALIGN(value, alignment) (((value) + ((alignment)-1)) & ~((alignment)-1))
#define ALIGN_32(value) ALIGN(value, 32)
#define ALIGN_16(value) ALIGN(value, 16)

hbDNNPackedHandle_t g_packed_dnn_handle;
hbDNNHandle_t g_dnn_handle;
#define MAX_PIPE_ID_USE (24)
#define MAX_TENSOR_INPUT_COUNT (3)
#define MAX_TENSOR_OUTPUT_COUNT (32)
int32_t  ucp_input_buffer_alloced[MAX_PIPE_ID_USE][MAX_TENSOR_INPUT_COUNT] = {0};
int32_t  ucp_output_buffer_alloced[MAX_PIPE_ID_USE][MAX_TENSOR_OUTPUT_COUNT] = {0};
hbUCPSysMem ucp_input_buffer_group[MAX_PIPE_ID_USE][MAX_TENSOR_INPUT_COUNT] = {0};
hbUCPSysMem ucp_output_buffer_group[MAX_PIPE_ID_USE][MAX_TENSOR_OUTPUT_COUNT] = {0};


#define HB_CHECK_SUCCESS(value, errmsg)             \
  do {                                              \
    /*value can be call of function*/               \
    auto ret_code = value;                          \
    if (ret_code != 0) {                            \
      printf("{%s}, error code: {%d}", errmsg, ret_code); \
      return ret_code;                              \
    }                                               \
  } while (0);

std::vector<std::vector<std::vector<int>>> g_points_;

/**
 * Config definition for Fcos
 */
struct QATFcosConfig {
  std::vector<int> strides;
  int class_num;
  std::vector<std::string> class_names;
  std::string det_name_list;
  std::vector<std::vector<int>> feat_size;

  std::string Str() {
    std::stringstream ss;
    ss << "strides: ";
    for (const auto &stride : strides) {
      ss << stride << " ";
    }
    ss << "; class_num: " << class_num;
    return ss.str();
  }
};

typedef struct {
  int16_t _max_id;
  int16_t _max_val;
  int16_t h_index;
  int16_t w_index;
  int16_t _padding[4]; // skip 8 bytes only for padding
  int16_t score[80];
  int16_t bbox[4];
  int16_t centerness;
  int8_t _data[6]; // 6 byte align for filter data
} Filter2DData;

#define CLAMP(x, min, max) ((x) > (max) ? (max) : ((x) < (min) ? (min) : (x)))

Bbox Distance2BBox(const std::vector<int> &point, const  int16_t *bbox,
                   const float scale, int stride, int max_h, int max_w) {
  Bbox rect{};
  float x1 = point[0] - bbox[0] * scale * stride;
  float y1 = point[1] - bbox[1] * scale * stride;
  float x2 = point[0] + bbox[2] * scale * stride;
  float y2 = point[1] + bbox[3] * scale * stride;
  rect.xmin = CLAMP(x1, 0, max_w);
  rect.ymin = CLAMP(y1, 0, max_h);
  rect.xmax = CLAMP(x2, 0, max_w);
  rect.ymax = CLAMP(y2, 0, max_h);
  return rect;
}


void GetOriginImgInfo(std::unordered_map<std::string, std::vector<int>> &res,
                      std::string file_name) {
  std::ifstream fIn(file_name);
  if (fIn) {
    std::string str;
    while (std::getline(fIn, str)) {
      std::istringstream lineStream(str);
      std::vector<std::string> tokens;
      while (std::getline(lineStream, str, ' ')) {
        tokens.push_back(str);
      }
      if (tokens.size() == 3) {
        res[tokens[0]].push_back(std::stof(tokens[1]));
        res[tokens[0]].push_back(std::stof(tokens[2]));
      }
    }
  }
  assert(res.size() == 5000);
}


QATFcosConfig default_qat_fcos_config = {
    {{8, 16, 32, 64, 128}},
    80,
    {"person",        "bicycle",      "car",
     "motorcycle",    "airplane",     "bus",
     "train",         "truck",        "boat",
     "traffic light", "fire hydrant", "stop sign",
     "parking meter", "bench",        "bird",
     "cat",           "dog",          "horse",
     "sheep",         "cow",          "elephant",
     "bear",          "zebra",        "giraffe",
     "backpack",      "umbrella",     "handbag",
     "tie",           "suitcase",     "frisbee",
     "skis",          "snowboard",    "sports ball",
     "kite",          "baseball bat", "baseball glove",
     "skateboard",    "surfboard",    "tennis racket",
     "bottle",        "wine glass",   "cup",
     "fork",          "knife",        "spoon",
     "bowl",          "banana",       "apple",
     "sandwich",      "orange",       "broccoli",
     "carrot",        "hot dog",      "pizza",
     "donut",         "cake",         "chair",
     "couch",         "potted plant", "bed",
     "dining table",  "toilet",       "tv",
     "laptop",        "mouse",        "remote",
     "keyboard",      "cell phone",   "microwave",
     "oven",          "toaster",      "sink",
     "refrigerator",  "book",         "clock",
     "vase",          "scissors",     "teddy bear",
     "hair drier",    "toothbrush"},
     "",
     {{64, 64}, {32, 32}, {16, 16}, {8, 8}, {4, 4}},
    };


struct ScoreId {
  float score;
  int id;
};

float score_threshold_ = 0.50;
float nms_threshold_ = 0.65;
int nms_top_k_ = 5000;
QATFcosConfig fcos_config_ = default_qat_fcos_config;

template <typename T> struct Parsing_s {
  std::vector<T> seg;
  int32_t num_classes = 0;
  int32_t width = 0;
  int32_t height = 0;
};

// static uint8_t bgr_putpalette[] = {
//     128, 64,  128, 244, 35,  232, 70,  70,  70,  102, 102, 156, 190, 153, 153,
//     153, 153, 153, 250, 170, 30,  220, 220, 0,   107, 142, 35,  152, 251, 152,
//     0,   130, 180, 220, 20,  60,  255, 0,   0,   0,   0,   142, 0,   0,   70,
//     0,   60,  100, 0,   80,  100, 0,   0,   230, 119, 11,  32};

#define BSWAP_32(x) static_cast<int32_t>(__builtin_bswap32(x))

#define r_int32(x, big_endian)                                                 \
  (big_endian) ? BSWAP_32((x)) : static_cast<int32_t>((x))

float DequantiScale(int32_t data, bool big_endian, float &scale_value) {
  return static_cast<float>(r_int32(data, big_endian)) * scale_value;
}



int32_t read_pym_y_data(hbDNNTensor *input_tensor,
                          char *address, uint16_t width, uint16_t height, int32_t copy) {
  int stride = input_tensor->properties.validShape.dimensionSize[2];
  vio_print_dbg("pym width=%d, height=%d, stride=%d \n", width, height,
                 stride);

  if (width > stride || address == NULL) {
    vio_print_err("invaid pym paramter\n");
    return -1;
  }

  if (copy == 1) {
	  uint8_t *data = (uint8_t *)address;
	  // padding Y
	  uint8_t *y_data =
	      reinterpret_cast<uint8_t *>(input_tensor->sysMem.virAddr);
	  for (int32_t h = 0; h < height; ++h) {
	    auto *raw = y_data + h * stride;
	    memcpy(raw, data, width);
	    data += width;
	  }
  } else {
	 input_tensor->sysMem.virAddr = address;
	 vio_print_dbg("no copy from pym buffer to bpu input, input viraddr =%p", address);
  }
  return 0;
}


int32_t read_pym_uv_data(hbDNNTensor *input_tensor,
                          char *address, uint16_t width, uint16_t height, int32_t copy) {

  int stride = ALIGN_16(width);
  vio_print_dbg("pym uv width=%d, height=%d, stride=%d \n", width, height,
                 stride);
		  
  if (address == NULL) {
    vio_print_err("invaid pym paramter\n");
    return -1;
  }

  if (copy == 1) {
	  uint8_t *data = (uint8_t *)address;
	  // padding uv
	  uint8_t *uv_data =
	      reinterpret_cast<uint8_t *>(input_tensor->sysMem.virAddr);
	  for (int32_t h = 0; h < height / 2; ++h) {
	    auto *raw = uv_data + h * stride;
	    memcpy(raw, data, width);
	    data += width;
	  }
  } else {
	 input_tensor->sysMem.virAddr = address;
	 vio_print_dbg("no copy from pym buffer to bpu input, input viraddr =%p", address);
  }
  return 0;
}



int32_t bpu_dnn_init(const char *bpu_hbm_file) {

  /**===============================================================
   * Step1: load model
   * ===============================================================*/
  std::cout << "[INFO] model is: " << bpu_hbm_file << std::endl;
  
  // 第一步加载模型
  const char* model_file_name = bpu_hbm_file;
  hbDNNInitializeFromFiles(&g_packed_dnn_handle, &model_file_name, 1);

  // 第二步获取模型名称
  const char **model_name_list;
  int model_count = 0;
  hbDNNGetModelNameList(&model_name_list, &model_count, g_packed_dnn_handle);

  // 第三步获取dnn_handle
  hbDNNGetModelHandle(&g_dnn_handle, g_packed_dnn_handle, model_name_list[0]);

  std::cout << "[INFO] Load model succedded!" << std::endl;

  return 0;
}

void yolo5_nms(std::vector<Detection> &input, float iou_threshold, int top_k,
               std::vector<Detection> &result, bool suppress) {
  // sort order by score desc
  std::stable_sort(input.begin(), input.end(), std::greater<Detection>());

  std::vector<bool> skip(input.size(), false);

  // pre-calculate boxes area
  std::vector<float> areas;
  areas.reserve(input.size());
  for (size_t i = 0; i < input.size(); i++) {
    float width = input[i].bbox.xmax - input[i].bbox.xmin;
    float height = input[i].bbox.ymax - input[i].bbox.ymin;
    areas.push_back(width * height);
  }

  int count = 0;
  for (size_t i = 0; count < top_k && i < skip.size(); i++) {
    if (skip[i]) {
      continue;
    }
    skip[i] = true;
    ++count;

    for (size_t j = i + 1; j < skip.size(); ++j) {
      if (skip[j]) {
        continue;
      }
      if (suppress == false) {
        if (input[i].id != input[j].id) {
          continue;
        }
      }

      // intersection area
      float xx1 = std::max(input[i].bbox.xmin, input[j].bbox.xmin);
      float yy1 = std::max(input[i].bbox.ymin, input[j].bbox.ymin);
      float xx2 = std::min(input[i].bbox.xmax, input[j].bbox.xmax);
      float yy2 = std::min(input[i].bbox.ymax, input[j].bbox.ymax);

      if (xx2 > xx1 && yy2 > yy1) {
        float area_intersection = (xx2 - xx1) * (yy2 - yy1);
        float iou_ratio =
            area_intersection / (areas[j] + areas[i] - area_intersection);
        if (iou_ratio > iou_threshold) {
          skip[j] = true;
        }
      }
    }
    result.push_back(input[i]);
  }
}

int Fcos_PostProcess(hbDNNTensor *tensors,
                     uint16_t input_width, uint16_t input_height,
                     Perception *perception) {
  perception->type = Perception::DET;
  for (int i = 0; i < 5; i++) {
    hbUCPMemFlush(&(tensors[i].sysMem), HB_SYS_MEM_CACHE_INVALIDATE);
  }

  if (g_points_.empty()) {
    g_points_.resize(5);
    for (int i = 0; i < 5; i++) {
      // NHWC
      int feature_height = fcos_config_.feat_size[i][0];
      int feature_width =  fcos_config_.feat_size[i][1];
      int stride = fcos_config_.strides[i];
      std::vector<std::vector<int>> &ps = g_points_[i];
      int half_stride = stride / 2;
      for (int h = 0; h < feature_height; ++h) {
        for (int w = 0; w < feature_width; ++w) {
          int x = w * stride + half_stride;
          int y = h * stride + half_stride;
          ps.push_back({x, y});
        }
      }
    }
  }

  std::vector<std::vector<ScoreId>> scores;
  std::vector<Detection> dets;

  int ori_h = input_width;
  int ori_w = input_height;
  int input_h = input_width;
  int input_w = input_height;
  float w_scale;
  float h_scale;

  w_scale = static_cast<float>(ori_w) / input_w;
  h_scale = static_cast<float>(ori_h) / input_h;

  for (int i = 0; i < 5; i++) {
    // NHWC
    int feature_width = fcos_config_.feat_size[i][1];
 
    auto box_num = tensors[i * 6].properties.validShape.dimensionSize[0];
    // auto max_value = reinterpret_cast<int16_t*>(tensors[i*6].sysMem.virAddr);
    auto max_ids =  reinterpret_cast<int16_t*>(tensors[i*6 + 1].sysMem.virAddr);

    auto coords = reinterpret_cast<int16_t*>(tensors[i*6 + 2].sysMem.virAddr);

    auto qscores = reinterpret_cast<int16_t*>(tensors[i*6 + 3].sysMem.virAddr);
    auto score_scale = tensors[i* 6 + 3].properties.scale.scaleData[0];
    auto score_stride = tensors[i* 6 + 3].properties.stride[0] / tensors[i* 6 + 3].properties.stride[1];

    auto qbbox = reinterpret_cast<int16_t*>(tensors[i*6 + 4].sysMem.virAddr);
    auto bbox_scale = tensors[i* 6 + 4].properties.scale.scaleData[0];
    auto bbox_stride = tensors[i* 6 + 4].properties.stride[0] / tensors[i* 6 + 4].properties.stride[1];

    auto qcenterness = reinterpret_cast<int16_t*>(tensors[i*6 + 5].sysMem.virAddr);
    auto centerness_stride = tensors[i* 6 + 5].properties.stride[0] / tensors[i* 6 + 5].properties.stride[1];
    auto centerness_scale = tensors[i* 6 + 5].properties.scale.scaleData[0];
    for (int box_id = 0; box_id < box_num; box_id++) {
      float centerness =
          1 / (1 + exp(-(qcenterness[box_id * centerness_stride] * centerness_scale)));
      float score_threshold_middle =
          -std::log(centerness / (score_threshold_ * score_threshold_) - 1);

      auto max_id = max_ids[box_id];
      float score_max = qscores[box_id * score_stride + max_id] * score_scale;
      if (score_max > score_threshold_middle) {
        Detection det;
        int point_idx = coords[box_id * 2] * feature_width + coords[box_id *2 + 1];
        det.bbox = Distance2BBox(g_points_[i][point_idx], qbbox + box_id * bbox_stride, bbox_scale,
                                 fcos_config_.strides[i], 512, 512);
 
		det.bbox.xmin *= w_scale;
		det.bbox.xmax *= w_scale;
		det.bbox.ymin *= h_scale;
		det.bbox.ymax *= h_scale;

		auto score = qscores + box_id * score_stride;
        for (int j = 0; j < 80; j++) {
          float cls_score = score[j] * score_scale;
          if (cls_score > score_threshold_middle) {
            float score = 1 / (1 + exp(-cls_score));
            score = std::sqrt(score * centerness);
            det.score = score;
            det.class_name = fcos_config_.class_names[j].c_str();
            det.id = j;
            dets.push_back(det);
          }
        }
      } 
    }
  }

  yolo5_nms(dets, 0.6, 100, perception->det, false);

  return 0;
}





int prepare_tensor(hbDNNTensor *input_tensor, hbDNNTensor *output_tensor,
                   hbDNNHandle_t dnn_handle,uint32_t pipe_id) {
  int input_count = 0;
  int output_count = 0;
  hbDNNGetInputCount(&input_count, dnn_handle);
  hbDNNGetOutputCount(&output_count, dnn_handle);

  /** Tips:
   * For input memory size in most cases:
   * *   input_memSize = input[i].properties.alignedByteSize
   * but here for dynamic stride of y and uv，alignedByteSize is not fixed
   * For output memory size:
   * *   output_memSize = output[i].properties.alignedByteSize
   */
  hbDNNTensor *input = input_tensor;
  for (int i = 0; i < input_count; i++) {
        hbDNNGetInputTensorProperties(&input[i].properties, dnn_handle, i);

    /** Tips:
     * For input tensor, usually need to pad the input data according to stride obtained from properties.
     * but here for dynamic stride of y and uv，user needs to specify a value which should be 32 bytes aligned for the -1 position in stride.
     * */
    auto dim_len = input[i].properties.validShape.numDimensions;
    for (int32_t dim_i = dim_len - 1; dim_i >= 0; --dim_i) {
      if (input[i].properties.stride[dim_i] == -1) {
        auto cur_stride =
            input[i].properties.stride[dim_i + 1] *
            input[i].properties.validShape.dimensionSize[dim_i + 1];
        input[i].properties.stride[dim_i] = ALIGN_32(cur_stride);
      }
    }

	int input_memSize = input[i].properties.stride[0] *
                        input[i].properties.validShape.dimensionSize[0];

		vio_print_dbg("input_memSize[%d]= %d, properties.stride=%ld,dimemsionSize =%d",
			i, input_memSize, input[i].properties.stride[0], input[i].properties.validShape.dimensionSize[0]);
		if (ucp_input_buffer_alloced[pipe_id][i] == 0)  {
			hbUCPMallocCached(&ucp_input_buffer_group[pipe_id][i], input_memSize, 0);
			input[i].sysMem = ucp_input_buffer_group[pipe_id][i];
			ucp_input_buffer_alloced[pipe_id][i] = 1;
		} else {
			input[i].sysMem = ucp_input_buffer_group[pipe_id][i];
		}
  }

  hbDNNTensor *output = output_tensor;
  for (int i = 0; i < output_count; i++) {
	hbDNNGetOutputTensorProperties(&output[i].properties, dnn_handle, i);
	int output_memSize = output[i].properties.alignedByteSize;

	if(ucp_output_buffer_alloced[pipe_id][i] == 0) {
	    hbUCPMallocCached(&ucp_output_buffer_group[pipe_id][i], output_memSize, 0);
	    output[i].sysMem = ucp_output_buffer_group[pipe_id][i];
	    ucp_output_buffer_alloced[pipe_id][i] = 1;
	}else {
	    output[i].sysMem = ucp_output_buffer_group[pipe_id][i];
	}

  }
  return 0;
}


int32_t bpu_dnn_process(uint32_t pipe_id, char *address, uint16_t width,
                        uint16_t height, int32_t bpu_run_multicore) {
	int32_t ret = 0;
	vio_print_dbg("start pipe_id=%d\n", pipe_id);
    int32_t copy_from_pym = 0;
    // void * tmp_input_y_address;
    // void * tmp_input_uv_address;
	char *uv_address;
	int32_t stride;
	int output_height;
	int output_width;

    std::vector<hbDNNTensor> input_tensors;
    std::vector<hbDNNTensor> output_tensors;
    int input_count = 0;
    int output_count = 0;
	
    //第四步准备输入输出数据
    hbDNNGetInputCount(&input_count, g_dnn_handle);
    hbDNNGetOutputCount(&output_count, g_dnn_handle);
	if (input_count != 2) {
		vio_print_err("invalid input_count=%d\n", input_count);
		return -1;
	}
	if (output_count < 1) {
		vio_print_err("invalid output_count=%d\n", output_count);
		return -1;
	}
	input_tensors.resize(input_count);
	output_tensors.resize(output_count);
	prepare_tensor(input_tensors.data(), output_tensors.data(), g_dnn_handle, pipe_id);

	// tmp_input_y_address = input_tensors[0].sysMem.virAddr;
	// tmp_input_uv_address = input_tensors[1].sysMem.virAddr;

	ret = read_pym_y_data(&input_tensors[0], address, width, height, copy_from_pym);
	if (ret < 0)
		return ret;

	stride = ALIGN_16(width);
	vio_print_dbg("pym stride =%d\n", stride);
	uv_address = address + stride * height;
	ret = read_pym_uv_data(&input_tensors[1], uv_address, width, height, copy_from_pym);
	if (ret < 0)
		return ret;

	// 第五步清输入数据cache
	//input_tensors[1].sysMem.virAddr = address + 512*512;
	hbUCPMemFlush(&input_tensors[0].sysMem, HB_SYS_MEM_CACHE_CLEAN);
	hbUCPMemFlush(&input_tensors[1].sysMem, HB_SYS_MEM_CACHE_CLEAN);

	// 第六步创建异步推理任务
	hbDNNTensor *output = output_tensors.data();
	hbUCPTaskHandle_t task_handle{nullptr};
	hbDNNInferV2(&task_handle, output, input_tensors.data(), g_dnn_handle);

	// 第七步提交任务
	hbUCPSchedParam infer_sched_param;

	if (bpu_run_multicore != 1) {
		HB_UCP_INITIALIZE_SCHED_PARAM(&infer_sched_param);
	} else {
	    infer_sched_param.priority = HB_UCP_PRIORITY_LOWEST;
	    infer_sched_param.deviceId = 0U;
	    infer_sched_param.customId = 0;
		if (pipe_id < 4) {
			infer_sched_param.backend = HB_UCP_BPU_CORE_0;
		}
		else if (pipe_id >=4 && pipe_id < 8) {
			infer_sched_param.backend = HB_UCP_BPU_CORE_1;
		} else{
			infer_sched_param.backend = HB_UCP_BPU_CORE_2;
		}
	}

	hbUCPSubmitTask(task_handle, &infer_sched_param);

	// 第八步等待任务结束
	hbUCPWaitTaskDone(task_handle, 0);

    //第九步获取输出处理size属性
	for (int i = 0; i < output_count; i++) {
	  hbUCPMemFlush(&(output_tensors[i].sysMem), HB_SYS_MEM_CACHE_INVALIDATE);
	  hbDNNTensorProperties &output_properties = output_tensors[i].properties;
	  hbDNNGetTaskOutputTensorProperties(&output_properties, task_handle, 0, i);
	  output_height = output_properties.validShape.dimensionSize[1];
	  output_width = output_properties.validShape.dimensionSize[2];
	  vio_print_dbg("output_height=%d, output_width =%d", output_height, output_width);
	}

	// 第十步解析模型输出
	std::vector<Detection> dets;
	Perception *p_perception =  new Perception;
	p_perception->type = Perception::DET;
	Fcos_PostProcess(output, width, height, p_perception);
	vio_print_dbg("pipe_id = %u, detection size =%lu", pipe_id, p_perception->det.size());

	//draw line
	char *y_addr = address;
	char *uv_addr = address + width * height;
	int buf_w = width;
	int buf_h = height;
	int plane_size = buf_w * buf_h;

	vio_print_dbg("BPUCASE: y_addr %lx uv_addr %lx end buf %lx size %d x %d \n",
	             (uintptr_t)y_addr, (uintptr_t)uv_addr, ((uintptr_t)uv_addr + (uintptr_t)plane_size / 2), buf_w, buf_h);
	stYuvBuffInfo yuvBuffInfo;
	yuvBuffInfo.width = buf_w;
	yuvBuffInfo.height = buf_h;
	yuvBuffInfo.pYBuff = (uInt8 *)y_addr;
	yuvBuffInfo.pUVBuff = (uInt8 *)uv_addr;
	yuvBuffInfo.yuvType = TYPE_YUV420SP_NV12;

	uInt16 rect_left;
	uInt16 rect_top;
	uInt16 rect_right;
	uInt16 rect_bottom;
	Bbox bbox;
	int div = 1;

	for (size_t i = 0; i < p_perception->det.size(); i++) {

		if (strcmp(p_perception->det[i].class_name, "person") == 0 &&
		    p_perception->det[i].score > score_threshold_) {

		  bbox = p_perception->det[i].bbox;
		  rect_left = (uInt16)bbox.xmin / div;
		  rect_top = (uInt16)bbox.ymin / div;
		  rect_right = (uInt16)bbox.xmax / div,
		  rect_bottom = (uInt16)bbox.ymax / div;

		  vio_print_dbg("person_box %lu Draw Rect: left: %u, top: %u,"
		                 "right: %u, bottom: %u\n",
		                 i, rect_left, rect_top, rect_right, rect_bottom);

		  yuv_draw_rect(&yuvBuffInfo, rect_left, rect_top, rect_right, rect_bottom,
		                YUV_GREEN, 10);

		} else if (strcmp(p_perception->det[i].class_name, "car") == 0 &&
		           p_perception->det[i].score > score_threshold_) {

		  bbox = p_perception->det[i].bbox;
		  rect_left = (uInt16)bbox.xmin / div;
		  rect_top = (uInt16)bbox.ymin / div;
		  rect_right = (uInt16)bbox.xmax / div,
		  rect_bottom = (uInt16)bbox.ymax / div;

		  vio_print_dbg("car_box %lu Draw Rect: left: %d, top: %d,"
		                 "right: %d, bottom: %d\n",
		                 i, rect_left, rect_top, rect_right, rect_bottom);

		  yuv_draw_rect(&yuvBuffInfo, rect_left, rect_top, rect_right, rect_bottom,
		                YUV_YELLOW, 10);
		}
	}

	hb_mem_flush_buf_with_vaddr((uint64_t)y_addr, 512*512);
	hb_mem_flush_buf_with_vaddr((uint64_t)uv_addr, 512*512/2);

	delete p_perception;

	// 释放任务
	hbUCPReleaseTask(task_handle);

	return 0;
}

void bpu_dnn_mem_release(void) {
	for (int pipe_id = 0; pipe_id < MAX_PIPE_ID_USE; pipe_id++) {
		for (int i = 0; i < MAX_TENSOR_INPUT_COUNT; i++) {
			if(ucp_input_buffer_alloced[pipe_id][i] == 1) {
				hbUCPFree(&ucp_input_buffer_group[pipe_id][i]);
				ucp_input_buffer_alloced[pipe_id][i] = 0;
			}
		}

		for (int j = 0; j < MAX_TENSOR_OUTPUT_COUNT; j++) {
			if(ucp_output_buffer_alloced[pipe_id][j] == 1) {
				hbUCPFree(&ucp_output_buffer_group[pipe_id][j]);
				ucp_output_buffer_alloced[pipe_id][j] = 0;
			}
		}
	}
}

void bpu_dnn_deinit(void) {
	// 释放内存
	bpu_dnn_mem_release();
	// 释放模型
	hbDNNRelease(g_packed_dnn_handle);
	std::cout << "[INFO] Offload model successfully!" << std::endl;
}
