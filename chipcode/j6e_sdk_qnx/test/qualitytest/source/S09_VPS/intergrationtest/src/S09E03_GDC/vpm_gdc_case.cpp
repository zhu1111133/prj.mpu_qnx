#include <unistd.h>
#include <stdio.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>

#include "gtest/gtest.h"
#include "gdc_json_parser.h"
#include "common_utils.h"
#include "vpm_gdc_case.h"
#include "vpm_test.h"
#include "md5.h"
#include "hb_vin_data_info.h"
#include "hb_vpm_data_info.h"
#include "hb_vio_interface.h"
#include "buf_info_convert.h"
#include "hb_mem_mgr.h"

#include "hbn_vpf_interface.h"
#include "hb_vpfhl_interface.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#ifdef __cplusplus
}
#endif /* __cplusplus */

#include "iar_draw.h"
#ifdef ENABLE_DISPLAY
#include "idu_interface.h"
#endif
#define vio_test_pr_fmt(fmt) "[VIO TEST GDC TC]:[%s][%d]" fmt, __func__, __LINE__
#define ALIGN_UP(a, size) (((a) + (size)-1u) & (~((size)-1u)))

using namespace ::testing;

pthread_mutex_t GdcTest_lock;

class VpmGdcTest : public testing::Test {
    protected:
	virtual void SetUp()
	{
		std::cout << "SetUp VpmGdcTest case" << std::endl;
		pthread_mutex_init(&GdcTest_lock, NULL);
		m_pipeid = 0;
		hb_mem_module_open();
	}

	virtual void TearDown()
	{
		std::cout << "TearDown VpmGdcTest case" << std::endl;
		hb_mem_module_close();
		pthread_mutex_destroy(&GdcTest_lock);
	}

    public:
	uint32_t m_pipeid;
};

int gdc_cfg_bin_gen(const char *layout_file, char *config_file, void **cfg_buf, uint64_t *config_size)
{
	int ret = 0;
	window_t *windows = NULL;
	uint32_t wnd_num = 0;
	param_t gdc_param;
	size_t json_sz;
	FILE *f = fopen(layout_file, "r");
	if (!f) {
		vio_gtest_err("Can't open transfo para file %s\n", layout_file);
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

	char *json = (char *)malloc(json_sz + 1);
	rewind(f);
	json[fread(json, sizeof(char), json_sz, f)] = 0;
	fclose(f);

	memset(&gdc_param, 0, sizeof(gdc_param));

	if (gdc_parse_json(json, &gdc_param, &windows, &wnd_num)) {
		vio_gtest_err("ERROR: Can't process json\n");
		gdc_parse_json_clean(&windows, wnd_num);
		return -1;
	}

	free(json);
	json = NULL;

	if (gdc_param.format == FMT_UNKNOWN) {
		vio_gtest_err("Can't process json: unknown frame format.\n");
		gdc_parse_json_clean(&windows, wnd_num);
		return -1;
	}

	if (wnd_num == 0) {
		vio_gtest_err("Warning: no windows are specified.\n");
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
	vio_gtest_dbg("gdc gen cfg_buf %p, size %lu \n", *cfg_buf, *config_size);
	gdc_parse_json_clean(&windows, wnd_num);
	return ret;
}

int gdc_cfg_bin_update(uint32_t pipe_id, const char *layout_file)
{
	int ret = 0;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	ret = gdc_cfg_bin_gen(layout_file, (char *)"./gdc.bin", (void **)&cfg_buf, &config_size);

	if (ret == 0) {
		vio_gtest_dbg("pipe(%u) cfg_buf(%p) size(%lu)\n", pipe_id, cfg_buf, config_size);
		ret = hb_vio_set_gdc_cfg(pipe_id, cfg_buf, config_size);
		if (cfg_buf) {
			hb_vio_free_gdc_cfg(cfg_buf);
			vio_gtest_dbg("free config_buf %p size(%lu)\n", cfg_buf, config_size);
			cfg_buf = NULL;
		}
		if (ret < 0) {
			vio_gtest_dbg("gdc cfg bin set failed.\n");
			return -1;
		}
	} else {
		vio_gtest_dbg("gdc cfg bin gen failed.\n");
		return -1;
	}
	vio_gtest_dbg("pipe(%u)gdc bin update done.File %s size %lu\n", pipe_id, layout_file, config_size);
	return ret;
}

int gdc_feedback_func(vpm_test_context *context)
{
	int ret = 0;
	char file_name[100];
	hb_vio_buffer_t buf;
	hb_vio_buffer_t dst_buf;

	char src_input_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	if (context->gdc_src_pic != NULL) {
		src_pic = context->gdc_src_pic;
	}

	char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *gdc_cfg = gdc_cfg_file;
	if (context->gdc_cfg != NULL) {
		gdc_cfg = context->gdc_cfg;
	}

	work_info_t *info = &context->work_info;

	if (info->work_count == 0) {
		vio_gtest_dbg("pipe(%u)gdc_cfg_bin_update in first run : cfg (%s)!\n", info->pipe_id, gdc_cfg);
		ret = gdc_cfg_bin_update(info->pipe_id, gdc_cfg);
		if (ret < 0) {
			return -1;
		}
	}

	info->work_count++;

	ret = hb_vio_get_data(info->pipe_id, HB_VIO_GDC_FEEDBACK_SRC_DATA, &buf);
	if (ret < 0) {
		vio_gtest_dbg("hb_vio_get_data GDC_FEEDBACK error!\n");
		return -1;
	}
	vio_gtest_dbg("pipe(%u)gdc fb buf(%d)img_addr.w = %d, h = %d, stride = %d\n", info->pipe_id,
		      buf.img_info.buf_index, buf.img_addr.width, buf.img_addr.height, buf.img_addr.stride_size);

	int size = buf.img_addr.stride_size * buf.img_addr.height;
	if ((context->read_file_once & (1 << buf.img_info.buf_index)) == 0) {
		context->read_file_once |= 1 << buf.img_info.buf_index;
		read_yuv420_file(src_pic, buf.img_addr.addr[0], buf.img_addr.addr[1], size);
	}
	if (context->need_dump) {
		snprintf(file_name, sizeof(file_name), "./gdc_src_%d_%d_%d.yuv", buf.img_addr.width,
			 buf.img_addr.height, info->work_count);

		dumpToFile2plane(file_name, buf.img_addr.addr[0], buf.img_addr.addr[1],
				 buf.img_addr.width * buf.img_addr.height,
				 buf.img_addr.width * buf.img_addr.height / 2);
	}

	vio_gtest_dbg("hb_vio_gdc_process start, rotate %d\n", context->need_gdc_process);
	pthread_mutex_lock(&GdcTest_lock);
	ret = hb_vio_run_gdc(info->pipe_id, &buf, &dst_buf, context->need_gdc_process);
	pthread_mutex_unlock(&GdcTest_lock);

	if (ret < 0) {
		vio_gtest_dbg("hb_vio_gdc_process failed.\n");
		hb_vio_free_gdcbuf(info->pipe_id, &buf);
		return -1;
	}
	normal_buf_info_print(&dst_buf);

	if (context->need_dump) {
		snprintf(file_name, sizeof(file_name), "./gdc_out_%d_%d_%d.yuv", dst_buf.img_addr.stride_size,
			 dst_buf.img_addr.height, info->work_count);

		dumpToFile2plane(file_name, dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
				 dst_buf.img_addr.stride_size * dst_buf.img_addr.height,
				 dst_buf.img_addr.stride_size * dst_buf.img_addr.height / 2);
	}
	if (context->md5_check) {
		uint8_t md5_value[MD5_LEN];
		memset(md5_value, 0, MD5_LEN);
		if (info->work_count == 1) {
			/* save md5 value of first frame */
			buf_md5_sum(&dst_buf, HB_VIO_GDC_DATA, context->md5_data);
			vio_gtest_dbg("Pipe(%u)GDC init md5.\n", info->pipe_id);
			print_hash(context->md5_data);
		} else {
			buf_md5_sum(&dst_buf, HB_VIO_GDC_DATA, md5_value);
			if (memcmp(md5_value, context->md5_data, MD5_LEN)) {
				vio_gtest_dbg("Pipe(%u)md5 check fail ,free gdc buf.\n", info->pipe_id);
				vio_gtest_dbg("Pipe(%u)md5 stand value.\n", info->pipe_id);
				print_hash(context->md5_data);
				vio_gtest_dbg("Pipe(%u)md5 check value.\n", info->pipe_id);
				print_hash(md5_value);
				hb_vio_free_gdcbuf(info->pipe_id, &buf);
				hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
				return -55555;
			}
		}
	}
	hb_vio_free_gdcbuf(info->pipe_id, &buf);
	hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
	vio_gtest_dbg("gdc_fb process done rotate %d.\n", context->need_gdc_process);
	return 0;
}

int gdc_feedback_no_cache_func(vpm_test_context *context)
{
	int ret = 0;
	char file_name[100];
	hb_vio_buffer_t buf;
	hb_vio_buffer_t dst_buf;

	char src_input_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	if (context->gdc_src_pic != NULL) {
		src_pic = context->gdc_src_pic;
	}

	char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *gdc_cfg = gdc_cfg_file;
	if (context->gdc_cfg != NULL) {
		gdc_cfg = context->gdc_cfg;
	}

	work_info_t *info = &context->work_info;

	if (info->work_count == 0) {
		vio_gtest_dbg("pipe(%u)gdc_cfg_bin_update in first run : cfg (%s)!\n", info->pipe_id, gdc_cfg);
		ret = gdc_cfg_bin_update(info->pipe_id, gdc_cfg);
		if (ret < 0) {
			info->work_count = context->loop_cnt;
			return -1;
		}
	}

	info->work_count++;

	ret = hb_vio_get_data(info->pipe_id, HB_VIO_GDC_FEEDBACK_SRC_DATA, &buf);
	if (ret < 0) {
		vio_gtest_dbg("hb_vio_get_data GDC_FEEDBACK error!\n");
		return -1;
	}
	vio_gtest_dbg("pipe(%u)gdc fb buf(%d)img_addr.w = %d, h = %d, stride = %d\n", info->pipe_id,
		      buf.img_info.buf_index, buf.img_addr.width, buf.img_addr.height, buf.img_addr.stride_size);

	int size = buf.img_addr.stride_size * buf.img_addr.height;
	read_yuv420_file(src_pic, buf.img_addr.addr[0], buf.img_addr.addr[1], size);

	if (context->need_dump) {
		snprintf(file_name, sizeof(file_name), "./gdc_src_%d_%d_%d.yuv", buf.img_addr.width,
			 buf.img_addr.height, info->work_count);

		dumpToFile2plane(file_name, buf.img_addr.addr[0], buf.img_addr.addr[1],
				 buf.img_addr.width * buf.img_addr.height,
				 buf.img_addr.width * buf.img_addr.height / 2);
	}

	vio_gtest_dbg("hb_vio_gdc_process start, rotate %d\n", context->need_gdc_process);
	pthread_mutex_lock(&GdcTest_lock);
	ret = hb_vio_run_gdc(info->pipe_id, &buf, &dst_buf, context->need_gdc_process);
	pthread_mutex_unlock(&GdcTest_lock);

	if (ret < 0) {
		vio_gtest_dbg("hb_vio_gdc_process failed.\n");
		hb_vio_free_gdcbuf(info->pipe_id, &buf);
		info->work_count = context->loop_cnt;
		return -1;
	}
	normal_buf_info_print(&dst_buf);

	if (context->need_dump) {
		snprintf(file_name, sizeof(file_name), "./gdc_out_%d_%d_%d.yuv", dst_buf.img_addr.stride_size,
			 dst_buf.img_addr.height, info->work_count);

		dumpToFile2plane(file_name, dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
				 dst_buf.img_addr.stride_size * dst_buf.img_addr.height,
				 dst_buf.img_addr.stride_size * dst_buf.img_addr.height / 2);
	}
	if (context->md5_check) {
		uint8_t md5_value[MD5_LEN];
		memset(md5_value, 0, MD5_LEN);
		if (info->work_count == 1) {
			/* save md5 value of first frame */
			buf_md5_sum(&dst_buf, HB_VIO_GDC_DATA, context->md5_data);
			vio_gtest_dbg("Pipe(%u)GDC init md5.\n", info->pipe_id);
			print_hash(context->md5_data);
		} else {
			buf_md5_sum(&dst_buf, HB_VIO_GDC_DATA, md5_value);
			if (memcmp(md5_value, context->md5_data, MD5_LEN)) {
				vio_gtest_dbg("Pipe(%u)md5 check fail ,free gdc buf.\n", info->pipe_id);
				vio_gtest_dbg("Pipe(%u)md5 stand value.\n", info->pipe_id);
				print_hash(context->md5_data);
				vio_gtest_dbg("Pipe(%u)md5 check value.\n", info->pipe_id);
				print_hash(md5_value);
				hb_vio_free_gdcbuf(info->pipe_id, &buf);
				hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
				return -55555;
			}
		}
	}

	hb_vio_free_gdcbuf(info->pipe_id, &buf);
	hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
	vio_gtest_dbg("gdc_fb process done rotate %d.\n", context->need_gdc_process);
	return 0;
}
void *gdc_feedback_differ_pipe_custom_thread(void *arg)
{
	int ret = 0;
	char file_name[100];
	hb_vio_buffer_t buf;
	hb_vio_buffer_t dst_buf;
	vpm_test_context *context = (vpm_test_context *)arg;

	char src_input_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *gdc_cfg = gdc_cfg_file;
	work_info_t *info = &context->work_info;

	if (info->pipe_id == 0) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/camera_0_layout.json";
		context->need_gdc_process = 0;
		src_pic = "/app/testcase/S09_VPS/testsuite/res/720p_fisheye_0.yuv";
	} else if (info->pipe_id == 1) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/camera_1_layout.json";
		context->need_gdc_process = 180;
		src_pic = "/app/testcase/S09_VPS/testsuite/res/720p_fisheye_1.yuv";
	} else if (info->pipe_id == 2) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/camera_2_layout.json";
		context->need_gdc_process = 90;
		src_pic = "/app/testcase/S09_VPS/testsuite/res/720p_fisheye_2.yuv";
	} else if (info->pipe_id == 3) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/camera_3_layout.json";
		context->need_gdc_process = 270;
		src_pic = "/app/testcase/S09_VPS/testsuite/res/720p_fisheye_3.yuv";
	} else {
		vio_gtest_err("wrong info->pipe_id %d", info->pipe_id);
		EXPECT_EQ(-1, 0);
		return NULL;
	}

	vio_gtest_dbg("pipe(%u)gdc_cfg_bin_update in first run : cfg (%s)!\n", info->pipe_id, gdc_cfg);
	ret = gdc_cfg_bin_update(info->pipe_id, gdc_cfg);
	if (ret < 0) {
		EXPECT_EQ(-1, 0);
		return NULL;
	}

	ret = hb_vio_get_data(info->pipe_id, HB_VIO_GDC_FEEDBACK_SRC_DATA, &buf);
	if (ret < 0) {
		vio_gtest_dbg("hb_vio_get_data GDC_FEEDBACK error!\n");
		EXPECT_EQ(-1, 0);
		return NULL;
	}
	vio_gtest_dbg("pipe(%u)gdc fb buf(%d)img_addr.w = %d, h = %d, stride = %d\n", info->pipe_id,
		      buf.img_info.buf_index, buf.img_addr.width, buf.img_addr.height, buf.img_addr.stride_size);

	int size = buf.img_addr.stride_size * buf.img_addr.height;
	read_yuv420_file(src_pic, buf.img_addr.addr[0], buf.img_addr.addr[1], size);

	if (context->need_dump) {
		snprintf(file_name, sizeof(file_name), "./gdc_src_%d_%d_%d.yuv", buf.img_addr.width,
			 buf.img_addr.height, info->work_count);

		dumpToFile2plane(file_name, buf.img_addr.addr[0], buf.img_addr.addr[1],
				 buf.img_addr.width * buf.img_addr.height,
				 buf.img_addr.width * buf.img_addr.height / 2);
	}

	while (context->work_info.work_count < context->loop_cnt) {
		info->work_count++;

		vio_gtest_dbg("hb_vio_gdc_process start, rotate %d\n", context->need_gdc_process);
		pthread_mutex_lock(&GdcTest_lock);
		ret = hb_vio_run_gdc(info->pipe_id, &buf, &dst_buf, context->need_gdc_process);
		pthread_mutex_unlock(&GdcTest_lock);

		if (ret < 0) {
			vio_gtest_dbg("hb_vio_gdc_process failed.\n");
			hb_vio_free_gdcbuf(info->pipe_id, &buf);
			EXPECT_EQ(-1, 0);
			return NULL;
		}
		normal_buf_info_print(&dst_buf);

		if (context->need_dump) {
			snprintf(file_name, sizeof(file_name), "./gdc_out_%d_%d_%d_pipe%d.yuv",
				 dst_buf.img_addr.stride_size, dst_buf.img_addr.height, info->work_count,
				 info->pipe_id);

			dumpToFile2plane(file_name, dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
					 dst_buf.img_addr.stride_size * dst_buf.img_addr.height,
					 dst_buf.img_addr.stride_size * dst_buf.img_addr.height / 2);
		}
		hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
	}
	hb_vio_free_gdcbuf(info->pipe_id, &buf);

	vio_gtest_dbg("gdc_fb process done rotate %d.\n", context->need_gdc_process);
	return 0;
}

void *gdc_feedback_differ_pipe_differ_size_thread(void *arg)
{
	int ret = 0;
	char file_name[100];
	hb_vio_buffer_t buf;
	hb_vio_buffer_t dst_buf;
	vpm_test_context *context = (vpm_test_context *)arg;

	char src_input_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *gdc_cfg = gdc_cfg_file;
	work_info_t *info = &context->work_info;

	if (info->pipe_id == 0) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
		context->need_gdc_process = 0;
		src_pic = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	} else if (info->pipe_id == 1) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/720p_0_affine.json";
		context->need_gdc_process = 0;
		src_pic = "/app/testcase/S09_VPS/testsuite/res/720p.yuv";
	} else if (info->pipe_id == 2) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/2160p_0_affine.json";
		context->need_gdc_process = 0;
		src_pic = "/app/testcase/S09_VPS/testsuite/res/4k.yuv";
	} else if (info->pipe_id == 3) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_90_affine.json";
		context->need_gdc_process = 90;
		src_pic = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	} else {
		vio_gtest_err("wrong info->pipe_id %d", info->pipe_id);
		EXPECT_EQ(-1, 0);
		return NULL;
	}

	vio_gtest_dbg("pipe(%u)gdc_cfg_bin_update in first run : cfg (%s)!\n", info->pipe_id, gdc_cfg);
	ret = gdc_cfg_bin_update(info->pipe_id, gdc_cfg);
	if (ret < 0) {
		EXPECT_EQ(-1, 0);
		return NULL;
	}

	ret = hb_vio_get_data(info->pipe_id, HB_VIO_GDC_FEEDBACK_SRC_DATA, &buf);
	if (ret < 0) {
		vio_gtest_dbg("hb_vio_get_data GDC_FEEDBACK error!\n");
		EXPECT_EQ(-1, 0);
		return NULL;
	}
	vio_gtest_dbg("pipe(%u)gdc fb buf(%d)img_addr.w = %d, h = %d, stride = %d\n", info->pipe_id,
		      buf.img_info.buf_index, buf.img_addr.width, buf.img_addr.height, buf.img_addr.stride_size);

	int size = buf.img_addr.stride_size * buf.img_addr.height;
	read_yuv420_file(src_pic, buf.img_addr.addr[0], buf.img_addr.addr[1], size);

	if (context->need_dump) {
		snprintf(file_name, sizeof(file_name), "./gdc_src_%d_%d_%d.yuv", buf.img_addr.width,
			 buf.img_addr.height, info->work_count);

		dumpToFile2plane(file_name, buf.img_addr.addr[0], buf.img_addr.addr[1],
				 buf.img_addr.width * buf.img_addr.height,
				 buf.img_addr.width * buf.img_addr.height / 2);
	}

	while (context->work_info.work_count < context->loop_cnt) {
		info->work_count++;

		vio_gtest_info("hb_vio_gdc_process start, rotate %d\n", context->need_gdc_process);
		pthread_mutex_lock(&GdcTest_lock);
		ret = hb_vio_run_gdc(info->pipe_id, &buf, &dst_buf, context->need_gdc_process);
		pthread_mutex_unlock(&GdcTest_lock);

		if (ret < 0) {
			vio_gtest_err("hb_vio_gdc_process failed.\n");
			hb_vio_free_gdcbuf(info->pipe_id, &buf);
			EXPECT_EQ(-1, 0);
			return NULL;
		}
		normal_buf_info_print(&dst_buf);

		if (context->need_dump) {
			snprintf(file_name, sizeof(file_name), "./gdc_out_%d_%d_%d_pipe%d.yuv",
				 dst_buf.img_addr.stride_size, dst_buf.img_addr.height, info->work_count,
				 info->pipe_id);

			dumpToFile2plane(file_name, dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
					 dst_buf.img_addr.stride_size * dst_buf.img_addr.height,
					 dst_buf.img_addr.stride_size * dst_buf.img_addr.height / 2);
		}
		hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
	}
	hb_vio_free_gdcbuf(info->pipe_id, &buf);

	vio_gtest_dbg("gdc_fb process done rotate %d.\n", context->need_gdc_process);
	return 0;
}

int gdc_feedback_differ_size_func(vpm_test_context *context)
{
	int ret = 0;
	char file_name[100];
	hb_vio_buffer_t buf;
	hb_vio_buffer_t dst_buf;

	char src_input_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *gdc_cfg = gdc_cfg_file;
	work_info_t *info = &context->work_info;

	if (info->work_count % 4 == 0) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/camera_0_layout.json";
		context->need_gdc_process = 0;
		src_pic = "/app/testcase/S09_VPS/testsuite/res/720p_fisheye_0.yuv";
	} else if (info->work_count % 4 == 1) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/camera_1_layout.json";
		context->need_gdc_process = 180;
		src_pic = "/app/testcase/S09_VPS/testsuite/res/720p_fisheye_1.yuv";
	} else if (info->work_count % 4 == 2) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/camera_2_layout.json";
		context->need_gdc_process = 90;
		src_pic = "/app/testcase/S09_VPS/testsuite/res/720p_fisheye_2.yuv";
	} else if (info->work_count % 4 == 3) {
		gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/camera_3_layout.json";
		context->need_gdc_process = 270;
		src_pic = "/app/testcase/S09_VPS/testsuite/res/720p_fisheye_3.yuv";
	} else {
		vio_gtest_err("wrong %d", info->work_count);
		EXPECT_EQ(-1, 0);
	}

	info->work_count++;
	vio_gtest_dbg("pipe(%u)gdc_cfg_bin_update in first run : cfg (%s)!\n", info->pipe_id, gdc_cfg);
	ret = gdc_cfg_bin_update(info->pipe_id, gdc_cfg);
	if (ret < 0) {
		return -1;
	}

	ret = hb_vio_get_data(info->pipe_id, HB_VIO_GDC_FEEDBACK_SRC_DATA, &buf);
	if (ret < 0) {
		vio_gtest_dbg("hb_vio_get_data GDC_FEEDBACK error!\n");
		return -1;
	}
	vio_gtest_dbg("pipe(%u)gdc fb buf(%d)img_addr.w = %d, h = %d, stride = %d\n", info->pipe_id,
		      buf.img_info.buf_index, buf.img_addr.width, buf.img_addr.height, buf.img_addr.stride_size);

	int size = buf.img_addr.stride_size * buf.img_addr.height;
	read_yuv420_file(src_pic, buf.img_addr.addr[0], buf.img_addr.addr[1], size);

	if (context->need_dump) {
		snprintf(file_name, sizeof(file_name), "./gdc_src_%d_%d_%d.yuv", buf.img_addr.width,
			 buf.img_addr.height, info->work_count);

		dumpToFile2plane(file_name, buf.img_addr.addr[0], buf.img_addr.addr[1],
				 buf.img_addr.width * buf.img_addr.height,
				 buf.img_addr.width * buf.img_addr.height / 2);
	}

	vio_gtest_dbg("hb_vio_gdc_process start, rotate %d\n", context->need_gdc_process);
	pthread_mutex_lock(&GdcTest_lock);
	ret = hb_vio_run_gdc(info->pipe_id, &buf, &dst_buf, context->need_gdc_process);
	pthread_mutex_unlock(&GdcTest_lock);

	if (ret < 0) {
		vio_gtest_dbg("hb_vio_gdc_process failed.\n");
		hb_vio_free_gdcbuf(info->pipe_id, &buf);
		return -1;
	}
	normal_buf_info_print(&dst_buf);

	if (context->need_dump) {
		snprintf(file_name, sizeof(file_name), "./gdc_out_%d_%d_%d.yuv", dst_buf.img_addr.stride_size,
			 dst_buf.img_addr.height, info->work_count);

		dumpToFile2plane(file_name, dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
				 dst_buf.img_addr.stride_size * dst_buf.img_addr.height,
				 dst_buf.img_addr.stride_size * dst_buf.img_addr.height / 2);
	}
	if (context->md5_check) {
		uint8_t md5_value[MD5_LEN];
		memset(md5_value, 0, MD5_LEN);
		if (info->work_count == 1) {
			/* save md5 value of first frame */
			buf_md5_sum(&dst_buf, HB_VIO_GDC_DATA, context->md5_data);
			vio_gtest_dbg("Pipe(%u)GDC init md5.\n", info->pipe_id);
			print_hash(context->md5_data);
		} else {
			buf_md5_sum(&dst_buf, HB_VIO_GDC_DATA, md5_value);
			if (memcmp(md5_value, context->md5_data, MD5_LEN)) {
				vio_gtest_dbg("Pipe(%u)md5 check fail ,free gdc buf.\n", info->pipe_id);
				vio_gtest_dbg("Pipe(%u)md5 stand value.\n", info->pipe_id);
				print_hash(context->md5_data);
				vio_gtest_dbg("Pipe(%u)md5 check value.\n", info->pipe_id);
				print_hash(md5_value);
				hb_vio_free_gdcbuf(info->pipe_id, &buf);
				hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
				return -55555;
			}
		}
	}
	hb_vio_free_gdcbuf(info->pipe_id, &buf);
	hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
	vio_gtest_dbg("gdc_fb process done rotate %d.\n", context->need_gdc_process);
	return 0;
}

void *gdc_feedback_worker_thread(void *arg)
{
	int32_t ret;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;

	vio_gtest_dbg("pipe(%u)Test(%s)gdc_feedback_worker_thread Ready !\n", info->pipe_id, buf_name[info->data_type]);

	while (info->running) {
		ret = gdc_feedback_func(context);
		if (ret < 0) {
			context->error[info->data_type]++;
			vio_gtest_dbg("pipe(%u)Test(%s)gdc_data_worker faild, total %u \n", info->pipe_id,
				      buf_name[info->data_type], context->error[info->data_type]);
		}
		usleep(TEST_SLEEP_TIME);
	}

	vio_gtest_dbg("pipe(%u)Test(%s)gdc_data_worker_thread quit !\n", info->pipe_id, buf_name[info->data_type]);

	return NULL;
}

int gdc_cfg_bin_opt_update(uint32_t pipe_id, int32_t gdc_id, const char *layout_file)
{
	int ret = 0;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	ret = gdc_cfg_bin_gen(layout_file, (char *)"./gdc.bin", (void **)&cfg_buf, &config_size);

	if (ret == 0) {
		vio_gtest_dbg("pipe(%u) cfg_buf(%p) size(%lu)\n", pipe_id, cfg_buf, config_size);
		ret = hb_vio_set_gdc_cfg_opt(pipe_id, gdc_id, cfg_buf, config_size);
		if (cfg_buf) {
			hb_vio_free_gdc_cfg(cfg_buf);
			vio_gtest_dbg("free config_buf %p size(%lu)\n", cfg_buf, config_size);
			cfg_buf = NULL;
		}
		if (ret < 0) {
			vio_gtest_dbg("gdc cfg bin set failed.\n");
			return -1;
		}
	} else {
		vio_gtest_dbg("gdc cfg bin gen failed.\n");
		return -1;
	}
	vio_gtest_dbg("pipe(%u)gdc bin update done.File %s size %lu\n", pipe_id, layout_file, config_size);
	return ret;
}

int gdc_feedback_opt_func(vpm_test_context *context)
{
	int ret = 0;
	char file_name[100];
	hb_vio_buffer_t buf;
	hb_vio_buffer_t dst_buf;

	char src_input_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	if (context->gdc_src_pic != NULL) {
		src_pic = context->gdc_src_pic;
	}

	char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *gdc_cfg = gdc_cfg_file;
	if (context->gdc_cfg != NULL) {
		gdc_cfg = context->gdc_cfg;
	}

	work_info_t *info = &context->work_info;
	info->work_count++;

	vio_gtest_dbg("pipe(%u)gdc fb process cfg (%s)!\n", info->pipe_id, gdc_cfg);
	ret = gdc_cfg_bin_opt_update(info->pipe_id, context->gdc_id, gdc_cfg);
	if (ret < 0) {
		return -1;
	}

	ret = hb_vio_get_data(info->pipe_id, HB_VIO_GDC_FEEDBACK_SRC_DATA, &buf);
	if (ret < 0) {
		vio_gtest_dbg("hb_vio_get_data GDC_FEEDBACK error!\n");
		return -1;
	}
	vio_gtest_dbg("pipe(%u)gdc fb buf(%d)img_addr.w = %d, h = %d, stride = %d\n", info->pipe_id,
		      buf.img_info.buf_index, buf.img_addr.width, buf.img_addr.height, buf.img_addr.stride_size);

	int size = buf.img_addr.stride_size * buf.img_addr.height;
	read_yuv420_file(src_pic, buf.img_addr.addr[0], buf.img_addr.addr[1], size);

	vio_gtest_dbg("hb_vio_gdc_process start, rotate %d\n", context->need_gdc_process);
	pthread_mutex_lock(&GdcTest_lock);
	ret = hb_vio_run_gdc_opt(info->pipe_id, context->gdc_id, &buf, &dst_buf, context->need_gdc_process);
	pthread_mutex_unlock(&GdcTest_lock);

	if (ret < 0) {
		vio_gtest_dbg("hb_vio_gdc_process failed.\n");
		hb_vio_free_gdcbuf(info->pipe_id, &buf);
		return -1;
	}
	normal_buf_info_print(&dst_buf);

	snprintf(file_name, sizeof(file_name), "./gdc_out_%d_%d_%d.yuv", dst_buf.img_addr.width,
		 dst_buf.img_addr.height, info->work_count);
	if (context->need_dump) {
		dumpToFile2plane(file_name, dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
				 dst_buf.img_addr.width * dst_buf.img_addr.height,
				 dst_buf.img_addr.width * dst_buf.img_addr.height / 2);
	}
	hb_vio_free_gdcbuf(info->pipe_id, &buf);
	hb_vio_free_gdcbuf(info->pipe_id, &dst_buf);
	vio_gtest_dbg("gdc_fb process done rotate %d.\n", context->need_gdc_process);
	return 0;
}

TEST_F(VpmGdcTest, gdc_init)
{
	vio_gtest_dbg("Test case VpmGdcTest gdc_init.\n");
	uint32_t pipe_id = m_pipeid;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 0;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = 0;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	TestContext.work_info.data_type = HB_VIO_GDC_DATA;
	context_info_check(&TestContext);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	gdc_cfg_bin_gen(TestContext.gdc_cfg, NULL, (void **)&cfg_buf, &config_size);

	vio_gtest_dbg("Pipe(%u) cfg_buf(%p) size(%lu)\n", pipe_id, cfg_buf, config_size);
	ASSERT_EQ(hb_vio_set_gdc_cfg(pipe_id, cfg_buf, config_size), 0);
	hb_vio_free_gdc_cfg(cfg_buf);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmGdcTest, gdc_check)
{
	vio_gtest_dbg("Test case VpmGdcTest gdc_check.\n");
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 0;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = 0;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	TestContext.work_info.data_type = HB_VIO_GDC_DATA;
	context_info_check(&TestContext);

	ASSERT_EQ(hb_vio_set_gdc_cfg(pipe_id, cfg_buf, config_size), -HB_VIO_INVALID_OPERATION);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	gdc_cfg_bin_gen(TestContext.gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
	vio_gtest_dbg("Pipe(%u) cfg_buf(%p) size(%lu)\n", pipe_id, cfg_buf, config_size);
	ASSERT_EQ(hb_vio_set_gdc_cfg(pipe_id, cfg_buf, config_size), 0);
	ASSERT_EQ(hb_vio_set_gdc_cfg(17, cfg_buf, config_size), -HB_VIO_BAD_VALUE);
	ASSERT_EQ(hb_vio_set_gdc_cfg(pipe_id, NULL, config_size), -HB_VIO_GDC_NULL_POINTER);
	ASSERT_EQ(hb_vio_set_gdc_cfg(pipe_id, cfg_buf, 0), -HB_VIO_GDC_BAD_VALUE);
	ASSERT_EQ(hb_vio_set_gdc_cfg(pipe_id, cfg_buf, 10000000), -HB_VIO_GDC_BAD_VALUE);
	hb_vio_free_gdc_cfg(cfg_buf);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmGdcTest, gdc_feedback)
{
	vio_gtest_dbg("Test case VpmGdcTest gdc_feedback.\n");
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 0;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = 0;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 10;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	TestContext.work_info.data_type = HB_VIO_GDC_DATA;
	context_info_check(&TestContext);

#ifdef ENABLE_DISPLAY
	if (TestContext.iar_display > 0) {
		ASSERT_EQ(start_iar_display(&TestContext), (int32_t)0);
	}
#endif

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	while (TestContext.work_info.work_count < TestContext.loop_cnt) {
		EXPECT_EQ(gdc_feedback_func(&TestContext), (int32_t)0);
		vio_gtest_dbg("pipe(%d)Test gdc feedback work loop %d.\n", pipe_id, TestContext.work_info.work_count);
	}
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
#ifdef ENABLE_DISPLAY
	if (TestContext.iar_display > 0) {
		ASSERT_EQ(stop_iar_display(&TestContext), (int32_t)0);
	}
#endif
}

TEST_F(VpmGdcTest, gdc_feedback_nocache)
{
	vio_gtest_dbg("Test case VpmGdcTest gdc_feedback_nocache.\n");
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 0;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = 0;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 10;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	TestContext.work_info.data_type = HB_VIO_GDC_DATA;
	context_info_check(&TestContext);

#ifdef ENABLE_DISPLAY
	if (TestContext.iar_display > 0) {
		ASSERT_EQ(start_iar_display(&TestContext), (int32_t)0);
	}
#endif

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	while (TestContext.work_info.work_count < TestContext.loop_cnt) {
		EXPECT_EQ(gdc_feedback_no_cache_func(&TestContext), (int32_t)0);
		vio_gtest_dbg("pipe(%d)Test gdc feedback work loop %d.\n", pipe_id, TestContext.work_info.work_count);
	}
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
#ifdef ENABLE_DISPLAY
	if (TestContext.iar_display > 0) {
		ASSERT_EQ(stop_iar_display(&TestContext), (int32_t)0);
	}
#endif
}

TEST_F(VpmGdcTest, gdc_feedback_differ_size)
{
	vio_gtest_dbg("Test case VpmGdcTest gdc_feedback.\n");
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 0;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = 0;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 10;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	TestContext.work_info.data_type = HB_VIO_GDC_DATA;
	context_info_check(&TestContext);

#ifdef ENABLE_DISPLAY
	if (TestContext.iar_display > 0) {
		ASSERT_EQ(start_iar_display(&TestContext), (int32_t)0);
	}
#endif

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	while (TestContext.work_info.work_count < TestContext.loop_cnt) {
		EXPECT_EQ(gdc_feedback_differ_size_func(&TestContext), (int32_t)0);
		vio_gtest_dbg("pipe(%d)Test gdc feedback work loop %d.\n", pipe_id, TestContext.work_info.work_count);
	}
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
#ifdef ENABLE_DISPLAY
	if (TestContext.iar_display > 0) {
		ASSERT_EQ(stop_iar_display(&TestContext), (int32_t)0);
	}
#endif
}

TEST_F(VpmGdcTest, gdc_feedback_differ_pipe_custom)
{
	vio_gtest_dbg("------- Test case VpmGdcTest gdc_feedback_differ_pipe_custom -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = 0;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_GDC_DATA;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 1;
		TestContext[id].work_info.work_count = 0;
		TestContext[id].error[TestContext[id].work_info.data_type] = 0;
		ret = pthread_create(&TestContext[id].work_info.thid, NULL, gdc_feedback_differ_pipe_custom_thread,
				     (void *)(&TestContext[id]));
		ASSERT_EQ(ret, 0);
		vio_gtest_dbg("pipe(%d)Test gdc work thread %lu---running.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test gdc work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test gdc work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		/*
			* pym stop do ndone wake up may dq failed one frame
			* so allow little dq fails
			*/
		EXPECT_LE(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmGdcTest, gdc_feedback_differ_pipe_differ_size)
{
	vio_gtest_dbg("------- Test case VpmGdcTest gdc_feedback_differ_pipe_differ_size -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].need_gdc_process = 0;
		TestContext[id].need_pym_process = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_GDC_DATA;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 1;
		TestContext[id].work_info.work_count = 0;
		TestContext[id].error[TestContext[id].work_info.data_type] = 0;
		ret = pthread_create(&TestContext[id].work_info.thid, NULL, gdc_feedback_differ_pipe_differ_size_thread,
				     (void *)(&TestContext[id]));
		ASSERT_EQ(ret, 0);
		vio_gtest_dbg("pipe(%d)Test gdc work thread %lu---running.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test gdc work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test gdc work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		/*
			* pym stop do ndone wake up may dq failed one frame
			* so allow little dq fails
			*/
		EXPECT_LE(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}

	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmGdcTest, gdc_init_opt_check)
{
	vio_gtest_dbg("Test case VpmGdcTest gdc_init_opt_check.\n");
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 0;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = 0;
	TestContext.need_pym_process = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	TestContext.work_info.data_type = HB_VIO_GDC_DATA;
	context_info_check(&TestContext);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	gdc_cfg_bin_gen(TestContext.gdc_cfg, NULL, (void **)&cfg_buf, &config_size);

	vio_gtest_dbg("Pipe(%u) cfg_buf(%p) size(%lu)\n", pipe_id, cfg_buf, config_size);
	ASSERT_EQ(hb_vio_set_gdc_cfg_opt(pipe_id, 0, cfg_buf, config_size), 0);
	ASSERT_EQ(hb_vio_set_gdc_cfg_opt(pipe_id, 1, cfg_buf, config_size), 0);
	ASSERT_EQ(hb_vio_set_gdc_cfg_opt(pipe_id, 2, cfg_buf, config_size), -HB_VIO_BAD_VALUE);
	ASSERT_EQ(hb_vio_set_gdc_cfg_opt(-1, 2, cfg_buf, config_size), -HB_VIO_BAD_VALUE);
	hb_vio_free_gdc_cfg(cfg_buf);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmGdcTest, gdc_feedback_opt)
{
	vio_gtest_dbg("Test case VpmGdcTest gdc_feedback_opt.\n");
	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 0;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = 0;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 1;
	TestContext.gdc_id = 1;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	TestContext.work_info.work_count = 0;
	TestContext.work_info.data_type = HB_VIO_GDC_DATA;
	context_info_check(&TestContext);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	while (TestContext.work_info.work_count < TestContext.loop_cnt) {
		EXPECT_EQ(gdc_feedback_opt_func(&TestContext), (int32_t)0);
		vio_gtest_dbg("pipe(%d)Test gdc feedback work loop %d.\n", pipe_id, TestContext.work_info.work_count);
	}

	TestContext.loop_cnt = 1;
	TestContext.gdc_id = 0;
	TestContext.work_info.work_count = 0;
	context_info_check(&TestContext);

	while (TestContext.work_info.work_count < TestContext.loop_cnt) {
		EXPECT_EQ(gdc_feedback_opt_func(&TestContext), (int32_t)0);
		vio_gtest_dbg("pipe(%d)Test gdc feedback work loop %d.\n", pipe_id, TestContext.work_info.work_count);
	}
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmGdcTest, gdc_process_adv)
{
	vio_gtest_dbg("Test case VpmGdcTest gdc_process_adv.\n");
	gdc_config_t gdc_user_cfg;
	hb_vio_buffer_t src_buf;
	hb_vio_buffer_t dst_buf;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	void *gdc_cfg_vaddr = NULL;

	hb_mem_common_buf_t hb_common_buf;
	int64_t alloc_flags = 0;

	memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));

	alloc_flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
		      HB_MEM_USAGE_CACHED;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 0;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = 0;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 10;
	TestContext.gdc_id = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.work_info.work_count = 0;
	TestContext.work_info.data_type = HB_VIO_GDC_DATA;
	context_info_check(&TestContext);

	char src_input_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	const char *src_pic = src_input_file;
	if (TestContext.gdc_src_pic != NULL) {
		src_pic = TestContext.gdc_src_pic;
	}

	char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	const char *gdc_cfg = gdc_cfg_file;
	if (TestContext.gdc_cfg != NULL) {
		gdc_cfg = TestContext.gdc_cfg;
	}

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf), 0);
	int size = src_buf.img_addr.stride_size * src_buf.img_addr.height;

	vio_gtest_info("gdc src buffer size = %d,src_buf.img_addr.addr[0] =%p,src_buf.img_addr.addr[1]=%p\n", size,
		       src_buf.img_addr.addr[0], src_buf.img_addr.addr[1]);

	read_yuv420_file(src_pic, src_buf.img_addr.addr[0], src_buf.img_addr.addr[1], size);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_buf.img_addr.addr[0], src_buf.img_info.size[0]);
	hb_mem_flush_buf_with_vaddr((uint64_t)src_buf.img_addr.addr[1], src_buf.img_info.size[1]);

	if (TestContext.need_dump) {
		char file_name[100];
		snprintf(file_name, sizeof(file_name), "./gdc_src_%d_%d_%d.yuv", src_buf.img_addr.width,
			 src_buf.img_addr.height, TestContext.work_info.work_count);
		dumpToFile2plane(file_name, src_buf.img_addr.addr[0], src_buf.img_addr.addr[1],
				 src_buf.img_addr.width * src_buf.img_addr.height,
				 src_buf.img_addr.width * src_buf.img_addr.height / 2);
	}

	gdc_cfg_bin_gen(gdc_cfg, NULL, (void **)&cfg_buf, &config_size);

	if (TestContext.need_gdc_process == 0 || TestContext.need_gdc_process == 180) {
		gdc_user_cfg.input_width = 1920;
		gdc_user_cfg.input_height = 1080;
		gdc_user_cfg.input_stride = 1920;
		gdc_user_cfg.output_width = 1920;
		gdc_user_cfg.output_height = 1080;
		gdc_user_cfg.output_stride = 1920;
	} else if (TestContext.need_gdc_process == 90 || TestContext.need_gdc_process == 270) {
		gdc_user_cfg.input_width = 1920;
		gdc_user_cfg.input_height = 1080;
		gdc_user_cfg.input_stride = 1920;
		gdc_user_cfg.output_width = 1080; //swap gdc output w & h and make sure width was 16 align
		gdc_user_cfg.output_height = 1920;
		gdc_user_cfg.output_stride = 1088;
	} else {
		vio_gtest_dbg("Wrong gdc rotate %d was set", TestContext.need_gdc_process);
		ASSERT_EQ(1, 0);
	}
	gdc_user_cfg.div_width = 0;
	gdc_user_cfg.div_height = 0;
	gdc_user_cfg.sequential_mode = 0;
	gdc_user_cfg.total_planes = 2;
	gdc_user_cfg.config_size = config_size;

	ASSERT_EQ(hb_mem_alloc_com_buf(config_size, alloc_flags, &hb_common_buf), 0);

	gdc_cfg_vaddr = hb_common_buf.virt_addr;
	gdc_user_cfg.config_addr = (uint64_t)hb_common_buf.virt_addr;

	vio_gtest_info("pipe(%d) lmd Test gdc cfg fd %d vaddr 0x%lx paddr 0x%lx  size %u.\n", pipe_id, hb_common_buf.fd,
	       (uintptr_t)gdc_cfg_vaddr, hb_common_buf.phys_addr, gdc_user_cfg.config_size);

	ASSERT_NE(gdc_cfg_vaddr, (void *)NULL);
	memcpy(gdc_cfg_vaddr, cfg_buf, config_size);

	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)hb_common_buf.virt_addr, config_size), 0);

	while (TestContext.work_info.work_count < TestContext.loop_cnt) {
		TestContext.work_info.work_count++;
		ASSERT_EQ(hb_vio_run_gdc_adv(pipe_id, TestContext.gdc_id, &gdc_user_cfg, &src_buf, &dst_buf,
					     TestContext.need_gdc_process),
			  (int)0);

		if (TestContext.need_dump) {
			char file_name[100];
			snprintf(file_name, sizeof(file_name), "./gdc_out_%d_%d_%d_pipe%d.yuv",
				 dst_buf.img_addr.stride_size, dst_buf.img_addr.height,
				 TestContext.work_info.work_count, pipe_id);
			dumpToFile2plane(file_name, dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
					 dst_buf.img_addr.stride_size * dst_buf.img_addr.height,
					 dst_buf.img_addr.stride_size * dst_buf.img_addr.height / 2);
		}
		ASSERT_EQ(hb_vio_free_gdcbuf(pipe_id, &dst_buf), 0);
	}
	ASSERT_EQ(hb_vio_free_gdcbuf(pipe_id, &src_buf), 0);
	hb_vio_free_gdc_cfg(cfg_buf);
	hb_mem_free_buf_with_vaddr((uint64_t)gdc_cfg_vaddr);
	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmGdcTest, gdc_process_adv_user)
{
	vio_gtest_info("Test case VpmGdcTest gdc_process_adv_user.\n");
	gdc_config_t gdc_user_cfg;
	hb_vio_buffer_t src_buf;
	hb_vio_buffer_t dst_buf = { 0 };
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	void *gdc_cfg_vaddr = NULL;

	hb_mem_common_buf_t hb_common_buf;
	int64_t alloc_flags = 0;
	hb_mem_graphic_buf_t grap_buffer;

	memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
	memset(&grap_buffer, 0, sizeof(hb_mem_graphic_buf_t));

	alloc_flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
		      HB_MEM_USAGE_CACHED;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 0;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = 0;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 10;
	TestContext.gdc_id = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.gdc_src_pic = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	TestContext.gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	TestContext.work_info.work_count = 0;
	TestContext.work_info.data_type = HB_VIO_GDC_DATA;
	context_info_check(&TestContext);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf), 0);
	int size = src_buf.img_addr.stride_size * src_buf.img_addr.height;

	vio_gtest_info("gdc src buffer size = %d,src_buf.img_addr.addr[0] =%p,src_buf.img_addr.addr[1]=%p\n", size,
		       src_buf.img_addr.addr[0], src_buf.img_addr.addr[1]);

	read_yuv420_file(TestContext.gdc_src_pic, src_buf.img_addr.addr[0], src_buf.img_addr.addr[1], size);

	gdc_cfg_bin_gen(TestContext.gdc_cfg, NULL, (void **)&cfg_buf, &config_size);

	if (TestContext.need_gdc_process == 0 || TestContext.need_gdc_process == 180) {
		gdc_user_cfg.input_width = 1920;
		gdc_user_cfg.input_height = 1080;
		gdc_user_cfg.input_stride = 1920;
		gdc_user_cfg.output_width = 1920;
		gdc_user_cfg.output_height = 1080;
		gdc_user_cfg.output_stride = 1920;
	} else if (TestContext.need_gdc_process == 90 || TestContext.need_gdc_process == 270) {
		gdc_user_cfg.input_width = 1920;
		gdc_user_cfg.input_height = 1080;
		gdc_user_cfg.input_stride = 1920;
		gdc_user_cfg.output_width = 1080; //swap gdc output w & h and make sure width was 16 align
		gdc_user_cfg.output_height = 1920;
		gdc_user_cfg.output_stride = 1088;
	} else {
		vio_gtest_dbg("Wrong gdc rotate %d was set", TestContext.need_gdc_process);
		ASSERT_EQ(1, 0);
	}
	gdc_user_cfg.div_width = 0;
	gdc_user_cfg.div_height = 0;
	gdc_user_cfg.sequential_mode = 0;
	gdc_user_cfg.total_planes = 2;
	gdc_user_cfg.config_size = config_size;

	memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
	ASSERT_EQ(hb_mem_alloc_com_buf(config_size, alloc_flags, &hb_common_buf), 0);

	gdc_cfg_vaddr = hb_common_buf.virt_addr;
	gdc_user_cfg.config_addr = (uint64_t)hb_common_buf.virt_addr;

	vio_gtest_dbg("pipe(%d)Test gdc cfg fd %d vaddr 0x%lx paddr 0x%lx  size %u.\n", pipe_id, hb_common_buf.fd,
		      (uintptr_t)gdc_cfg_vaddr, gdc_user_cfg.config_addr, gdc_user_cfg.config_size);

	ASSERT_NE(gdc_cfg_vaddr, (void *)NULL);
	memcpy(gdc_cfg_vaddr, cfg_buf, config_size);

	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)hb_common_buf.virt_addr, config_size), 0);

	alloc_flags = 0;
	int32_t format = MEM_PIX_FMT_NV12;
	int32_t width, height, stride;
	width = gdc_user_cfg.output_width;
	height = gdc_user_cfg.output_height;
	stride = gdc_user_cfg.output_stride;

	vpm_hb_mem_init();

	alloc_flags = HB_MEM_USAGE_MAP_INITIALIZED | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD | HB_MEM_USAGE_CPU_READ_OFTEN |
		      HB_MEM_USAGE_CPU_WRITE_OFTEN;
	alloc_flags = alloc_flags | HB_MEM_USAGE_CACHED;

	ASSERT_EQ(hb_mem_alloc_graph_buf(width, height, format, alloc_flags, stride, height, &grap_buffer), 0);

	dst_buf.img_info.fd[0] = grap_buffer.fd[0];
	dst_buf.img_info.fd[1] = grap_buffer.fd[1];
	dst_buf.img_info.planeCount = grap_buffer.plane_cnt;
	dst_buf.img_info.pipeline_id = 0;
	dst_buf.img_addr.width = width;
	dst_buf.img_addr.stride_size = stride;
	dst_buf.img_addr.height = height;
	dst_buf.img_addr.addr[0] = (char *)grap_buffer.virt_addr[0];
	dst_buf.img_addr.paddr[0] = grap_buffer.phys_addr[0];
	dst_buf.img_info.size[0] = grap_buffer.size[0];
	dst_buf.img_addr.addr[1] = (char *)grap_buffer.virt_addr[1];
	dst_buf.img_addr.paddr[1] = grap_buffer.phys_addr[1];
	dst_buf.img_info.size[1] = grap_buffer.size[1];

	vio_gtest_info("dst graph buffer wxh=%dx%d,fd:%d,%d,size =%d,%d,addr=%p,%p,paddr=%lx,%lx,\n", width, height,
		       dst_buf.img_info.fd[0], dst_buf.img_info.fd[1], dst_buf.img_info.size[0],
		       dst_buf.img_info.size[1], dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
		       dst_buf.img_addr.paddr[0], dst_buf.img_addr.paddr[1]);

	while (TestContext.work_info.work_count < TestContext.loop_cnt) {
		TestContext.work_info.work_count++;
		ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, TestContext.gdc_id, &gdc_user_cfg, &src_buf, &dst_buf,
						  TestContext.need_gdc_process),
			  (int)0);

		if (TestContext.need_dump) {
			char file_name[100];
			snprintf(file_name, sizeof(file_name), "./gdc_out_%d_%d_%d.yuv", dst_buf.img_addr.width,
				 dst_buf.img_addr.height, TestContext.work_info.work_count);
			dumpToFile2plane(file_name, dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
					 dst_buf.img_addr.width * dst_buf.img_addr.height,
					 dst_buf.img_addr.width * dst_buf.img_addr.height / 2);
		}
	}
	ASSERT_EQ(hb_vio_free_gdcbuf(pipe_id, &src_buf), 0);
	hb_vio_free_gdc_cfg(cfg_buf);
	hb_mem_free_buf_with_vaddr((uint64_t)gdc_cfg_vaddr);

	hb_mem_free_buf(grap_buffer.fd[0]);
	vpm_hb_mem_deinit();

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmGdcTest, gdc_process_adv_user_switch)
{
	vio_gtest_dbg("Test case VpmGdcTest gdc_process_adv_user_switch.\n");
	gdc_config_t gdc_user_cfg = { 0 };
	hb_vio_buffer_t src_buf = { 0 };
	hb_vio_buffer_t dst_buf = { 0 };

	hb_vio_buffer_t src_buf_other = { 0 };
	hb_vio_buffer_t dst_buf_other = { 0 };
	int dst_size;
	int src_size;
	int ret = 0;
	//uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	//uint32_t *cfg_buf_other = NULL;
	uint64_t config_size_other = 0;

	void *gdc_cfg_vaddr_other = NULL;
	void *gdc_cfg_vaddr = NULL;

	hb_mem_common_buf_t hb_common_buf;
	int64_t alloc_flags = 0;
	int32_t format = MEM_PIX_FMT_NV12;
	int32_t width, height, stride;
	hb_mem_graphic_buf_t grap_buffer;

	memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));

	alloc_flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
		      HB_MEM_USAGE_CACHED;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 0;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = 0;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 10;
	TestContext.gdc_id = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.gdc_src_pic = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	TestContext.gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	TestContext.work_info.work_count = 0;
	TestContext.work_info.data_type = HB_VIO_GDC_DATA;
	context_info_check(&TestContext);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

loop:
	uint32_t *cfg_buf = NULL;
	uint32_t *cfg_buf_other = NULL;
	TestContext.loop_cnt--;

#if 1
	//start gdc 1080p process
	ASSERT_EQ(hb_vio_get_data(pipe_id, HB_VIO_GDC_FEEDBACK_SRC_DATA, &src_buf), 0);
	src_size = src_buf.img_addr.stride_size * src_buf.img_addr.height;

	read_yuv420_file(TestContext.gdc_src_pic, src_buf.img_addr.addr[0], src_buf.img_addr.addr[1], src_size);

	//gdc_cfg_bin_gen("/app/bin/vps/vpm/res/1080p_0_affine.json", NULL, (void **)&cfg_buf1, &config_size);
	//hb_vio_free_gdc_cfg(cfg_buf1);
	gdc_cfg_bin_gen("/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json", NULL, (void **)&cfg_buf,
			&config_size);

	if (TestContext.need_gdc_process == 0 || TestContext.need_gdc_process == 180) {
		gdc_user_cfg.input_width = 1920;
		gdc_user_cfg.input_height = 1080;
		gdc_user_cfg.input_stride = 1920;
		gdc_user_cfg.output_width = 1920;
		gdc_user_cfg.output_height = 1080;
		gdc_user_cfg.output_stride = 1920;
	} else {
		vio_gtest_dbg("Wrong gdc rotate %d was set", TestContext.need_gdc_process);
		ASSERT_EQ(1, 0);
	}
	gdc_user_cfg.div_width = 0;
	gdc_user_cfg.div_height = 0;
	gdc_user_cfg.sequential_mode = 0;
	gdc_user_cfg.total_planes = 2;
	gdc_user_cfg.config_size = config_size;

	width = gdc_user_cfg.output_width;
	height = gdc_user_cfg.output_height;
	stride = gdc_user_cfg.output_stride;
	alloc_flags = HB_MEM_USAGE_MAP_INITIALIZED | HB_MEM_USAGE_PRIV_HEAP_2_RESERVERD | HB_MEM_USAGE_CPU_READ_OFTEN |
		      HB_MEM_USAGE_CPU_WRITE_OFTEN;
	alloc_flags = alloc_flags | HB_MEM_USAGE_CACHED;
	ASSERT_EQ(hb_mem_alloc_graph_buf(width, height, format, alloc_flags, stride, height, &grap_buffer), 0);
	dst_buf.img_info.fd[0] = grap_buffer.fd[0];
	dst_buf.img_info.fd[1] = grap_buffer.fd[1];
	dst_buf.img_addr.fd[0] = grap_buffer.fd[0];
	dst_buf.img_addr.fd[1] = grap_buffer.fd[1];
	dst_buf.img_info.planeCount = grap_buffer.plane_cnt;
	dst_buf.img_info.pipeline_id = 0;
	dst_buf.img_addr.width = width;
	dst_buf.img_addr.stride_size = stride;
	dst_buf.img_addr.height = height;
	dst_buf.img_addr.addr[0] = (char *)grap_buffer.virt_addr[0];
	dst_buf.img_addr.paddr[0] = grap_buffer.phys_addr[0];
	dst_buf.img_info.size[0] = grap_buffer.size[0];
	dst_buf.img_addr.addr[1] = (char *)grap_buffer.virt_addr[1];
	dst_buf.img_addr.paddr[1] = grap_buffer.phys_addr[1];
	dst_buf.img_info.size[1] = grap_buffer.size[1];

	vio_gtest_info("dst graph buffer wxh=%dx%d,fd:%d,%d,size =%d,%d,addr=%p,%p,paddr=%lx,%lx,\n", width, height,
		       dst_buf.img_info.fd[0], dst_buf.img_info.fd[1], dst_buf.img_info.size[0],
		       dst_buf.img_info.size[1], dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
		       dst_buf.img_addr.paddr[0], dst_buf.img_addr.paddr[1]);

	memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
	ASSERT_EQ(hb_mem_alloc_com_buf(config_size, alloc_flags, &hb_common_buf), 0);

	gdc_cfg_vaddr = hb_common_buf.virt_addr;
	gdc_user_cfg.config_addr = (uint64_t)hb_common_buf.virt_addr;

	vio_gtest_info("pipe(%d)Test gdc 1080p cfg fd %d vaddr 0x%lx paddr 0x%lx  size %u.\n", pipe_id, hb_common_buf.fd,
		       (uintptr_t)gdc_cfg_vaddr, gdc_user_cfg.config_addr, gdc_user_cfg.config_size);

	ASSERT_NE(gdc_cfg_vaddr, (void *)NULL);
	memcpy(gdc_cfg_vaddr, cfg_buf, config_size);

	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)hb_common_buf.virt_addr, config_size), 0);

	TestContext.work_info.work_count++;
	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, TestContext.gdc_id, &gdc_user_cfg, &src_buf, &dst_buf,
					  TestContext.need_gdc_process),
		  (int)0);

	if (TestContext.need_dump) {
		char file_name[100];
		snprintf(file_name, sizeof(file_name), "./gdc_out_%d_%d_%d.yuv", dst_buf.img_addr.width,
			 dst_buf.img_addr.height, TestContext.work_info.work_count);
		dumpToFile2plane(file_name, dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
				 dst_buf.img_addr.width * dst_buf.img_addr.height,
				 dst_buf.img_addr.width * dst_buf.img_addr.height / 2);
	}

	ASSERT_EQ(hb_vio_free_gdcbuf(pipe_id, &src_buf), 0);
	hb_vio_free_gdc_cfg(cfg_buf);
	hb_mem_free_buf_with_vaddr((uint64_t)gdc_cfg_vaddr);
	hb_mem_free_buf(grap_buffer.fd[0]);
#endif
#if 0
	//start gdc 720p process
	src_size = 1280*720;
	ASSERT_EQ(hb_mem_alloc_com_buf(src_size, alloc_flags, &hb_common_buf), 0);
	src_buf_other = src_buf;
	src_buf_other.img_info.pipeline_id = 0;
	src_buf_other.img_addr.width = 1280;
	src_buf_other.img_addr.stride_size = 1280;
	src_buf_other.img_addr.height = 720;
	src_buf_other.img_info.planeCount = 2;
	src_buf_other.img_addr.addr[0] = (char *)hb_common_buf.virt_addr;
	src_buf_other.img_addr.paddr[0] = hb_common_buf.phys_addr;
	src_buf_other.img_info.size[0] = src_size;

	memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
	ASSERT_EQ(hb_mem_alloc_com_buf(src_size/2, alloc_flags, &hb_common_buf), 0);
	src_buf_other.img_addr.addr[1] = (char *)hb_common_buf.virt_addr;
	src_buf_other.img_addr.paddr[1] = hb_common_buf.phys_addr;
	src_buf_other.img_info.size[1] = src_size/2;

#endif
#if 1
	hb_mem_graphic_buf_t src_grap_buffer;

	width = 1280;
	height = 720;
	stride = 1280;

	ASSERT_EQ(hb_mem_alloc_graph_buf(width, height, format, alloc_flags, stride, height, &src_grap_buffer), 0);

	src_buf_other.img_info.fd[0] = src_grap_buffer.fd[0];
	src_buf_other.img_info.fd[1] = src_grap_buffer.fd[1];

	src_buf_other.img_addr.fd[0] = src_grap_buffer.fd[0];
	src_buf_other.img_addr.fd[1] = src_grap_buffer.fd[1];
	src_buf_other.img_info.planeCount = src_grap_buffer.plane_cnt;
	src_buf_other.img_info.pipeline_id = 0;
	src_buf_other.img_addr.width = width;
	src_buf_other.img_addr.stride_size = stride;
	src_buf_other.img_addr.height = height;
	src_buf_other.img_addr.addr[0] = (char *)src_grap_buffer.virt_addr[0];
	src_buf_other.img_addr.paddr[0] = src_grap_buffer.phys_addr[0];
	src_buf_other.img_info.size[0] = src_grap_buffer.size[0];
	src_buf_other.img_addr.addr[1] = (char *)src_grap_buffer.virt_addr[1];
	src_buf_other.img_addr.paddr[1] = src_grap_buffer.phys_addr[1];
	src_buf_other.img_info.size[1] = src_grap_buffer.size[1];

	src_buf_other.img_info.data_type = HB_VIO_GDC_FEEDBACK_SRC_DATA;
	src_buf_other.img_info.buf_index = 0;

	src_size = src_buf_other.img_addr.stride_size * src_buf_other.img_addr.height;

	read_yuv420_file("/app/testcase/S09_VPS/testsuite/res/720p.yuv", src_buf_other.img_addr.addr[0],
			 src_buf_other.img_addr.addr[1], src_size);

	gdc_cfg_bin_gen("/app/testcase/S09_VPS/testsuite/res/720p_0_affine.json", NULL,
			(void **)&cfg_buf_other, &config_size_other);

	memset(&gdc_user_cfg, 0, sizeof(gdc_config_t));

	if (TestContext.need_gdc_process == 0 || TestContext.need_gdc_process == 180) {
		gdc_user_cfg.input_width = 1280;
		gdc_user_cfg.input_height = 720;
		gdc_user_cfg.input_stride = 1280;
		gdc_user_cfg.output_width = 1280;
		gdc_user_cfg.output_height = 720;
		gdc_user_cfg.output_stride = 1280;
	} else {
		vio_gtest_dbg("Wrong gdc rotate %d was set", TestContext.need_gdc_process);
		ASSERT_EQ(1, 0);
	}
	gdc_user_cfg.div_width = 0;
	gdc_user_cfg.div_height = 0;
	gdc_user_cfg.sequential_mode = 0;
	gdc_user_cfg.total_planes = 2;
	gdc_user_cfg.config_size = config_size_other;

	width = gdc_user_cfg.output_width;
	height = gdc_user_cfg.output_height;
	stride = gdc_user_cfg.output_stride;
	ASSERT_EQ(hb_mem_alloc_graph_buf(width, height, format, alloc_flags, stride, height, &grap_buffer), 0);
	dst_buf_other.img_info.fd[0] = grap_buffer.fd[0];
	dst_buf_other.img_info.fd[1] = grap_buffer.fd[1];

	dst_buf_other.img_addr.fd[0] = grap_buffer.fd[0];
	dst_buf_other.img_addr.fd[1] = grap_buffer.fd[1];

	dst_buf_other.img_info.planeCount = grap_buffer.plane_cnt;
	dst_buf_other.img_info.pipeline_id = 0;
	dst_buf_other.img_addr.width = width;
	dst_buf_other.img_addr.stride_size = stride;
	dst_buf_other.img_addr.height = height;
	dst_buf_other.img_addr.addr[0] = (char *)grap_buffer.virt_addr[0];
	dst_buf_other.img_addr.paddr[0] = grap_buffer.phys_addr[0];
	dst_buf_other.img_info.size[0] = grap_buffer.size[0];
	dst_buf_other.img_addr.addr[1] = (char *)grap_buffer.virt_addr[1];
	dst_buf_other.img_addr.paddr[1] = grap_buffer.phys_addr[1];
	dst_buf_other.img_info.size[1] = grap_buffer.size[1];

	vio_gtest_info("dst graph buffer wxh=%dx%d,fd:%d,%d,size =%d,%d,addr=%p,%p,paddr=%lx,%lx,\n", width, height,
		       dst_buf_other.img_info.fd[0], dst_buf_other.img_info.fd[1], dst_buf_other.img_info.size[0],
		       dst_buf_other.img_info.size[1], dst_buf_other.img_addr.addr[0], dst_buf_other.img_addr.addr[1],
		       dst_buf_other.img_addr.paddr[0], dst_buf_other.img_addr.paddr[1]);

	memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
	ASSERT_EQ(hb_mem_alloc_com_buf(config_size_other, alloc_flags, &hb_common_buf), 0);
	gdc_cfg_vaddr_other = hb_common_buf.virt_addr;
	gdc_user_cfg.config_addr = (uint64_t)hb_common_buf.virt_addr;
	vio_gtest_info("pipe(%d)Test gdc 720p cfg  fd %d vaddr 0x%lx paddr 0x%lx  size %u.\n", pipe_id, hb_common_buf.fd,
		       (uintptr_t)gdc_cfg_vaddr_other, gdc_user_cfg.config_addr, gdc_user_cfg.config_size);
	ASSERT_NE(gdc_cfg_vaddr_other, (void *)NULL);
	memcpy(gdc_cfg_vaddr_other, cfg_buf_other, config_size_other);

	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)hb_common_buf.virt_addr, config_size_other), 0);

	TestContext.work_info.work_count++;

	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, TestContext.gdc_id, &gdc_user_cfg, &src_buf_other, &dst_buf_other,
					  TestContext.need_gdc_process),
		  (int)0);
	dst_buf_other.img_addr.width = 1280;
	dst_buf_other.img_addr.height = 720;
	if (TestContext.need_dump) {
		char file_name[100];
		snprintf(file_name, sizeof(file_name), "./gdc_out_%d_%d_%d.yuv", dst_buf_other.img_addr.width,
			 dst_buf_other.img_addr.height, TestContext.work_info.work_count);
		dumpToFile2plane(file_name, dst_buf_other.img_addr.addr[0], dst_buf_other.img_addr.addr[1],
				 dst_buf_other.img_addr.width * dst_buf_other.img_addr.height,
				 dst_buf_other.img_addr.width * dst_buf_other.img_addr.height / 2);
	}

	hb_vio_free_gdc_cfg(cfg_buf_other);
	hb_mem_free_buf_with_vaddr((uint64_t)gdc_cfg_vaddr_other);

	hb_mem_free_buf(src_grap_buffer.fd[0]);
	hb_mem_free_buf(grap_buffer.fd[0]);
#endif

	if (TestContext.loop_cnt > 0) {
		goto loop;
	}

	vio_gtest_info("gdc 1080p and 720p done,total count = %d\n", TestContext.work_info.work_count);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmGdcTest, gdc_process_adv_user_common_buf)
{
	vio_gtest_dbg("Test case VpmGdcTest gdc_process_adv_user_common_buf.\n");
	gdc_config_t gdc_user_cfg = { 0 };

	hb_vio_buffer_t src_buf_other = { 0 };
	hb_vio_buffer_t dst_buf_other = { 0 };
	int dst_size;
	int src_size;
	int ret = 0;
	//uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	//uint32_t *cfg_buf_other = NULL;
	uint64_t config_size_other = 0;

	void *gdc_cfg_vaddr_other = NULL;
	hb_mem_common_buf_t hb_common_buf;
	int64_t alloc_flags = 0;
	int32_t format = MEM_PIX_FMT_NV12;
	int32_t width, height, stride;
	hb_mem_graphic_buf_t grap_buffer;

	memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));

	alloc_flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
		      HB_MEM_USAGE_CACHED;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 0;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = 0;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 10;
	TestContext.gdc_id = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.gdc_src_pic = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	TestContext.gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	TestContext.work_info.work_count = 0;
	TestContext.work_info.data_type = HB_VIO_GDC_DATA;
	context_info_check(&TestContext);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

loop:
	uint32_t *cfg_buf_other = NULL;
	TestContext.loop_cnt--;

	src_size = 1920 * 1080;
	ASSERT_EQ(hb_mem_alloc_com_buf(src_size * 3 / 2, alloc_flags, &hb_common_buf), 0);
	src_buf_other.img_info.data_type = HB_VIO_GDC_FEEDBACK_SRC_DATA;
	src_buf_other.img_info.buf_index = 0;
	src_buf_other.img_info.pipeline_id = 0;
	src_buf_other.img_addr.width = 1920;
	src_buf_other.img_addr.stride_size = 1920;
	src_buf_other.img_addr.height = 1080;
	src_buf_other.img_info.planeCount = 1;
	src_buf_other.img_addr.addr[0] = (char *)hb_common_buf.virt_addr;
	src_buf_other.img_addr.paddr[0] = hb_common_buf.phys_addr;
	src_buf_other.img_info.size[0] = src_size;
	src_buf_other.img_addr.addr[1] = (char *)hb_common_buf.virt_addr + src_size;
	src_buf_other.img_addr.paddr[1] = hb_common_buf.phys_addr + src_size;
	src_buf_other.img_info.size[1] = src_size / 2;

	read_yuv420_file(TestContext.gdc_src_pic, src_buf_other.img_addr.addr[0], src_buf_other.img_addr.addr[1],
			 src_size);

	gdc_cfg_bin_gen(TestContext.gdc_cfg, NULL, (void **)&cfg_buf_other, &config_size_other);

	memset(&gdc_user_cfg, 0, sizeof(gdc_config_t));

	if (TestContext.need_gdc_process == 0 || TestContext.need_gdc_process == 180) {
		gdc_user_cfg.input_width = 1920;
		gdc_user_cfg.input_height = 1080;
		gdc_user_cfg.input_stride = 1920;
		gdc_user_cfg.output_width = 1920;
		gdc_user_cfg.output_height = 1080;
		gdc_user_cfg.output_stride = 1920;
	} else {
		vio_gtest_dbg("Wrong gdc rotate %d was set", TestContext.need_gdc_process);
		ASSERT_EQ(1, 0);
	}
	gdc_user_cfg.div_width = 0;
	gdc_user_cfg.div_height = 0;
	gdc_user_cfg.sequential_mode = 0;
	gdc_user_cfg.total_planes = 2;
	gdc_user_cfg.config_size = config_size_other;

	src_size = gdc_user_cfg.input_width * gdc_user_cfg.input_height;
	ASSERT_EQ(hb_mem_alloc_com_buf(src_size * 3 / 2, alloc_flags, &hb_common_buf), 0);
	dst_buf_other.img_info.data_type = HB_VIO_GDC_FEEDBACK_SRC_DATA;
	dst_buf_other.img_info.buf_index = 0;
	dst_buf_other.img_info.pipeline_id = 0;
	dst_buf_other.img_addr.width = gdc_user_cfg.input_width;
	dst_buf_other.img_addr.stride_size = gdc_user_cfg.input_width;
	dst_buf_other.img_addr.height = gdc_user_cfg.input_height;
	dst_buf_other.img_info.planeCount = 1;
	dst_buf_other.img_addr.addr[0] = (char *)hb_common_buf.virt_addr;
	dst_buf_other.img_addr.paddr[0] = hb_common_buf.phys_addr;
	dst_buf_other.img_info.size[0] = src_size;
	dst_buf_other.img_addr.addr[1] = (char *)hb_common_buf.virt_addr + src_size;
	dst_buf_other.img_addr.paddr[1] = hb_common_buf.phys_addr + src_size;
	dst_buf_other.img_info.size[1] = src_size / 2;

	vio_gtest_info("dst graph buffer wxh=%dx%d,fd:%d,%d,size =%d,%d,addr=%p,%p,paddr=%lx,%lx,\n",
		       gdc_user_cfg.input_width, gdc_user_cfg.input_height, dst_buf_other.img_info.fd[0],
		       dst_buf_other.img_info.fd[1], dst_buf_other.img_info.size[0], dst_buf_other.img_info.size[1],
		       dst_buf_other.img_addr.addr[0], dst_buf_other.img_addr.addr[1], dst_buf_other.img_addr.paddr[0],
		       dst_buf_other.img_addr.paddr[1]);

	memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
	ASSERT_EQ(hb_mem_alloc_com_buf(config_size_other, alloc_flags, &hb_common_buf), 0);
	gdc_cfg_vaddr_other = hb_common_buf.virt_addr;
	gdc_user_cfg.config_addr = (uint64_t)hb_common_buf.virt_addr;
	vio_gtest_info("pipe(%d)Test gdc 1080p cfg  fd %d vaddr 0x%lx paddr 0x%lx  size %u.\n", pipe_id,
		       hb_common_buf.fd, (uintptr_t)gdc_cfg_vaddr_other, gdc_user_cfg.config_addr, gdc_user_cfg.config_size);
	ASSERT_NE(gdc_cfg_vaddr_other, (void *)NULL);
	memcpy(gdc_cfg_vaddr_other, cfg_buf_other, config_size_other);

	ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)hb_common_buf.virt_addr, config_size_other), 0);

	TestContext.work_info.work_count++;

	ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, TestContext.gdc_id, &gdc_user_cfg, &src_buf_other, &dst_buf_other,
					  TestContext.need_gdc_process),
		  (int)0);
	if (TestContext.need_dump) {
		char file_name[100];
		snprintf(file_name, sizeof(file_name), "./gdc_out_%d_%d_%d.yuv", dst_buf_other.img_addr.width,
			 dst_buf_other.img_addr.height, TestContext.work_info.work_count);
		dumpToFile2plane(file_name, dst_buf_other.img_addr.addr[0], dst_buf_other.img_addr.addr[1],
				 dst_buf_other.img_addr.width * dst_buf_other.img_addr.height,
				 dst_buf_other.img_addr.width * dst_buf_other.img_addr.height / 2);
	}

	hb_vio_free_gdc_cfg(cfg_buf_other);
	hb_mem_free_buf_with_vaddr((uint64_t)gdc_cfg_vaddr_other);

	hb_mem_free_buf_with_vaddr((uint64_t)src_buf_other.img_addr.addr[0]);
	hb_mem_free_buf_with_vaddr((uint64_t)dst_buf_other.img_addr.addr[0]);

	if (TestContext.loop_cnt > 0) {
		goto loop;
	}

	vio_gtest_info("1080p done,total count = %d\n", TestContext.work_info.work_count);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmGdcTest, gdc_process_common_buf_two_plane_not_conti)
{
	vio_gtest_dbg("Test case VpmGdcTest gdc_process_common_buf_two_plane_not_conti.\n");
	gdc_config_t gdc_user_cfg = { 0 };

	hb_vio_buffer_t src_buf = { 0 };
	hb_vio_buffer_t dst_buf = { 0 };
	int src_size;
	int ret = 0;
	uint64_t config_size = 0;

	void *gdc_cfg_vaddr = NULL;
	hb_mem_common_buf_t hb_common_buf;
	int64_t alloc_flags = 0;
	int32_t format = MEM_PIX_FMT_NV12;
	alloc_flags = HB_MEM_USAGE_PRIV_HEAP_2_RESERVED | HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN |
		      HB_MEM_USAGE_CACHED;

	vpm_test_context TestContext;
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 0;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = 0;
	TestContext.need_pym_process = 0;
	TestContext.loop_cnt = 10;
	TestContext.gdc_id = 0;
	TestContext.work_info.pipe_id = pipe_id;
	TestContext.gdc_src_pic = "/app/testcase/S09_VPS/testsuite/res/1080p.yuv";
	TestContext.gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	TestContext.work_info.work_count = 0;
	TestContext.work_info.data_type = HB_VIO_GDC_DATA;
	context_info_check(&TestContext);

	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_vio_start_pipeline(pipe_id), 0);

	while (TestContext.loop_cnt > 0) {
		uint32_t *cfg_buf = NULL;
		TestContext.loop_cnt--;

		src_size = 1920 * 1080;
		memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
		ASSERT_EQ(hb_mem_alloc_com_buf(src_size * 3 / 2, alloc_flags, &hb_common_buf), 0);
		src_buf.img_info.data_type = HB_VIO_GDC_FEEDBACK_SRC_DATA;
		src_buf.img_info.buf_index = 0;
		src_buf.img_info.pipeline_id = 0;
		src_buf.img_addr.width = 1920;
		src_buf.img_addr.stride_size = 1920;
		src_buf.img_addr.height = 1080;
		src_buf.img_info.planeCount = 1;
		src_buf.img_addr.addr[0] = (char *)hb_common_buf.virt_addr;
		src_buf.img_addr.paddr[0] = hb_common_buf.phys_addr;
		src_buf.img_info.size[0] = src_size;
		src_buf.img_addr.addr[1] = (char *)hb_common_buf.virt_addr + src_size;
		src_buf.img_addr.paddr[1] = hb_common_buf.phys_addr + src_size;
		src_buf.img_info.size[1] = src_size / 2;

		read_yuv420_file(TestContext.gdc_src_pic, src_buf.img_addr.addr[0], src_buf.img_addr.addr[1],
				 src_size);

		gdc_cfg_bin_gen(TestContext.gdc_cfg, NULL, (void **)&cfg_buf, &config_size);

		memset(&gdc_user_cfg, 0, sizeof(gdc_config_t));

		if (TestContext.need_gdc_process == 0 || TestContext.need_gdc_process == 180) {
			gdc_user_cfg.input_width = 1920;
			gdc_user_cfg.input_height = 1080;
			gdc_user_cfg.input_stride = 1920;
			gdc_user_cfg.output_width = 1920;
			gdc_user_cfg.output_height = 1080;
			gdc_user_cfg.output_stride = 1920;
		} else {
			vio_gtest_dbg("Wrong gdc rotate %d was set", TestContext.need_gdc_process);
			ASSERT_EQ(1, 0);
		}
		gdc_user_cfg.div_width = 0;
		gdc_user_cfg.div_height = 0;
		gdc_user_cfg.sequential_mode = 0;
		gdc_user_cfg.total_planes = 2;
		gdc_user_cfg.config_size = config_size;

		src_size = gdc_user_cfg.input_width * gdc_user_cfg.input_height;
		memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
		ASSERT_EQ(hb_mem_alloc_com_buf(src_size, alloc_flags, &hb_common_buf), 0);
		dst_buf.img_info.data_type = HB_VIO_GDC_FEEDBACK_SRC_DATA;
		dst_buf.img_info.buf_index = 0;
		dst_buf.img_info.pipeline_id = 0;
		dst_buf.img_addr.width = gdc_user_cfg.input_width;
		dst_buf.img_addr.stride_size = gdc_user_cfg.input_width;
		dst_buf.img_addr.height = gdc_user_cfg.input_height;
		dst_buf.img_info.planeCount = 1;
		dst_buf.img_addr.addr[0] = (char *)hb_common_buf.virt_addr;
		dst_buf.img_addr.paddr[0] = hb_common_buf.phys_addr;
		dst_buf.img_info.size[0] = src_size;

		memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
		ASSERT_EQ(hb_mem_alloc_com_buf(src_size / 2, alloc_flags, &hb_common_buf), 0);

		dst_buf.img_addr.addr[1] = (char *)hb_common_buf.virt_addr ;
		dst_buf.img_addr.paddr[1] = hb_common_buf.phys_addr;
		dst_buf.img_info.size[1] = src_size / 2;

		vio_gtest_info("dst graph buffer wxh=%dx%d,fd:%d,%d,size =%d,%d,addr=%p,%p,paddr=%lx,%lx,\n",
			       gdc_user_cfg.input_width, gdc_user_cfg.input_height, dst_buf.img_info.fd[0],
			       dst_buf.img_info.fd[1], dst_buf.img_info.size[0], dst_buf.img_info.size[1],
			       dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1], dst_buf.img_addr.paddr[0],
			       dst_buf.img_addr.paddr[1]);

		memset(&hb_common_buf, 0, sizeof(hb_mem_common_buf_t));
		ASSERT_EQ(hb_mem_alloc_com_buf(config_size, alloc_flags, &hb_common_buf), 0);
		gdc_cfg_vaddr = hb_common_buf.virt_addr;
		gdc_user_cfg.config_addr = (uint64_t)hb_common_buf.virt_addr;
		vio_gtest_info("pipe(%d)Test gdc 1080p cfg  fd %d vaddr 0x%lx paddr 0x%lx  size %u.\n", pipe_id,
			       hb_common_buf.fd, (uintptr_t)gdc_cfg_vaddr, gdc_user_cfg.config_addr, gdc_user_cfg.config_size);
		ASSERT_NE(gdc_cfg_vaddr, (void *)NULL);
		memcpy(gdc_cfg_vaddr, cfg_buf, config_size);

		ASSERT_EQ(hb_mem_flush_buf_with_vaddr((uint64_t)hb_common_buf.virt_addr, config_size), 0);

		TestContext.work_info.work_count++;

		ASSERT_EQ(hb_vio_run_gdc_adv_user(pipe_id, TestContext.gdc_id, &gdc_user_cfg, &src_buf, &dst_buf,
						  TestContext.need_gdc_process),
			  (int)0);
		if (TestContext.need_dump) {
			char file_name[100];
			snprintf(file_name, sizeof(file_name), "./gdc_out_%d_%d_%d.yuv", dst_buf.img_addr.width,
				 dst_buf.img_addr.height, TestContext.work_info.work_count);
			dumpToFile2plane(file_name, dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
					 dst_buf.img_addr.width * dst_buf.img_addr.height,
					 dst_buf.img_addr.width * dst_buf.img_addr.height / 2);
		}

		hb_vio_free_gdc_cfg(cfg_buf);
		hb_mem_free_buf_with_vaddr((uint64_t)gdc_cfg_vaddr);

		hb_mem_free_buf_with_vaddr((uint64_t)src_buf.img_addr.addr[0]);
		hb_mem_free_buf_with_vaddr((uint64_t)dst_buf.img_addr.addr[0]);
		hb_mem_free_buf_with_vaddr((uint64_t)dst_buf.img_addr.addr[1]);

	}

	vio_gtest_info("1080p done,total count = %d\n", TestContext.work_info.work_count);

	ASSERT_EQ(hb_vio_stop_pipeline(pipe_id), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

static int pym_gdc_quad_mix_process(vpm_test_context *context, int real_pipe)
{
	int ret = 0;
	char file_name[100];
	pym_buffer_v3_t pym_buf;
	hb_vio_buffer_t temp_buf;
	hb_vio_buffer_t dst_buf;
	uint32_t pipe_context;
	vpm_test_context *data_context = NULL;

	if (real_pipe < 0 || real_pipe > (int)HB_VIO_PIPELINE_MAX) {
		vio_gtest_dbg("invaild context %lu\n", (uintptr_t)data_context);
		return -1;
	}

	data_context = &context[real_pipe];
	work_info_t *info = &data_context->work_info;
	PYM_LAYER_TYPE pym_layer_type = (PYM_LAYER_TYPE)data_context->pym_show_layer;
	vio_gtest_dbg("=========== real_pipe %d pipe_id%d\n", real_pipe, info->pipe_id);
	ret = hb_vio_get_data(info->pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
	if (ret < 0) {
		vio_gtest_dbg("hb_vio_get_data HB_VIO_PYM_DATA_V3 error!\n");
		return -1;
	}
	pym_buf_info_print(&pym_buf);
	memset(&temp_buf, 0, sizeof(hb_vio_buffer_t));
	ret = get_img_info_from_pym(pym_layer_type, &pym_buf, &temp_buf);
	if (ret < 0) {
		vio_gtest_dbg("get_img_info_from_pym HB_VIO_PYM_DATA_V3 error!\n");
		ret = hb_vio_free_pymbuf(info->pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
		return -1;
	}
	uint32_t frame_id = temp_buf.img_info.frame_id;
	vio_gtest_dbg("=============== %d frame id %d\n", __LINE__, frame_id);
	if ((frame_id - 1) % 2 == 0) {
		pipe_context = real_pipe; // 0, 2// 1, 3
	} else {
		pipe_context = real_pipe + 2;
	}
	vio_gtest_dbg("=============== real_pipe %d frame_id %d pipe_context %d\n", real_pipe, frame_id, pipe_context);
	ret = hb_vio_run_gdc(pipe_context, &temp_buf, &dst_buf, context->need_gdc_process);
	if (ret < 0) {
		vio_gtest_dbg("hb_vio_run_gdc pipe: %d failed: %d\n", pipe_context, ret);
	}
	if (context->need_dump) {
		snprintf(file_name, sizeof(file_name), "./gdc_out_pipe_%d_%d_%d_%d.yuv", pipe_context,
			 dst_buf.img_addr.width, dst_buf.img_addr.height, info->work_count);
		dumpToFile2plane(file_name, dst_buf.img_addr.addr[0], dst_buf.img_addr.addr[1],
				 dst_buf.img_addr.width * dst_buf.img_addr.height,
				 dst_buf.img_addr.width * dst_buf.img_addr.height / 2);
	}
	ret = hb_vio_free_gdcbuf(pipe_context, &dst_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)gdc frame%d buf%d free failed.\n", info->pipe_id, pym_buf.pym_img_info.frame_id,
			      pym_buf.pym_img_info.buf_index);
	}
	ret = hb_vio_free_pymbuf(info->pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
	if (ret < 0) {
		vio_gtest_dbg("pipe(%u)pym frame%d buf%d free failed.\n", info->pipe_id, pym_buf.pym_img_info.frame_id,
			      pym_buf.pym_img_info.buf_index);
	}
	info->work_count++;
	return ret;
}

TEST_F(VpmGdcTest, quad_dts_cimdma_gdc_mix)
{
	vio_gtest_dbg("Test case VpmGdcTest quad_dts_cimdma_gdc_mix.\n");

	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_GDC_DATA;
		TestContext[id].work_info.running = 1;
		TestContext[id].buf_ctl[HB_VIO_GDC_DATA] = buf_trans_controler_init(id, HB_VIO_GDC_DATA, 8);
		context_info_check(&TestContext[id]);
	}
	ASSERT_EQ(hb_vio_cfg_check(vio_cfg_file, cam_cfg_file, cam_index), 0);
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);
	ASSERT_EQ(hb_cam_init(cam_index, cam_cfg_file), 0);

	vio_gtest_dbg("==== Test Stitch Prepare GDC cfg bin. start ====\n");
	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		char gdc_cfg_file[80] = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
		const char *gdc_cfg = gdc_cfg_file;
		if (TestContext[id].gdc_cfg != NULL) {
			gdc_cfg = TestContext[id].gdc_cfg;
		}

		if (TestContext[id].work_info.work_count == 0) {
			ASSERT_EQ(gdc_cfg_bin_update(TestContext[id].work_info.pipe_id, gdc_cfg), 0);
			vio_gtest_dbg("pipe(%u)gdc_cfg_bin_update cfg (%s) in first time.\n",
				      TestContext[id].work_info.pipe_id, gdc_cfg);
		}
	}
	vio_gtest_dbg("==== Test Stitch Prepare GDC cfg bin. end ====\n");

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		if (id < 2) {
			//data pipe 0 1 form one cim dma ch 0
			//data pipe 2 3 form one cim dma ch 1
			ASSERT_EQ(hb_cam_start(id), 0);
		}
	}
	vio_gtest_dbg("Test pym_gdc_4Stitch_multi_context failed Break stop stitch thread.\n");
	if (TestContext[0].loop_cnt != 0) {
		while (TestContext[0].work_info.work_count < TestContext[0].loop_cnt) {
			vio_gtest_dbg("pipe_id %d TestContext[0].loop_cnt %d start.\n",
				      TestContext[0].work_info.pipe_id, TestContext[0].work_info.work_count);
			ret = pym_gdc_quad_mix_process(TestContext, 0); //process 0,1 from pipe0
			ret |= pym_gdc_quad_mix_process(TestContext, 1); //process 2,3 from pipe2
			TestContext[0].work_info.work_count++;
			if (ret < 0) {
				vio_gtest_dbg("Test pym_gdc_4Stitch_multi_context failed Break stop stitch thread.\n");
				break;
			}
		}
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
		if (id < 2) {
			//data pipe 0 1 form one cim dma ch 0
			//data pipe 2 3 form one cim dma ch 1
			ASSERT_EQ(hb_cam_stop(id), 0);
		}
	}

	ASSERT_EQ(hb_cam_deinit(cam_index), 0);
	ASSERT_EQ(hb_vio_deinit(), 0);
}

TEST_F(VpmGdcTest, multi_gdc_feedback)
{
	vio_gtest_dbg("------- Test case VpmGdcTest multi_Gdc_feedback -----\n");
	int32_t ret;
	ASSERT_NE(pipe_mask, (uint32_t)0);
	vpm_test_context TestContext[HB_VIO_PIPELINE_MAX] = {0};

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", id);
		memset(&TestContext[id], 0x0, sizeof(vpm_test_context));
		TestContext[id].run_time = 10;
		TestContext[id].need_dump = 0;
		TestContext[id].work_info.pipe_id = id;
		TestContext[id].work_info.data_type = HB_VIO_GDC_DATA;
		TestContext[id].work_info.running = 1;
		context_info_check(&TestContext[id]);
	}
	ASSERT_EQ(hb_vio_init(vio_cfg_file), 0);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;

		ASSERT_EQ(hb_vio_start_pipeline(id), 0);
		vio_gtest_dbg("------- id = %d -pipe_mask-%d---\n", id, pipe_mask);

		ret = pthread_create(&TestContext[id].work_info.thid, NULL, gdc_feedback_worker_thread,
				     (void *)(&TestContext[id]));
		ASSERT_EQ(ret, 0);
		vio_gtest_dbg("pipe(%d)Test gdc work thread %lu---running.\n", id, TestContext[id].work_info.thid);
	}

	sleep(TestContext[0].run_time);

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		TestContext[id].work_info.running = 0;
		vio_gtest_dbg("pipe(%d)Test gdc work thread %lu---try stop.\n", id, TestContext[id].work_info.thid);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		pthread_join(TestContext[id].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test gdc work thread %lu---join done.\n", id, TestContext[id].work_info.thid);
		EXPECT_EQ(TestContext[id].error[TestContext[id].work_info.data_type], (uint32_t)0);
	}

	for (uint32_t id = 0; id < HB_VIO_PIPELINE_MAX; id++) {
		if (((pipe_mask >> id) & 0x0001) == 0)
			continue;
		ASSERT_EQ(hb_vio_stop_pipeline(id), 0);
	}
	ASSERT_EQ(hb_vio_deinit(), 0);
}

void *codec_vnode_feedback_thread(void *arg)
{
	int32_t vnode_fd;
	int32_t i;
	int32_t vflow_fd;
	hbn_vnode_image_t src_img = { 0 };

	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;
	vflow_fd = info->pipe_id;

	vio_gtest_dbg("pipe(%u)Test(%s)pym feedback worker_thread Ready !\n", info->pipe_id, buf_name[info->data_type]);

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd, HB_CODEC, 0);
	if (vnode_fd == 0) {
		return NULL;
	}
	printf("hbn_vflow_get_vnode_handle: %d\n", vnode_fd);
	hbn_vflow_start(vflow_fd);

	alloc_graphic_buffer(&src_img, 1920, 1080, 1, MEM_PIX_FMT_NV12);
	read_yuv420_file(context->gdc_src_pic, (char *)(src_img.buffer.virt_addr[0]),
			 (char *)(src_img.buffer.virt_addr[1]), src_img.buffer.size[0]);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[1], src_img.buffer.size[1]);

	//while (info->running) {
	for (i = 0; i < context->loop_cnt; i++) {
		hbn_vnode_sendframe(vnode_fd, 0, &src_img);
		// hbn_vnode_getframe(vnode_fd, 0, 1000, &out_img);
		// hbn_vnode_releaseframe(vnode_fd, 0, &out_img);
	}
	usleep(TEST_SLEEP_TIME);
	//}

	// dumpToFile2plane("dst_1080p.yuv",
	// 			(char *)(out_img.buffer.virt_addr[0]),
	// 			(char *)(out_img.buffer.virt_addr[1]),
	// 			out_img.buffer.size[0],
	// 			out_img.buffer.size[1]);

	hbn_vflow_stop(vflow_fd);
	hbn_vflow_destroy(vflow_fd);
	hb_mem_free_buf(src_img.buffer.fd[0]);
	vpm_hb_mem_deinit();

	vio_gtest_info("pipe(%u)Test(%s)pym feedback worker thread quit %d %d!\n", info->pipe_id,
		       buf_name[info->data_type], src_img.buffer.fd[0], src_img.buffer.fd[1]);

	return NULL;
}

void *gdc_feedback_ex_graphic_buf_thread(void *arg)
{
	int32_t ret;
	int32_t loop;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	uint64_t size = 0;
	void *outbufferY = {NULL};
	void *outbufferUv = {NULL};
	hb_mem_common_buf_t config_bin;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;
	hbn_vnode_image_t src_img = {0};
	hbn_vnode_image_t out_img = {0};
	int32_t gdc_handle = info->pipe_id;
	char fb_src_file[256];

	gdc_config_t gdc_config;
	gdc_cfg_bin_gen(context->gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
	alloc_com_buffer(&config_bin, config_size, 1);
	memcpy(config_bin.virt_addr, cfg_buf, config_size);
	hb_mem_flush_buf_with_vaddr((uint64_t)config_bin.virt_addr, config_size);

	gdc_config.config_addr = (uint64_t)config_bin.virt_addr;
	gdc_config.config_size = config_bin.size;
	gdc_config.input_width = 3840;
	gdc_config.input_height = 2160;
	gdc_config.input_stride = ALIGN_UP(gdc_config.input_width, 16);
	gdc_config.output_width = 3840;
	gdc_config.output_height = 2160;
	gdc_config.output_stride = ALIGN_UP(gdc_config.output_width, 16);
	gdc_config.div_width = 0;
	gdc_config.div_height = 0;
	gdc_config.total_planes = 2;
	gdc_config.sequential_mode = 0;

	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		size = (uint64_t)gdc_config.input_width * (uint64_t)gdc_config.input_height;
		vio_gtest_info("gdc_config buf size:%lu\n", size);
		ret = alloc_graphic_buffer(&src_img, gdc_config.input_width, gdc_config.input_height, 1, MEM_PIX_FMT_NV12);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer src_img failed\n");

		ret = alloc_graphic_buffer(&out_img, gdc_config.input_width, gdc_config.input_height, 1, MEM_PIX_FMT_NV12);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer out_img failed\n");

		ret = read_yuv420_file(context->gdc_src_pic,
						(char *)(src_img.buffer.virt_addr[0]),
						(char *)(src_img.buffer.virt_addr[1]),
						src_img.buffer.size[0]);
		if (ret < 0)
			vio_gtest_err("read_yuv420_file buffer failed\n");

		outbufferY = out_img.buffer.virt_addr[0];
		outbufferUv = out_img.buffer.virt_addr[1];

		hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0],
						src_img.buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[1],
						src_img.buffer.size[1]);
		hb_mem_flush_buf_with_vaddr((uint64_t)out_img.buffer.virt_addr[0],
						out_img.buffer.size[0]);
		hb_mem_flush_buf_with_vaddr((uint64_t)out_img.buffer.virt_addr[1],
						out_img.buffer.size[1]);

	}

	if (gdc_handle > 0) {
		for (loop = 0; loop < context->loop_cnt; loop++)
			gdcProcessImage(gdc_handle, src_img.buffer.virt_addr[0], src_img.buffer.virt_addr[1],
				outbufferY, outbufferUv, &gdc_config);

		snprintf(fb_src_file, sizeof(fb_src_file), "gdc_%dx%d_f%u.yuv", out_img.buffer.stride,
		out_img.buffer.vstride, out_img.info.frame_id);
		dumpToFile2plane(fb_src_file, (char *)(out_img.buffer.virt_addr[0]), (char *)(out_img.buffer.virt_addr[1]),
			 out_img.buffer.size[0], out_img.buffer.size[1]);
		ret = hb_mem_free_buf(config_bin.fd);
		if (ret < 0) {
			vio_gtest_err("gdc config bin free failed\n");
			context->error[context->work_info.pipe_id]++;
		}

		hbn_free_gdc_cfg(cfg_buf);
		if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
			ret = hb_mem_free_buf(src_img.buffer.fd[0]);
			if (ret < 0) {
				vio_gtest_err("gdc src buffer free failed\n");
				context->error[context->work_info.pipe_id]++;
			}
			ret = hb_mem_free_buf(out_img.buffer.fd[0]);
			if (ret < 0) {
				vio_gtest_err("gdc out buffer free failed\n");
				context->error[context->work_info.pipe_id]++;
			}
		}
	}
	vpm_hb_mem_deinit();
	return 0;
}

void *gdc_feedback_ex_common_buf_thread(void *arg)
{
	int32_t ret;
	int32_t loop;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	uint64_t size = 0;
	void *outbufferY = {NULL};
	void *outbufferUv = {NULL};
	hb_mem_common_buf_t src_common_buf = {0};
	hb_mem_common_buf_t dst_common_buf = {0};
	hb_mem_common_buf_t config_bin;
	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;
	int32_t gdc_handle = info->pipe_id;
	char fb_src_file[256];

	gdc_config_t gdc_config;
	gdc_cfg_bin_gen(context->gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
	alloc_com_buffer(&config_bin, config_size, 1);
	memcpy(config_bin.virt_addr, cfg_buf, config_size);
	hb_mem_flush_buf_with_vaddr((uint64_t)config_bin.virt_addr, config_size);

	gdc_config.config_addr = (uint64_t)config_bin.virt_addr;
	gdc_config.config_size = config_bin.size;
	gdc_config.input_width = 3840;
	gdc_config.input_height = 2160;
	gdc_config.input_stride = ALIGN_UP(gdc_config.input_width, 16);
	gdc_config.output_width = 3840;
	gdc_config.output_height = 2160;
	gdc_config.output_stride = ALIGN_UP(gdc_config.output_width, 16);
	gdc_config.div_width = 0;
	gdc_config.div_height = 0;
	gdc_config.total_planes = 2;
	gdc_config.sequential_mode = 0;

	if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
		size = (uint64_t)gdc_config.input_width * (uint64_t)gdc_config.input_height;
		ret = alloc_com_buffer(&src_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer src_img failed\n");

		ret = alloc_com_buffer(&dst_common_buf, size * 3/2, 1);
		if (ret < 0)
			vio_gtest_err("GDC alloc buffer out_img failed\n");

		ret = read_yuv420_file(context->gdc_src_pic, (char *)(src_common_buf.virt_addr),
				(char *)(src_common_buf.virt_addr + size), size);
		if (ret < 0)
			vio_gtest_err("read_yuv420_file buffer failed\n");

		outbufferY = dst_common_buf.virt_addr;
		outbufferUv = dst_common_buf.virt_addr + size;

		hb_mem_flush_buf_with_vaddr((uint64_t)src_common_buf.virt_addr, src_common_buf.size);
		hb_mem_flush_buf_with_vaddr((uint64_t)dst_common_buf.virt_addr, dst_common_buf.size);

	}

	if (gdc_handle > 0) {
		for (loop = 0; loop < context->loop_cnt; loop++)
			gdcProcessImage(gdc_handle, src_common_buf.virt_addr, src_common_buf.virt_addr + size, outbufferY, outbufferUv, &gdc_config);

		hb_mem_invalidate_buf_with_vaddr((uint64_t)dst_common_buf.virt_addr, dst_common_buf.size);
		usleep(TEST_SLEEP_TIME);
		snprintf(fb_src_file, sizeof(fb_src_file), "gdc_fb_src_%ldx%ld.yuv", (uint64_t)gdc_config.input_width , (uint64_t)gdc_config.input_height);
		dumpToFile2plane(fb_src_file, (char *)(dst_common_buf.virt_addr), (char *)(dst_common_buf.virt_addr + size),
			 size, size/2);
		ret = hb_mem_free_buf(config_bin.fd);
		if (ret < 0) {
			vio_gtest_err("gdc config bin free failed\n");
			context->error[context->work_info.pipe_id]++;
		}

		hbn_free_gdc_cfg(cfg_buf);
		if ((vnode_get_mode(gdc_handle) & 1 << BIND_M2M_INPUT) == 0) {
			ret = hb_mem_free_buf(src_common_buf.fd);
			if (ret < 0) {
				vio_gtest_err("gdc src buffer free failed\n");
				context->error[context->work_info.pipe_id]++;
			}
			ret = hb_mem_free_buf(dst_common_buf.fd);
			if (ret < 0) {
				vio_gtest_err("gdc out buffer free failed\n");
				context->error[context->work_info.pipe_id]++;
			}
		}
	}
	vpm_hb_mem_deinit();
	return 0;
}

TEST_F(VpmGdcTest, gdc_ex_graphic_api_process)
{
	vio_gtest_info("------- Test case VpmGdcTest vpf_gdc_test -----\n");
	int32_t ret;
	uint32_t hw_id = 0;
	vpm_test_context TestContext;
	hbn_vnode_handle_t gdc_handle;

	vio_gtest_dbg("Test prepare pipe TestContext.\n");
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.loop_cnt = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;
	TestContext.gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	context_info_check(&TestContext);


	gdc_handle = gdcInit(hw_id);
	vio_gtest_dbg("gdc_handle %ld -------------\n", gdc_handle);

	if (gdc_handle != 0) {
		TestContext.work_info.pipe_id = gdc_handle;
		ret = pthread_create(&TestContext.work_info.thid, NULL, gdc_feedback_ex_graphic_buf_thread,
				     (void *)(&TestContext));
		ASSERT_EQ(ret, 0);
	}

	pthread_join(TestContext.work_info.thid, NULL);
	vio_gtest_dbg("hw_id %d Test gdc work thread %lu---join done.\n", hw_id, TestContext.work_info.thid);
	EXPECT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);

	ASSERT_EQ(gdcDeinit(gdc_handle), 0);
	vio_gtest_dbg("gdcDeinit done hw_id %d.\n", hw_id);
	sleep(1);
}

TEST_F(VpmGdcTest, gdc_ex_common_api_process)
{
	vio_gtest_info("------- Test case VpmGdcTest vpf_gdc_test -----\n");
	int32_t ret;
	uint32_t hw_id = 0;
	vpm_test_context TestContext;
	hbn_vnode_handle_t gdc_handle;

	vio_gtest_dbg("Test prepare pipe TestContext.\n");
	memset(&TestContext, 0x0, sizeof(vpm_test_context));
	TestContext.run_time = 10;
	TestContext.loop_cnt = 10;
	TestContext.need_dump = 0;
	TestContext.need_gdc_process = -1;
	TestContext.need_pym_process = 0;
	TestContext.work_info.data_type = HB_VIO_PYM_DATA_V3;
	TestContext.work_info.running = 1;
	TestContext.gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
	context_info_check(&TestContext);


	gdc_handle = gdcInit(hw_id);
	vio_gtest_dbg("gdc_handle %ld -------------\n", gdc_handle);

	if (gdc_handle != 0) {
		TestContext.work_info.pipe_id = gdc_handle;
		ret = pthread_create(&TestContext.work_info.thid, NULL, gdc_feedback_ex_common_buf_thread,
				     (void *)(&TestContext));
		ASSERT_EQ(ret, 0);
	}

	pthread_join(TestContext.work_info.thid, NULL);
	vio_gtest_dbg("hw_id %d Test gdc work thread %lu---join done.\n", hw_id, TestContext.work_info.thid);
	EXPECT_EQ(TestContext.error[TestContext.work_info.data_type], (uint32_t)0);

	ASSERT_EQ(gdcDeinit(gdc_handle), 0);
	vio_gtest_dbg("gdcDeinit done hw_id %d.\n", hw_id);
	sleep(1);
}

#if 0


TEST_F(VpmGdcTest, vpf_codec_test)
{
	vio_gtest_info("------- Test case VpmPymTest vpf_codec_test -----\n");
	uint32_t pipe_id = m_pipeid;
	int32_t ret;
	int32_t i;

	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX];
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX];

	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 10;
		TestContext[i].need_dump = 0;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = pipe_id;
		TestContext[i].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[i].work_info.running = 1;
		TestContext[i].gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
		context_info_check(&TestContext[i]);
	}

	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);
	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] != 0) {
			TestContext[i].work_info.pipe_id = vflow_fd[i];
			ret = pthread_create(&TestContext[i].work_info.thid,
								NULL,
								codec_vnode_feedback_thread,
								(void *)(&TestContext[i]));
			ASSERT_EQ(ret, 0);
		}
	}
	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0)
			continue;
		pthread_join(TestContext[i].work_info.thid, NULL);
		vio_gtest_info("pipe(%d)Test pym work thread %lu---join done.\n",
		i,
		TestContext[i].work_info.thid);
		EXPECT_EQ(TestContext[i].error[TestContext[i].work_info.data_type], (uint32_t)0);
	}

	sleep(1);
}

void *gdc_bind_codec_vnode_feedback_thread(void *arg)
{
	int32_t ret;
	int32_t vnode_fd;
	int32_t venc_fd;
	int32_t i;
	int32_t channel_idx;
	int32_t vflow_fd;
	hbn_vnode_image_t src_img = {0};
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	hb_mem_common_buf_t config_bin;
	gdc_settings_t gdc_setting;
	media_codec_context_t* media_context;
    mc_video_codec_enc_params_t *params;
	FILE *fout;

	vpm_test_context *context = (vpm_test_context *) arg;
	work_info_t *info = &context->work_info;
	vflow_fd = info->pipe_id;

	printf("pipe(%u)Test(%s)pym feedback worker_thread Ready !\n",
		info->pipe_id, buf_name[info->data_type]);

	gdc_cfg_bin_gen(context->gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
	alloc_com_buffer(&config_bin, config_size, 1);
	memcpy(config_bin.virt_addr, cfg_buf, config_size);
	hb_mem_flush_buf_with_vaddr((uint64_t)config_bin.virt_addr, config_size);

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd, HB_GDC, 0);
	if (vnode_fd == 0)
		return NULL;

	venc_fd = hbn_vflow_get_vnode_handle(vflow_fd, HB_CODEC, 0);
	if (venc_fd == 0)
		return NULL;

	hbn_vflow_start(vflow_fd);

	hbn_vnode_get_attr(vnode_fd, &gdc_setting);
	gdc_setting.gdc_config.config_addr = config_bin.phys_addr;
	gdc_setting.gdc_config.config_size = config_bin.size;
	gdc_setting.binary_ion_id = config_bin.share_id;
	gdc_setting.binary_offset = config_bin.offset;
	hbn_vnode_set_attr_ex(vnode_fd, &gdc_setting);

	printf("wxh: %dx%d\n", gdc_setting.gdc_config.input_width, gdc_setting.gdc_config.input_height);
	alloc_graphic_buffer(&src_img, gdc_setting.gdc_config.input_stride, gdc_setting.gdc_config.input_height, 1,
			     MEM_PIX_FMT_NV12);
	read_yuv420_file(context->gdc_src_pic,
				(char *)(src_img.buffer.virt_addr[0]),
				(char *)(src_img.buffer.virt_addr[1]),
				src_img.buffer.size[0]);

	hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[1], src_img.buffer.size[1]);

	/////codec init
	media_context = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
    memset(media_context, 0x00, sizeof(media_codec_context_t));
    media_context->codec_id = MEDIA_CODEC_ID_H265;
    media_context->encoder = 1; //HB_TRUE;
    params = &(media_context->video_enc_params);
    params->enable_user_pts = 1;
    params->width = gdc_setting.gdc_config.input_width;
    params->height = gdc_setting.gdc_config.input_height;
    params->pix_fmt = MC_PIXEL_FORMAT_NV12;
    params->frame_buf_count = 5;
    params->external_frame_buf = 1;
    params->bitstream_buf_count = 5;
    params->bitstream_buf_size = 8192*1024;
    params->rc_params.mode = MC_AV_RC_MODE_H265CBR;

	printf("11 %dx%d\n", params->width, params->height);

	if (params->h265_enc_config.lossless_mode == 1) {
		params->rc_params.mode = MC_AV_RC_MODE_H265VBR;
		ret = hb_mm_mc_get_rate_control_config(media_context, &params->rc_params);
		params->rc_params.h265_vbr_params.intra_period = 30;
		params->rc_params.h265_vbr_params.frame_rate = 30;
		params->rc_params.h265_vbr_params.intra_qp = 20;
		params->rc_params.h265_vbr_params.qp_map_enable = 0;
		params->gop_params.decoding_refresh_type = 2;
		params->gop_params.gop_preset_idx = 2;
	} else {
		params->rc_params.mode = MC_AV_RC_MODE_H265CBR;
		ret = hb_mm_mc_get_rate_control_config(media_context, &params->rc_params);
		if (!ret) {
			params->rc_params.h265_cbr_params.bit_rate = 5000;
			params->rc_params.h265_cbr_params.frame_rate = 30;
			params->rc_params.h265_cbr_params.intra_period = 30;
			params->gop_params.decoding_refresh_type = 2;
			params->gop_params.gop_preset_idx = 2;
			params->mir_direction = MC_DIRECTION_NONE;
			params->frame_cropping_flag = 0;
		}
	}

	if (media_context->codec_id == MEDIA_CODEC_ID_H264 || media_context->codec_id == MEDIA_CODEC_ID_H265) { 
        params->gop_params.decoding_refresh_type = 2;
        params->gop_params.gop_preset_idx = 2;
        params->rot_degree = MC_CCW_0;
        params->mir_direction = MC_DIRECTION_NONE;
        params->frame_cropping_flag = 0;
        // params->crop_rect.x_pos = 0;
        // params->crop_rect.y_pos = 0;
        // params->crop_rect.width = 1918;
        // params->crop_rect.height = 1080;
    } else if (media_context->codec_id == MEDIA_CODEC_ID_JPEG) {
        params->jpeg_enc_config.quality_factor = 90;
        params->frame_cropping_flag = 0;
        // params->crop_rect.x_pos = 0;
        // params->crop_rect.y_pos = 0;
        // params->crop_rect.width = width;
        // params->crop_rect.height = 1072;
        params->mjpeg_enc_config.restart_interval = 0; // width/16;
    }

	
	// printf("%dx%d\n", media_context->video_enc_params.width, media_context->video_enc_params.height);
    ret = hb_mm_mc_initialize(media_context);
    if (ret != 0) {
        printf("hb_mm_mc_initialize failed, ret: %x\n", ret);
        return NULL;
    }

	ret = hbn_get_codec_channel_idx(venc_fd, media_context->encoder, &channel_idx);
	if (ret != 0) {
        printf("hbn_get_codec_channel_idx failed, ret: %x\n", ret);
        return NULL;
    }
	printf("channel_idx: %d\n", channel_idx);
	ret = hb_mm_mc_vpf_init(media_context, channel_idx);
	if (ret != 0) {
        printf("hb_mm_mc_vpf_init failed, ret: %x\n", ret);
        return NULL;
    }

	ret = hb_mm_mc_configure(media_context);
    if (ret != 0) {
        printf("hb_mm_mc_configure failed, ret: %x\n", ret);
        return NULL;
    }

    mc_av_codec_startup_params_t startup_params;
    startup_params.video_enc_startup_params.receive_frame_number = 0;
    ret = hb_mm_mc_start(media_context, &startup_params);
    if (ret != 0) {
        printf("hb_mm_mc_start failed, ret: %x\n", ret);
        return NULL;
    }
	fout = fopen("/map/test_vpf.h265", "wb");

	// system("cat /sys/kernel/debug/ion/heaps/cma_reserved");
	// system("cat /sys/kernel/debug/ion/heaps/ion_cma");
	// system("cat /sys/kernel/debug/ion/heaps/carvout");

	//while (info->running) {
		for (i = 0; i < context->loop_cnt; i++) {
			media_codec_buffer_t outputBuffer;
			media_codec_output_buffer_info_t info;

			hbn_vnode_sendframe(vnode_fd, 0, &src_img);
			// ret = test_codec_dqbuf(codec_src_fd, &out_img.info);
			// if (ret == 0) {
			// 	test_codec_qbuf(codec_src_fd, &out_img.info);
			// }

			memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
			memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
			ret = hb_mm_mc_dequeue_output_buffer(media_context, &outputBuffer, &info, 3000);
			if (ret == 0) {
				if (fout) {
					printf("fwrite %d\n", outputBuffer.vstream_buf.size);
					fwrite(outputBuffer.vstream_buf.vir_ptr,
						outputBuffer.vstream_buf.size, 1, fout);
				}
				
				ret = hb_mm_mc_queue_output_buffer(media_context, &outputBuffer, 100);
			}

		}
		usleep(TEST_SLEEP_TIME);
	//}
	fclose(fout);
	hb_mm_mc_stop(media_context);
	hb_mm_mc_release(media_context);

	hbn_vflow_stop(vflow_fd);
	hbn_vflow_destroy(vflow_fd);
	hb_mem_free_buf(src_img.buffer.fd[0]);
	hb_mem_free_buf(config_bin.fd);
	vpm_hb_mem_deinit();

	vio_gtest_info("pipe(%u)Test(%s)pym feedback worker thread quit %d %d!\n",
		info->pipe_id, buf_name[info->data_type], src_img.buffer.fd[0], src_img.buffer.fd[1]);

	return NULL;
}

TEST_F(VpmGdcTest, vpf_gdc_bind_codec_test)
{
	vio_gtest_info("------- Test case VpmPymTest vpf_gdc_bind_codec_test -----\n");
	uint32_t pipe_id = m_pipeid;
	int32_t ret;
	int32_t i;
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX];
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX];

	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 10;
		TestContext[i].need_dump = 0;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = pipe_id;
		TestContext[i].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[i].work_info.running = 1;
		TestContext[i].gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
		context_info_check(&TestContext[i]);
	}

	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);
	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		printf("vflow_fd[%d]: %ld\n", i, vflow_fd[i]);
		if (vflow_fd[i] != 0) {
			TestContext[i].work_info.pipe_id = vflow_fd[i];
			ret = pthread_create(&TestContext[i].work_info.thid,
								NULL,
								gdc_bind_codec_vnode_feedback_thread,
								(void *)(&TestContext[i]));
			ASSERT_EQ(ret, 0);
		}
	}
	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0)
			continue;
		pthread_join(TestContext[i].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n",
		i,
		TestContext[i].work_info.thid);
		EXPECT_EQ(TestContext[i].error[TestContext[i].work_info.data_type], (uint32_t)0);
	}

	sleep(1);
}

#define SET_BYTE(_p, _b) *_p++ = (unsigned char)_b;

#define SET_BUFFER(_p, _buf, _len) \
	memcpy(_p, _buf, _len);    \
	(_p) += (_len);

static int build_dec_seq_header(uint8_t *        pbHeader,
    const media_codec_id_t codStd, const AVStream* st, int* sizelength)
{
    AVCodecParameters* avc = st->codecpar;

    uint8_t* pbMetaData = avc->extradata;
    int nMetaData = avc->extradata_size;
    uint8_t* p =    pbMetaData;
    uint8_t *a =    p + 4 - ((long) p & 3);
    uint8_t* t =    pbHeader;
    int         size;
    int         sps, pps, i, nal;

    size = 0;
    *sizelength = 4; // default size length(in bytes) = 4
    if (codStd == MEDIA_CODEC_ID_H264) {
        if (nMetaData > 1 && pbMetaData && pbMetaData[0] == 0x01) {
            // check mov/mo4 file format stream
            p += 4;
            *sizelength = (*p++ & 0x3) + 1;
            sps = (*p & 0x1f); // Number of sps
            p++;
            for (i = 0; i < sps; i++) {
                nal = (*p << 8) + *(p + 1) + 2;
                SET_BYTE(t, 0x00);
                SET_BYTE(t, 0x00);
                SET_BYTE(t, 0x00);
                SET_BYTE(t, 0x01);
                SET_BUFFER(t, p+2, nal-2);
                p += nal;
                size += (nal - 2 + 4); // 4 => length of start code to be inserted
            }

            pps = *(p++); // number of pps
            for (i = 0; i < pps; i++)
            {
                nal = (*p << 8) + *(p + 1) + 2;
                SET_BYTE(t, 0x00);
                SET_BYTE(t, 0x00);
                SET_BYTE(t, 0x00);
                SET_BYTE(t, 0x01);
                SET_BUFFER(t, p+2, nal-2);
                p += nal;
                size += (nal - 2 + 4); // 4 => length of start code to be inserted
            }
        }
        else if(nMetaData > 3) {
            size = -1;// return to meaning of invalid stream data;
            for (; p < a; p++) {
                if (p[0] == 0 && p[1] == 0 && p[2] == 1)  {
                    // find startcode
                    size = avc->extradata_size;
                    if (pbMetaData && 0x00 == pbMetaData[size-1]) {
                        size-=1;
                    }
                    if (!pbHeader || !pbMetaData)
                        return 0;
                    SET_BUFFER(pbHeader, pbMetaData, size);
                    break;
                }
            }
        }
    } else if (codStd == MEDIA_CODEC_ID_H265) {
        if (nMetaData > 1 && pbMetaData && pbMetaData[0] == 0x01) {
            static const int8_t nalu_header[4] = { 0, 0, 0, 1 };
            int numOfArrays = 0;
            uint16_t numNalus = 0;
            uint16_t nalUnitLength = 0;
            uint32_t offset = 0;

            p += 21;
            *sizelength = (*p++ & 0x3) + 1;
            numOfArrays = *p++;

            while(numOfArrays--) {
                p++;   // NAL type
                numNalus = (*p << 8) + *(p + 1);
                p+=2;
                for(i = 0;i < numNalus;i++)
                {
                    nalUnitLength = (*p << 8) + *(p + 1);
                    p+=2;
                    //if(i == 0)
                    {
                        memcpy(pbHeader + offset, nalu_header, 4);
                        offset += 4;
                        memcpy(pbHeader + offset, p, nalUnitLength);
                        offset += nalUnitLength;
                    }
                    p += nalUnitLength;
                }
            }

            size = offset;
        } else if(nMetaData > 3) {
            size = -1;// return to meaning of invalid stream data;

            for (; p < a; p++)
            {
                if (p[0] == 0 && p[1] == 0 && p[2] == 1) // find startcode
                {
                    size = avc->extradata_size;
                    if (!pbHeader || !pbMetaData)
                        return 0;
                    SET_BUFFER(pbHeader, pbMetaData, size);
                    break;
                }
            }
        }
    } else {
        SET_BUFFER(pbHeader, pbMetaData, nMetaData);
        size = nMetaData;
    }

    return size;
}

void *send_stream(void *arg)
{
    int ret;
    AVFormatContext *avContext = NULL;
    AVPacket avpacket = {0};
    int videoIndex;
    uint8_t *seqHeader = NULL;
    int seqHeaderSize = 0;
    // uint8_t *picHeader = NULL;
    // int picHeaderSize;
    int firstPacket = 0;
    int eos = 0;
    // int bufSize = 0;
    // int count = 0;
    // int mmz_index = 0;
    int error = 0;
    unsigned long long pts = 0;
    AVDictionary *option = 0;
   	media_codec_context_t* context = (media_codec_context_t*)arg;

    av_dict_set(&option, "stimeout", "3000000", 0); 
    av_dict_set(&option, "bufsize", "1024000", 0);
    av_dict_set(&option, "rtsp_transport", "tcp", 0);
	ret = avformat_open_input(&avContext, "./res/total.h265", 0, &option);
	if (ret != 0) {
		printf("avformat_open_input: %d, retry\n", ret);
		return NULL;
	}
    ret = avformat_find_stream_info(avContext, 0);
    videoIndex = av_find_best_stream(avContext, AVMEDIA_TYPE_VIDEO, -1, -1, NULL, 0);
    av_init_packet(&avpacket);

    while (1) {
        media_codec_buffer_t inputBuffer;
        memset(&inputBuffer, 0x00, sizeof(media_codec_buffer_t));

        ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);
        if (ret != 0) {
            printf("hb_mm_mc_dequeue_input_buffer failed %x\n", ret);
            break;
        }
        inputBuffer.vstream_buf.pts = pts;
        printf("pts: %lld\n", pts);
        pts++;
        if (!avpacket.size) {
            error = av_read_frame(avContext, &avpacket);
        }
        if (error < 0) {
            inputBuffer.vstream_buf.stream_end = 1;
            inputBuffer.vstream_buf.size = 0;
            // break;
        } else {
            seqHeaderSize = 0;
            if (firstPacket) {
                AVCodecParameters* codec;
                int retSize = 0;
                codec = avContext->streams[videoIndex]->codecpar;
                seqHeader = (uint8_t*)malloc(codec->extradata_size + 1024);
                if (seqHeader == NULL) {
                    printf("Failed to mallock seqHeader\n");
                    error = eos = 1;
                    break;
                }
                memset((void*)seqHeader, 0x00, codec->extradata_size + 1024);

                seqHeaderSize = build_dec_seq_header(seqHeader,
                    context->codec_id,
                    avContext->streams[videoIndex], &retSize);
                if (seqHeaderSize < 0) {
                    printf("Failed to build seqHeader\n");
                    error = eos = 1;
                    break;
                }
                firstPacket = 0;
            }
            
            if ((avpacket.size <= (int)inputBuffer.vstream_buf.size)
                && (seqHeaderSize <= (int)inputBuffer.vstream_buf.size)) {
                int bufSize = 0;
                if (seqHeaderSize) {
                    memcpy((char*)inputBuffer.vstream_buf.vir_ptr,
                        seqHeader, seqHeaderSize);
                    bufSize = seqHeaderSize;
                } else {
                    memcpy((char*)inputBuffer.vstream_buf.vir_ptr,
                        avpacket.data, avpacket.size);
                    bufSize = avpacket.size;
                    av_packet_unref(&avpacket);
                    avpacket.size = 0;
                }
                inputBuffer.vstream_buf.size = bufSize;
            } else {
                printf("The stream buffer is too small!\n");
                error = eos = 1;
                break;
            }

            if (seqHeader) {
                free(seqHeader);
                seqHeader = NULL;
            }
        }
        printf("send stream: %d\n", inputBuffer.vstream_buf.size);
        ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
        if (ret != 0) {
            printf("hb_mm_mc_queue_input_buffer failed %x\n", ret);
            break;
        }
        if (inputBuffer.vstream_buf.stream_end)
            break;
    }

    if (avContext)
        avformat_close_input(&avContext);
    if (seqHeader) {
        free(seqHeader);
        seqHeader = NULL;
    }

	return NULL;
}

void *codec_bind_gdc_vnode_feedback_thread(void *arg)
{
	int32_t ret;
	int32_t vnode_fd;
	int32_t i;
	int32_t vflow_fd;
	int32_t channel_idx = 0;
	int32_t vdec_fd;

	// hobot_vnode_image_t src_img = {0};
	hbn_vnode_image_t out_img;
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	hb_mem_common_buf_t config_bin;
	gdc_settings_t gdc_setting;
	media_codec_context_t* media_context;
    mc_video_codec_dec_params_t *params;
	pthread_t thread_id;

	vpm_test_context *context = (vpm_test_context *) arg;
	work_info_t *info = &context->work_info;
	vflow_fd = info->pipe_id;

	gdc_cfg_bin_gen(context->gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
	alloc_com_buffer(&config_bin, config_size, 1);
	memcpy(config_bin.virt_addr, cfg_buf, config_size);
	hb_mem_flush_buf_with_vaddr((uint64_t)config_bin.virt_addr, config_size);

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd, HB_GDC, 0);
	if (vnode_fd == 0)
		return NULL;

	vdec_fd = hbn_vflow_get_vnode_handle(vflow_fd, HB_CODEC, 0);
	if (vdec_fd == 0)
		return NULL;

	hbn_vflow_start(vflow_fd);

	hbn_vnode_get_attr(vnode_fd, &gdc_setting);
	gdc_setting.gdc_config.config_addr = config_bin.phys_addr;
	gdc_setting.gdc_config.config_size = config_bin.size;
	gdc_setting.binary_ion_id = config_bin.share_id;
	gdc_setting.binary_offset = config_bin.offset;
	hbn_vnode_set_attr_ex(vnode_fd, &gdc_setting);

	// size = gdc_setting.gdc_config.input_stride * gdc_setting.gdc_config.input_height;
	// alloc_graphic_buffer(&src_img, gdc_setting.gdc_config.input_stride, gdc_setting.gdc_config.input_height, 1,
	// 		     MEM_PIX_FMT_NV12);
	// read_yuv420_file(context->gdc_src_pic,
	// 			(char *)(src_img.buffer.virt_addr[0]),
	// 			(char *)(src_img.buffer.virt_addr[1]),
	// 			src_img.buffer.size[0]);

	// hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[0], src_img.buffer.size[0]);
	// hb_mem_flush_buf_with_vaddr((uint64_t)src_img.buffer.virt_addr[1], src_img.buffer.size[1]);

	// codec_cap_fd = open("/dev/codec0_cap", O_RDWR);
	// if (codec_cap_fd < 0)
	// 	printf("node /dev/codec0_cap open failed.\n");
	// int32_t flow_id = 0;
	// test_codec_bind(codec_cap_fd, &flow_id);

	media_context = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
    memset(media_context, 0x00, sizeof(media_codec_context_t));
    media_context->codec_id = MEDIA_CODEC_ID_H265;
    media_context->encoder = 0;
    params = &(media_context->video_dec_params);
    params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE; // MC_FEEDING_MODE_FRAME_SIZE;
    params->pix_fmt = MC_PIXEL_FORMAT_NV12;
    params->bitstream_buf_count = 10;
    params->frame_buf_count = 10;
    params->bitstream_buf_size = ((1920 * 1080 * 3 / 2) + 0x3FF) & (~0x3FF);
    params->external_bitstream_buf = 0;
    if (media_context->codec_id == MEDIA_CODEC_ID_H264) {
        params->h264_dec_config.bandwidth_Opt = 1;
        params->h264_dec_config.reorder_enable = 0;
        params->h264_dec_config.skip_mode = 0;
    } else if (media_context->codec_id == MEDIA_CODEC_ID_H265) {
        params->h265_dec_config.bandwidth_Opt = 1;
        params->h265_dec_config.reorder_enable = 0;
        params->h265_dec_config.skip_mode = 0;
        params->h265_dec_config.cra_as_bla = 0;
        params->h265_dec_config.dec_temporal_id_mode = 0;
        params->h265_dec_config.target_dec_temporal_id_plus1 = 0;
    } else {
        params->mjpeg_dec_config.rot_degree = MC_CCW_0;
        params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
        params->mjpeg_dec_config.frame_crop_enable = 0;
    }

    ret = hb_mm_mc_initialize(media_context);
    if (ret != 0) {
        printf("hb_mm_mc_initialize failed, ret: %x\n", ret);
        return NULL;
    }

	ret = hbn_get_codec_channel_idx(vdec_fd, media_context->encoder, &channel_idx);
	if (ret != 0) {
        printf("hbn_get_codec_channel_idx failed, ret: %x\n", ret);
        return NULL;
    }

	ret = hb_mm_mc_vpf_init(media_context, channel_idx);
	if (ret != 0) {
        printf("hb_mm_mc_vpf_init failed, ret: %x\n", ret);
        return NULL;
    }

    ret = hb_mm_mc_configure(media_context);
    if (ret != 0) {
        printf("hb_mm_mc_configure failed, ret: %x\n", ret);
        return NULL;
    }
    mc_av_codec_startup_params_t startup_params;
    startup_params.video_enc_startup_params.receive_frame_number = 0;
    ret = hb_mm_mc_start(media_context, &startup_params);
    if (ret != 0) {
        printf("hb_mm_mc_start failed, ret: %x\n", ret);
        return NULL;
    }

	pthread_create(&thread_id, NULL, send_stream, media_context);

	//while (info->running) {
		for (i = 0; i < context->loop_cnt; i++) {
			// test_codec_qbuf(codec_cap_fd, &src_img.info);
			hbn_vnode_getframe(vnode_fd, 0, 1000, &out_img);
			if (i == 0) {
				char name[128];
				snprintf(name, 128, "gdc%03d_1080p.yuv", i);
				dumpToFile2plane(name,
				(char *)(out_img.buffer.virt_addr[0]),
				(char *)(out_img.buffer.virt_addr[1]),
				out_img.buffer.size[0],
				out_img.buffer.size[1]);
			}
			hbn_vnode_releaseframe(vnode_fd, 0, &out_img);
			// ret = test_codec_dqbuf(codec_cap_fd, &src_img.info);
			
		}
		usleep(TEST_SLEEP_TIME);
	//}

	hb_mm_mc_stop(media_context);
	hb_mm_mc_release(media_context);

	hbn_vflow_stop(vflow_fd);
	hbn_vflow_destroy(vflow_fd);
	// hb_mem_free_buf(src_img.buffer.fd[0]);
	hb_mem_free_buf(config_bin.fd);
	vpm_hb_mem_deinit();

	return NULL;
}

TEST_F(VpmGdcTest, vpf_codec_bind_gdc_test)
{
	vio_gtest_info("------- Test case VpmPymTest vpf_codec_bind_gdc_test -----\n");
	uint32_t pipe_id = m_pipeid;
	int32_t ret;
	int32_t i;
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX];
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX];

	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 10;
		TestContext[i].need_dump = 0;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = pipe_id;
		TestContext[i].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[i].work_info.running = 1;
		TestContext[i].gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
		context_info_check(&TestContext[i]);
	}

	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);
	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		printf("vflow_fd[%d]: %ld\n", i, vflow_fd[i]);
		if (vflow_fd[i] != 0) {
			TestContext[i].work_info.pipe_id = vflow_fd[i];
			ret = pthread_create(&TestContext[i].work_info.thid,
								NULL,
								codec_bind_gdc_vnode_feedback_thread,
								(void *)(&TestContext[i]));
			ASSERT_EQ(ret, 0);
		}
	}
	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0)
			continue;
		pthread_join(TestContext[i].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n",
		i,
		TestContext[i].work_info.thid);
		EXPECT_EQ(TestContext[i].error[TestContext[i].work_info.data_type], (uint32_t)0);
	}

	sleep(1);
}

void *codec_bind_gdc_bind_codec_vnode_feedback_thread(void *arg)
{
	int32_t ret;
	int32_t vnode_fd;
	int32_t i;
	int32_t vflow_fd;
	// hobot_vnode_image_t src_img = {0};
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0;
	hb_mem_common_buf_t config_bin;
	gdc_settings_t gdc_setting;
	media_codec_context_t* media_context;
    mc_video_codec_dec_params_t *params;
	media_codec_context_t* media_context_enc;
    mc_video_codec_enc_params_t *params_enc;
	pthread_t thread_id;
	int32_t channel_idx = 0;
	int32_t vdec_fd, venc_fd;

	vpm_test_context *context = (vpm_test_context *) arg;
	work_info_t *info = &context->work_info;
	vflow_fd = info->pipe_id;

	gdc_cfg_bin_gen(context->gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
	alloc_com_buffer(&config_bin, config_size, 1);
	memcpy(config_bin.virt_addr, cfg_buf, config_size);
	hb_mem_flush_buf_with_vaddr((uint64_t)config_bin.virt_addr, config_size);

	vnode_fd = hbn_vflow_get_vnode_handle(vflow_fd, HB_GDC, 0);
	if (vnode_fd == 0)
		return NULL;

	vdec_fd = hbn_vflow_get_vnode_handle(vflow_fd, HB_CODEC, 0);
	if (vdec_fd == 0)
		return NULL;

	venc_fd = hbn_vflow_get_vnode_handle(vflow_fd, HB_CODEC, 1);
	if (venc_fd == 0)
		return NULL;

	hbn_vflow_start(vflow_fd);

	hbn_vnode_get_attr(vnode_fd, &gdc_setting);
	gdc_setting.gdc_config.config_addr = config_bin.phys_addr;
	gdc_setting.gdc_config.config_size = config_bin.size;
	hbn_vnode_set_attr_ex(vnode_fd, &gdc_setting);

	// vdec init
	media_context = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
    memset(media_context, 0x00, sizeof(media_codec_context_t));
    media_context->codec_id = MEDIA_CODEC_ID_H265;
    media_context->encoder = 0;
    params = &(media_context->video_dec_params);
    params->feed_mode = MC_FEEDING_MODE_STREAM_SIZE; // MC_FEEDING_MODE_FRAME_SIZE;
    params->pix_fmt = MC_PIXEL_FORMAT_NV12;
    params->bitstream_buf_count = 10;
    params->frame_buf_count = 10;
    params->bitstream_buf_size = ((1920 * 1080 * 3 / 2) + 0x3FF) & (~0x3FF);
    params->external_bitstream_buf = 0;
    if (media_context->codec_id == MEDIA_CODEC_ID_H264) {
        params->h264_dec_config.bandwidth_Opt = 1;
        params->h264_dec_config.reorder_enable = 0;
        params->h264_dec_config.skip_mode = 0;
    } else if (media_context->codec_id == MEDIA_CODEC_ID_H265) {
        params->h265_dec_config.bandwidth_Opt = 1;
        params->h265_dec_config.reorder_enable = 0;
        params->h265_dec_config.skip_mode = 0;
        params->h265_dec_config.cra_as_bla = 0;
        params->h265_dec_config.dec_temporal_id_mode = 0;
        params->h265_dec_config.target_dec_temporal_id_plus1 = 0;
    } else {
        params->mjpeg_dec_config.rot_degree = MC_CCW_0;
        params->mjpeg_dec_config.mir_direction = MC_DIRECTION_NONE;
        params->mjpeg_dec_config.frame_crop_enable = 0;
    }

    ret = hb_mm_mc_initialize(media_context);
    if (ret != 0) {
        printf("hb_mm_mc_initialize failed, ret: %x\n", ret);
        return NULL;
    }

	ret = hbn_get_codec_channel_idx(vdec_fd, media_context->encoder, &channel_idx);
	if (ret != 0) {
        printf("hbn_get_codec_channel_idx failed, ret: %x\n", ret);
        return NULL;
    }

	ret = hb_mm_mc_vpf_init(media_context, channel_idx);
	if (ret != 0) {
        printf("hb_mm_mc_vpf_init failed, ret: %x\n", ret);
        return NULL;
    }

    ret = hb_mm_mc_configure(media_context);
    if (ret != 0) {
        printf("hb_mm_mc_configure failed, ret: %x\n", ret);
        return NULL;
    }
    mc_av_codec_startup_params_t startup_params;
    startup_params.video_enc_startup_params.receive_frame_number = 0;
    ret = hb_mm_mc_start(media_context, &startup_params);
    if (ret != 0) {
        printf("hb_mm_mc_start failed, ret: %x\n", ret);
        return NULL;
    }

	//
	/////venc init
	media_context_enc = (media_codec_context_t*)malloc(sizeof(media_codec_context_t));
    memset(media_context_enc, 0x00, sizeof(media_codec_context_t));
    media_context_enc->codec_id = MEDIA_CODEC_ID_H265;
    media_context_enc->encoder = 1; //HB_TRUE;
    params_enc = &(media_context_enc->video_enc_params);
    params_enc->enable_user_pts = 1;
    params_enc->width = gdc_setting.gdc_config.input_width;
    params_enc->height = gdc_setting.gdc_config.input_height;
    params_enc->pix_fmt = MC_PIXEL_FORMAT_NV12;
    params_enc->frame_buf_count = 5;
    params_enc->external_frame_buf = 1;
    params_enc->bitstream_buf_count = 5;
    params_enc->bitstream_buf_size = 8192*1024;
    params_enc->rc_params.mode = MC_AV_RC_MODE_H265CBR;

	if (params_enc->h265_enc_config.lossless_mode == 1) {
		params_enc->rc_params.mode = MC_AV_RC_MODE_H265VBR;
		ret = hb_mm_mc_get_rate_control_config(media_context_enc, &params_enc->rc_params);
		params_enc->rc_params.h265_vbr_params.intra_period = 30;
		params_enc->rc_params.h265_vbr_params.frame_rate = 30;
		params_enc->rc_params.h265_vbr_params.intra_qp = 20;
		params_enc->rc_params.h265_vbr_params.qp_map_enable = 0;
		params_enc->gop_params.decoding_refresh_type = 2;
		params_enc->gop_params.gop_preset_idx = 2;
	} else {
		params_enc->rc_params.mode = MC_AV_RC_MODE_H265CBR;
		ret = hb_mm_mc_get_rate_control_config(media_context_enc, &params_enc->rc_params);
		if (!ret) {
			params_enc->rc_params.h265_cbr_params.bit_rate = 5000;
			params_enc->rc_params.h265_cbr_params.frame_rate = 30;
			params_enc->rc_params.h265_cbr_params.intra_period = 30;
			params_enc->gop_params.decoding_refresh_type = 2;
			params_enc->gop_params.gop_preset_idx = 2;
			params_enc->mir_direction = MC_DIRECTION_NONE;
			params_enc->frame_cropping_flag = 0;
		}
	}

	if (media_context_enc->codec_id == MEDIA_CODEC_ID_H264 || media_context_enc->codec_id == MEDIA_CODEC_ID_H265) {
        params_enc->gop_params.decoding_refresh_type = 2;
        params_enc->gop_params.gop_preset_idx = 2;
        params_enc->rot_degree = MC_CCW_0;
        params_enc->mir_direction = MC_DIRECTION_NONE;
        params_enc->frame_cropping_flag = 0;
        // params->crop_rect.x_pos = 0;
        // params->crop_rect.y_pos = 0;
        // params->crop_rect.width = 1918;
        // params->crop_rect.height = 1080;
    } else if (media_context_enc->codec_id == MEDIA_CODEC_ID_JPEG) {
        params_enc->jpeg_enc_config.quality_factor = 90;
        params_enc->frame_cropping_flag = 0;
        // params->crop_rect.x_pos = 0;
        // params->crop_rect.y_pos = 0;
        // params->crop_rect.width = width;
        // params->crop_rect.height = 1072;
        params_enc->mjpeg_enc_config.restart_interval = 0; // width/16;
    }

    ret = hb_mm_mc_initialize(media_context_enc);
    if (ret != 0) {
        printf("hb_mm_mc_initialize failed, ret: %x\n", ret);
        return NULL;
    }

	ret = hbn_get_codec_channel_idx(venc_fd, media_context_enc->encoder, &channel_idx);
	if (ret != 0) {
        printf("hbn_get_codec_channel_idx failed, ret: %x\n", ret);
        return NULL;
    }

	ret = hb_mm_mc_vpf_init(media_context_enc, channel_idx);
	if (ret != 0) {
        printf("hb_mm_mc_vpf_init failed, ret: %x\n", ret);
        return NULL;
    }

	ret = hb_mm_mc_configure(media_context_enc);
    if (ret != 0) {
        printf("hb_mm_mc_configure failed, ret: %x\n", ret);
        return NULL;
    }

    mc_av_codec_startup_params_t startup_params_enc;
    startup_params_enc.video_enc_startup_params.receive_frame_number = 0;
    ret = hb_mm_mc_start(media_context_enc, &startup_params_enc);
    if (ret != 0) {
        printf("hb_mm_mc_start failed, ret: %x\n", ret);
        return NULL;
    }
	FILE *fout = fopen("/map/vdec_gdc_venc.h265", "wb");
	pthread_create(&thread_id, NULL, send_stream, media_context);

	//while (info->running) {
		for (i = 0; i < context->loop_cnt; i++) {
			media_codec_buffer_t outputBuffer;
			media_codec_output_buffer_info_t info;

			memset(&outputBuffer, 0x00, sizeof(media_codec_buffer_t));
			memset(&info, 0x00, sizeof(media_codec_output_buffer_info_t));
			ret = hb_mm_mc_dequeue_output_buffer(media_context_enc, &outputBuffer, &info, 3000);
			if (ret == 0) {
				if (fout) {
					printf("fwrite %d\n", outputBuffer.vstream_buf.size);
					fwrite(outputBuffer.vstream_buf.vir_ptr,
						outputBuffer.vstream_buf.size, 1, fout);
				}
				
				ret = hb_mm_mc_queue_output_buffer(media_context_enc, &outputBuffer, 100);
			}

		}
		usleep(TEST_SLEEP_TIME);
	//}
	fclose(fout);
	hb_mm_mc_stop(media_context_enc);
	hb_mm_mc_release(media_context_enc);
	//////////////////////////////////////////
	hb_mm_mc_stop(media_context);
	hb_mm_mc_release(media_context);
	hbn_vflow_stop(vflow_fd);
	hbn_vflow_destroy(vflow_fd);
	// hb_mem_free_buf(src_img.buffer.fd[0]);
	hb_mem_free_buf(config_bin.fd);
	vpm_hb_mem_deinit();

	return NULL;
}

TEST_F(VpmGdcTest, vpf_codec_bind_gdc_bind_codec_test)
{
	vio_gtest_info("------- Test case vpf_codec_bind_gdc_bind_codec_test -----\n");
	uint32_t pipe_id = m_pipeid;
	int32_t ret;
	int32_t i;
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX];
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX];

	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 10;
		TestContext[i].need_dump = 0;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = pipe_id;
		TestContext[i].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[i].work_info.running = 1;
		TestContext[i].gdc_cfg = "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json";
		context_info_check(&TestContext[i]);
	}

	hbn_vflow_create_cfg(vio_cfg_file, vflow_fd);
	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		printf("vflow_fd[%d]: %ld\n", i, vflow_fd[i]);
		if (vflow_fd[i] != 0) {
			TestContext[i].work_info.pipe_id = vflow_fd[i];
			ret = pthread_create(&TestContext[i].work_info.thid,
								NULL,
								codec_bind_gdc_bind_codec_vnode_feedback_thread,
								(void *)(&TestContext[i]));
			ASSERT_EQ(ret, 0);
		}
	}
	for (i = 0; i < (int32_t)HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0)
			continue;
		pthread_join(TestContext[i].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n",
		i,
		TestContext[i].work_info.thid);
		EXPECT_EQ(TestContext[i].error[TestContext[i].work_info.data_type], (uint32_t)0);
	}

	sleep(1);
}
#endif
