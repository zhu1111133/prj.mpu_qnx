#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>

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
#include "iar_draw.h"
#include "buf_info_convert.h"
#include "bpu_process.h"
#include "frame_info_state_check.h"
#include "hb_mem_mgr.h"
#include "hbn_vpf_interface.h"
#include "hbn_pym_cfg.h"
#include "hbn_isp_cfg.h"
#include "hbn_vin_cfg.h"
#include "hb_camera_interface.h"

#ifdef ENABLE_DISPLAY
#include "idu_interface.h"
#endif

#ifdef ENABLE_HBPLAYER
#include "hb_tool_server.h"
tool_event_t *vpf_scenario_event;
#endif
#define vio_test_pr_fmt(fmt) "[VIO TEST PYM TC]:[%s][%d]" fmt, __func__, __LINE__
#define STH_INDEX 5
#define YNR_INDEX 4
#define VIN_INDEX 3
#define ISP_INDEX 2
#define GDC_INDEX 1
#define PYM_INDEX 0

using namespace ::testing;

class VpfTest : public testing::Test {
    protected:
	virtual void SetUp()
	{
		std::cout << "SetUp VpmPymTest case" << std::endl;
		pthread_mutex_init(&pym_lock, NULL);
		dp_worker_init();
		m_pipeid = 0;
#ifdef ENABLE_HBPLAYER
		vpf_scenario_event = hb_tool_start_transfer(0);
		hb_tool_event_setcb(vpf_scenario_event, NULL, NULL, NULL, NULL, NULL);
#endif
		vpm_frame_check_init();
	}

	virtual void TearDown()
	{
		std::cout << "TearDown VpmPymTest case" << std::endl;
		pthread_mutex_destroy(&pym_lock);
		dp_worker_deinit();
#ifdef ENABLE_HBPLAYER
		hb_tool_stop_transfer(vpf_scenario_event);
#endif
	}

    public:
	uint32_t m_pipeid;
	pthread_mutex_t pym_lock;
};

void dump_vnode_image_group(uint32_t pipe_id, uint32_t id, uint32_t index,
	hbn_vnode_image_group_t *out_img_group)
{
	char file_name[MAX_VIO_FILE_NAME];
	int size;
	int i;

	for (i = 0; i < HBN_LAYER_MAXIMUM; i++) {
		if ((out_img_group->buf_group.bit_map & (1 << i)) == 0)
			continue;
		hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img_group->buf_group.graph_group[i].virt_addr[0],
						 out_img_group->buf_group.graph_group[i].size[0]);
		hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img_group->buf_group.graph_group[i].virt_addr[1],
						 out_img_group->buf_group.graph_group[i].size[1]);

		snprintf(file_name, sizeof(file_name), "s%u_pym_n%d_ds%d_%dx%d_f%u.yuv", pipe_id, index, i,
			 out_img_group->buf_group.graph_group[i].stride, out_img_group->buf_group.graph_group[i].vstride,
			 out_img_group->info.frame_id);

		dumpToFile2plane(file_name, (char *)(out_img_group->buf_group.graph_group[i].virt_addr[0]),
				 (char *)(out_img_group->buf_group.graph_group[i].virt_addr[1]),
				 out_img_group->buf_group.graph_group[i].size[0], out_img_group->buf_group.graph_group[i].size[1]);
	}
	vio_gtest_info("[S%d][N%d] out_img_group bitmap = %d\n", pipe_id, id, out_img_group->buf_group.bit_map);
}

int vpf_gdc_cfg_bin_gen(const char *layout_file, char *config_file, void **cfg_buf, uint64_t *config_size)
{
	int ret = 0;
	window_t *windows = NULL;
	uint32_t wnd_num = 0;
	param_t gdc_param;

	FILE *f = fopen(layout_file, "r");
	if (f == NULL) {
		vio_gtest_err("Can't open transfo para file %s\n", layout_file);
		return -1;
	}

	fseek(f, 0, SEEK_END);
	int32_t json_sz = ftell(f);
	if (json_sz < 0) {
		fclose(f);
		return json_sz;
	}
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

	ret = hbn_gen_gdc_cfg(&gdc_param, windows, wnd_num, cfg_buf, config_size);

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

static void id_convert_name(int id, char *name)
{
	switch (id) {
	case VIN_INDEX:
		sprintf(name, "vin");
		break;
	case ISP_INDEX:
		sprintf(name, "isp0");
		break;
	case YNR_INDEX:
		sprintf(name, "ynr");
		break;
	case PYM_INDEX:
		sprintf(name, "pym");
		break;
	case GDC_INDEX:
		sprintf(name, "gdc");
		break;
	case STH_INDEX:
		sprintf(name, "sth");
		break;
	default:
		vio_gtest_err("wrong group id %d\n", id);
		break;
	}
}
void dump_vnode_image(uint32_t pipe_id, uint32_t id, uint32_t index, hbn_vnode_image_t *out_img)
{
	char file_name[MAX_VIO_FILE_NAME];
	int size;
	char ip_name[64];

	hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img->buffer.virt_addr[0], out_img->buffer.size[0]);
	hb_mem_invalidate_buf_with_vaddr((uint64_t)out_img->buffer.virt_addr[1], out_img->buffer.size[1]);
	id_convert_name(id, ip_name);
	snprintf(file_name, sizeof(file_name), "s%u_%s_n%d_%dx%d_f%u.yuv", pipe_id, ip_name,
		index, out_img->buffer.stride,
		out_img->buffer.vstride, out_img->info.frame_id);
	dumpToFile2plane(file_name, (char *)(out_img->buffer.virt_addr[0]), (char *)(out_img->buffer.virt_addr[1]),
			 out_img->buffer.size[0], out_img->buffer.size[1]);
	vio_gtest_info("[S%d][N%d] %s out_img dump done\n", pipe_id, id, ip_name);
}

static void apply_src_yuv_file(char *src_file, uint32_t width)
{
	if (width == 3840)
		snprintf(src_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/4k.yuv");
	else if (width == 1920)
		snprintf(src_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/1080p.yuv");
	else if (width == 1280)
		snprintf(src_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/720.yuv");
	else
		snprintf(src_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/32*32.yuv");

	vio_gtest_dbg("width %d, src_file %s\n", width, src_file);
}

static void apply_src_raw_file(char *src_file, uint32_t width)
{
	if (width == 3840)
		snprintf(src_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/4k.raw");
	else if (width == 1920)
		snprintf(src_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/1080p.raw");
	else if (width == 1280)
		snprintf(src_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/720p.raw");
	else
		snprintf(src_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/480p.raw");

	vio_gtest_dbg("width %d, src_file %s\n", width, src_file);
}

static void apply_gdc_layout_file(char *src_file, uint32_t width)
{
	if (width == 3840)
		snprintf(src_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/2160p_0_affine.json");
	else if (width == 1920)
		snprintf(src_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/1080p_0_affine.json");
	else
		snprintf(src_file, MAX_VIO_FILE_NAME, "/app/testcase/S09_VPS/testsuite/res/720p_0_affine.json");

	vio_gtest_dbg("width %d, src_file %s\n", width, src_file);
}

void *vpf_scenario_thread(void *arg)
{
	int32_t ret;
	int32_t cond_time;
	uint32_t timeout;
	int32_t vnode_fd[10][HBN_MAX_VNODE_CONFIG] = { 0 };
	int32_t i, loop;
	int64_t vflow_fd;
	char src_file_path[MAX_VIO_FILE_NAME] = "/app/testcase/S09_VPS/testsuite/res/4k.yuv";
	char *src_file = src_file_path;
	hbn_vnode_image_t src_img[10][HBN_MAX_VNODE_CONFIG] = { 0 };
	hb_mem_common_buf_t config_bin[HBN_MAX_VNODE_CONFIG];
	hbn_vnode_image_group_t out_img_group = { 0 };
	hbn_vnode_image_t out_img = { 0 };
	pym_cfg_t pym_cfg[HBN_MAX_VNODE_CONFIG] = { 0 };
	isp_cfg_t isp_cfg[HBN_MAX_VNODE_CONFIG] = { 0 };
	vin_attr_t vin_cfg[HBN_MAX_VNODE_CONFIG] = { 0 };
	gdc_settings_t gdc_setting = { 0 };
	uint32_t *cfg_buf = NULL;
	uint64_t config_size = 0, size = 0;

	vpm_test_context *context = (vpm_test_context *)arg;
	work_info_t *info = &context->work_info;
	cond_time = context->condition_time;
	vflow_fd = info->priv_fd;
	timeout = context->timeout_period;

	vio_gtest_info("pipe(%u)Test(%s)pym feedback worker_thread Ready,context->need_dump = %d!\n", info->pipe_id,
		       buf_name[info->data_type], context->need_dump);

	for (i = 0; i < HBN_MAX_VNODE_CONFIG; i++) {
		vnode_fd[PYM_INDEX][i] = hbn_vflow_get_vnode_handle(vflow_fd, HB_PYM, i);
		if (vnode_fd[PYM_INDEX][i] > 0) {
			ret = hbn_vnode_get_attr(vnode_fd[PYM_INDEX][i], &pym_cfg[i]);
			if (ret < 0)
				goto err;
			if (pym_cfg[i].pym_mode == PYM_M2M_MODE &&
			    (vnode_get_mode(vnode_fd[PYM_INDEX][i]) & 1 << BIND_M2M_INPUT) == 0) {
				ret = alloc_graphic_buffer(&src_img[PYM_INDEX][i],
							   pym_cfg[i].chn_ctrl.src_in_stride_y,
							   pym_cfg[i].chn_ctrl.src_in_height, 1, MEM_PIX_FMT_NV12);
				if (ret < 0) {
					vio_gtest_info("PYM alloc buffer failed;");
					goto err;
				}
				if (context->pym_src_pic == NULL) {
					apply_src_yuv_file(src_file, pym_cfg[i].chn_ctrl.src_in_width);
					ret = read_yuv420_file(src_file,
						       (char *)(src_img[PYM_INDEX][i].buffer.virt_addr[0]),
						       (char *)(src_img[PYM_INDEX][i].buffer.virt_addr[1]),
						       src_img[PYM_INDEX][i].buffer.size[0]);
				} else {
					ret = read_yuv420_file(context->pym_src_pic,
								(char *)(src_img[PYM_INDEX][i].buffer.virt_addr[0]),
								(char *)(src_img[PYM_INDEX][i].buffer.virt_addr[1]),
								src_img[PYM_INDEX][i].buffer.size[0]);
				}
				if (ret < 0)
					goto err;

				hb_mem_flush_buf_with_vaddr((uint64_t)src_img[PYM_INDEX][i].buffer.virt_addr[0],
							    src_img[PYM_INDEX][i].buffer.size[0]);
				hb_mem_flush_buf_with_vaddr((uint64_t)src_img[PYM_INDEX][i].buffer.virt_addr[1],
							    src_img[PYM_INDEX][i].buffer.size[1]);
			}
		}

		vnode_fd[GDC_INDEX][i] = hbn_vflow_get_vnode_handle(vflow_fd, HB_GDC, i);
		if (vnode_fd[GDC_INDEX][i] > 0) {
			ret = hbn_vnode_get_attr(vnode_fd[GDC_INDEX][i], &gdc_setting);
			if (ret < 0)
				goto err;

			if (context->gdc_cfg == NULL) {
				apply_gdc_layout_file(src_file, gdc_setting.gdc_config.input_stride);
				vpf_gdc_cfg_bin_gen(src_file, NULL, (void **)&cfg_buf, &config_size);
			} else {
				vpf_gdc_cfg_bin_gen(context->gdc_cfg, NULL, (void **)&cfg_buf, &config_size);
			}
			alloc_com_buffer(&config_bin[i], config_size, 1);
			memcpy(config_bin[i].virt_addr, cfg_buf, config_size);
			hb_mem_flush_buf_with_vaddr((uint64_t)config_bin[i].virt_addr, config_size);

			gdc_setting.gdc_config.config_addr = config_bin[i].phys_addr;
			gdc_setting.gdc_config.config_size = config_bin[i].size;
			gdc_setting.binary_ion_id = config_bin[i].share_id;
			gdc_setting.binary_offset = config_bin[i].offset;
			ret = hbn_vnode_set_attr_ex(vnode_fd[GDC_INDEX][i], &gdc_setting);
			if (ret < 0)
				goto err;

			if ((vnode_get_mode(vnode_fd[GDC_INDEX][i]) & 1 << BIND_M2M_INPUT) == 0) {
				size = (uint64_t)gdc_setting.gdc_config.input_stride * (uint64_t)gdc_setting.gdc_config.input_height;
				ret = alloc_graphic_buffer(&src_img[GDC_INDEX][i],
							   gdc_setting.gdc_config.input_stride,
							   gdc_setting.gdc_config.input_height, 1, MEM_PIX_FMT_NV12);
				if (ret < 0) {
					vio_gtest_info("GDC alloc buffer failed;");
					goto err;
				}
				if (context->pym_src_pic == NULL) {
					apply_src_yuv_file(src_file, gdc_setting.gdc_config.input_stride);
					ret = read_yuv420_file(src_file,
						       (char *)(src_img[GDC_INDEX][i].buffer.virt_addr[0]),
						       (char *)(src_img[GDC_INDEX][i].buffer.virt_addr[1]),
						       src_img[GDC_INDEX][i].buffer.size[0]);
				} else {
					ret = read_yuv420_file(context->gdc_src_pic,
						       (char *)(src_img[GDC_INDEX][i].buffer.virt_addr[0]),
						       (char *)(src_img[GDC_INDEX][i].buffer.virt_addr[1]),
						       src_img[GDC_INDEX][i].buffer.size[0]);
				}
				if (ret < 0)
					goto err;

				hb_mem_flush_buf_with_vaddr((uint64_t)src_img[GDC_INDEX][i].buffer.virt_addr[0],
							    src_img[GDC_INDEX][i].buffer.size[0]);
				hb_mem_flush_buf_with_vaddr((uint64_t)src_img[GDC_INDEX][i].buffer.virt_addr[1],
							    src_img[GDC_INDEX][i].buffer.size[1]);
			}
		}

		vnode_fd[ISP_INDEX][i] = hbn_vflow_get_vnode_handle(vflow_fd, HB_ISP, i);
		if (vnode_fd[ISP_INDEX][i] > 0) {
			ret = hbn_vnode_get_attr(vnode_fd[ISP_INDEX][i], &isp_cfg[i]);
			if (ret < 0)
				goto err;

			ret = hbn_vnode_get_ochn_attr(vnode_fd[ISP_INDEX][i], 0, &isp_cfg[i].ochn_attr);
			if (ret < 0)
				goto err;

			ret = alloc_graphic_buffer(&src_img[ISP_INDEX][i], isp_cfg[i].isp_attr.size.width * 1.5,
						   isp_cfg[i].isp_attr.size.height, 1, MEM_PIX_FMT_NV12);
			if (ret < 0) {
				vio_gtest_info("ISP alloc buffer failed;");
				goto err;
			}

			if (context->isp_src_pic == NULL) {
				apply_src_raw_file(src_file, isp_cfg[i].isp_attr.size.width);
				read_raw_file(src_file,
					      (char *)(src_img[ISP_INDEX][i].buffer.virt_addr[0]),
					      src_img[ISP_INDEX][i].buffer.size[0]);
			} else {
				read_raw_file(context->isp_src_pic,
					      (char *)(src_img[ISP_INDEX][i].buffer.virt_addr[0]),
					      src_img[ISP_INDEX][i].buffer.size[0]);
			}
			hb_mem_flush_buf_with_vaddr((uint64_t)src_img[ISP_INDEX][i].buffer.virt_addr[0],
						    src_img[ISP_INDEX][i].buffer.size[0]);
		}

		vnode_fd[VIN_INDEX][i] = hbn_vflow_get_vnode_handle(vflow_fd, HB_VIN, i);
		if (vnode_fd[VIN_INDEX][i] > 0) {
			ret = hbn_vnode_get_attr(vnode_fd[VIN_INDEX][i], &vin_cfg[i]);
			if (ret < 0)
				goto err;
		}
	}
	do {
		ret = hbn_vflow_start(vflow_fd);
		if (ret < 0)
			goto err;

		for (loop = 0; loop < context->loop_cnt; loop++) {
			for (i = 0; i < HBN_MAX_VNODE_CONFIG; i++) {
				if (vnode_fd[VIN_INDEX][i] > 0) {
					if (vin_cfg[i].vin_ochn_attr[VIN_MAIN_FRAME].ddr_en != 0) {
						ret = hbn_vnode_getframe(vnode_fd[VIN_INDEX][i], 0, timeout, &out_img);
						if (ret < 0)
							context->error[info->pipe_id]++;

						if (context->need_dump & 1 << VIN_INDEX) {
							hb_mem_invalidate_buf_with_vaddr(
								(uint64_t)out_img.buffer.virt_addr[0],
								out_img.buffer.size[0]);
							hb_mem_invalidate_buf_with_vaddr(
								(uint64_t)out_img.buffer.virt_addr[1],
								out_img.buffer.size[1]);
							dump_vnode_image(info->pipe_id, VIN_INDEX, i, &out_img);
						}
						hbn_vnode_releaseframe(vnode_fd[VIN_INDEX][i], 0, &out_img);
					}
				}
				if (vnode_fd[ISP_INDEX][i] > 0) {
					if (isp_cfg[i].isp_attr.channel.slot_id >= 4 &&
					    (vnode_get_mode(vnode_fd[ISP_INDEX][i]) & 1 << BIND_M2M_INPUT) == 0) {
						hbn_vnode_sendframe(vnode_fd[ISP_INDEX][i], 0,
								    &src_img[ISP_INDEX][i]);
					}
					if (isp_cfg[i].ochn_attr.axi_output_mode != 0) {
						ret = hbn_vnode_getframe_group(vnode_fd[ISP_INDEX][i], 0, timeout,
									       &out_img_group);
						if (ret < 0)
							context->error[info->pipe_id]++;

						if (context->need_dump & 1 << ISP_INDEX)
							dump_vnode_image_group(info->pipe_id, ISP_INDEX, i,
									       &out_img_group);

						hbn_vnode_releaseframe_group(vnode_fd[ISP_INDEX][i], 0,
									     &out_img_group);
					}
				}

				if (vnode_fd[PYM_INDEX][i] > 0) {
					if (pym_cfg[i].pym_mode == PYM_M2M_MODE &&
					    (vnode_get_mode(vnode_fd[PYM_INDEX][i]) & 1 << BIND_M2M_INPUT) == 0) {
						hbn_vnode_sendframe(vnode_fd[PYM_INDEX][i], 0,
								    &src_img[PYM_INDEX][i]);
					}

					if (cond_time != 0) {
						if (cond_time == -1)
							cond_time = 0;
						ret = hbn_vnode_getframe_group_cond(vnode_fd[PYM_INDEX][i], 0, timeout,
										    cond_time, &out_img_group);
					} else {
						ret = hbn_vnode_getframe_group(vnode_fd[PYM_INDEX][i], 0, timeout,
									       &out_img_group);
					}
					if (ret < 0)
						context->error[info->pipe_id]++;

					if (context->need_dump & 1 << PYM_INDEX)
						dump_vnode_image_group(info->pipe_id, PYM_INDEX, i, &out_img_group);

					hbn_vnode_releaseframe_group(vnode_fd[PYM_INDEX][i], 0, &out_img_group);
				}
				if (vnode_fd[GDC_INDEX][i] > 0) {
					if ((vnode_get_mode(vnode_fd[GDC_INDEX][i]) & 1 << BIND_M2M_INPUT) == 0) {
						hbn_vnode_sendframe(vnode_fd[GDC_INDEX][i], 0,
								    &src_img[GDC_INDEX][i]);
					}

					ret = hbn_vnode_getframe(vnode_fd[GDC_INDEX][i], 0, timeout, &out_img);
					if (ret < 0)
						context->error[info->pipe_id]++;

					if (context->need_dump & 1 << GDC_INDEX) {
						dump_vnode_image(info->pipe_id, GDC_INDEX, i, &out_img);
					}
					hbn_vnode_releaseframe(vnode_fd[GDC_INDEX][i], 0, &out_img);
				}
			}
		}

		sleep(context->run_time);
		ret = hbn_vflow_stop(vflow_fd);
		if (ret < 0) {
			context->error[info->pipe_id]++;
			goto err;
		}
	} while (context->vio_start_stop--);

	for (i = 0; i < HBN_MAX_VNODE_CONFIG; i++) {
		if (vnode_fd[PYM_INDEX][i] > 0 && pym_cfg[i].pym_mode == PYM_M2M_MODE &&
		    (vnode_get_mode(vnode_fd[PYM_INDEX][i]) & 1 << BIND_M2M_INPUT) == 0) {
			ret = hb_mem_free_buf(src_img[PYM_INDEX][i].buffer.fd[0]);
			if (ret < 0) {
				vio_gtest_info("pym src buffer free failed\n");
				context->error[info->pipe_id]++;
			}
		}

		if (vnode_fd[GDC_INDEX][i] > 0) {
			ret = hb_mem_free_buf(config_bin[i].fd);
			if (ret < 0) {
				vio_gtest_info("gdc config bin free failed\n");
				context->error[info->pipe_id]++;
			}

			hbn_free_gdc_cfg(cfg_buf);
			if ((vnode_get_mode(vnode_fd[GDC_INDEX][i]) & 1 << BIND_M2M_INPUT) == 0) {
				ret = hb_mem_free_buf(src_img[GDC_INDEX][i].buffer.fd[0]);
				if (ret < 0) {
					vio_gtest_info("gdc src buffer free failed\n");
					context->error[info->pipe_id]++;
				}
			}
		}
		if (vnode_fd[ISP_INDEX][i] > 0) {
			ret = hb_mem_free_buf(src_img[ISP_INDEX][i].buffer.fd[0]);
			if (ret < 0) {
				vio_gtest_info("isp src buffer free failed\n");
				context->error[info->pipe_id]++;
			}
		}
	}
	hbn_vflow_destroy(vflow_fd);
	vpm_hb_mem_deinit();

	vio_gtest_info("pipe(%u)Test(%s)pym feedback worker thread quit!\n", info->pipe_id, buf_name[info->data_type]);

	return NULL;
err:
	context->error[info->pipe_id]++;
	return NULL;
}

TEST_F(VpfTest, vpf_multi_streams)
{
	vio_gtest_info("------- Test case VpmPymTest vpf_multi_streams -----\n");
	uint32_t pipe_id = m_pipeid;
	int32_t ret;
	int32_t i;
	uint32_t port_index = 0;
	uint32_t camera_index = 0;
	hbn_vflow_handle_t vflow_fd[HBN_VFLOW_PIPELINE_MAX];
	vpm_test_context TestContext[HBN_VFLOW_PIPELINE_MAX];

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		vio_gtest_dbg("Test prepare pipe TestContext(%d).\n", i);
		memset(&TestContext[i], 0x0, sizeof(vpm_test_context));
		TestContext[i].run_time = 0;
		TestContext[i].loop_cnt = 0;
		TestContext[i].need_dump = 0;
		TestContext[i].timeout_period = 1000;
		TestContext[i].need_gdc_process = -1;
		TestContext[i].need_pym_process = 0;
		TestContext[i].work_info.pipe_id = i;
		TestContext[i].work_info.data_type = HB_VIO_PYM_DATA_V3;
		TestContext[i].work_info.running = 1;
		context_info_check(&TestContext[i]);
	}

	memset(vflow_fd, 0, sizeof(hbn_vflow_handle_t) * HBN_VFLOW_PIPELINE_MAX);
	EXPECT_EQ(hbn_vflow_create_cfg(vio_cfg_file, vflow_fd), 0);

	if (cam_cfg_file)
		EXPECT_EQ(hbn_camera_init_cfg(cam_cfg_file), 0);

	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] != 0) {
			TestContext[i].work_info.pipe_id = i;
			TestContext[i].work_info.priv_fd = vflow_fd[i];
			ret = pthread_create(&TestContext[i].work_info.thid, NULL, vpf_scenario_thread,
					     (void *)(&TestContext[i]));
		}
	}
	for (i = 0; i < HBN_VFLOW_PIPELINE_MAX; i++) {
		if (vflow_fd[i] == 0)
			continue;
		pthread_join(TestContext[i].work_info.thid, NULL);
		vio_gtest_dbg("pipe(%d)Test pym work thread %lu---join done.\n", i, TestContext[i].work_info.thid);
		EXPECT_EQ(TestContext[i].error[i], (uint32_t)0);
	}

	sleep(1);
}
