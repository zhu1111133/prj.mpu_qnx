// Copyright 2022, Inc.
// All rights reserved.

#include "bpu_process.h"
#include "common_utils.h"
#include "buf_info_convert.h"
#include "yuv_draw_rect.h"

int bpu_module_process(vpm_test_context *TestContext, VIO_DATA_TYPE_E data_type, pym_buffer_v3_t *pym_buf,
		       PYM_LAYER_TYPE enable_layer, hb_vio_buffer_t *normal_buf)
{
#if 0
	if(TestContext == NULL) {
		vio_gtest_dbg("BPU process null Testcontext or buf!\n");
		return -1;
	}

	int ret = 0;
	hbrt_model_handle_t model_handle = g_model_handle;
	const hbrt_feature_handle_t *feature_handle = g_feature_handle;
	hbrt_ri_input_info_t ri_input_info;
	bpu_addr_t bpu_region = g_bpu_region;
	int total_size = g_bpu_total_size;

	if(model_handle.handle == 0 || feature_handle == NULL || enable_layer > PYM_INVAILD_DATA) {
		vio_gtest_dbg("BPU not ready for this test case . pym enable_layer %d\n", enable_layer);
		return 0;
	}
	uint32_t pipe_id;
	if (data_type == HB_VIO_PYM_DATA_V3 && pym_buf != NULL) {
		pipe_id = pym_buf->pym_img_info.pipeline_id;
	} else if (normal_buf != NULL) {
		pipe_id = normal_buf->img_info.pipeline_id;
	} else {
		vio_gtest_dbg("invaild data was set for bpu process.\n");
		return -1;
	}

	ret = bpu_process_prepare(*feature_handle, &ri_input_info, data_type, pym_buf, enable_layer, normal_buf);
	if(ret < 0) {
		vio_gtest_dbg("BPUCASE:bpu_process_prepare failed\n");
		return ret;
	}
	uint32_t bpu_core_id = pipe_id % 2;

	int avl_id =  hb_bpu_core_fc_avl_id(bpu_core_id);

	uint32_t ri_id = avl_id % 256; //vaild ri id was (0 ~ 255), avl_id was vaild interrupt num

	uint32_t bpu_core_mask = ((bpu_core_id == 0) ? 0x1 : 0x2);
	vio_gtest_dbg("BPUCASE:bpu_process pipe %u bpu core %u Mask %x ri_id %d\n", pipe_id,
																				bpu_core_id,
																				bpu_core_mask,
																				ri_id);

	ret = bpu_process(model_handle,
					&ri_input_info,
					bpu_region,
					total_size,
					ri_id,
					bpu_core_mask);
	if (ret < 0) {
		vio_gtest_dbg("BPUCASE:bpu_process failed\n");
		return ret;
	}

	if (TestContext->hbm_type == HBM_DETECT) {
		bernoulli_hw_detection_post_process_bbox_with_pad_type_t *box_person = NULL;
		bernoulli_hw_detection_post_process_bbox_with_pad_type_t *box_vehicle = NULL;
		uint16_t person_box_num = 0;
		uint16_t vehicle_box_num = 0;

		ret = detect_result_attach(model_handle,
								ri_id,
								&box_person,
								&person_box_num,
								&box_vehicle,
								&vehicle_box_num);
		if(ret < 0) {
			vio_gtest_dbg("BPUCASE:detect_result_attach failed\n");
			return ret;
		}

		address_info_t img_info;
		memset(&img_info, 0, sizeof(address_info_t));

		if (data_type == HB_VIO_PYM_DATA_V3) {
			if (pym_buf == NULL) {
					vio_gtest_dbg("pym buf type%d NULL send for bpu.\n", data_type);
					return -1;
				}
				ret = pym_layer_img_info_attach(pym_buf, enable_layer, &img_info);
				if(ret < 0) {
					vio_gtest_dbg("pym layer %d info for bpu process was invaild\n", (int)enable_layer);
					return -1;
				}
			} else {
				if (normal_buf == NULL) {
					vio_gtest_dbg("normal buf type%d NULL send for bpu.\n", data_type);
					return -1;
				}
				img_info = normal_buf->img_addr;
				vio_gtest_dbg("normal buf type%d was send for bpu\n", data_type);
		}

		char *y_addr = img_info.addr[0];
		char *uv_addr = img_info.addr[1];
		int buf_w = img_info.width;
		int buf_h = img_info.height;
		int plane_size = buf_w*buf_h;
#ifdef DEBUG_VPS_TEST_INFO
		vio_gtest_dbg("BPUCASE: y_addr %x uv_addr %x end buf %x size %d x %d \n",
		y_addr, uv_addr, (uv_addr + plane_size/2), buf_w, buf_h);
#endif
		stYuvBuffInfo yuvBuffInfo;
		yuvBuffInfo.width = buf_w;
		yuvBuffInfo.height = buf_h;
		yuvBuffInfo.pYBuff = (uInt8 *)y_addr;
		yuvBuffInfo.pUVBuff = (uInt8 *)uv_addr;
		yuvBuffInfo.yuvType = TYPE_YUV420SP_NV12;

		struct timeval start_run_time;
		gettimeofday(&start_run_time, NULL);

		uInt16 rect_left;
		uInt16 rect_top;
		uInt16 rect_right;
		uInt16 rect_bottom;
	for(int i = 0; i < person_box_num; i++) {
		rect_left	= (uInt16)box_person[i].left/4;
		rect_top	= (uInt16)box_person[i].top/4;
		rect_right	= (uInt16)box_person[i].right/4,
		rect_bottom = (uInt16)box_person[i].bottom/4;
#ifdef DEBUG_VPS_TEST_INFO
		vio_gtest_dbg("BPUCASE: person_box %d Draw Rect: left: %d, top: %d,"
			"right: %d, bottom: %d bpu result : left: %d, top: %d, right: %d,"
			"bottom: %d score %d\n",
					i,
					rect_left,
					rect_top,
					rect_right,
					rect_bottom,
					box_person[i].left,
					box_person[i].top,
					box_person[i].right,
					box_person[i].bottom,
					box_person[i].score);
#endif
		yuv_draw_rect(&yuvBuffInfo, rect_left, rect_top, rect_right, rect_bottom, YUV_DARK_GREEN, 10);
	}
	struct timeval run_time_check;
	gettimeofday(&run_time_check, NULL);
#ifdef DEBUG_VPS_TEST_INFO
	vio_gtest_dbg("BPUCASE: person box draw Cost %d us\n", time_cost_us(&start_run_time, &run_time_check));
#endif
	for(int i = 0; i < vehicle_box_num; i++) {
		rect_left	= (uInt16)box_vehicle[i].left/4;
		rect_top	= (uInt16)box_vehicle[i].top/4;
		rect_right	= (uInt16)box_vehicle[i].right/4,
		rect_bottom = (uInt16)box_vehicle[i].bottom/4;
#ifdef DEBUG_VPS_TEST_INFO
		vio_gtest_dbg("BPUCASE: vehicle %d Draw Rect: left: %d, top: %d, right: %d, bottom: %d "
			"bpu result : left: %d, top: %d, right: %d, bottom: %d score %d\n",
					i,
					rect_left,
					rect_top,
					rect_right,
					rect_bottom,
					box_vehicle[i].left,
					box_vehicle[i].top,
					box_vehicle[i].right,
					box_vehicle[i].bottom,
					box_vehicle[i].score);
#endif
		yuv_draw_rect(&yuvBuffInfo, rect_left, rect_top, rect_right, rect_bottom, YUV_LIGHT_PURPLE, 10);
	}
	struct timeval run_time_check_1;
	gettimeofday(&run_time_check_1, NULL);
#ifdef DEBUG_VPS_TEST_INFO
	vio_gtest_dbg("BPUCASE: vehicle box draw Cost %d us\n", time_cost_us(&run_time_check, &run_time_check_1));
#endif
	}



	struct timeval before_time = {0};
	gettimeofday(&before_time, NULL);
	if(TestContext->hbm_type == HBM_MODEL_OPT_3) {
		CHECK_HBRT_ERROR(hbrtRiDestroy(ri_id));
	}
	bpu_process_clean(&ri_input_info);

    struct timeval after_time = {0};
	gettimeofday(&after_time, NULL);
	vio_gtest_dbg("Bpu hbrtRiDestroy,bpu_process_clean  Cost %lu us\n", time_cost_us(&before_time, &after_time));

	vio_gtest_dbg("BPUCASE: Check bpu process loop %d done.\n", TestContext->work_info.work_count);
#endif
	return 0;
}
