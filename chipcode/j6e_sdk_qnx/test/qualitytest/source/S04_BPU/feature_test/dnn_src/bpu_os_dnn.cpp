#include <iostream>
#include <opencv2/opencv.hpp>
#include <string>
#include <vector>

#include "base/algorithm.h"
#include "base/perception_common.h"
#include "bpu_os_dnn.h"
#include "yuv_draw_rect.h"

#include "hobot/dnn/hb_dnn.h"
#include "hobot/hb_ucp.h"
#include "hobot/hb_ucp_sys.h"

#define vio_test_pr_fmt(fmt) \
	"[SCENARIO BPU DNN]:[%s][%d]" fmt, __func__, __LINE__

using namespace std;
using namespace cv;

hbDNNPackedHandle_t g_packed_dnn_handle;
hbDNNHandle_t	    g_dnn_handle;

// std::vector<std::vector<std::vector<int> > > g_points_;

/**
 * Config definition for Fcos
 */
struct QATFcosConfig {
	std::vector<int> strides;
	int		 class_num;
	// std::vector<std::string> class_names;
	const char	*class_names[80];
	std::string	 det_name_list;

	std::string Str()
	{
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
	int8_t	_data[6]; // 6 byte align for filter data
} Filter2DData;

#define CLAMP(x, min, max) ((x) > (max) ? (max) : ((x) < (min) ? (min) : (x)))

Bbox Distance2BBox(const std::vector<int> &point, const Filter2DData &box_info,
		   const float *scale, int stride, int max_h, int max_w)
{
	Bbox  rect{};
	float x1 = point[0] - box_info.bbox[0] * scale[0] * stride;
	float y1 = point[1] - box_info.bbox[1] * scale[1] * stride;
	float x2 = point[0] + box_info.bbox[2] * scale[2] * stride;
	float y2 = point[1] + box_info.bbox[3] * scale[3] * stride;
	rect.xmin = CLAMP(x1, 0, max_w);
	rect.ymin = CLAMP(y1, 0, max_h);
	rect.xmax = CLAMP(x2, 0, max_w);
	rect.ymax = CLAMP(y2, 0, max_h);
	return rect;
}

void GetOriginImgInfo(std::unordered_map<std::string, std::vector<int> > &res,
		      std::string file_name)
{
	std::ifstream fIn(file_name);
	if (fIn) {
		std::string str;
		while (std::getline(fIn, str)) {
			std::istringstream	 lineStream(str);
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
	{ { 8, 16, 32, 64, 128 } },
	80,
	{ "person",	   "bicycle",	   "car",
	  "motorcycle",	   "airplane",	   "bus",
	  "train",	   "truck",	   "boat",
	  "traffic light", "fire hydrant", "stop sign",
	  "parking meter", "bench",	   "bird",
	  "cat",	   "dog",	   "horse",
	  "sheep",	   "cow",	   "elephant",
	  "bear",	   "zebra",	   "giraffe",
	  "backpack",	   "umbrella",	   "handbag",
	  "tie",	   "suitcase",	   "frisbee",
	  "skis",	   "snowboard",	   "sports ball",
	  "kite",	   "baseball bat", "baseball glove",
	  "skateboard",	   "surfboard",	   "tennis racket",
	  "bottle",	   "wine glass",   "cup",
	  "fork",	   "knife",	   "spoon",
	  "bowl",	   "banana",	   "apple",
	  "sandwich",	   "orange",	   "broccoli",
	  "carrot",	   "hot dog",	   "pizza",
	  "donut",	   "cake",	   "chair",
	  "couch",	   "potted plant", "bed",
	  "dining table",  "toilet",	   "tv",
	  "laptop",	   "mouse",	   "remote",
	  "keyboard",	   "cell phone",   "microwave",
	  "oven",	   "toaster",	   "sink",
	  "refrigerator",  "book",	   "clock",
	  "vase",	   "scissors",	   "teddy bear",
	  "hair drier",	   "toothbrush" },
	""
};

struct ScoreId {
	float score;
	int   id;
};

float	      score_threshold_ = 0.50;
float	      nms_threshold_ = 0.65;
int	      nms_top_k_ = 5000;
QATFcosConfig fcos_config_ = default_qat_fcos_config;

template <typename T> struct Parsing_s {
	std::vector<T> seg;
	int32_t	       num_classes = 0;
	int32_t	       width = 0;
	int32_t	       height = 0;
};

static uint8_t bgr_putpalette[] = { 128, 64,  128, 244, 35,  232, 70,  70,  70,
				    102, 102, 156, 190, 153, 153, 153, 153, 153,
				    250, 170, 30,  220, 220, 0,	  107, 142, 35,
				    152, 251, 152, 0,	130, 180, 220, 20,  60,
				    255, 0,   0,   0,	0,   142, 0,   0,   70,
				    0,	 60,  100, 0,	80,  100, 0,   0,   230,
				    119, 11,  32 };

#define BSWAP_32(x) static_cast<int32_t>(__builtin_bswap32(x))

#define r_int32(x, big_endian) \
	(big_endian) ? BSWAP_32((x)) : static_cast<int32_t>((x))

float DequantiScale(int32_t data, bool big_endian, float &scale_value)
{
	return static_cast<float>(r_int32(data, big_endian)) * scale_value;
}

int32_t read_pym_yuv_data(hbDNNTensor *input_tensor, char *address,
			  uint16_t width, uint16_t height, int32_t copy,
			  uint32_t pipe_id)
{
	int  stride = input_tensor->properties.validShape.dimensionSize[3];
	auto tensorType = input_tensor->properties.tensorType;
	test_vio_verbose(
		"pipe(%d) pym width=%d, height=%d, stride=%d tensorType=%d.\n",
		pipe_id, width, height, stride, tensorType);
#if 0
	if (width > stride || address == NULL) {
		test_vio_err("pipe(%d) invaid pym paramter\n", pipe_id);
		return -1;
	}
#endif

	if (copy == 1) {
		uint8_t *data = (uint8_t *)address;

		// padding Y
		uint8_t *y_data = reinterpret_cast<uint8_t *>(
			input_tensor->sysMem[0].virAddr);
		for (int32_t h = 0; h < height; ++h) {
			auto *raw = y_data + h * stride;
			memcpy(raw, data, width);
			data += width;
		}
		// padding uv
		uint8_t *uv_data = y_data + height * stride;
		for (int32_t h = 0; h < height / 2; ++h) {
			auto *raw = uv_data + h * stride;
			memcpy(raw, data, width);
			data += width;
		}
		test_vio_verbose(
			"pipe(%d) copy from pym buffer to bpu input, input viraddr =%p",
			pipe_id, address);
	} else {
		input_tensor->sysMem[0].virAddr = address;
		test_vio_verbose(
			"pipe(%d) no copy from pym buffer to bpu input, input viraddr =%p",
			pipe_id, address);
	}
	return 0;
}

int32_t bpu_dnn_init(const char *bpu_hbm_file)
{
	int32_t ret = 0;
	/**===============================================================
   * Step1: load model
   * ===============================================================*/
	std::cout << "[INFO] model is: " << bpu_hbm_file << std::endl;

	// 第一步加载模型
	const char *model_file_name = bpu_hbm_file;
	ret = hbDNNInitializeFromFiles(&g_packed_dnn_handle, &model_file_name,
				       1);
	if (ret) {
		test_vio_err("hbDNNInitializeFromFiles ret=%d.\n", ret);
		return -1;
	}

	// 第二步获取模型名称
	const char **model_name_list;
	int	     model_count = 0;
	ret = hbDNNGetModelNameList(&model_name_list, &model_count,
				    g_packed_dnn_handle);
	if (ret) {
		test_vio_err("hbDNNGetModelNameList ret=%d.\n", ret);
		return -1;
	}

	// 第三步获取dnn_handle
	ret = hbDNNGetModelHandle(&g_dnn_handle, g_packed_dnn_handle,
				  model_name_list[0]);
	if (ret) {
		test_vio_err("hbDNNGetModelHandle ret=%d.\n", ret);
		return -1;
	}

	std::cout << "[INFO] Load model succedded!" << std::endl;

	return 0;
}

void yolo5_nms(std::vector<Detection> &input, float iou_threshold, int top_k,
	       std::vector<Detection> &result, bool suppress)
{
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
			float xx1 = std::max(input[i].bbox.xmin,
					     input[j].bbox.xmin);
			float yy1 = std::max(input[i].bbox.ymin,
					     input[j].bbox.ymin);
			float xx2 = std::min(input[i].bbox.xmax,
					     input[j].bbox.xmax);
			float yy2 = std::min(input[i].bbox.ymax,
					     input[j].bbox.ymax);

			if (xx2 > xx1 && yy2 > yy1) {
				float area_intersection =
					(xx2 - xx1) * (yy2 - yy1);
				float iou_ratio = area_intersection /
						  (areas[j] + areas[i] -
						   area_intersection);
				if (iou_ratio > iou_threshold) {
					skip[j] = true;
				}
			}
		}
		result.push_back(input[i]);
	}
}

int Fcos_PostProcess(hbDNNTensor *tensors, uint16_t input_width,
		     uint16_t input_height, Perception *perception)
{
	std::vector<std::vector<std::vector<int> > > g_points_;

	perception->type = Perception::DET;
	for (int i = 0; i < 5; i++) {
		hbUCPMemFlush(&(tensors[i].sysMem[0]),
			      HB_SYS_MEM_CACHE_INVALIDATE);
	}

	if (g_points_.empty()) {
		g_points_.resize(5);
		for (int i = 0; i < 5; i++) {
			// NHWC
			int feature_height =
				tensors[i]
					.properties.validShape.dimensionSize[1];
			int feature_width =
				tensors[i]
					.properties.validShape.dimensionSize[2];
			int stride = fcos_config_.strides[i];
			std::vector<std::vector<int> > &ps = g_points_[i];
			int half_stride = stride / 2;
			for (int h = 0; h < feature_height; ++h) {
				for (int w = 0; w < feature_width; ++w) {
					int x = w * stride + half_stride;
					int y = h * stride + half_stride;
					ps.push_back({ x, y });
				}
			}
		}
	}

	std::vector<std::vector<ScoreId> > scores;
	std::vector<Detection>		   dets;

	int   ori_h = input_width;
	int   ori_w = input_height;
	int   input_h = input_width;
	int   input_w = input_height;
	float w_scale;
	float h_scale;

	w_scale = static_cast<float>(ori_w) / input_w;
	h_scale = static_cast<float>(ori_h) / input_h;

	for (int i = 0; i < 5; i++) {
		auto *data = reinterpret_cast<uint8_t *>(
			tensors[i].sysMem[0].virAddr);
		// NHWC
		int feature_width =
			tensors[i].properties.validShape.dimensionSize[2];
		auto  box_num = reinterpret_cast<uint32_t *>(data);
		auto  scale = tensors[i].properties.scale.scaleData;
		auto  score_scale = scale + 8;
		auto  bbox_scale = score_scale + 80;
		auto  centerness_scale = bbox_scale + 4;
		auto *fitler2d_data =
			reinterpret_cast<Filter2DData *>(data + 64);
		for (int box_id = 0; box_id < box_num[0]; box_id++) {
			if (box_id > 300)
				continue;

			auto &filter2d = fitler2d_data[box_id];
			float centerness = 1 / (1 + exp(-filter2d.centerness *
							centerness_scale[0]));
			float score_threshold_middle =
				-std::log(centerness / (score_threshold_ *
							score_threshold_) -
					  1);

			auto max_id = filter2d._max_id;
			if (max_id >= 80) {
				printf("invalid max_id=%d\n", max_id);
				continue;
			}

			float score_max =
				filter2d.score[max_id] * score_scale[max_id];
			if (score_max > score_threshold_middle) {
				Detection det;
				int	  point_idx =
					filter2d.h_index * feature_width +
					filter2d.w_index;
				if (g_points_[i].size() <= point_idx) {
					test_vio_info(
						"invalid gpoint size %d\n",
						g_points_[i].size());
					continue;
				}
				det.bbox = Distance2BBox(
					g_points_[i][point_idx], filter2d,
					bbox_scale, fcos_config_.strides[i],
					512, 512);
				det.bbox.xmin *= w_scale;
				det.bbox.xmax *= w_scale;
				det.bbox.ymin *= h_scale;
				det.bbox.ymax *= h_scale;

				for (int j = 0; j < 80; j++) {
					float cls_score = filter2d.score[j] *
							  score_scale[j];
					if (cls_score >
					    score_threshold_middle) {
						float score =
							1 /
							(1 + exp(-cls_score));
						score = std::sqrt(score *
								  centerness);
						det.score = score;
						// det.class_name =
						// 	fcos_config_
						// 		.class_names[j]
						// 		.c_str();
						det.class_name =
							fcos_config_
								.class_names[j];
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

int32_t bpu_dnn_process(uint32_t pipe_id, char *address, uint16_t width,
			uint16_t height)
{
	int32_t ret = 0;
	test_vio_verbose("start pipe(%d)\n", pipe_id);
	int32_t		     copy_from_pym = 0;
	void		    *tmp_input_address;
	hb_mem_buffer_type_t buffer_type;
	hb_mem_common_buf_t  com_buf;
	hb_mem_graphic_buf_t graph_buf;

	// 第四步准备输入数据
	hbDNNTensor	      input;
	hbDNNTensorProperties input_properties;
	ret = hbDNNGetInputTensorProperties(&input_properties, g_dnn_handle, 0);
	if (ret < 0) {
		test_vio_err("pipe(%d) hbDNNGetInputTensorProperties ret=%d.\n",
			     pipe_id, ret);
		return ret;
	}
	input.properties = input_properties;
	auto &mem = input.sysMem[0];

	int yuv_length = width * height * 3 / 2;
	ret = hbUCPMallocCached(&mem, yuv_length, 0);
	if (ret < 0) {
		test_vio_err("pipe(%d) hbUCPMallocCached ret=%d.\n", pipe_id,
			     ret);
		return ret;
	}

	// 这里默认yuv_data指向一块合法内存空间
	// memcpy(mem.virAddr, yuv_data, yuv_length);
	tmp_input_address = input.sysMem[0].virAddr;
	ret = read_pym_yuv_data(&input, address, width, height, copy_from_pym,
				pipe_id);
	if (ret < 0) {
		test_vio_err("pipe(%d) read_pym_yuv_data ret=%d.\n", pipe_id,
			     ret);
		return ret;
	}

	hbUCPMemFlush(&mem, HB_SYS_MEM_CACHE_CLEAN);

	// 第五步准备模型输出数据的空间
	int output_count;
	ret = hbDNNGetOutputCount(&output_count, g_dnn_handle);
	if (ret) {
		test_vio_err("pipe(%d) hbDNNGetOutputCount ret=%d.\n", pipe_id,
			     ret);
		return ret;
	}
	hbDNNTensor *outputs = new hbDNNTensor[output_count];
	for (int i = 0; i < output_count; i++) {
		hbDNNTensorProperties &output_properties =
			outputs[i].properties;
		hbDNNGetOutputTensorProperties(&output_properties, g_dnn_handle,
					       i);
		int	  out_aligned_size = output_properties.alignedByteSize;
		hbSysMem &mem = outputs[i].sysMem[0];
		hbUCPMallocCached(&mem, out_aligned_size, 0);
#if 0
		test_vio_verbose("pipe(%d) outputs_tensor_phyAddr[%d] %#lx \
			outputs_tensor_virAddr[%d] %p outputs_tensor_memSize[%d] %#lx.\n",
			      pipe_id, i, outputs[i].sysMem[0].phyAddr, i,
			      outputs[i].sysMem[0].virAddr, i,
			      outputs[i].sysMem[0].memSize);
#endif
	}

	// 第六步创建异步推理任务
	hbUCPTaskHandle_t task_handle{ nullptr };
	ret = hbDNNInferV2(&task_handle, outputs, &input, g_dnn_handle);
	if (ret) {
		test_vio_err("pipe(%d) hbDNNInferV2 ret=%d.\n", pipe_id, ret);
		return ret;
	}

	test_vio_verbose(
		"pipe(%d) tensor_Mem_phyAddr0 %#lx  tensor_Mem_virAddr0 %p tensor_Mem_memSize0 %#lx \
		tensor_Mem_phyAddr1 %#lx  tensor_Mem_virAddr1 %p tensor_Mem_memSize1 %#lx.\n",
		pipe_id, input.sysMem[0].phyAddr, input.sysMem[0].virAddr,
		input.sysMem[0].memSize, input.sysMem[1].phyAddr,
		input.sysMem[1].virAddr, input.sysMem[1].memSize);

	// 第七步提交任务
	hbUCPSchedParam infer_sched_param;
	HB_UCP_INITIALIZE_SCHED_PARAM(&infer_sched_param);
	ret = hbUCPSubmitTask(task_handle, &infer_sched_param);
	if (ret) {
		test_vio_err("pipe(%d) hbUCPSubmitTask ret=%d.\n", pipe_id,
			     ret);
		ret = hb_mem_get_buf_type_and_buf_with_vaddr(
			reinterpret_cast<uint64_t>(address), &buffer_type,
			&com_buf, &graph_buf);
		if (!ret) {
			test_vio_err(
				"pipe(%d) com_buf virt_addr %p phys_addr %#lx size %#lx\n",
				pipe_id, com_buf.virt_addr, com_buf.phys_addr,
				com_buf.size);
		} else {
			test_vio_err(
				"pipe(%d) hb_mem_get_buf_type_and_buf_with_vaddr ret=%d.\n",
				pipe_id, ret);
		}
		test_vio_err(
			"pipe(%d) tensor_Mem_phyAddr0 %#lx  tensor_Mem_virAddr0 %p tensor_Mem_memSize0 %#lx \
		tensor_Mem_phyAddr1 %#lx  tensor_Mem_virAddr1 %p tensor_Mem_memSize1 %#lx.\n",
			pipe_id, input.sysMem[0].phyAddr,
			input.sysMem[0].virAddr, input.sysMem[0].memSize,
			input.sysMem[1].phyAddr, input.sysMem[1].virAddr,
			input.sysMem[1].memSize);

		for (int i = 0; i < output_count; i++) {
			ret = hb_mem_get_buf_type_and_buf_with_vaddr(
				reinterpret_cast<uint64_t>(
					outputs[i].sysMem[0].virAddr),
				&buffer_type, &com_buf, &graph_buf);
			if (!ret) {
				test_vio_err(
					"pipe(%d) outputs_com_buf[%d] virt_addr %p phys_addr %#lx size %#lx\n",
					pipe_id, i, com_buf.virt_addr,
					com_buf.phys_addr, com_buf.size);
			} else {
				test_vio_err(
					"pipe(%d) hb_mem_get_buf_type_and_buf_with_vaddr ret=%d.\n",
					pipe_id, ret);
			}
			test_vio_err("pipe(%d) outputs_tensor_phyAddr[%d] %#lx \
			outputs_tensor_virAddr[%d] %p outputs_tensor_memSize[%d] %#lx.\n",
				     pipe_id, i, outputs[i].sysMem[0].phyAddr,
				     i, outputs[i].sysMem[0].virAddr, i,
				     outputs[i].sysMem[0].memSize);
		}
		return ret;
	}

	// 第八步等待任务结束
	ret = hbUCPWaitTaskDone(task_handle, 0);
	if (ret) {
		test_vio_err("pipe(%d) hbUCPWaitTaskDone ret=%d.\n", pipe_id,
			     ret);
		ret = hb_mem_get_buf_type_and_buf_with_vaddr(
			reinterpret_cast<uint64_t>(address), &buffer_type,
			&com_buf, &graph_buf);
		if (!ret) {
			test_vio_err(
				"pipe(%d) com_buf virt_addr %p phys_addr %#lx size %#lx\n",
				pipe_id, com_buf.virt_addr, com_buf.phys_addr,
				com_buf.size);
		} else {
			test_vio_err(
				"pipe(%d) hb_mem_get_buf_type_and_buf_with_vaddr ret=%d.\n",
				pipe_id, ret);
		}
		test_vio_err(
			"pipe(%d) tensor_Mem_phyAddr0 %#lx  tensor_Mem_virAddr0 %p tensor_Mem_memSize0 %#lx \
		tensor_Mem_phyAddr1 %#lx  tensor_Mem_virAddr1 %p tensor_Mem_memSize1 %#lx.\n",
			pipe_id, input.sysMem[0].phyAddr,
			input.sysMem[0].virAddr, input.sysMem[0].memSize,
			input.sysMem[1].phyAddr, input.sysMem[1].virAddr,
			input.sysMem[1].memSize);

		for (int i = 0; i < output_count; i++) {
			ret = hb_mem_get_buf_type_and_buf_with_vaddr(
				reinterpret_cast<uint64_t>(
					outputs[i].sysMem[0].virAddr),
				&buffer_type, &com_buf, &graph_buf);
			if (!ret) {
				test_vio_err(
					"pipe(%d) outputs_com_buf[%d] virt_addr %p phys_addr %#lx size %#lx\n",
					pipe_id, i, com_buf.virt_addr,
					com_buf.phys_addr, com_buf.size);
			} else {
				test_vio_err(
					"pipe(%d) hb_mem_get_buf_type_and_buf_with_vaddr ret=%d.\n",
					pipe_id, ret);
			}
			test_vio_err("pipe(%d) outputs_tensor_phyAddr[%d] %#lx \
			outputs_tensor_virAddr[%d] %p outputs_tensor_memSize[%d] %#lx.\n",
				     pipe_id, i, outputs[i].sysMem[0].phyAddr,
				     i, outputs[i].sysMem[0].virAddr, i,
				     outputs[i].sysMem[0].memSize);
		}
		return ret;
	}

	// 第九步解析模型输出
	for (int i = 0; i < output_count; i++) {
		ret = hb_mem_invalidate_buf_with_vaddr(
			reinterpret_cast<uint64_t>(
				outputs[i].sysMem[0].virAddr),
			outputs[i].sysMem[0].memSize);
		if (ret) {
			test_vio_err(
				"pipe(%d) hb_mem_invalidate_buf_with_vaddr ret=%d.\n",
				pipe_id, ret);
		}
	}
	int  aligned_w = outputs[0].properties.alignedShape.dimensionSize[3];
	int  output_height = outputs[0].properties.validShape.dimensionSize[1];
	int  output_width = outputs[0].properties.validShape.dimensionSize[2];
	auto quanti_type = outputs[0].properties.quantiType;

	test_vio_verbose(
		"pipe(%d) outputs.size =%lu, aligned_w =%d, output_height "
		"=%dx%d, quanti_type =%d\n",
		pipe_id, output_count, aligned_w, output_height, output_width,
		quanti_type);

	std::vector<Detection> dets;
	Perception	      *p_perception = new Perception;
	p_perception->type = Perception::DET;

	Fcos_PostProcess(outputs, width, height, p_perception);
	test_vio_verbose("pipe(%d), detection size =%lu", pipe_id,
			 p_perception->det.size());

	//draw line
	char *y_addr = address;
	char *uv_addr = address + width * height;
	int   buf_w = width;
	int   buf_h = height;
	int   plane_size = buf_w * buf_h;

	test_vio_verbose(
		"pipe(%d), BPUCASE: y_addr %lx uv_addr %lx end buf %lx size %d x %d \n",
		pipe_id, (uintptr_t)y_addr, (uintptr_t)uv_addr,
		((uintptr_t)uv_addr + (uintptr_t)plane_size / 2), buf_w, buf_h);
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
	Bbox   bbox;
	int    div = 1;

	for (int i = 0; i < p_perception->det.size(); i++) {
		if (strcmp(p_perception->det[i].class_name, "person") == 0 &&
		    p_perception->det[i].score > score_threshold_) {
			bbox = p_perception->det[i].bbox;
			rect_left = (uInt16)bbox.xmin / div;
			rect_top = (uInt16)bbox.ymin / div;
			rect_right = (uInt16)bbox.xmax / div,
			rect_bottom = (uInt16)bbox.ymax / div;

			test_vio_verbose(
				"pipe(%d), person_box %d Draw Rect: left: %d, top: %d,"
				"right: %d, bottom: %d\n",
				pipe_id, i, rect_left, rect_top, rect_right,
				rect_bottom);

			yuv_draw_rect(&yuvBuffInfo, rect_left, rect_top,
				      rect_right, rect_bottom, YUV_GREEN, 10);

		} else if (strcmp(p_perception->det[i].class_name, "car") ==
				   0 &&
			   p_perception->det[i].score > score_threshold_) {
			bbox = p_perception->det[i].bbox;
			rect_left = (uInt16)bbox.xmin / div;
			rect_top = (uInt16)bbox.ymin / div;
			rect_right = (uInt16)bbox.xmax / div,
			rect_bottom = (uInt16)bbox.ymax / div;

			test_vio_verbose(
				"pipe(%d), car_box %d Draw Rect: left: %d, top: %d,"
				"right: %d, bottom: %d\n",
				pipe_id, i, rect_left, rect_top, rect_right,
				rect_bottom);

			yuv_draw_rect(&yuvBuffInfo, rect_left, rect_top,
				      rect_right, rect_bottom, YUV_YELLOW, 10);
		}
	}

	// 释放任务
	ret = hbUCPReleaseTask(task_handle);
	if (ret) {
		test_vio_err("pipe(%d) hbUCPReleaseTask ret=%d.\n", pipe_id,
			     ret);
	}

	// 释放内存
	input.sysMem[0].virAddr = tmp_input_address;
	ret = hbUCPFree(&(input.sysMem[0]));
	if (ret) {
		test_vio_err("pipe(%d) hbUCPFree input ret=%d.\n", pipe_id,
			     ret);
	}

	for (int i = 0; i < output_count; i++) {
		ret = hbUCPFree(&(outputs[i].sysMem[0]));
		if (ret) {
			test_vio_err("pipe(%d) hbUCPFree output[%d] ret=%d.\n",
				     pipe_id, i, ret);
		}
	}

	// 删除
	delete p_perception;
	delete outputs;

	return 0;
}

void bpu_dnn_deinit(void)
{
	// 释放模型
	hbDNNRelease(g_packed_dnn_handle);
	std::cout << "[INFO] Offload model successfully!" << std::endl;
}
