#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/time.h>
#include <openssl/md5.h>

#include "gtest/gtest.h"
#include "hb_vin_data_info.h"
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "common_utils.h"
#include "vpm_pym_case.h"
#include "vpm_gdc_case.h"
#include "gdc_json_parser.h"
#include "vpm_test.h"
#include "dp_worker.h"
#include "md5.h"
//#include "iar_draw.h"
#include "buf_info_convert.h"
#include "bpu_process.h"
#include "frame_info_state_check.h"
#include "hb_mem_mgr.h"
#include "hbn_vpf_interface.h"
#include "cJSON.h"

#ifdef ENABLE_DISPLAY
#include "idu_interface.h"
#endif
#define YNR_IOC_MAGIC 'v'
#define YNR_GET_PARAME _IOR(YNR_IOC_MAGIC, 1, struct hobot_ynr_channel_config_data)
#define YNR_SET_PARAME _IOW(YNR_IOC_MAGIC, 2, struct hobot_ynr_channel_config_data)
#ifdef ENABLE_HBPLAYER
#include "hb_tool_server.h"
tool_event_t *vpm_ynr_event;
#endif
#define vio_test_pr_fmt(fmt) "[VIO TEST YNR TC]:[%s][%d]" fmt, __func__, __LINE__
#define IMAGE_NAME_MAX 64
#define YNR_DUMP_PATH "/userdata/ynr_dump/"

using namespace ::testing;

struct hobot_2dnr_channel_dynamic_config_data {
	uint32_t ch_nr2d_y_sigma_lut_thd_o[32];
	uint32_t ch_nr2d_y_sigma_lut_slope[32];
	uint32_t ch_nr2d_uv_sigma_lut_thd_o[16];
	uint32_t ch_nr2d_uv_sigma_lut_slope[16];
	uint32_t ch_nr2d_uv_match_dist_thd;
	uint32_t ch_nr2d_y_match_dist_thd;
};

struct hobot_3dnr_channel_dynamic_config_data {
	uint32_t ch_nr3d_pix_blk_en;
	uint32_t ch_nr3d_blk_uvd_en;
#if 0
    uint32_t ch_nr3d_force_en;
#endif
	uint32_t ch_nr3d_md_blk_strength;
	uint32_t ch_nr3d_md_pix_strength;
	uint32_t ch_nr3d_md_mode;
	uint32_t ch_nr3d_mr_blend_wgt;
	uint32_t ch_nr3d_mr_thd_h;
	uint32_t ch_nr3d_mr_thd_l;
	uint32_t ch_nr3d_motion_lut_slope[4];
	uint32_t ch_nr3d_motion_lut_thd_o[5];
	uint32_t ch_nr3d_motion_lut_thd_i[5];
};

struct hobot_ynr_channel_config_data {
	uint32_t ch0_nr2d_en;
	uint32_t ch0_nr3d_en;
	struct hobot_2dnr_channel_dynamic_config_data channel_dynamic_config_2dnr_data;
	struct hobot_3dnr_channel_dynamic_config_data channel_dynamic_config_3dnr_data;
};

class VpmYnr : public testing::Test {
    protected:
	virtual void SetUp()
	{
		std::cout << "SetUp VpmYnr case" << std::endl;
		pthread_mutex_init(&ynr_lock, NULL);
		dp_worker_init();
		m_pipeid = 0;
#ifdef ENABLE_HBPLAYER
		vpm_ynr_event = hb_tool_start_transfer(0);
		hb_tool_event_setcb(vpm_ynr_event, NULL, NULL, NULL, NULL, NULL);
#endif
		vpm_frame_check_init();
	}

	virtual void TearDown()
	{
		std::cout << "TearDown VpmYnr case" << std::endl;
		pthread_mutex_destroy(&ynr_lock);
		dp_worker_deinit();
#ifdef ENABLE_HBPLAYER
		hb_tool_stop_transfer(vpm_ynr_event);
#endif
	}

    public:
	uint32_t m_pipeid;
	pthread_mutex_t ynr_lock;
};

int32_t ynr_json_parser_config(const char *cfg_file, uint32_t pipeline_id, uint32_t *ch_img_height,
			       uint32_t *ch_img_width, char *source_image, struct hobot_ynr_channel_config_data *data)
{
	int32_t ret = 0, i;
	int32_t array_size, array_index;
	FILE *vio_fp;
	cJSON *node;
	cJSON *ynr;
	cJSON *config;
	cJSON *pipeline;
	cJSON *p_node, *pp_node;
	cJSON *arrayitem;
	int32_t fread_ret;
	struct stat statbuf;
	char *filebuf;
	char name[32];
	uint32_t value[128];

	vio_gtest_info("vflow cfg: %s", cfg_file);
	vio_fp = fopen(cfg_file, "r");
	if (vio_fp == NULL) {
		vio_gtest_err("vio open %s fail!!", cfg_file);
		return -1;
	}
	(void)stat(cfg_file, &statbuf);
	if (statbuf.st_size == 0) {
		vio_gtest_err("cfg_file size is zero !!\n");
		fclose(vio_fp);
		return -2;
	}
	filebuf = (char *)malloc(statbuf.st_size + 1);
	if (filebuf == NULL) {
		vio_gtest_err("vfow json malloc buff fail !!");
		fclose(vio_fp);
		return -3;
	}
	memset(filebuf, 0, (statbuf.st_size + 1));

	fread_ret = fread(filebuf, statbuf.st_size, 1, vio_fp);
	vio_gtest_dbg("filebuf read size : %d", fread_ret);

	node = cJSON_Parse((const char *)filebuf);
	if (node == NULL) {
		vio_gtest_err("Parse rootinfo json failed!");
		ret = -4;
		goto error0;
	}

	snprintf(name, sizeof(name), "pipeline%u", pipeline_id);
	pipeline = cJSON_GetObjectItem(node, name);
	if (pipeline == NULL) {
		vio_gtest_err("%s %d %s is null", __func__, __LINE__, name);
		ret = -5;
		goto error0;
	}
	ynr = cJSON_GetObjectItem(pipeline, "ynr_node0");
	if (ynr == NULL) {
		vio_gtest_err("%s %d ynr node is null", __func__, __LINE__);
		ret = -6;
		goto error0;
	}
	config = cJSON_GetObjectItem(ynr, "config");
	if (config == NULL) {
		vio_gtest_err("%s %d ynr config is null", __func__, __LINE__);
		ret = -7;
		goto error0;
	}
	p_node = cJSON_GetObjectItem(config, "ch_img_height");
	if (p_node == NULL) {
		vio_gtest_err("%s %d ynr ch_img_height is null", __func__, __LINE__);
		ret = -8;
		goto error0;
	}
	*ch_img_height = p_node->valueint;
	vio_gtest_info("ch_img_height = %d", *ch_img_height);
	p_node = cJSON_GetObjectItem(config, "ch_img_width");
	if (p_node == NULL) {
		vio_gtest_err("%s %d ynr ch_img_width is null", __func__, __LINE__);
		ret = -9;
		goto error0;
	}
	*ch_img_width = p_node->valueint;
	vio_gtest_info(" ch_img_width = %d", *ch_img_width);
	p_node = cJSON_GetObjectItem(config, "source_image");
	if (p_node == NULL) {
		vio_gtest_err("%s %d ynr source_image is null", __func__, __LINE__);
		//goto error0;
	} else {
		memcpy((void *)source_image, (const void *)p_node->valuestring, IMAGE_NAME_MAX);
		vio_gtest_info(" source_image = %s", source_image);
	}
	if (data != NULL) {
		p_node = cJSON_GetObjectItem(config, "denoise_data");
		if (NULL != p_node) {
			pp_node = cJSON_GetObjectItem(p_node, "ch0_nr2d_en");
			if (pp_node != NULL) {
				data->ch0_nr2d_en = pp_node->valueint;
			} else {
				vio_gtest_err("%s %d denoise_data ch0_nr2d_en is null", __func__, __LINE__);
			}

			pp_node = cJSON_GetObjectItem(p_node, "ch_nr2d_uv_match_dist_thd");
			if (pp_node != NULL) {
				data->channel_dynamic_config_2dnr_data.ch_nr2d_uv_match_dist_thd = pp_node->valueint;
			} else {
				vio_gtest_err("%s %d denoise_data ch_nr2d_uv_match_dist_thd is null", __func__,
					      __LINE__);
			}

			pp_node = cJSON_GetObjectItem(p_node, "ch_nr2d_y_match_dist_thd");
			if (pp_node != NULL) {
				data->channel_dynamic_config_2dnr_data.ch_nr2d_y_match_dist_thd = pp_node->valueint;
			} else {
				vio_gtest_err("%s %d denoise_data ch_nr2d_y_match_dist_thd is null", __func__,
					      __LINE__);
			}

			pp_node = cJSON_GetObjectItem(p_node, "ch_nr2d_y_sigma_lut_thd_o");
			if (pp_node != NULL) {
				array_size = cJSON_GetArraySize(pp_node);
				for (array_index = 0; array_index < array_size; array_index++) {
					arrayitem = cJSON_GetArrayItem(pp_node, array_index);
					data->channel_dynamic_config_2dnr_data.ch_nr2d_y_sigma_lut_thd_o[array_index] =
						arrayitem->valueint;
				}
			} else {
				vio_gtest_err("%s %d denoise_data ch_nr2d_y_sigma_lut_thd_o is null", __func__,
					      __LINE__);
			}

			pp_node = cJSON_GetObjectItem(p_node, "ch_nr2d_y_sigma_lut_slope");
			if (pp_node != NULL) {
				array_size = cJSON_GetArraySize(pp_node);
				for (array_index = 0; array_index < array_size; array_index++) {
					arrayitem = cJSON_GetArrayItem(pp_node, array_index);
					data->channel_dynamic_config_2dnr_data.ch_nr2d_y_sigma_lut_slope[array_index] =
						arrayitem->valueint;
				}
			} else {
				vio_gtest_err("%s %d denoise_data ch_nr2d_y_sigma_lut_slope is null", __func__,
					      __LINE__);
			}

			pp_node = cJSON_GetObjectItem(p_node, "ch_nr2d_uv_sigma_lut_thd_o");
			if (pp_node != NULL) {
				array_size = cJSON_GetArraySize(pp_node);
				for (array_index = 0; array_index < array_size; array_index++) {
					arrayitem = cJSON_GetArrayItem(pp_node, array_index);
					data->channel_dynamic_config_2dnr_data.ch_nr2d_uv_sigma_lut_thd_o[array_index] =
						arrayitem->valueint;
				}
			} else {
				vio_gtest_err("%s %d denoise_data ch_nr2d_uv_sigma_lut_thd_o is null", __func__,
					      __LINE__);
			}

			pp_node = cJSON_GetObjectItem(p_node, "ch_nr2d_uv_sigma_lut_slope");
			if (pp_node != NULL) {
				array_size = cJSON_GetArraySize(pp_node);
				for (array_index = 0; array_index < array_size; array_index++) {
					arrayitem = cJSON_GetArrayItem(pp_node, array_index);
					data->channel_dynamic_config_2dnr_data.ch_nr2d_uv_sigma_lut_slope[array_index] =
						arrayitem->valueint;
				}
			} else {
				vio_gtest_err("%s %d denoise_data ch_nr2d_uv_sigma_lut_slope is null", __func__,
					      __LINE__);
			}

			pp_node = cJSON_GetObjectItem(p_node, "ch0_nr3d_en");
			if (pp_node != NULL) {
				data->ch0_nr3d_en = pp_node->valueint;
			} else {
				vio_gtest_err("%s %d denoise_data ch0_nr3d_en is null", __func__, __LINE__);
			}

			pp_node = cJSON_GetObjectItem(p_node, "ch_nr3d_pix_blk_en");
			if (pp_node != NULL) {
				data->channel_dynamic_config_3dnr_data.ch_nr3d_pix_blk_en = pp_node->valueint;
			} else {
				vio_gtest_err("%s %d denoise_data ch_nr3d_pix_blk_en is null", __func__, __LINE__);
			}

			pp_node = cJSON_GetObjectItem(p_node, "ch_nr3d_blk_uvd_en");
			if (pp_node != NULL) {
				data->channel_dynamic_config_3dnr_data.ch_nr3d_blk_uvd_en = pp_node->valueint;
			} else {
				vio_gtest_err("%s %d denoise_data ch_nr3d_blk_uvd_en is null", __func__, __LINE__);
			}

			pp_node = cJSON_GetObjectItem(p_node, "ch_nr3d_md_blk_strength");
			if (pp_node != NULL) {
				data->channel_dynamic_config_3dnr_data.ch_nr3d_md_blk_strength = pp_node->valueint;
			} else {
				vio_gtest_err("%s %d denoise_data ch_nr3d_md_blk_strength is null", __func__, __LINE__);
			}

			pp_node = cJSON_GetObjectItem(p_node, "ch_nr3d_md_pix_strength");
			if (pp_node != NULL) {
				data->channel_dynamic_config_3dnr_data.ch_nr3d_md_pix_strength = pp_node->valueint;
			} else {
				vio_gtest_err("%s %d denoise_data ch_nr3d_md_pix_strength is null", __func__, __LINE__);
			}

			pp_node = cJSON_GetObjectItem(p_node, "ch_nr3d_md_mode");
			if (pp_node != NULL) {
				data->channel_dynamic_config_3dnr_data.ch_nr3d_md_mode = pp_node->valueint;
			} else {
				vio_gtest_err("%s %d denoise_data ch_nr3d_md_mode is null", __func__, __LINE__);
			}

			pp_node = cJSON_GetObjectItem(p_node, "ch_nr3d_mr_blend_wgt");
			if (pp_node != NULL) {
				data->channel_dynamic_config_3dnr_data.ch_nr3d_mr_blend_wgt = pp_node->valueint;
			} else {
				vio_gtest_err("%s %d denoise_data ch_nr3d_mr_blend_wgt is null", __func__, __LINE__);
			}

			pp_node = cJSON_GetObjectItem(p_node, "ch_nr3d_mr_thd_h");
			if (pp_node != NULL) {
				data->channel_dynamic_config_3dnr_data.ch_nr3d_mr_thd_h = pp_node->valueint;
			} else {
				vio_gtest_err("%s %d denoise_data ch_nr3d_mr_thd_h is null", __func__, __LINE__);
			}

			pp_node = cJSON_GetObjectItem(p_node, "ch_nr3d_mr_thd_l");
			if (pp_node != NULL) {
				data->channel_dynamic_config_3dnr_data.ch_nr3d_mr_thd_l = pp_node->valueint;
			} else {
				vio_gtest_err("%s %d denoise_data ch_nr3d_mr_thd_l is null", __func__, __LINE__);
			}

			pp_node = cJSON_GetObjectItem(p_node, "ch_nr3d_motion_lut_slope");
			if (pp_node != NULL) {
				array_size = cJSON_GetArraySize(pp_node);
				for (array_index = 0; array_index < array_size; array_index++) {
					arrayitem = cJSON_GetArrayItem(pp_node, array_index);
					data->channel_dynamic_config_3dnr_data.ch_nr3d_motion_lut_slope[array_index] =
						arrayitem->valueint;
				}
			} else {
				vio_gtest_err("%s %d denoise_data ch_nr3d_motion_lut_slope is null", __func__,
					      __LINE__);
			}

			pp_node = cJSON_GetObjectItem(p_node, "ch_nr3d_motion_lut_thd_o");
			if (pp_node != NULL) {
				array_size = cJSON_GetArraySize(pp_node);
				for (array_index = 0; array_index < array_size; array_index++) {
					arrayitem = cJSON_GetArrayItem(pp_node, array_index);
					data->channel_dynamic_config_3dnr_data.ch_nr3d_motion_lut_thd_o[array_index] =
						arrayitem->valueint;
				}
			} else {
				vio_gtest_err("%s %d denoise_data ch_nr3d_motion_lut_thd_o is null", __func__,
					      __LINE__);
			}

			pp_node = cJSON_GetObjectItem(p_node, "ch_nr3d_motion_lut_thd_i");
			if (pp_node != NULL) {
				array_size = cJSON_GetArraySize(pp_node);
				for (array_index = 0; array_index < array_size; array_index++) {
					arrayitem = cJSON_GetArrayItem(pp_node, array_index);
					data->channel_dynamic_config_3dnr_data.ch_nr3d_motion_lut_thd_i[array_index] =
						arrayitem->valueint;
				}
			} else {
				vio_gtest_err("%s %d denoise_data ch_nr3d_motion_lut_thd_i is null", __func__,
					      __LINE__);
			}
		}
	}

error0:

	fclose(vio_fp);
	free(filebuf);
	return ret;
}

#if 0
TEST_F(VpmYnr, vpf_ynr_test)
{
	vio_gtest_info("------- Test case VpmYnr vpf_ynr_test -----\n");
	uint32_t pipe_id = 0;
	int32_t ret, i;
	hbn_vnode_image_t src_img = {0};
	hbn_vnode_image_t out_img;
	
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX];
	int32_t vnode_ynr_fd;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	//TestContext.need_dump = 0;
	//TestContext.need_gdc_process = -1;
	//TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;
	// TestContext.gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	context_info_check(&TestContext);

	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);
	if (vflow_fd[0] < 0) {
		vio_gtest_info("ynr hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	vnode_ynr_fd = hbn_vflow_get_vnode_handle(vflow_fd[0], HB_YNR, 0);
	if (vnode_ynr_fd < 0) {
		vio_gtest_info("ynr hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	ret = hbn_vflow_start(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_info("ynr hbn_vflow_start failed!\n");
		return;
	}
	alloc_graphic_buffer(&src_img, 2000, 2000, 1, MEM_PIX_FMT_NV12);
	src_img.info.bufferindex = 0;
	read_yuv420_file("/userdata/YnrInImg.yuv",
				(char *)(src_img.buffer.virt_addr[0]),
				(char *)(src_img.buffer.virt_addr[1]),
				src_img.buffer.size[0]);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[1], src_img.buffer.size[1]);
	src_img.info.frame_id = 0;
	src_img.info.timestamps = 0;
	src_img.info.tv.tv_sec = 0;
	src_img.info.tv.tv_usec = 0;

	for (i = 0; i < TestContext.loop_cnt; i++) {
		vio_gtest_info("working ...!\n");
		src_img.info.frame_id = 10 + i;
		src_img.info.timestamps = 100 + i;
		src_img.info.tv.tv_sec = 1000 + i;
		src_img.info.tv.tv_usec = 10000 + i;
		hbn_vnode_sendframe(vnode_ynr_fd, 0, &src_img);
		hbn_vnode_getframe(vnode_ynr_fd, 0, 10000, &out_img);
		hbn_vnode_releaseframe(vnode_ynr_fd, 0, &out_img);
	}
	ret = hbn_vflow_stop(vflow_fd[0]);
	if (ret < 0) {
		vio_gtest_info("ynr hbn_vflow_stop failed!\n");
		return;
	}

	hbn_vflow_destroy(vflow_fd[0]);
	hb_mem_free_buf(src_img.buffer.fd[0]);
	vpm_hb_mem_deinit();

	TestContext.run_time--;
}
#endif

TEST_F(VpmYnr, vpf_ynr_multi_test)
{
	vio_gtest_info("------- Test case VpmYnr vpf_ynr_multi_test -----\n");
	uint32_t i;
	int32_t j;
	int32_t ret;
	uint32_t ch_img_height[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	uint32_t ch_img_width[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	char source_image[IMAGE_NAME_MAX] = { 0 };
	char file_name[128] = { 0 };
	char file_type[] = "yuv";
	hbn_vnode_image_t src_img[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vnode_image_t out_img[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	//hbn_vnode_image_group_t out_img_group[HBN_VFLOW_PIPELINE_MAX];
	vpf_ext_ctrl_t ext_data;
	struct hobot_ynr_channel_config_data data[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	int32_t vnode_ynr_fd = 0;
	struct timeval tm;
	double delta_time, ip_performance;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;

	context_info_check(&TestContext);

	if (access(YNR_DUMP_PATH, 0)) {
		ret = mkdir(YNR_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for raw dump failed !\n", YNR_DUMP_PATH);
		}
	}

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	if (vflow_fd[0] < 0) {
		vio_gtest_info("ynr hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		vio_gtest_info("zhangzhilu vflow %d\n", i);

		src_img[i].info.frame_id = 0;
		src_img[i].info.timestamps = 0;
		src_img[i].info.tv.tv_sec = 0;
		src_img[i].info.tv.tv_usec = 0;

		ynr_json_parser_config(vio_cfg_file, i, &ch_img_height[i], &ch_img_width[i], source_image, &data[i]);
		ASSERT_EQ(alloc_graphic_buffer(&src_img[i], ch_img_width[i], ch_img_height[i], 1, MEM_PIX_FMT_NV12), 0);
		ASSERT_EQ(read_yuv420_file(source_image, (char *)(src_img[i].buffer.virt_addr[0]),
					   (char *)(src_img[i].buffer.virt_addr[1]), src_img[i].buffer.size[0]),
			  0);
		ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[0],
						      src_img[i].buffer.size[0]),
			  0);
		ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[1],
						      src_img[i].buffer.size[1]),
			  0);

		vnode_ynr_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0);
		ASSERT_GE(vnode_ynr_fd, 0);
		if (vnode_ynr_fd < 0) {
			vio_gtest_info("ynr hbn_vflow_get_vnode_handle failed!\n");
			return;
		}

		ASSERT_EQ(hbn_vflow_start(vflow_fd[i]), 0);
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		vnode_ynr_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0);
		ASSERT_GE(vnode_ynr_fd, 0);

		vio_gtest_info("flow %d ---!\n", i);

		/* Set the noise reduction parameters of ynr through the ioctl interface */
		ext_data.id = YNR_SET_PARAME;
		ext_data.arg = &data[i];
		ASSERT_EQ(hbn_vnode_set_ctrl(vnode_ynr_fd, &ext_data), HBN_STATUS_SUCESS);

		for (j = 0; j < TestContext.loop_cnt; j++) {
			vio_gtest_info("working ...!\n");
			tm = { 0 };
			gettimeofday(&tm, NULL);
			src_img[i].info.frame_id = j;
			src_img[i].info.tv.tv_sec = tm.tv_sec;
			src_img[i].info.tv.tv_usec = tm.tv_usec;
			src_img[i].info.timestamps = (long long)tm.tv_sec * 10000 + tm.tv_usec;
			vio_gtest_info("src_img info:V%d_%dx%d_F%d_T%ld-S%ld-U%ld.%s", i, ch_img_width[i],
				       ch_img_height[i], src_img[i].info.frame_id, src_img[i].info.timestamps,
				       src_img[i].info.tv.tv_sec, src_img[i].info.tv.tv_usec, file_type);
#ifdef DROP_FRAME_TEST
			if (hbn_vnode_sendframe(vnode_ynr_fd, 0, &src_img[i]) == 0) {
				if (hbn_vnode_getframe(vnode_ynr_fd, 0, 10000, &out_img[i]) == 0) {
					vio_gtest_info("out_img info:V%d_%dx%d_F%d_T%ld-S%ld-U%ld.%s", i,
						       ch_img_width[i], ch_img_height[i], out_img[i].info.frame_id,
						       out_img[i].info.timestamps, out_img[i].info.tv.tv_sec,
						       out_img[i].info.tv.tv_usec, file_type);
					if (TestContext.need_dump == 1) {
						hb_mem_invalidate_buf_with_vaddr(
							(uint64_t)out_img[i].buffer.virt_addr[0],
							out_img[i].buffer.size[0]);
						hb_mem_invalidate_buf_with_vaddr(
							(uint64_t)out_img[i].buffer.virt_addr[1],
							out_img[i].buffer.size[1]);
						sprintf(file_name, "%s/V%d_%dx%d_F%d_T%ld-S%ld-U%ld.%s", YNR_DUMP_PATH,
							i, ch_img_width[i], ch_img_height[i], out_img[i].info.frame_id,
							out_img[i].info.timestamps, out_img[i].info.tv.tv_sec,
							out_img[i].info.tv.tv_usec, file_type);
						vio_gtest_info("dump file: %s ...!\n", file_name);
						ASSERT_EQ(dumpToFile2plane(
								  file_name, (char *)out_img[i].buffer.virt_addr[0],
								  (char *)out_img[i].buffer.virt_addr[1],
								  out_img[i].buffer.size[0], out_img[i].buffer.size[1]),
							  0);
					}
					ASSERT_EQ(hbn_vnode_releaseframe(vnode_ynr_fd, 0, &out_img[i]), 0);
				} else {
					vio_gtest_info("hbn_vnode_getframe failed");
				}
			} else {
				vio_gtest_info("hbn_vnode_sendframe failed");
			}
#else
			ASSERT_EQ(hbn_vnode_sendframe(vnode_ynr_fd, 0, &src_img[i]), 0);

			ASSERT_EQ(hbn_vnode_getframe(vnode_ynr_fd, 0, 10000, &out_img[i]), 0);
			vio_gtest_info("out_img info:V%d_%dx%d_F%d_T%ld-S%ld-U%ld.%s", i, ch_img_width[i],
				       ch_img_height[i], out_img[i].info.frame_id, out_img[i].info.timestamps,
				       out_img[i].info.tv.tv_sec, out_img[i].info.tv.tv_usec, file_type);
			if (TestContext.need_dump == 1) {
				hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img[i].buffer.virt_addr[0],
								 out_img[i].buffer.size[0]);
				hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img[i].buffer.virt_addr[1],
								 out_img[i].buffer.size[1]);
				sprintf(file_name, "%s/V%d_%dx%d_F%d_T%ld-S%ld-U%ld.%s", YNR_DUMP_PATH, i,
					ch_img_width[i], ch_img_height[i], out_img[i].info.frame_id,
					out_img[i].info.timestamps, out_img[i].info.tv.tv_sec,
					out_img[i].info.tv.tv_usec, file_type);
				vio_gtest_info("dump file: %s ...!\n", file_name);
				ASSERT_EQ(dumpToFile2plane(file_name, (char *)out_img[i].buffer.virt_addr[0],
							   (char *)out_img[i].buffer.virt_addr[1],
							   out_img[i].buffer.size[0], out_img[i].buffer.size[1]),
					  0);
			}
			ASSERT_EQ(hbn_vnode_releaseframe(vnode_ynr_fd, 0, &out_img[i]), 0);
#endif
			gettimeofday(&tm, NULL);
			delta_time = (((long long)tm.tv_sec * 10000 + tm.tv_usec) - src_img[i].info.timestamps);
			ip_performance = ch_img_width[i] * ch_img_height[i] / delta_time;
			vio_gtest_info("IP processing performance is %.2f M/s, %.2f us/frame\n", ip_performance,
				       delta_time);
			//ASSERT_EQ(hbn_vnode_getframe_group(vnode_ynr_fd, 0, 10000, &out_img_group[i]), 0);
			//ASSERT_EQ(hbn_vnode_releaseframe_group(vnode_ynr_fd, 0, &out_img_group[i]), 0);
		}
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		ASSERT_EQ(hbn_vflow_stop(vflow_fd[i]), 0);

		hbn_vflow_destroy(vflow_fd[i]);
		hb_mem_free_buf(src_img[i].buffer.fd[0]);
	}

	vpm_hb_mem_deinit();

	TestContext.run_time--;
}

TEST_F(VpmYnr, vpf_ynr_bind_pym)
{
	vio_gtest_info("------- Test case VpmYnr vpf_ynr_bind_pym -----\n");
	uint32_t i;
	int32_t j;
	int32_t ret;
	uint32_t ch_img_height[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	uint32_t ch_img_width[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	char source_image[IMAGE_NAME_MAX] = { 0 };
	char file_name[128] = { 0 };
	char file_type[] = "yuv";
	hbn_vnode_image_t src_img[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vnode_image_group_t out_img[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	// hbn_vnode_image_group_t out_img_group[HBN_VFLOW_PIPELINE_MAX];
	vpf_ext_ctrl_t ext_data;
	struct hobot_ynr_channel_config_data data[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	int32_t vnode_ynr_fd = 0, vnode_pym_fd = 0;
	struct timeval tm;
	double delta_time, ip_performance;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;

	context_info_check(&TestContext);

	if (access(YNR_DUMP_PATH, 0)) {
		ret = mkdir(YNR_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for raw dump failed !\n", YNR_DUMP_PATH);
		}
	}

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	if (vflow_fd[0] < 0) {
		vio_gtest_info("ynr hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		vio_gtest_info("zhangzhilu vflow %d\n", i);

		src_img[i].info.frame_id = 0;
		src_img[i].info.timestamps = 0;
		src_img[i].info.tv.tv_sec = 0;
		src_img[i].info.tv.tv_usec = 0;

		ynr_json_parser_config(vio_cfg_file, i, &ch_img_height[i], &ch_img_width[i], source_image, &data[i]);
		ASSERT_EQ(alloc_graphic_buffer(&src_img[i], ch_img_width[i], ch_img_height[i], 1, MEM_PIX_FMT_NV12), 0);
		ASSERT_EQ(read_yuv420_file(source_image, (char *)(src_img[i].buffer.virt_addr[0]),
					   (char *)(src_img[i].buffer.virt_addr[1]), src_img[i].buffer.size[0]),
			  0);
		ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[0],
						      src_img[i].buffer.size[0]),
			  0);
		ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[1],
						      src_img[i].buffer.size[1]),
			  0);

		vnode_ynr_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0);
		ASSERT_GE(vnode_ynr_fd, 0);
		ASSERT_EQ(hbn_vflow_start(vflow_fd[i]), 0);
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		vnode_ynr_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0);
		ASSERT_GE(vnode_ynr_fd, 0);
		vnode_pym_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_PYM, 0);
		ASSERT_GE(vnode_pym_fd, 0);

		vio_gtest_info("flow %d ---!\n", i);

		/* Set the noise reduction parameters of ynr through the ioctl interface */
		ext_data.id = YNR_SET_PARAME;
		ext_data.arg = &data[i];
		ASSERT_EQ(hbn_vnode_set_ctrl(vnode_ynr_fd, &ext_data), HBN_STATUS_SUCESS);

		for (j = 0; j < TestContext.loop_cnt; j++) {
			vio_gtest_info("working ...!\n");
			tm = { 0 };
			gettimeofday(&tm, NULL);
			src_img[i].info.frame_id = j;
			src_img[i].info.tv.tv_sec = tm.tv_sec;
			src_img[i].info.tv.tv_usec = tm.tv_usec;
			src_img[i].info.timestamps = (long long)tm.tv_sec * 10000 + tm.tv_usec;
			vio_gtest_info("src_img info:V%d_%dx%d_F%d_T%ld-S%ld-U%ld.%s", i, ch_img_width[i],
				       ch_img_height[i], src_img[i].info.frame_id, src_img[i].info.timestamps,
				       src_img[i].info.tv.tv_sec, src_img[i].info.tv.tv_usec, file_type);

			ASSERT_EQ(hbn_vnode_sendframe(vnode_ynr_fd, 0, &src_img[i]), 0);
			ASSERT_EQ(hbn_vnode_getframe_group(vnode_pym_fd, 0, 10000, &out_img[i]), 0);
			vio_gtest_info("out_img info:V%d_%dx%d_F%d_T%ld-S%ld-U%ld.%s", i, ch_img_width[i],
				       ch_img_height[i], out_img[i].info.frame_id,
				       out_img[i].info.timestamps, out_img[i].info.tv.tv_sec,
				       out_img[i].info.tv.tv_usec, file_type);
			if (TestContext.need_dump == 1) {
				hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img[i].buf_group.graph_group[0].virt_addr[0],
								 out_img[i].buf_group.graph_group[0].size[0]);
				hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img[i].buf_group.graph_group[0].virt_addr[1],
								 out_img[i].buf_group.graph_group[0].size[1]);
				sprintf(file_name, "%s/V%d_%dx%d_F%d_T%ld-S%ld-U%ld.%s", YNR_DUMP_PATH, i,
					ch_img_width[i], ch_img_height[i], out_img[i].info.frame_id,
					out_img[i].info.timestamps, out_img[i].info.tv.tv_sec,
					out_img[i].info.tv.tv_usec, file_type);
				vio_gtest_info("dump file: %s ...!\n", file_name);
				ASSERT_EQ(dumpToFile2plane(file_name, (char *)out_img[i].buf_group.graph_group[0].virt_addr[0],
							   (char *)out_img[i].buf_group.graph_group[0].virt_addr[1],
							   out_img[i].buf_group.graph_group[0].size[0],
							   out_img[i].buf_group.graph_group[0].size[1]),
					  0);
			}
			ASSERT_EQ(hbn_vnode_releaseframe_group(vnode_pym_fd, 0, &out_img[i]), 0);

			gettimeofday(&tm, NULL);
			delta_time = (((long long)tm.tv_sec * 10000 + tm.tv_usec) - src_img[i].info.timestamps);
			ip_performance = ch_img_width[i] * ch_img_height[i] / delta_time;
			vio_gtest_info("IP processing performance is %.2f M/s, %.2f us/frame\n", ip_performance,
				       delta_time);
			// ASSERT_EQ(hbn_vnode_getframe_group(vnode_ynr_fd, 0, 10000, &out_img_group[i]), 0);
			// ASSERT_EQ(hbn_vnode_releaseframe_group(vnode_ynr_fd, 0, &out_img_group[i]), 0);
		}
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		ASSERT_EQ(hbn_vflow_stop(vflow_fd[i]), 0);

		hbn_vflow_destroy(vflow_fd[i]);
		hb_mem_free_buf(src_img[i].buffer.fd[0]);
	}

	vpm_hb_mem_deinit();

	TestContext.run_time--;
}

#define PICTURE_NUM 20
struct ynr_image_info {
	char name[64];
	char input_md5[64];
	char output_md5[64];
};
struct ynr_image_info image_info_1920x1080_100lux_2d3d[PICTURE_NUM] = {
	{"20220301153031_771_0_1920_1080_46636.yuv", "a9ca32c6e60624dd894b5250da35ebc0",
	 "a311495d98d2de35a25bc187023a5dff"},
	{"20220301153032_031_0_1920_1080_46643.yuv", "a681639ba83201b63e8e6b74e7db4097",
	 "e8e4dde1bf5e6ce332d3e012f6a9636d"},
	{"20220301153032_299_0_1920_1080_46652.yuv", "e1efdc9807979cf0ec4e336617f26817",
	 "2f3db0cf13db8dac99ebbc99f8f42cd9"},
	{"20220301153032_545_0_1920_1080_46661.yuv", "2280ff85706a9ea3db36d19288de9c9a",
	 "5dd651febf6d82d6d98ccc0ad42da8fb"},
	{"20220301153032_716_0_1920_1080_46668.yuv", "00d37754aecd61fdba204b49e4e26ad3",
	 "bc1f5e54189a804c74acd534813b7fe1"},
	{"20220301153032_928_0_1920_1080_46676.yuv", "796d524fddd421af1f467f55b789dbac",
	 "b970a0d2eb8671112f9dee8339a31046"},
	{"20220301153033_162_0_1920_1080_46684.yuv", "4cd89817a02ff3ced82a7a4d91ce2aab",
	 "207789bf36a5f08bde9a4ce5dcafb6cc"},
	{"20220301153033_399_0_1920_1080_46691.yuv", "26be4012f7e0a40e43537c06cdd8e187",
	 "adfc1287fa050c397be26d7a60d31d0e"},
	{"20220301153033_575_0_1920_1080_46700.yuv", "880defefdb38bfabfdc2adaa770dbdab",
	 "46637335acdfa7ced917737a84a708e7"},
	{"20220301153033_750_0_1920_1080_46705.yuv", "4771ab23272bd7416d8411f45c7c3eb9",
	 "031e4190df24de87c09f9fdc7ae1a6c0"},
	{"20220301153034_002_0_1920_1080_46711.yuv", "fe49825a03678d666f5ed37cce31ba51",
	 "d3680853afec7bba5da1ec0e6b669026"},
	{"20220301153034_201_0_1920_1080_46718.yuv", "a1ca35ec0df76cea9ea304a500547a90",
	 "fcb9c3024ba5c425f87b75260843c85d"},
	{"20220301153034_441_0_1920_1080_46726.yuv", "7fb0987792c2fe68a54c273c0b41a594",
	 "1399a958c10a99f222a83a03c7e9afd3"},
	{"20220301153034_691_0_1920_1080_46731.yuv", "e16043b2e616fd5570cd79136539b784",
	 "39ae11914155b88f61d5287d75d29995"},
	{"20220301153034_974_0_1920_1080_46736.yuv", "52db19d47434c5698cb522b60fcf332b",
	 "9ff594c8a6710dca50f03d11cc60e065"},
	{"20220301153035_189_0_1920_1080_46743.yuv", "21b23d13d52c42d4b03a2b0d2c75b526",
	 "73e355731b252b7f40c3e900e542bc14"},
	{"20220301153035_390_0_1920_1080_46750.yuv", "17527e7e0595ba26c9835aa74cbea8d2",
	 "481800cc70982a8b0093b47359bb9702"},
	{"20220301153035_631_0_1920_1080_46757.yuv", "307534b0f36ae5e027bf25c00b517438",
	 "c11728bc48538c9e21112f41f33c3be0"},
	{"20220301153035_996_0_1920_1080_46765.yuv", "c3c179a252651d7e4f7bb08e433b714c",
	 "c0c9c8a03bc8c255df5ad1ba269b0b58"},
	{"20220301153036_150_0_1920_1080_46773.yuv", "715594f5f63ca5015bb69168d8a43fe6",
	 "e493e8d205e9bb9a4ffe49b9bd42ffcd"}};
struct ynr_image_info image_info_1920x1080_100lux_3d[PICTURE_NUM] = {
	{"20220301153031_771_0_1920_1080_46636.yuv", "a9ca32c6e60624dd894b5250da35ebc0",
	 "a9ca32c6e60624dd894b5250da35ebc0"},
	{"20220301153032_031_0_1920_1080_46643.yuv", "a681639ba83201b63e8e6b74e7db4097",
	 "143b487fef96ec3c654cb7e75212b59f"},
	{"20220301153032_299_0_1920_1080_46652.yuv", "e1efdc9807979cf0ec4e336617f26817",
	 "0988b82aa6b304d1e3814e12d5fcfa80"},
	{"20220301153032_545_0_1920_1080_46661.yuv", "2280ff85706a9ea3db36d19288de9c9a",
	 "0610fe98787f4b9b455e8cbd4e40b83f"},
	{"20220301153032_716_0_1920_1080_46668.yuv", "00d37754aecd61fdba204b49e4e26ad3",
	 "10b2a79ae22b4288824a72e5c407d81e"},
	{"20220301153032_928_0_1920_1080_46676.yuv", "796d524fddd421af1f467f55b789dbac",
	 "0eed60f8412b3903e3cfc799b013bdc3"},
	{"20220301153033_162_0_1920_1080_46684.yuv", "4cd89817a02ff3ced82a7a4d91ce2aab",
	 "147f3c28bbb79b1f166ac2ec371004e0"},
	{"20220301153033_399_0_1920_1080_46691.yuv", "26be4012f7e0a40e43537c06cdd8e187",
	 "491515e3e026a949f2a21bbc07e44b83"},
	{"20220301153033_575_0_1920_1080_46700.yuv", "880defefdb38bfabfdc2adaa770dbdab",
	 "a0a3716360706d1b33e33a0245debba2"},
	{"20220301153033_750_0_1920_1080_46705.yuv", "4771ab23272bd7416d8411f45c7c3eb9",
	 "854995b1ab0cf07d82071a56195dcb24"},
	{"20220301153034_002_0_1920_1080_46711.yuv", "fe49825a03678d666f5ed37cce31ba51",
	 "d7ca23309225a4b5bdbe2454ec093c84"},
	{"20220301153034_201_0_1920_1080_46718.yuv", "a1ca35ec0df76cea9ea304a500547a90",
	 "d95f21f51eef6d7956767acee69bc6c7"},
	{"20220301153034_441_0_1920_1080_46726.yuv", "7fb0987792c2fe68a54c273c0b41a594",
	 "17e0dec52d89b1d9a0b9e9c4e43d74a5"},
	{"20220301153034_691_0_1920_1080_46731.yuv", "e16043b2e616fd5570cd79136539b784",
	 "10354e2c6224d6c1422c094af169ede2"},
	{"20220301153034_974_0_1920_1080_46736.yuv", "52db19d47434c5698cb522b60fcf332b",
	 "e3aa82f77f6e1decaf4a3e3d06e2ef1f"},
	{"20220301153035_189_0_1920_1080_46743.yuv", "21b23d13d52c42d4b03a2b0d2c75b526",
	 "0131cfb447306de575a9b1e24dd62a1b"},
	{"20220301153035_390_0_1920_1080_46750.yuv", "17527e7e0595ba26c9835aa74cbea8d2",
	 "33374735b3104cc874a4be03d26a585e"},
	{"20220301153035_631_0_1920_1080_46757.yuv", "307534b0f36ae5e027bf25c00b517438",
	 "e3a1d76f4250548e9d01503ba8845f6d"},
	{"20220301153035_996_0_1920_1080_46765.yuv", "c3c179a252651d7e4f7bb08e433b714c",
	 "b265487027788a89360edce1b54cac4a"},
	{"20220301153036_150_0_1920_1080_46773.yuv", "715594f5f63ca5015bb69168d8a43fe6",
	 "20dc9d94c7b6f3170f7de9fcea00e897"}};
struct ynr_image_info image_info_1920x1080_100lux_2d[PICTURE_NUM] = {
	{"20220301153031_771_0_1920_1080_46636.yuv", "a9ca32c6e60624dd894b5250da35ebc0",
	 "a311495d98d2de35a25bc187023a5dff"},
	{"20220301153032_031_0_1920_1080_46643.yuv", "a681639ba83201b63e8e6b74e7db4097",
	 "e146c2fa3cde424078fc532e7557f4c0"},
	{"20220301153032_299_0_1920_1080_46652.yuv", "e1efdc9807979cf0ec4e336617f26817",
	 "8bc043a0b29768130484cd1c79430f6f"},
	{"20220301153032_545_0_1920_1080_46661.yuv", "2280ff85706a9ea3db36d19288de9c9a",
	 "99f1e4f818f930d187aa8a7371e2ee06"},
	{"20220301153032_716_0_1920_1080_46668.yuv", "00d37754aecd61fdba204b49e4e26ad3",
	 "aab452211063cc524d6cb1fd54e6cf4f"},
	{"20220301153032_928_0_1920_1080_46676.yuv", "796d524fddd421af1f467f55b789dbac",
	 "d8f3cbebd9811780cda4a822ed0da871"},
	{"20220301153033_162_0_1920_1080_46684.yuv", "4cd89817a02ff3ced82a7a4d91ce2aab",
	 "5b6e28d46e2eaa4523f82f8a0e48a26f"},
	{"20220301153033_399_0_1920_1080_46691.yuv", "26be4012f7e0a40e43537c06cdd8e187",
	 "e2a8ca1b6a7d9d8303af20b9bab31f4c"},
	{"20220301153033_575_0_1920_1080_46700.yuv", "880defefdb38bfabfdc2adaa770dbdab",
	 "99b5da4908204e5451df23ab57b6c351"},
	{"20220301153033_750_0_1920_1080_46705.yuv", "4771ab23272bd7416d8411f45c7c3eb9",
	 "6674319f3afe94cbcb61ffb6199b4ab9"},
	{"20220301153034_002_0_1920_1080_46711.yuv", "fe49825a03678d666f5ed37cce31ba51",
	 "58bf4f8ee710aa3df4771d6db4f67834"},
	{"20220301153034_201_0_1920_1080_46718.yuv", "a1ca35ec0df76cea9ea304a500547a90",
	 "e7f8e23ba260b169ff64489b225414f4"},
	{"20220301153034_441_0_1920_1080_46726.yuv", "7fb0987792c2fe68a54c273c0b41a594",
	 "3b3a8c64a4c1279434038d2c0f7fe40f"},
	{"20220301153034_691_0_1920_1080_46731.yuv", "e16043b2e616fd5570cd79136539b784",
	 "1315b8dfe092fc88f0d787b3ea4de148"},
	{"20220301153034_974_0_1920_1080_46736.yuv", "52db19d47434c5698cb522b60fcf332b",
	 "73fbb94a88131a7bac5b772c1fb14231"},
	{"20220301153035_189_0_1920_1080_46743.yuv", "21b23d13d52c42d4b03a2b0d2c75b526",
	 "3df2b2a1b9e9126a3d081930b64a1713"},
	{"20220301153035_390_0_1920_1080_46750.yuv", "17527e7e0595ba26c9835aa74cbea8d2",
	 "89e5035cd56980b7ae82edfca034815b"},
	{"20220301153035_631_0_1920_1080_46757.yuv", "307534b0f36ae5e027bf25c00b517438",
	 "57b39604f4e051d76fda944a9e57c8aa"},
	{"20220301153035_996_0_1920_1080_46765.yuv", "c3c179a252651d7e4f7bb08e433b714c",
	 "1bdcdec55f95f8b694df7749c9a41f1d"},
	{"20220301153036_150_0_1920_1080_46773.yuv", "715594f5f63ca5015bb69168d8a43fe6",
	 "b907683ef6ad50cb9500e0618d42d4dd"}};
char dir[] = "/app/testcase/S09_VPS/testsuite/res/ynr_img/1920x1080/100lux/";

TEST_F(VpmYnr, vpf_ynr_input_output_md5_check)
{
	vio_gtest_info("------- Test case VpmYnr vpf_ynr_input_output_md5_check -----\n");
	uint32_t i;
	int32_t j;
	int32_t ret;
	uint32_t ch_img_height[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	uint32_t ch_img_width[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	char file_name[128] = { 0 };
	hbn_vnode_image_t src_img[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vnode_image_t out_img[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	vpf_ext_ctrl_t ext_data;
	struct hobot_ynr_channel_config_data data[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	int32_t vnode_ynr_fd = 0;
	struct timeval tm;
	double delta_time, ip_performance;
	uint8_t md5_value[MD5_LEN];
	char md5_str[MD5_LEN * 2 + 2];
	struct ynr_image_info *image_info_1920x1080_100lux = NULL;
	int md5_result;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;

	context_info_check(&TestContext);

	if (access(YNR_DUMP_PATH, 0)) {
		ret = mkdir(YNR_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for raw dump failed !\n", YNR_DUMP_PATH);
		}
	}

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);

	if (vflow_fd[0] < 0) {
		vio_gtest_info("ynr hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		vio_gtest_info("zhangzhilu vflow %d\n", i);

		src_img[i].info.frame_id = 0;
		src_img[i].info.timestamps = 0;
		src_img[i].info.tv.tv_sec = 0;
		src_img[i].info.tv.tv_usec = 0;

		ynr_json_parser_config(vio_cfg_file, i, &ch_img_height[i], &ch_img_width[i], file_name, &data[i]);
		ASSERT_EQ(alloc_graphic_buffer(&src_img[i], ch_img_width[i], ch_img_height[i], 1, MEM_PIX_FMT_NV12), 0);

		vnode_ynr_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0);
		ASSERT_GE(vnode_ynr_fd, 0);
		ASSERT_EQ(hbn_vflow_start(vflow_fd[i]), 0);
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		vnode_ynr_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0);
		ASSERT_GE(vnode_ynr_fd, 0);

		vio_gtest_info("flow %d ---!\n", i);

		/* Set the noise reduction parameters of ynr through the ioctl interface */
		ext_data.id = YNR_SET_PARAME;
		ext_data.arg = &data[i];
		ASSERT_EQ(hbn_vnode_set_ctrl(vnode_ynr_fd, &ext_data), HBN_STATUS_SUCESS);
		if (data[i].ch0_nr2d_en && data[i].ch0_nr3d_en) {
			image_info_1920x1080_100lux = image_info_1920x1080_100lux_2d3d;
			vio_gtest_info("flow %d, 2d and 3d noise reduction verification\n", i);
		} else if (data[i].ch0_nr2d_en) {
			image_info_1920x1080_100lux = image_info_1920x1080_100lux_2d;
			vio_gtest_info("flow %d, 2d noise reduction verification\n", i);
		} else if (data[i].ch0_nr3d_en) {
			image_info_1920x1080_100lux = image_info_1920x1080_100lux_3d;
			vio_gtest_info("flow %d, 3d noise reduction verification\n", i);
		} else {
			vio_gtest_err("Both 3DNR and 2DNR are off");
		}

		for (j = 0; j < PICTURE_NUM; j++) {
			vio_gtest_info("working ...!\n");
			memset(file_name, 0, sizeof(file_name));
			sprintf(file_name, "%s%s", dir, image_info_1920x1080_100lux->name);
			vio_gtest_info("input frame name: %s\n", file_name);
			ASSERT_EQ(read_yuv420_file(file_name, (char *)(src_img[i].buffer.virt_addr[0]),
						   (char *)(src_img[i].buffer.virt_addr[1]), src_img[i].buffer.size[0]),
				  0);
			ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[0],
							      src_img[i].buffer.size[0]),
				  0);
			ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[1],
							      src_img[i].buffer.size[1]),
				  0);

			memset(md5_value, 0, MD5_LEN);
			vnode_imge_md5_sum(&src_img[i], md5_value);
			format_hash(md5_value, md5_str, sizeof(md5_str));
			vio_gtest_info("input frame, Expected MD5: %s, Calculated MD5: %s\n",
				       image_info_1920x1080_100lux->input_md5, md5_str);
			//coverity[var_deref_model:SUPPRESS]
			if (strcmp(image_info_1920x1080_100lux->input_md5, md5_str) == 0) {
				vio_gtest_info("input frame is %s, MD5 check OK\n", file_name);
				md5_result = 0;
			} else {
				vio_gtest_info("input frame is %s, MD5 check error\n", file_name);
				md5_result = -1;
			}
			ASSERT_EQ(md5_result, 0);

			ASSERT_EQ(hbn_vnode_sendframe(vnode_ynr_fd, 0, &src_img[i]), 0);
			ASSERT_EQ(hbn_vnode_getframe(vnode_ynr_fd, 0, 10000, &out_img[i]), 0);

			if (TestContext.need_dump == 1) {
				hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img[i].buffer.virt_addr[0],
								 out_img[i].buffer.size[0]);
				hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img[i].buffer.virt_addr[1],
								 out_img[i].buffer.size[1]);
				memset(file_name, 0, sizeof(file_name));
				sprintf(file_name, "%s%s", YNR_DUMP_PATH, image_info_1920x1080_100lux->name);
				vio_gtest_info("output frame name: %s\n", file_name);
				ASSERT_EQ(dumpToFile2plane(file_name, (char *)out_img[i].buffer.virt_addr[0],
							   (char *)out_img[i].buffer.virt_addr[1],
							   out_img[i].buffer.size[0], out_img[i].buffer.size[1]),
					  0);
			}

			memset(md5_value, 0, MD5_LEN);
			vnode_imge_md5_sum(&out_img[i], md5_value);
			format_hash(md5_value, md5_str, sizeof(md5_str));
			vio_gtest_info("output frame, Expected MD5: %s, Calculated MD5: %s\n",
				       image_info_1920x1080_100lux->output_md5, md5_str);
			if (strcmp(image_info_1920x1080_100lux->output_md5, md5_str) == 0) {
				vio_gtest_info("output frame is %s, MD5 check OK\n", file_name);
				md5_result = 0;
			} else {
				vio_gtest_info("output frame is %s, MD5 check error\n", file_name);
				md5_result = -1;
			}
			ASSERT_EQ(md5_result, 0);
			ASSERT_EQ(hbn_vnode_releaseframe(vnode_ynr_fd, 0, &out_img[i]), 0);
			image_info_1920x1080_100lux++;

			gettimeofday(&tm, NULL);
			delta_time = (((long long)tm.tv_sec * 10000 + tm.tv_usec) - src_img[i].info.timestamps);
			ip_performance = ch_img_width[i] * ch_img_height[i] / delta_time;
			vio_gtest_info("IP processing performance is %.2f M/s, %.2f us/frame\n", ip_performance,
				       delta_time);
		}
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		ASSERT_EQ(hbn_vflow_stop(vflow_fd[i]), 0);

		hbn_vflow_destroy(vflow_fd[i]);
		hb_mem_free_buf(src_img[i].buffer.fd[0]);
	}

	vpm_hb_mem_deinit();

	TestContext.run_time--;
}

TEST_F(VpmYnr, vpf_cim_bind_ynr)
{
	vio_gtest_info("------- Test case VpmYnr vpf_cim_bind_ynr -----\n");
	uint32_t i;
	int32_t j;
	int32_t ret;
	uint32_t ch_img_height[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	uint32_t ch_img_width[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	char source_image[IMAGE_NAME_MAX] = { 0 };
	vpf_ext_ctrl_t ext_data;
	struct hobot_ynr_channel_config_data data[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	char file_name[128] = { 0 };
	char file_type[] = "yuv";
	hbn_vnode_image_t src_img[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vnode_image_t out_img[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	// hbn_vnode_image_group_t out_img_group[HBN_VFLOW_PIPELINE_MAX];
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	int32_t vnode_ynr_fd = 0;
	int32_t vnode_vin_fd = 0;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;

	context_info_check(&TestContext);

	if (access(YNR_DUMP_PATH, 0)) {
		ret = mkdir(YNR_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for raw dump failed !\n", YNR_DUMP_PATH);
		}
	}

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	if (vflow_fd[0] < 0) {
		vio_gtest_info("ynr hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		ynr_json_parser_config(vio_cfg_file, i, &ch_img_height[i], &ch_img_width[i], source_image, &data[i]);
		vnode_vin_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_VIN, 0);
		ASSERT_GE(vnode_vin_fd, 0);
		vnode_ynr_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0);
		ASSERT_GE(vnode_ynr_fd, 0);
		ASSERT_EQ(hbn_vflow_start(vflow_fd[i]), 0);
		/* Set the noise reduction parameters of ynr through the ioctl interface */
		ext_data.id = YNR_SET_PARAME;
		ext_data.arg = &data[i];
		ASSERT_EQ(hbn_vnode_set_ctrl(vnode_ynr_fd, &ext_data), HBN_STATUS_SUCESS);
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		vnode_vin_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_VIN, 0);
		ASSERT_GE(vnode_vin_fd, 0);
		vnode_ynr_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0);
		ASSERT_GE(vnode_ynr_fd, 0);
		vio_gtest_info("flow %d ---!\n", i);

		for (j = 0; j < TestContext.loop_cnt; j++) {
			vio_gtest_info("working ...!\n");
			ASSERT_EQ(hbn_vnode_getframe(vnode_ynr_fd, 0, 100000, &out_img[i]), 0);
			vio_gtest_info("out_img info:V%d_%dx%d_F%d_T%ld-S%ld-U%ld.%s", i, ch_img_width[i],
				       ch_img_height[i], out_img[i].info.frame_id, out_img[i].info.timestamps,
				       out_img[i].info.tv.tv_sec, out_img[i].info.tv.tv_usec, file_type);
			if (TestContext.need_dump == 1) {
				hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img[i].buffer.virt_addr[0],
								 out_img[i].buffer.size[0]);
				hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img[i].buffer.virt_addr[1],
								 out_img[i].buffer.size[1]);
				sprintf(file_name, "%s/V%d_%dx%d_F%d_T%ld-S%ld-U%ld.%s", YNR_DUMP_PATH, i,
					ch_img_width[i], ch_img_height[i], out_img[i].info.frame_id,
					out_img[i].info.timestamps, out_img[i].info.tv.tv_sec,
					out_img[i].info.tv.tv_usec, file_type);
				vio_gtest_info("dump file: %s ...!\n", file_name);
				ASSERT_EQ(dumpToFile2plane(file_name, (char *)out_img[i].buffer.virt_addr[0],
							   (char *)out_img[i].buffer.virt_addr[1],
							   out_img[i].buffer.size[0], out_img[i].buffer.size[1]),
					  0);
			}
			ASSERT_EQ(hbn_vnode_releaseframe(vnode_ynr_fd, 0, &out_img[i]), 0);
		}
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		ASSERT_EQ(hbn_vflow_stop(vflow_fd[i]), 0);

		hbn_vflow_destroy(vflow_fd[i]);
		hb_mem_free_buf(src_img[i].buffer.fd[0]);
	}

	vpm_hb_mem_deinit();

	TestContext.run_time--;
}

TEST_F(VpmYnr, vpf_cim_bind_ynr_bind_pym)
{
	vio_gtest_info("------- Test case VpmYnr vpf_cim_bind_ynr_bind_pym -----\n");
	uint32_t i;
	int32_t j;
	int32_t ret;
	uint32_t ch_img_height[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	uint32_t ch_img_width[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	char source_image[IMAGE_NAME_MAX] = { 0 };
	vpf_ext_ctrl_t ext_data;
	struct hobot_ynr_channel_config_data data[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	char file_name[128] = { 0 };
	char file_type[] = "yuv";
	hbn_vnode_image_t src_img[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vnode_image_t out_img[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	// hbn_vnode_image_group_t out_img_group[HBN_VFLOW_PIPELINE_MAX];
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	int32_t vnode_vin_fd = 0;
	int32_t vnode_pym_fd = 0;
	int32_t vnode_ynr_fd = 0;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;

	context_info_check(&TestContext);

	if (access(YNR_DUMP_PATH, 0)) {
		ret = mkdir(YNR_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for raw dump failed !\n", YNR_DUMP_PATH);
		}
	}

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	if (vflow_fd[0] < 0) {
		vio_gtest_info("ynr hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		ynr_json_parser_config(vio_cfg_file, i, &ch_img_height[i], &ch_img_width[i], source_image, &data[i]);
		vnode_vin_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_VIN, 0);
		ASSERT_GE(vnode_vin_fd, 0);
		ASSERT_EQ(hbn_vflow_start(vflow_fd[i]), 0);
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		vnode_vin_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_VIN, 0);
		ASSERT_GE(vnode_vin_fd, 0);
		vnode_ynr_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0);
		ASSERT_GE(vnode_ynr_fd, 0);
		vnode_pym_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_PYM, 0);
		ASSERT_GE(vnode_pym_fd, 0);
		vio_gtest_info("flow %d ---!\n", i);

		/* Set the noise reduction parameters of ynr through the ioctl interface */
		ext_data.id = YNR_SET_PARAME;
		ext_data.arg = &data[i];
		ASSERT_EQ(hbn_vnode_set_ctrl(vnode_ynr_fd, &ext_data), HBN_STATUS_SUCESS);

		for (j = 0; j < TestContext.loop_cnt; j++) {
			vio_gtest_info("working ...!\n");
			ASSERT_EQ(hbn_vnode_getframe(vnode_pym_fd, 0, 10000, &out_img[i]), 0);
			vio_gtest_info("out_img info:V%d_%dx%d_F%d_T%ld-S%ld-U%ld.%s", i, ch_img_width[i],
				       ch_img_height[i], out_img[i].info.frame_id, out_img[i].info.timestamps,
				       out_img[i].info.tv.tv_sec, out_img[i].info.tv.tv_usec, file_type);
			if (TestContext.need_dump == 1) {
				hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img[i].buffer.virt_addr[0],
								 out_img[i].buffer.size[0]);
				hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img[i].buffer.virt_addr[1],
								 out_img[i].buffer.size[1]);
				sprintf(file_name, "%s/V%d_%dx%d_F%d_T%ld-S%ld-U%ld.%s", YNR_DUMP_PATH, i,
					ch_img_width[i], ch_img_height[i], out_img[i].info.frame_id,
					out_img[i].info.timestamps, out_img[i].info.tv.tv_sec,
					out_img[i].info.tv.tv_usec, file_type);
				vio_gtest_info("dump file: %s ...!\n", file_name);
				ASSERT_EQ(dumpToFile2plane(file_name, (char *)out_img[i].buffer.virt_addr[0],
							   (char *)out_img[i].buffer.virt_addr[1],
							   out_img[i].buffer.size[0], out_img[i].buffer.size[1]),
					  0);
			}
			ASSERT_EQ(hbn_vnode_releaseframe(vnode_pym_fd, 0, &out_img[i]), 0);
		}
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		ASSERT_EQ(hbn_vflow_stop(vflow_fd[i]), 0);

		hbn_vflow_destroy(vflow_fd[i]);
		hb_mem_free_buf(src_img[i].buffer.fd[0]);
	}

	vpm_hb_mem_deinit();

	TestContext.run_time--;
}

TEST_F(VpmYnr, vpf_isp_bind_ynr)
{
	vio_gtest_info("------- Test case VpmYnr vpf_isp_bind_ynr -----\n");
	uint32_t i;
	int32_t j;
	int32_t ret;
	uint32_t ch_img_height[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	uint32_t ch_img_width[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	char source_image[IMAGE_NAME_MAX] = { 0 };
	vpf_ext_ctrl_t ext_data;
	struct hobot_ynr_channel_config_data data[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	char file_name[128] = { 0 };
	char file_type[] = "yuv";
	hbn_vnode_image_t src_img[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vnode_image_t out_img[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	// hbn_vnode_image_group_t out_img_group[HBN_VFLOW_PIPELINE_MAX];
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	int32_t vnode_ynr_fd = 0;
	int32_t vnode_isp_fd = 0;
	uint32_t size_raw = 0;
	struct timeval tm;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;

	context_info_check(&TestContext);

	if (access(YNR_DUMP_PATH, 0)) {
		ret = mkdir(YNR_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for raw dump failed !\n", YNR_DUMP_PATH);
		}
	}

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	if (vflow_fd[0] < 0) {
		vio_gtest_info("ynr hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;

		src_img[i].info.frame_id = 0;
		src_img[i].info.timestamps = 0;
		src_img[i].info.tv.tv_sec = 0;
		src_img[i].info.tv.tv_usec = 0;

		ynr_json_parser_config(vio_cfg_file, i, &ch_img_height[i], &ch_img_width[i], source_image, &data[i]);
		ASSERT_EQ(alloc_graphic_buffer(&src_img[i], ch_img_width[i], ch_img_height[i], 1, MEM_PIX_FMT_RAW24),
			  0);
		size_raw = load_file_2_buff_nosize(source_image, (char *)(src_img[i].buffer.virt_addr[0]));
		ASSERT_GE(size_raw, 0);
		ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)src_img[i].buffer.virt_addr[0], size_raw), 0);

		vnode_isp_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_ISP, 0);
		ASSERT_GE(vnode_isp_fd, 0);
		ASSERT_EQ(hbn_vflow_start(vflow_fd[i]), 0);
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		vnode_isp_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_ISP, 0);
		ASSERT_GE(vnode_isp_fd, 0);
		vnode_ynr_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0);
		ASSERT_GE(vnode_ynr_fd, 0);
		vio_gtest_info("flow %d ---!\n", i);

		/* Set the noise reduction parameters of ynr through the ioctl interface */
		ext_data.id = YNR_SET_PARAME;
		ext_data.arg = &data[i];
		ASSERT_EQ(hbn_vnode_set_ctrl(vnode_ynr_fd, &ext_data), HBN_STATUS_SUCESS);

		for (j = 0; j < TestContext.loop_cnt; j++) {
			vio_gtest_info("working ...!\n");
			tm = { 0 };
			gettimeofday(&tm, NULL);
			src_img[i].info.frame_id = j;
			src_img[i].info.tv.tv_sec = tm.tv_sec;
			src_img[i].info.tv.tv_usec = tm.tv_usec;
			src_img[i].info.timestamps = (long long)tm.tv_sec * 10000 + tm.tv_usec;
			vio_gtest_info("src_img info:V%d_%dx%d_F%d_T%ld-S%ld-U%ld.%s", i, ch_img_width[i],
				       ch_img_height[i], src_img[i].info.frame_id, src_img[i].info.timestamps,
				       src_img[i].info.tv.tv_sec, src_img[i].info.tv.tv_usec, file_type);
			ASSERT_EQ(hbn_vnode_sendframe(vnode_isp_fd, 0, &src_img[i]), 0);
			ASSERT_EQ(hbn_vnode_getframe(vnode_ynr_fd, 0, 10000, &out_img[i]), 0);
			vio_gtest_info("out_img info:V%d_%dx%d_F%d_T%ld-S%ld-U%ld.%s", i, ch_img_width[i],
				       ch_img_height[i], out_img[i].info.frame_id, out_img[i].info.timestamps,
				       out_img[i].info.tv.tv_sec, out_img[i].info.tv.tv_usec, file_type);
			if (TestContext.need_dump == 1) {
				hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img[i].buffer.virt_addr[0],
								 out_img[i].buffer.size[0]);
				hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img[i].buffer.virt_addr[1],
								 out_img[i].buffer.size[1]);
				sprintf(file_name, "%s/V%d_%dx%d_F%d_T%ld-S%ld-U%ld.%s", YNR_DUMP_PATH, i,
					ch_img_width[i], ch_img_height[i], out_img[i].info.frame_id,
					out_img[i].info.timestamps, out_img[i].info.tv.tv_sec,
					out_img[i].info.tv.tv_usec, file_type);
				vio_gtest_info("dump file: %s ...!\n", file_name);
				ASSERT_EQ(dumpToFile2plane(file_name, (char *)out_img[i].buffer.virt_addr[0],
							   (char *)out_img[i].buffer.virt_addr[1],
							   out_img[i].buffer.size[0], out_img[i].buffer.size[1]),
					  0);
			}
			ASSERT_EQ(hbn_vnode_releaseframe(vnode_ynr_fd, 0, &out_img[i]), 0);
		}
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		ASSERT_EQ(hbn_vflow_stop(vflow_fd[i]), 0);

		hbn_vflow_destroy(vflow_fd[i]);
		hb_mem_free_buf(src_img[i].buffer.fd[0]);
	}

	vpm_hb_mem_deinit();

	TestContext.run_time--;
}

TEST_F(VpmYnr, vpf_cim_bind_isp_bind_ynr)
{
	vio_gtest_info("------- Test case VpmYnr vpf_cim_bind_isp_bind_ynr -----\n");
	uint32_t i;
	int32_t j;
	int32_t ret;
	uint32_t ch_img_height[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	uint32_t ch_img_width[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	char source_image[IMAGE_NAME_MAX] = { 0 };
	vpf_ext_ctrl_t ext_data;
	struct hobot_ynr_channel_config_data data[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	char file_name[128] = { 0 };
	char file_type[] = "yuv";
	hbn_vnode_image_t src_img[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vnode_image_t out_img[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	// hbn_vnode_image_group_t out_img_group[HBN_VFLOW_PIPELINE_MAX];
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	int32_t vnode_ynr_fd = 0;
	int32_t vnode_vin_fd = 0;
	int32_t vnode_isp_fd = 0;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;

	context_info_check(&TestContext);

	if (access(YNR_DUMP_PATH, 0)) {
		ret = mkdir(YNR_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for raw dump failed !\n", YNR_DUMP_PATH);
		}
	}

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	if (vflow_fd[0] < 0) {
		vio_gtest_info("ynr hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		ynr_json_parser_config(vio_cfg_file, i, &ch_img_height[i], &ch_img_width[i], source_image, &data[i]);
		vnode_vin_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_VIN, 0);
		ASSERT_GE(vnode_vin_fd, 0);
		ASSERT_EQ(hbn_vflow_start(vflow_fd[i]), 0);
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		vnode_vin_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_VIN, 0);
		ASSERT_GE(vnode_vin_fd, 0);
		vnode_isp_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_ISP, 0);
		ASSERT_GE(vnode_isp_fd, 0);
		vnode_ynr_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0);
		ASSERT_GE(vnode_ynr_fd, 0);
		vio_gtest_info("flow %d ---!\n", i);

		/* Set the noise reduction parameters of ynr through the ioctl interface */
		ext_data.id = YNR_SET_PARAME;
		ext_data.arg = &data[i];
		ASSERT_EQ(hbn_vnode_set_ctrl(vnode_ynr_fd, &ext_data), HBN_STATUS_SUCESS);

		for (j = 0; j < TestContext.loop_cnt; j++) {
			vio_gtest_info("working ...!\n");
			ASSERT_EQ(hbn_vnode_getframe(vnode_ynr_fd, 0, 10000, &out_img[i]), 0);
			vio_gtest_info("out_img info:V%d_%dx%d_F%d_T%ld-S%ld-U%ld.%s", i, ch_img_width[i],
				       ch_img_height[i], out_img[i].info.frame_id, out_img[i].info.timestamps,
				       out_img[i].info.tv.tv_sec, out_img[i].info.tv.tv_usec, file_type);
			if (TestContext.need_dump == 1) {
				hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img[i].buffer.virt_addr[0],
								 out_img[i].buffer.size[0]);
				hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img[i].buffer.virt_addr[1],
								 out_img[i].buffer.size[1]);
				sprintf(file_name, "%s/V%d_%dx%d_F%d_T%ld-S%ld-U%ld.%s", YNR_DUMP_PATH, i,
					ch_img_width[i], ch_img_height[i], out_img[i].info.frame_id,
					out_img[i].info.timestamps, out_img[i].info.tv.tv_sec,
					out_img[i].info.tv.tv_usec, file_type);
				vio_gtest_info("dump file: %s ...!\n", file_name);
				ASSERT_EQ(dumpToFile2plane(file_name, (char *)out_img[i].buffer.virt_addr[0],
							   (char *)out_img[i].buffer.virt_addr[1],
							   out_img[i].buffer.size[0], out_img[i].buffer.size[1]),
					  0);
			}
			ASSERT_EQ(hbn_vnode_releaseframe(vnode_ynr_fd, 0, &out_img[i]), 0);
		}
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		ASSERT_EQ(hbn_vflow_stop(vflow_fd[i]), 0);

		hbn_vflow_destroy(vflow_fd[i]);
		hb_mem_free_buf(src_img[i].buffer.fd[0]);
	}

	vpm_hb_mem_deinit();

	TestContext.run_time--;
}

TEST_F(VpmYnr, vpf_cim_bind_isp_bind_ynr_bind_pym)
{
	vio_gtest_info("------- Test case VpmYnr vpf_cim_bind_isp_bind_ynr_bind_pym -----\n");
	uint32_t i;
	int32_t j;
	int32_t ret;
	uint32_t ch_img_height[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	uint32_t ch_img_width[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	char source_image[IMAGE_NAME_MAX] = { 0 };
	vpf_ext_ctrl_t ext_data;
	struct hobot_ynr_channel_config_data data[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	char file_name[128] = { 0 };
	char file_type[] = "yuv";
	hbn_vnode_image_t src_img[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vnode_image_t out_img[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vnode_image_group_t out_img_group[HBN_VFLOW_PIPELINE_MAX];
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	int32_t vnode_ynr_fd = 0;
	int32_t vnode_vin_fd = 0;
	int32_t vnode_isp_fd = 0;
	int32_t vnode_pym_fd = 0;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;

	context_info_check(&TestContext);

	if (access(YNR_DUMP_PATH, 0)) {
		ret = mkdir(YNR_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for raw dump failed !\n", YNR_DUMP_PATH);
		}
	}

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	if (vflow_fd[0] < 0) {
		vio_gtest_info("ynr hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		ynr_json_parser_config(vio_cfg_file, i, &ch_img_height[i], &ch_img_width[i], source_image, &data[i]);
		vnode_vin_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_VIN, 0);
		ASSERT_GE(vnode_vin_fd, 0);
		ASSERT_EQ(hbn_vflow_start(vflow_fd[i]), 0);
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		vnode_vin_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_VIN, 0);
		ASSERT_GE(vnode_vin_fd, 0);
		vnode_isp_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_ISP, 0);
		ASSERT_GE(vnode_isp_fd, 0);
		vnode_ynr_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0);
		ASSERT_GE(vnode_ynr_fd, 0);
		vnode_pym_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_PYM, 0);
		ASSERT_GE(vnode_pym_fd, 0);
		vio_gtest_info("flow %d ---!\n", i);

		/* Set the noise reduction parameters of ynr through the ioctl interface */
		ext_data.id = YNR_SET_PARAME;
		ext_data.arg = &data[i];
		ASSERT_EQ(hbn_vnode_set_ctrl(vnode_ynr_fd, &ext_data), HBN_STATUS_SUCESS);

		for (j = 0; j < TestContext.loop_cnt; j++) {
			vio_gtest_info("working ...!\n");
			ASSERT_EQ(hbn_vnode_getframe_group(vnode_pym_fd, 0, 10000, &out_img_group[i]), 0);
			vio_gtest_info("out_img info:V%d_%dx%d_F%d_T%ld-S%ld-U%ld.%s", i, ch_img_width[i],
				       ch_img_height[i], out_img[i].info.frame_id, out_img[i].info.timestamps,
				       out_img[i].info.tv.tv_sec, out_img[i].info.tv.tv_usec, file_type);
			memcpy(&out_img[i].buffer, &out_img_group[i].buf_group.graph_group[0],
					sizeof(hb_mem_graphic_buf_t));
			if (TestContext.need_dump == 1) {
				hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img[i].buffer.virt_addr[0],
								 out_img[i].buffer.size[0]);
				hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img[i].buffer.virt_addr[1],
								 out_img[i].buffer.size[1]);
				sprintf(file_name, "%s/V%d_%dx%d_F%d_T%ld-S%ld-U%ld.%s", YNR_DUMP_PATH, i,
					ch_img_width[i], ch_img_height[i], out_img[i].info.frame_id,
					out_img[i].info.timestamps, out_img[i].info.tv.tv_sec,
					out_img[i].info.tv.tv_usec, file_type);
				vio_gtest_info("dump file: %s ...!\n", file_name);
				ASSERT_EQ(dumpToFile2plane(file_name, (char *)out_img[i].buffer.virt_addr[0],
							   (char *)out_img[i].buffer.virt_addr[1],
							   out_img[i].buffer.size[0], out_img[i].buffer.size[1]),
					  0);
			}
			ASSERT_EQ(hbn_vnode_releaseframe_group(vnode_pym_fd, 0, &out_img_group[i]), 0);
		}
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		ASSERT_EQ(hbn_vflow_stop(vflow_fd[i]), 0);

		hbn_vflow_destroy(vflow_fd[i]);
		hb_mem_free_buf(src_img[i].buffer.fd[0]);
	}

	vpm_hb_mem_deinit();

	TestContext.run_time--;
}


TEST_F(VpmYnr, vpf_cim_bind_isp_bind_ynr_bind_pym_debug)
{
	vio_gtest_info("------- Test case VpmYnr vpf_cim_bind_isp_bind_ynr_bind_pym -----\n");
	uint32_t i;
	int32_t j;
	int32_t ret;
	uint32_t ch_img_height[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	uint32_t ch_img_width[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	char source_image[IMAGE_NAME_MAX] = { 0 };
	vpf_ext_ctrl_t ext_data;
	struct hobot_ynr_channel_config_data data[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	char file_name[128] = { 0 };
	char file_type[] = "yuv";
	hbn_vnode_image_t src_img[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vnode_image_t dump_img;
	hbn_vnode_image_group_t ynr_input_img[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	hbn_vnode_image_group_t out_img_group[HBN_VFLOW_PIPELINE_MAX];
	hbn_vnode_image_group_t ynr_out_img_group[HBN_VFLOW_PIPELINE_MAX];
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX] = { 0 };
	int32_t vnode_ynr_fd = 0;
	int32_t vnode_vin_fd = 0;
	int32_t vnode_isp_fd = 0;
	int32_t vnode_pym_fd = 0;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;

	context_info_check(&TestContext);

	if (access(YNR_DUMP_PATH, 0)) {
		ret = mkdir(YNR_DUMP_PATH, 0777);
		if (ret < 0) {
			vio_gtest_err("mkdir %s for raw dump failed !\n", YNR_DUMP_PATH);
		}
	}

	ASSERT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);
	if (vflow_fd[0] < 0) {
		vio_gtest_info("ynr hbn_vflow_get_vnode_handle failed!\n");
		return;
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		ynr_json_parser_config(vio_cfg_file, i, &ch_img_height[i], &ch_img_width[i], source_image, &data[i]);
		vnode_vin_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_VIN, 0);
		ASSERT_GE(vnode_vin_fd, 0);
		ASSERT_EQ(hbn_vflow_start(vflow_fd[i]), 0);
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		vnode_vin_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_VIN, 0);
		ASSERT_GE(vnode_vin_fd, 0);
		vnode_isp_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_ISP, 0);
		ASSERT_GE(vnode_isp_fd, 0);
		vnode_ynr_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0);
		ASSERT_GE(vnode_ynr_fd, 0);
		vnode_pym_fd = hbn_vflow_get_vnode_handle(vflow_fd[i], HB_PYM, 0);
		ASSERT_GE(vnode_pym_fd, 0);
		vio_gtest_info("flow %d ---!\n", i);

		/* Set the noise reduction parameters of ynr through the ioctl interface */
		ext_data.id = YNR_SET_PARAME;
		ext_data.arg = &data[i];
		// ASSERT_EQ(hbn_vnode_set_ctrl(vnode_ynr_fd, &ext_data), HBN_STATUS_SUCESS);

		for (j = 0; j < TestContext.loop_cnt; j++) {
			vio_gtest_info("working ...!\n");
			ASSERT_EQ(hbn_vnode_getframe_group(vnode_pym_fd, 0, 10000, &out_img_group[i]), 0);
			ASSERT_EQ(hbn_vnode_getframe_group(vnode_ynr_fd, 0, 10000, &ynr_out_img_group[i]), 0);
			ynr_input_img[i].buf_group.bit_map = 3;
			memcpy(&ynr_input_img[i].info, &out_img_group[i].info, sizeof(hbn_frame_info_t));
			memcpy(&ynr_input_img[i].buf_group.graph_group[0], &out_img_group[i].buf_group.graph_group[0],
					sizeof(hb_mem_graphic_buf_t));
			memcpy(&ynr_input_img[i].buf_group.graph_group[1], &ynr_out_img_group[i].buf_group.graph_group[1],
					sizeof(hb_mem_graphic_buf_t));
			memcpy(&dump_img.info, &ynr_out_img_group[i].info, sizeof(hbn_frame_info_t));
			memcpy(&dump_img.buffer, &ynr_out_img_group[i].buf_group.graph_group[0],
					sizeof(hb_mem_graphic_buf_t));
			ASSERT_EQ(hbn_vnode_sendframe_group(vnode_ynr_fd, 1, &ynr_input_img[i]), 0);

			if (TestContext.need_dump == 1) {
				hb_mem_invalidate_buf_with_vaddr((uint64_t)dump_img.buffer.virt_addr[0],
								 dump_img.buffer.size[0]);
				hb_mem_invalidate_buf_with_vaddr((uint64_t)dump_img.buffer.virt_addr[1],
								 dump_img.buffer.size[1]);
				sprintf(file_name, "V%d_%dx%d_F%d_T%ld-S%ld-U%ld.%s", i,
					ch_img_width[i], ch_img_height[i], dump_img.info.frame_id,
					dump_img.info.timestamps, dump_img.info.tv.tv_sec,
					dump_img.info.tv.tv_usec, file_type);
				vio_gtest_info("dump file: %s ...!\n", file_name);
				ASSERT_EQ(dumpToFile2plane(file_name, (char *)dump_img.buffer.virt_addr[0],
							   (char *)dump_img.buffer.virt_addr[1],
							   dump_img.buffer.size[0], dump_img.buffer.size[1]), 0);
			}

			ASSERT_EQ(hbn_vnode_releaseframe_group(vnode_pym_fd, 0, &out_img_group[i]), 0);
			ASSERT_EQ(hbn_vnode_releaseframe_group(vnode_ynr_fd, 0, &ynr_out_img_group[i]), 0);
		}
	}

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0 || hbn_vflow_get_vnode_handle(vflow_fd[i], HB_YNR, 0) < 0)
			continue;
		ASSERT_EQ(hbn_vflow_stop(vflow_fd[i]), 0);

		hbn_vflow_destroy(vflow_fd[i]);
		hb_mem_free_buf(src_img[i].buffer.fd[0]);
	}

	vpm_hb_mem_deinit();

	TestContext.run_time--;
}