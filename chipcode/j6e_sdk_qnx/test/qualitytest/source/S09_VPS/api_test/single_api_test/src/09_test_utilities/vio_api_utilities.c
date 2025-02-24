#include <stdlib.h>
#include <errno.h>
#include "gdc_json_parser.h"
#include "hb_vio_interface.h"
#include "hb_vpm_common.h"
#include "hb_vpm_data_info.h"
#include "vio_api_test.h"
#include "vio_api_utilities.h"
#include "vio_test_utilities.h"


// int gdc_cfg_bin_gen(char *layout_file, char* config_file, uint64_t *config_size);
// int gdc_cfg_bin_update(uint32_t pipe_id, const char *layout_file, uint32_t gdc_id, int is_gdc_opt);
int testSetUP(int api_order, const char *vio_cfg, uint32_t pipe_mask, const char *cam_cfg, uint32_t cam_index,
	      uint32_t cam_mask, int sensor_type)
{
	test_api_info("============testSetUP begin============");
	int ret = 0;
	if (api_order == (int)BEFORE_VIO_INIT) {
		test_api_info("BEFORE_VIO_INIT");
	}
	if (api_order >= (int)VIO_INIT) {
		test_api_info("VIO_INIT");
		//ret += hb_vio_cfg_check(vio_cfg,cam_cfg,cam_index);
		ret += hb_vio_init(vio_cfg);
		if (sensor_type != (int)FEEDBACK && cam_cfg != NULL) {
			ret += hb_cam_init(cam_index, cam_cfg);
		}
	}
	if (api_order >= (int)VIO_START) {
		test_api_info("VIO_START");
		for (uint32_t i = 0; i < MAX_PIPE; i++) {
			if (BIT(i) & pipe_mask) {
				ret += hb_vio_start_pipeline(i);
				if (sensor_type != (int)FEEDBACK && cam_cfg != NULL) {
					ret += hb_cam_start(i);
				}
			}
		}
	}
	if (api_order >= (int)VIO_STOP) {
		test_api_info("VIO_STOP");
		if (sensor_type != (int)FEEDBACK && cam_cfg != NULL) {
			for (uint32_t i = 0; i < MAX_PIPE; i++) {
				if (BIT(i) & pipe_mask) {
					ret += hb_cam_stop(i);
				}
			}
		}
		for (uint32_t i = 0; i < MAX_PIPE; i++) {
			if (BIT(i) & pipe_mask) {
				ret += hb_vio_stop_pipeline(i);
			}
		}
	}
	if (api_order >= (int)VIO_DEINIT) {
		if (sensor_type != (int)FEEDBACK && cam_cfg != NULL) {
			ret += hb_cam_deinit(cam_index);
		}
		ret += hb_vio_deinit();
	}
	if (ret != 0) {
		test_api_info("testSetUP failed..., ret=%d", ret);
	}
	test_api_info("============testSetUP   end============");
	return ret;
}

void testTearDown(int api_order, uint32_t pipe_mask, uint32_t cam_index, uint32_t cam_mask, int sensor_type)
{
	test_api_info("============testTearDown begin============");
	int ret = 0;
	if (api_order == (int)VIO_INIT || api_order == (int)VIO_STOP) {
		if (sensor_type != (int)FEEDBACK) {
			hb_cam_deinit(cam_index);
		}
		hb_vio_deinit();
	} else if (api_order == (int)VIO_START) {
		if (sensor_type != (int)FEEDBACK) {
			for (uint32_t i = 0; i < MAX_PIPE; i++) {
				if (BIT(i) & pipe_mask) {
					ret += hb_cam_stop(i);
				}
			}
			hb_cam_deinit(cam_index);
		}
		for (uint32_t i = 0; i < MAX_PIPE; i++) {
			if (BIT(i) & pipe_mask) {
				hb_vio_stop_pipeline(i);
			}
		}
		hb_vio_deinit();
	}
	test_api_info("============testTearDown   end============");
}
//coverity[pass_by_value:SUPPRESS]
void dumpVioBuf(uint32_t pipeline_id, hb_vio_buffer_t src_buf, uint32_t loops, uint32_t type)
{
	char file_name[256] = { 0 };
	uint16_t stride = src_buf.img_addr.stride_size;
	uint16_t width = src_buf.img_addr.width;
	uint16_t height = src_buf.img_addr.height;
	uint16_t size = stride * height;
	snprintf(file_name, sizeof(file_name), "./vio_pipe%2u_loop%6u_type%2u_w%u_h%u_s%u.yuv", pipeline_id, loops,
		 type, width, height, stride);
	dumpToFile2plane(file_name, src_buf.img_addr.addr[0], src_buf.img_addr.addr[1], (uint32_t)size, (uint32_t)(size / 2u));
}

int testPYMFeedback(uint32_t pipeline_id, hb_vio_buffer_t *src_buf, const char *fbyuv)
{
	return -1;
}

int testFeedbackWithType(uint32_t pipeline_id, hb_vio_buffer_t *src_buf, VIO_DATA_TYPE_E fb_type)
{
	return -1;
}

int test_read_yuv420_file(const char *filename, char *addr0, char *addr1, uint32_t y_size)
{
	test_api_info("read file  addr0 = %p, addr1 = %p, ysize = %d", (void *)addr0, (void *)addr1, y_size);

	if (filename == NULL || addr0 == NULL || y_size == 0u) {
		test_api_info("ERR(%s):null param.\n", __func__);
		return -1;
	}

	FILE *Fd = NULL;
	Fd = fopen(filename, "r");
	char *buffer = NULL;

	if (Fd == NULL) {
		test_api_info("ERR(%s):open(%s) fail\n", __func__, filename);
		return -1;
	}

	buffer = (char *)malloc(y_size + y_size / 2u);
	
	if (buffer == NULL) {
		test_api_info("malloc buffer fail\n");
		fclose(Fd);
		return -1;
	}

	if (fread(buffer, 1, y_size, Fd) != y_size) {
		test_api_info("1read bin(%s) to addr fail\n", filename);
		fclose(Fd);
		free(buffer);
		return -1;
	}

	if (fread(buffer + y_size, 1, y_size / 2u, Fd) != (int)(y_size / 2u)) {
		test_api_info("2 read bin(%s) to addr fail\n", filename);
		fclose(Fd);
		free(buffer);
		return -1;
	}

	memcpy(addr0, buffer, y_size);
	memcpy(addr1, buffer + y_size, y_size / 2u);

	fflush(Fd);

	if (Fd != NULL)
		fclose(Fd);
	if (buffer != NULL)
		free(buffer);

	test_api_info("(%s):file read(%s), size(%d)\n", __func__, filename, y_size);
	return 0;
}

int gdc_cfg_bin_gen_adv(const char *layout_file, char *config_file, void **cfg_buf, uint64_t *config_size)
{
	int ret = 0;
	window_t *windows = NULL;
	uint32_t wnd_num = 0;
	param_t gdc_param;
	size_t json_sz;

	FILE *f = fopen(layout_file, "r");
	if (f == NULL) {
		printf("Can't open transfo para file %s\n", layout_file);
		return -1;
	}

	fseek(f, 0, SEEK_END);
	errno = 0;
	long ftell_ret = ftell(f);

	if (ftell_ret == -1) {
		fclose(f);
		return -1;
	}
	else
		json_sz = ftell_ret;
	
	char *json = (char *)malloc(json_sz + 1u);
	rewind(f);
	json[fread(json, sizeof(char), json_sz, f)] = 0;
	fclose(f);

	memset(&gdc_param, 0, sizeof(gdc_param));

	if (gdc_parse_json(json, &gdc_param, &windows, &wnd_num)) {
		printf("ERROR: Can't process json\n");
		gdc_parse_json_clean(&windows, wnd_num);
		return -1;
	}

	free(json);
	json = NULL;

	if (gdc_param.format == FMT_UNKNOWN) {
		printf("Can't process json: unknown frame format.\n");
		gdc_parse_json_clean(&windows, wnd_num);
		return -1;
	}

	if (wnd_num == 0u) {
		printf("Warning: no windows are specified.\n");
		gdc_parse_json_clean(&windows, wnd_num);
		return -1;
	}

	ret = hb_vio_gen_gdc_cfg(&gdc_param, windows, wnd_num, cfg_buf, config_size);

	if (ret == 0 && config_file != NULL) {
		FILE *f = fopen(config_file, "wb");
		if (f != NULL) {
			fwrite(*cfg_buf, sizeof(char), *config_size, f);
			fclose(f);
		}
	}
	printf("gdc gen cfg_buf %p, size %lu \n", *cfg_buf, *config_size);
	gdc_parse_json_clean(&windows, wnd_num);
	return ret;
}

static int gdc_cfg_bin_gen_native(const char *layout_file, char *config_file, uint64_t *config_size)
{
	int ret = 0;
	window_t *windows = NULL;
	uint32_t wnd_num = 0;
	param_t gdc_param;
	size_t json_sz;
	static int act_height_custom = 0;
	static int act_witdh_custom = 0;

	printf("lmd gdc_cfg_bin_gen\n");

	// Open input configuration file
	FILE *f = fopen(layout_file, "r");
	if (f == NULL) {
		test_vio_bad("Can't open transfer para file %s\n", layout_file);
		return -1;
	}

	fseek(f, 0, SEEK_END);
	errno = 0;
	long ftell_ret = ftell(f);

	if (ftell_ret == -1) {
		fclose(f);
		return -1;
	}
	else
		json_sz = ftell_ret;

	char *json = (char *)malloc(json_sz + 1u);
	test_vio_debug("malloc buffer %s.\n", "gdc_cfg_bin_gen");
	rewind(f);
	json[fread(json, sizeof(char), json_sz, f)] = 0;
	fclose(f);

	// Parse input configuration and extract transformation
	// and input/output window information
	memset(&gdc_param, 0, sizeof(gdc_param));

	if (gdc_parse_json(json, &gdc_param, &windows, &wnd_num)) {
		test_vio_bad("ERROR: Can't process json\n");
		gdc_parse_json_clean(&windows, wnd_num);
		return -1;
	}

	act_height_custom = gdc_param.out.h;
	act_witdh_custom = gdc_param.out.w;

	free(json);
	test_vio_debug("free buffer %s.\n", "gdc_cfg_bin_gen");
	json = NULL;

	if (gdc_param.format == FMT_UNKNOWN) {
		test_vio_bad("Can't process json: unknown frame format.\n");
		gdc_parse_json_clean(&windows, wnd_num);
		return -1;
	}

	if (wnd_num == 0u) {
		test_vio_bad("Warning: no windows are specified.\n");
		gdc_parse_json_clean(&windows, wnd_num);
		return -1;
	}

	ret = hb_vio_gen_gdc_cfg(&gdc_param, windows, wnd_num, &g_config_buffer, config_size);

	if (ret == 0 && config_file != NULL) {
		// Write binary sequence to output file
		FILE *f = fopen(config_file, "wb");
		if (f != NULL) {
			fwrite(g_config_buffer, sizeof(char), *config_size, f);
			fclose(f);
		}
	}
	test_vio_debug("gdc gen cfg_buf %p, size %lu \n", g_config_buffer, *config_size);
	gdc_parse_json_clean(&windows, wnd_num);
	return ret;
}

static int gdc_cfg_bin_update(uint32_t pipe_id, const char *layout_file, uint32_t gdc_id, int is_gdc_opt)
{
	int ret;
	uint64_t config_size = 0;
	char gdc_bin_file[256] = "./gdc.bin";

	printf("gdc_cfg_bin_update before \n");
	ret = gdc_cfg_bin_gen_native(layout_file, gdc_bin_file, &config_size);
	printf("gdc_cfg_bin_update after \n");

	if (ret == 0) {
		printf("pipe(%u) cfg_buf(%p) size(%lu)\n", pipe_id, g_config_buffer, config_size);
		if (is_gdc_opt == 1) {
			ret = hb_vio_set_gdc_cfg_opt(pipe_id, gdc_id, (uint32_t *)g_config_buffer, config_size);
		} else {
			ret = hb_vio_set_gdc_cfg(pipe_id, (uint32_t *)g_config_buffer, config_size);
		}
		if (g_config_buffer != NULL) {
			hb_vio_free_gdc_cfg((uint32_t *)g_config_buffer);
			printf("free config_buf %p size(%lu)\n", g_config_buffer, config_size);
			g_config_buffer = NULL;
		}
		if (ret < 0) {
			printf("gdc cfg bin set failed.\n");
			return -1;
		}
	} else {
		printf("gdc cfg bin gen failed.\n");
		return -1;
	}
	printf("pipe(%u)gdc bin update done.File %s size %lu\n", pipe_id, layout_file, config_size);
	return ret;
}

int testWithGdcSetUP(const char *gdc_cfg, uint32_t gdc_id, int gdc_rotate, int is_gdc_opt, int api_order,
		     const char *vio_cfg, uint32_t pipe_mask, const char *cam_cfg, uint32_t cam_index,
		     uint32_t cam_mask, int sensor_type)
{
	test_api_info("============testWithGdcSetUP begin============");
	int ret = 0;
	if (api_order == (int)BEFORE_VIO_INIT) {
		test_api_info("BEFORE_VIO_INIT");
	}
	if (api_order >= (int)VIO_INIT) {
		test_api_info("VIO_INIT");
		ret += hb_vio_init(vio_cfg);
		if (sensor_type != (int)FEEDBACK) {
			ret += hb_cam_init(cam_index, cam_cfg);
		}

		if ((gdc_rotate > -1) && (gdc_cfg != NULL)) {
			for (uint32_t i = 0; i < MAX_PIPE; i++) {
				if (BIT(i) & pipe_mask) {
					test_api_info("begin to gdc_cfg_bin_update");
					test_api_info("gdc_rotate=%d, gdc_cfg=%s", gdc_rotate, gdc_cfg);
					ret = gdc_cfg_bin_update(i, gdc_cfg, gdc_id, is_gdc_opt);
					if (ret < 0) {
						test_api_info("gdc_cfg_bin_update failed\n");
						return -1;
					} else {
						test_api_info("gdc_cfg_bin_update success");
					}
				}
			}
		}
	}

	if (api_order >= (int)VIO_START) {
		test_api_info("VIO_START");
		for (uint32_t i = 0; i < MAX_PIPE; i++) {
			if (BIT(i) & pipe_mask) {
				ret += hb_vio_start_pipeline(i);
				if (sensor_type != (int)FEEDBACK) {
					ret += hb_cam_start(i);
				}
			}
		}
	}
	if (api_order >= (int)VIO_STOP) {
		test_api_info("VIO_STOP");
		if (sensor_type != (int)FEEDBACK) {
			for (uint32_t i = 0; i < MAX_PIPE; i++) {
				if (BIT(i) & cam_mask) {
					ret += hb_cam_stop(i);
				}
			}
		}
		for (uint32_t i = 0; i < MAX_PIPE; i++) {
			if (BIT(i) & pipe_mask) {
				ret += hb_vio_stop_pipeline(i);
			}
		}
	}
	if (api_order >= (int)VIO_DEINIT) {
		if (sensor_type != (int)FEEDBACK) {
			ret += hb_cam_deinit(cam_index);
		}
		ret += hb_vio_deinit();
	}
	if (ret != 0) {
		test_api_info("testWithGdcSetUP failed..., ret=%d", ret);
	}
	test_api_info("============testWithGdcSetUP   end============");
	return ret;
}

void testWithGdcTearDown(const char *gdc_cfg, uint32_t gdc_id, int rotate, int is_gdc_opt, int api_order,
			 uint32_t pipe_mask, uint32_t cam_index, uint32_t cam_mask, int sensor_type)
{
	test_api_info("============testWithGdcTearDown begin============");
	int ret = 0;

	if (g_config_buffer != NULL) {
		hb_vio_free_gdc_cfg((uint32_t *)g_config_buffer);
		g_config_buffer = NULL;
	}

	if (api_order == (int)VIO_INIT || api_order == (int)VIO_STOP) {
		if (sensor_type != (int)FEEDBACK) {
			ret += hb_cam_deinit(cam_index);
		}
		hb_vio_deinit();
	} else if (api_order == (int)VIO_START) {
		if (sensor_type != (int)FEEDBACK) {
			for (uint32_t i = 0; i < MAX_PIPE; i++) {
				if (BIT(i) & cam_mask) {
					ret += hb_cam_stop(i);
				}
			}
			ret += hb_cam_deinit(cam_index);
		}
		for (uint32_t i = 0; i < MAX_PIPE; i++) {
			if (BIT(i) & pipe_mask) {
				hb_vio_stop_pipeline(i);
			}
		}
		hb_vio_deinit();
	}
	test_api_info("============testWithGdcTearDown   end============");
}
