#include "tuning_tool.h"
#include "hb_comm_isp.h"
#include "hb_vpm_data_info.h"
#include "hbn_vpf_interface.h"
#include "hb_isp_internal.h"
#include "hb_media_codec.h"
#include "hb_media_error.h"
#include <stdio.h>
#define ISP_TOOL (1u)
#define ISP_FB_TOOL (2u)
#define ISP_FB_MULTI_TOOL (3u)
#define CIM_FB_TOOL (4u)
#define CTX_SIZE (0x20000) //128k
#define FORMAT_RAW8 (1u)
#define FORMAT_RAW12 (2u)
#define FORMAT_RAW16 (3u)
#define FORMAT_RAW20 (4u)
#define CONTEXT_GET (1u)
#define CONTEXT_SET (2u)
#ifdef ENABLE_HBPLAYER
tool_event_t *g_vpm_isp_event;
#endif
char *g_format;
char g_raw_list[MAX_FILES][MAX_PATH] = {0};
char g_ctx_list[MAX_FILES][MAX_PATH] = {0};
int32_t g_frameid = 0;
int32_t g_dump_count;

media_codec_context_t codec_context = { 0 };
media_codec_context_t *context = &codec_context;
static int32_t parse_isp_attr(tool_param_t *param) {
	int32_t ret;
	isp_attr_t isp_attr;
	isp_ochn_attr_t isp_ochn_attr;
	hbn_vnode_handle_t isp_vnode_fd;
	ret = get_isp_pipe(param->vpm_param.pipe_id, &isp_vnode_fd);
	if (ret < 0) {
		tuning_log("get isp pipe failed, pipe_id = %d",
			   param->vpm_param.pipe_id);
		return -1;
	}

	ret = hbn_vnode_get_attr(isp_vnode_fd, &isp_attr);
	if (ret < 0) {
		tuning_log("pipe(%u)hbn_vnode_get_attr failed\n",
			   param->vpm_param.pipe_id);
		return -1;
	}
	param->isp_param.height = isp_attr.size.height;
	param->isp_param.width = isp_attr.size.width;
	ret = hbn_vnode_get_ochn_attr(isp_vnode_fd, 0, &isp_ochn_attr);
	if (ret < 0) {
		tuning_log("pipe(%u)hbn_vnode_get_ochn_attr failed\n",
			   param->vpm_param.pipe_id);
		return -1;
	}

	if (param->codec_param.enable != 0u) {
		if (isp_ochn_attr.axi_output_mode != AXI_OUTPUT_MODE_YUV420 &&
		    isp_ochn_attr.axi_output_mode != AXI_OUTPUT_MODE_YUV420_RAW12 &&
		    isp_ochn_attr.axi_output_mode != AXI_OUTPUT_MODE_YUV420_RAW16 &&
		    isp_ochn_attr.axi_output_mode != AXI_OUTPUT_MODE_YUV420_RAW16_LSB) {
			tuning_log("pipe(%u)axi_output_mode %d not NV12 ,failed\n", param->vpm_param.pipe_id,
				   isp_ochn_attr.axi_output_mode);
			return -1;
		}
	}

	if (isp_ochn_attr.axi_output_mode == AXI_OUTPUT_MODE_RGB888) {
		param->isp_param.type = RGB;
	} else if (isp_ochn_attr.axi_output_mode >= AXI_OUTPUT_MODE_RAW8 &&
			isp_ochn_attr.axi_output_mode  <= AXI_OUTPUT_MODE_RAW24) {
		param->isp_param.type = RAW;
	} else if (isp_ochn_attr.axi_output_mode >= AXI_OUTPUT_MODE_YUV444 &&
			isp_ochn_attr.axi_output_mode <= AXI_OUTPUT_MODE_YUV420) {
		param->isp_param.type = YUV;
	} else if (isp_ochn_attr.axi_output_mode >= AXI_OUTPUT_MODE_YUV420_RAW12 &&
			isp_ochn_attr.axi_output_mode <= AXI_OUTPUT_MODE_YUV422_RAW16) {
		param->isp_param.type = YUV_RAW;
	}

	return 0;
}

static int32_t init_encoding_jpeg_nv12(tool_param_t *param) {
	int32_t ret;
	mc_av_codec_startup_params_t startup_params;
	memset(&startup_params, 0x00, sizeof(mc_av_codec_startup_params_t));

	context->codec_id = MEDIA_CODEC_ID_JPEG;
	context->encoder = 1;
	mc_video_codec_enc_params_t *params;
	params = &context->video_enc_params;
	params->width = param->isp_param.width;
	params->height = param->isp_param.height;
	params->pix_fmt = MC_PIXEL_FORMAT_NV12;
	params->frame_buf_count = 3;
	params->rot_degree = MC_CCW_0;
	params->mir_direction = MC_DIRECTION_NONE;
	params->frame_cropping_flag = 0;
	params->external_frame_buf = 1;
	params->jpeg_enc_config.extended_sequential = 0;
	params->bitstream_buf_count = 3;
	if(param->codec_param.quality_factor != 0u) {
		params->jpeg_enc_config.quality_factor = param->codec_param.quality_factor;
		tuning_log("codec quality_factor=%d", param->codec_param.quality_factor);
	}
	ret = hb_mm_mc_initialize(context);
	if (ret < 0) {
		tuning_log("hb_mm_mc_initialize failed");
		return ret;
	}
	ret = hb_mm_mc_configure(context);
	if (ret < 0) {
		tuning_log("hb_mm_mc_configure failed");
		return ret;
	}
	ret = hb_mm_mc_start(context, &startup_params);
	if (ret < 0) {
		tuning_log("hb_mm_mc_start failed");
		return ret;
	}
	return ret;
}

static void deinit_encoding_jpeg_nv12() {
	hb_mm_mc_stop(context);
	hb_mm_mc_release(context);
}

static int32_t load_raw_from_file(hb_vio_buffer_t *fb_data, int32_t i, tool_param_t *param)
{
	int32_t ret;
	int32_t filesize;
	int32_t filesize_2ainfo;
	int32_t filesize_2ainfo_short;
	struct stat statbuf;
	ae_info_t ae_info;
	awb_info_t awb_info;
	char* raw_addr = NULL;
	FILE* file = NULL;

	if (param->isp_param.raw_format == FORMAT_RAW8) {
		filesize = fb_data->img_addr.width * fb_data->img_addr.height;
		filesize_2ainfo = fb_data->img_addr.width * (fb_data->img_addr.height + 1);
	} else if (param->isp_param.raw_format == FORMAT_RAW12) {
		filesize = fb_data->img_addr.width * fb_data->img_addr.height * 3 / 2;
		filesize_2ainfo = fb_data->img_addr.width * (fb_data->img_addr.height + 1) * 3 / 2;
	} else if (param->isp_param.raw_format == FORMAT_RAW16) {
		filesize = fb_data->img_addr.width * fb_data->img_addr.height * 2;
		filesize_2ainfo = fb_data->img_addr.width * (fb_data->img_addr.height + 1) * 2;
	} else if (param->isp_param.raw_format == FORMAT_RAW20) {
		filesize = fb_data->img_addr.width * fb_data->img_addr.height * 5 / 2;
		filesize_2ainfo = fb_data->img_addr.width * (fb_data->img_addr.height + 1) * 5 / 2;
	} else {
		tuning_log("Illegal raw format %d", param->isp_param.raw_format);
		return -1;
	}
	filesize_2ainfo_short = filesize + sizeof(tuning_data_t);

	if (strcmp(g_raw_list[i], "") == 0) {
		tuning_log("raw file name is null");
		return -1;
	} else {
		// tuning_log("load %s", g_raw_list[i]);
	}

	(void)stat(g_raw_list[i], &statbuf);
	if (0 == statbuf.st_size) {
		tuning_log("%s cfg file size is zero", g_raw_list[i]);
		return -1;
	}

	if (filesize != statbuf.st_size && filesize_2ainfo != statbuf.st_size &&
	    filesize_2ainfo_short != statbuf.st_size) {
		tuning_log("target_size:%d/%d/%d , rawfile_size:%ld, not equal", filesize, filesize_2ainfo,
			   filesize_2ainfo_short, statbuf.st_size);
		return -1;
	}

	file = fopen(g_raw_list[i], "r");
	if (file == NULL) {
		tuning_log("fdopen failed");
		return -1;
	}

	ret = fread(fb_data->img_addr.addr[0], 1, statbuf.st_size, file);
	if (ret != statbuf.st_size) {
		tuning_log("fread fail %d", ret);
		ret = -1;
		goto err;
	}
	raw_addr = fb_data->img_addr.addr[0];

	if (param->isp_param.en_set_aeinfo) {
		if (statbuf.st_size != filesize) {
			uint32_t* ptr;
			ptr = (uint32_t*)&raw_addr[filesize];
			if (*ptr == 0xffffff01) {
				uint32_t *t_ae_info_u32 = (uint32_t *)(&ae_info);
				ptr = (uint32_t*)&raw_addr[filesize + 4];
				for (int32_t j = 0; j < 7; j++) {
					t_ae_info_u32[j] = ptr[j];
				}
				tuning_log("ae_exposure %d, again %d, dgain %d, ispgain %d, sys_exposure %d",
					   ae_info.ae_exposure, ae_info.again, ae_info.dgain, ae_info.ispgain,
					   ae_info.sys_exposure);
				ret = get_isp_pipe(param->vpm_param.pipe_id, &param->isp_param.vnode_fd);
				if (ret < 0) {
					tuning_log("get isp pipe failed, pipe_id = %d", param->vpm_param.pipe_id);
					ret = -1;
					goto err;
				}

				ret = hbn_isp_set_algo(param->isp_param.vnode_fd, ISP_ALGO_AE, OPT_MODE_MANUAL);
				if (ret < 0) {
					tuning_log("set ae algo fail, ret=%d", ret);
					ret = -1;
					goto err;
				}

				ret = hb_isp_set_ae_info(param->vpm_param.pipe_id, &ae_info);
				if (ret < 0) {
					tuning_log("set ae info fail, ret=%d", ret);
					ret = -1;
					goto err;
				}
			} else {
				tuning_log("ae info format erorr");
				ret = -1;
				goto err;
			}

			ptr = (uint32_t*)&raw_addr[filesize + 40];
			if (*ptr == 0xffffff02) {
				uint32_t *t_awb_info_u32 = (uint32_t *)(&awb_info);
				for (int32_t j = 0; j < 3; j++) {
					ptr = (uint32_t*)&raw_addr[filesize + 44];
					t_awb_info_u32[j] = ptr[j];
				}
				tuning_log("rgain %d, bgain %d, cct %d", awb_info.rgain, awb_info.bgain, awb_info.cct);
				ret = hbn_isp_set_algo(param->isp_param.vnode_fd, ISP_ALGO_AWB, OPT_MODE_MANUAL);
				if (ret < 0) {
					tuning_log("set awb algo fail, ret=%d", ret);
					ret = -1;
					goto err;
				}
				ret = hb_isp_set_awb_info(param->vpm_param.pipe_id, &awb_info);
				if (ret < 0) {
					tuning_log("set awb info fail, ret=%d", ret);
					ret = -1;
					goto err;
				}
			} else {
				tuning_log("awb info format erorr");
				ret = -1;
				goto err;
			}
		} else {
			tuning_log("raw file don't have ae info");
			ret = -1;
			goto err;
		}
	}
err:
	fclose(file);
	return ret;
}

static int32_t load_ctx_from_file(int32_t i, tool_param_t *param)
{
	int32_t fd, ret;
	struct stat statbuf;

	if (strcmp(g_raw_list[i], "") == 0) {
		tuning_log("raw file name is null");
		return -1;
	}

	(void)stat(g_ctx_list[i], &statbuf);
	if (0 == statbuf.st_size) {
		tuning_log("cfg file size is zero");
		return -1;
	}

	fd = open(g_ctx_list[i], O_RDWR);
	if (fd < 0) {
		tuning_log("open file %s fail", g_ctx_list[i]);
		return -1;
	}

	ret = read(fd, &param->isp_param.isp_ctx[i].crc16, sizeof(param->isp_param.isp_ctx[i].crc16));
	if (sizeof(param->isp_param.isp_ctx[i].crc16) != ret) {
		tuning_log("read fail %d", ret);
		close(fd);
		return -1;
	}

	ret = read(fd, param->isp_param.isp_ctx[i].ptr, CTX_SIZE);
	if (CTX_SIZE != ret) {
		tuning_log("read fail %d", ret);
		close(fd);
		return -1;
	}
	param->isp_param.isp_ctx[i].len = CTX_SIZE;
	close(fd);
	return 0;
}

static void *isp_scanf_thread(void *arg)
{
	tool_param_t param;
	int32_t ret;

	memcpy(&param, arg, sizeof(tool_param_t));

	while (1) {
		if (param.isp_param.dump_cnt) {
			g_dump_count = param.isp_param.dump_cnt;
			param.isp_param.dump_cnt = 0;
		} else {
			tuning_log("press scanf [1-%d] to dump", MAX_DUMP_CNT);
			ret = scanf("%d", &g_dump_count);
			if (ret != 1 || g_dump_count > MAX_DUMP_CNT) {
				tuning_log("invalid input, count = %d", g_dump_count);
				while (getchar() != '\n')
					;
				continue;
			}
		}
	}
	return NULL;
}

static int32_t isp_dump_func(tool_param_t *param, int32_t dump_count)
{
	int32_t ret, i, j;
	int32_t raw_dump = 0;
	int32_t yuv_dump = 0;
	int32_t size;
	int32_t plane_size[2];
	char yuv_file[100] = { 0 };
	char ctx_file[100] = { 0 };
	char raw_file[100] = { 0 };
	ae_info_t ae_info[MAX_DUMP_CNT];
	awb_info_t awb_info[MAX_DUMP_CNT];
	isp_ochn_attr_t ochn_attr;
	hbn_vnode_handle_t isp_vnode_fd;
	pym_buffer_v3_t* pym_buffer;

	if (param->isp_param.en_ynr) {
		param->pym_param.data_type = HB_VIO_PYM_DATA_V3;
		for (i = 0; i < dump_count; i++) {
			ret = hb_vio_get_data(param->vpm_param.pipe_id, param->pym_param.data_type,
					      &param->pym_param.pym_buf[i]);
			if (ret < 0) {
				tuning_log("get pym data fail %d", ret);
				return -1;
			} else {
				tuning_log("yuv frame id = %d", param->pym_param.pym_buf[i].pym_img_info.frame_id);
			}
		}

		for (i = 0; i < dump_count; i++) {
			param->pym_param.dump_index++;
			pym_buffer = &param->pym_param.pym_buf[i];
			for (j = 0; j < 6; j++) {
				if (pym_buffer->ds_out[j].addr[0] == NULL || pym_buffer->ds_out[j].addr[1] == NULL) {
					break;
				}
				size = pym_buffer->ds_out[j].height * pym_buffer->ds_out->stride_size;
				plane_size[0] = size;
				plane_size[1] = size / 2;
				tuning_log("pym layer %d size = %d", j, size);
				hb_mem_invalidate_buf_with_vaddr((uint64_t)pym_buffer->ds_out[j].addr[0],
								 plane_size[0]);
				hb_mem_invalidate_buf_with_vaddr((uint64_t)pym_buffer->ds_out[j].addr[1],
								 plane_size[1]);
				snprintf(yuv_file, sizeof(yuv_file), "%s/%s_pym_layer%d_index%d_frameid%d.yuv",
					 param->isp_param.output_dirpath, g_format, j, param->pym_param.dump_index,
					 pym_buffer->pym_img_info.frame_id);
				dumpToFile2plane(yuv_file, pym_buffer->ds_out[j].addr[0], pym_buffer->ds_out[j].addr[1],
						 plane_size[0], plane_size[1]);
			}

			ret = hb_vio_free_pymbuf(param->vpm_param.pipe_id, param->pym_param.data_type, &param->pym_param.pym_buf[i]);
			if (ret < 0) {
				tuning_log("free_pymbuf fail %d", ret);
				break;
			}
		}
	} else {
		ret = get_isp_pipe(param->vpm_param.pipe_id, &isp_vnode_fd);
		if (ret < 0) {
			tuning_log("get isp pipe failed, pipe_id = %d", param->vpm_param.pipe_id);
			return -1;
		}

		ret = hbn_vnode_get_ochn_attr(isp_vnode_fd, 0, &ochn_attr);
		if (ret < 0) {
			tuning_log("pipe(%u)hbn_vnode_get_ochn_attr failed\n", param->vpm_param.pipe_id);
			return -1;
		}

		if (ochn_attr.axi_output_mode <= AXI_OUTPUT_MODE_RAW24 || ochn_attr.axi_output_mode == AXI_OUTPUT_MODE_RAW16_LSB) {
			param->isp_param.data_type = HB_VIO_ISP_RAW_DATA;
			raw_dump = 1;
		} else if (ochn_attr.axi_output_mode <= AXI_OUTPUT_MODE_YUV420) {
			param->isp_param.data_type = HB_VIO_ISP_YUV_DATA;
			yuv_dump = 1;
		} else {
			param->isp_param.data_type = HB_VIO_ISP_YUV_DATA;
			raw_dump = 1;
			yuv_dump = 1;
		}

		for (i = 0; i < dump_count; i++) {
			ret = hb_vio_get_data(param->vpm_param.pipe_id, param->isp_param.data_type,
					      &param->isp_param.isp_buf[i]);
			if (ret < 0) {
				tuning_log("get isp data fail %d", ret);
				return -1;
			} else {
				tuning_log("yuv frame id = %d", param->isp_param.isp_buf[i].img_info.frame_id);
				tuning_log("size = %d", param->isp_param.isp_buf[i].img_info.size[0]);
				for (j = 0; j < HB_VIO_BUFFER_MAX_PLANES; j++) {
					if (param->isp_param.isp_buf[i].img_addr.addr[j] &&
					    param->isp_param.isp_buf[i].img_info.size[j]) {
						hb_mem_invalidate_buf_with_vaddr(
							(uint64_t)param->isp_param.isp_buf[i].img_addr.addr[j],
							param->isp_param.isp_buf[i].img_info.size[j]);
					}
				}
			}

			if (param->isp_param.en_get_aeinfo) {
				ret = hb_isp_get_ae_info(param->vpm_param.pipe_id, &ae_info[i]);
				if (ret < 0) {
					tuning_log("get ae info failed");
					return -1;
				} else {
					tuning_log("get ae info done");
					param->isp_param.tuning_data[i].ae_head = 0xffffff01;
					param->isp_param.tuning_data[i].ae_info[0] = ae_info[i].ae_exposure;
					param->isp_param.tuning_data[i].ae_info[1] = ae_info[i].again;
					param->isp_param.tuning_data[i].ae_info[2] = ae_info[i].dgain;
					param->isp_param.tuning_data[i].ae_info[3] = ae_info[i].ispgain;
					param->isp_param.tuning_data[i].ae_info[4] = ae_info[i].sys_exposure;
					param->isp_param.tuning_data[i].ae_info[5] = ae_info[i].status_info_exp_log2;
					param->isp_param.tuning_data[i].ae_info[6] = ae_info[i].cur_lux;
				}

				ret = hb_isp_get_awb_info(param->vpm_param.pipe_id, &awb_info[i]);
				if (ret < 0) {
					tuning_log("get awb info failed");
					return -1;
				} else {
					tuning_log("get awb info done");
					param->isp_param.tuning_data[i].awb_head = 0xffffff02;
					param->isp_param.tuning_data[i].awb_info[0] = awb_info[i].rgain;
					param->isp_param.tuning_data[i].awb_info[1] = awb_info[i].bgain;
					param->isp_param.tuning_data[i].awb_info[2] = awb_info[i].cct;
				}
			}

			if (param->isp_param.en_get_ctx) {
				param->isp_param.isp_ctx[i].frame_id = param->isp_param.isp_buf[i].img_info.frame_id;
				ret = hb_isp_get_context(param->vpm_param.pipe_id, &param->isp_param.isp_ctx[i]);
				if (ret < 0) {
					tuning_log("get context failed");
				} else {
					tuning_log("context frame id = %d", param->isp_param.isp_ctx[i].frame_id);
				}
			}
		}

		for (i = 0; i < dump_count; i++) {
			param->isp_param.dump_index++;
			if (yuv_dump) {
				snprintf(yuv_file, sizeof(yuv_file), "%s/%s_index%d_frameid%d.yuv",
					 param->isp_param.output_dirpath, g_format, param->isp_param.dump_index,
					 param->isp_param.isp_buf[i].img_info.frame_id);
				dumpToFile2plane(yuv_file, param->isp_param.isp_buf[i].img_addr.addr[0],
						 param->isp_param.isp_buf[i].img_addr.addr[1],
						 param->isp_param.isp_buf[i].img_info.size[0],
						 param->isp_param.isp_buf[i].img_info.size[1]);
			}

			if (raw_dump) {
				if (param->isp_param.en_get_aeinfo) {
					snprintf(raw_file, sizeof(raw_file), "%s/%s_index%d_2ainfo_frameid%d.raw",
						 param->isp_param.output_dirpath, g_format, param->isp_param.dump_index,
						 param->isp_param.isp_ctx[i].frame_id);
					if (yuv_dump) {
						dumpToFile(raw_file, param->isp_param.isp_buf[i].img_addr.addr[2],
							   param->isp_param.isp_buf[i].img_info.size[2]);
					} else {
						dumpToFile(raw_file, param->isp_param.isp_buf[i].img_addr.addr[0],
							   param->isp_param.isp_buf[i].img_info.size[0]);
					}
					dumpToFileAppend(raw_file, (char *)&param->isp_param.tuning_data[i],
							 sizeof(tuning_data_t));
				} else {
					snprintf(raw_file, sizeof(raw_file), "%s/%s_index%d_frameid%d.raw",
						 param->isp_param.output_dirpath, g_format, param->isp_param.dump_index,
						 param->isp_param.isp_buf[i].img_info.frame_id);
					if (yuv_dump) {
						dumpToFile(raw_file, param->isp_param.isp_buf[i].img_addr.addr[2],
							   param->isp_param.isp_buf[i].img_info.size[2]);
					} else {
						dumpToFile(raw_file, param->isp_param.isp_buf[i].img_addr.addr[0],
							   param->isp_param.isp_buf[i].img_info.size[0]);
					}
				}
			}

			if (param->isp_param.en_get_ctx) {
				snprintf(ctx_file, sizeof(ctx_file), "%s/%s_index%d_frameid%d.ctx",
					 param->isp_param.output_dirpath, g_format, param->isp_param.dump_index,
					 param->isp_param.isp_ctx[i].frame_id);
				dumpToFile(ctx_file, (char *)&param->isp_param.isp_ctx[i].crc16,
					   sizeof(param->isp_param.isp_ctx[i].crc16));
				dumpToFileAppend(ctx_file, param->isp_param.isp_ctx[i].ptr, CTX_SIZE);
			}

			ret = hb_vio_free_ispbuf(param->vpm_param.pipe_id, &param->isp_param.isp_buf[i]);
			if (ret < 0) {
				tuning_log("free_ispbuf fail %d", ret);
				break;
			}
		}
	}
	return 0;
}


static int32_t isp_get_data_func(tool_param_t *param)
{
	int32_t ret;
	hbn_vnode_handle_t isp_vnode_fd;
	hbn_vnode_handle_t ynr_vnode_fd;
	// hb_vio_buffer_t isp_buf;
	pym_buffer_v3_t pym_buf;
	isp_ochn_attr_t ochn_attr;
	hbn_vnode_image_group_t ynr_input_img;
	hbn_vnode_image_group_t ynr_out_img_group;
	hb_mem_buffer_type_t type;
	if (param->isp_param.en_ynr) {
		param->pym_param.data_type = HB_VIO_PYM_DATA_V3;
		ret = hb_vio_get_data(param->vpm_param.pipe_id, param->pym_param.data_type, &pym_buf);
		if (ret < 0) {
			tuning_log("get pym data failed %d", ret);
			return -1;
		}
#ifdef ENABLE_HBPLAYER
		if (param->isp_param.en_ynr_debug) {
			hb_mem_get_buf_type_and_buf_with_vaddr((uint64_t)pym_buf.ds_out[0].addr[0], &type, NULL,
							       &ynr_input_img.buf_group.graph_group[0]);
			ret = get_ynr_fd_by_pipe(param->vpm_param.pipe_id, &ynr_vnode_fd);
			if (ret < 0) {
				tuning_log("get ynr vnode failed, pipe_id = %d", param->vpm_param.pipe_id);
				(void)hb_vio_free_pymbuf(param->vpm_param.pipe_id, param->pym_param.data_type,
							 &pym_buf);
				return ret;
			}
			ret = hbn_vnode_getframe_group(ynr_vnode_fd, 0, 1000, &ynr_out_img_group);
			if (ret < 0) {
				tuning_log("get ynr debug data failed %d, check 3d_en", ret);
				(void)hb_vio_free_pymbuf(param->vpm_param.pipe_id, param->pym_param.data_type,
							 &pym_buf);
				return ret;
			}
			ynr_input_img.buf_group.bit_map = 3;
			memcpy(&ynr_input_img.info, &ynr_out_img_group.info, sizeof(hbn_frame_info_t));
			memcpy(&ynr_input_img.buf_group.graph_group[1], &ynr_out_img_group.buf_group.graph_group[1],
			       sizeof(hb_mem_graphic_buf_t));
			hbn_vnode_sendframe_group(ynr_vnode_fd, 1, &ynr_input_img);
			if (param->isp_param.en_hbplayer) {
				tuning_pym_hbplayer_show((void *)g_vpm_isp_event, &pym_buf, PYM_DS0_DATA);
				tuning_hbn_ynr_hbplayer_show((void *)g_vpm_isp_event, 1, &ynr_out_img_group);
			}

			ret = hbn_vnode_releaseframe_group(ynr_vnode_fd, 0, &ynr_out_img_group);
			if (ret < 0) {
				tuning_log("release ynr data failed %d", ret);
				(void)hb_vio_free_pymbuf(param->vpm_param.pipe_id, param->pym_param.data_type,
							 &pym_buf);
				return -1;
			}
		} else {
			if (param->isp_param.en_hbplayer) {
				tuning_pym_hbplayer_show((void *)g_vpm_isp_event, &pym_buf, PYM_DS0_DATA);
			}
		}
#endif
		ret = hb_vio_free_pymbuf(param->vpm_param.pipe_id, param->pym_param.data_type, &pym_buf);
		if (ret < 0) {
			tuning_log("free pym buf fail %d", ret);
			return ret;
		}
	} else {
		ret = get_isp_pipe(param->vpm_param.pipe_id, &isp_vnode_fd);
		if (ret < 0) {
			tuning_log("get isp pipe failed, pipe_id = %d", param->vpm_param.pipe_id);
			return ret;
		}

		ret = hbn_vnode_get_ochn_attr(isp_vnode_fd, 0, &ochn_attr);
		if (ret < 0) {
			tuning_log("pipe(%u)hbn_vnode_get_ochn_attr failed!\n", param->vpm_param.pipe_id);
			return -1;
		}

		if (ochn_attr.axi_output_mode <= AXI_OUTPUT_MODE_RAW24 || ochn_attr.axi_output_mode == AXI_OUTPUT_MODE_RAW16_LSB) {
			param->isp_param.data_type = HB_VIO_ISP_RAW_DATA;
		} else if (ochn_attr.axi_output_mode <= AXI_OUTPUT_MODE_YUV420) {
			param->isp_param.data_type = HB_VIO_ISP_YUV_DATA;
		} else {
			param->isp_param.data_type = HB_VIO_ISP_YUV_DATA;
		}
#if 0
		ret = hb_vio_get_data(param->vpm_param.pipe_id, param->isp_param.data_type, &isp_buf);
		if (ret < 0) {
			tuning_log("get data fail %d", ret);
			return 0;
		}

		if (param->isp_param.data_type == HB_VIO_ISP_YUV_DATA) {
			// check isp data
			uint32_t g_mean = 0;
			float rg = 0;
			float bg = 0;
			uint32_t check_size = isp_buf.img_addr.height * isp_buf.img_addr.stride_size;
			ret = yuv_pic_check(0, isp_buf.img_addr.width, isp_buf.img_addr.height, 17, 25,
					    (uint8_t *)isp_buf.img_addr.addr[0], check_size,
					    (uint8_t *)isp_buf.img_addr.addr[1], check_size / 2, &g_mean, &rg, &bg);
			if (ret < 0) {
				tuning_log("yuv pic check failed, ret = %d", ret);
				return 0;
			}
			// printf("mean %d, rg %f, bg %f\n", g_mean, rg, bg);
		}

#ifdef ENABLE_HBPLAYER
		if (param->isp_param.en_hbplayer) {
				ae_info_t ae_info;
				awb_info_t awb_info;
				void *buffer = calloc(isp_buf.img_addr.stride_size * 2, 1);
				tuning_data_t *tuning_data = (tuning_data_t *)buffer;
				ret = hb_isp_get_ae_info(param->vpm_param.pipe_id, &ae_info);
				if (ret < 0) {
					tuning_log("get ae info failed");
					free(buffer);
					return -1;
				} else {
					// tuning_log("get ae info done");
					tuning_data->ae_head = 0xffffff01;
					tuning_data->ae_info[0] = ae_info.ae_exposure;
					tuning_data->ae_info[1] = ae_info.again;
					tuning_data->ae_info[2] = ae_info.dgain;
					tuning_data->ae_info[3] = ae_info.ispgain;
					tuning_data->ae_info[4] = ae_info.sys_exposure;
					tuning_data->ae_info[5] = ae_info.status_info_exp_log2;
					tuning_data->ae_info[6] = ae_info.cur_lux;
				}

				ret = hb_isp_get_awb_info(param->vpm_param.pipe_id, &awb_info);
				if (ret < 0) {
					// tuning_log("get awb info failed");
					free(buffer);
					return -1;
				} else {
					// tuning_log("get awb info done");
					tuning_data->awb_head = 0xffffff02;
					tuning_data->awb_info[0] = awb_info.rgain;
					tuning_data->awb_info[1] = awb_info.bgain;
					tuning_data->awb_info[2] = awb_info.cct;
				}
				tuning_isp_hbplayer_show((void *)g_vpm_isp_event, &isp_buf, buffer);
				free(buffer);

				ret = send_awb_stats_info(g_vpm_isp_event, param->vpm_param.pipe_id);
				if (ret < 0) {
					tuning_log("send awb stats failed");
					// return ret;
				}
				ret = send_ae_stats_info(g_vpm_isp_event, param->vpm_param.pipe_id);
				if (ret < 0) {
					tuning_log("send ae stats failed");
					// return ret;
				}
		}
#endif
		ret = hb_vio_free_ispbuf(param->vpm_param.pipe_id, &isp_buf);
		if (ret < 0) {
			tuning_log("free_ispbuf fail %d", ret);
			return ret;
		}
#endif
#ifdef ENABLE_HBPLAYER
		hbn_vnode_image_group_t out_img_group;
		ret = hbn_vnode_getframe_group(isp_vnode_fd, 0, 1000, &out_img_group);
		if (ret < 0) {
			tuning_log("get isp data failed");
			return -1;
		}
		if (param->isp_param.en_hbplayer) {
				ae_info_t ae_info;
				awb_info_t awb_info;
				void *buffer = calloc(out_img_group.buf_group.graph_group[0].stride * 2, 1);
				tuning_data_t *tuning_data = (tuning_data_t *)buffer;
				ret = hb_isp_get_ae_info(param->vpm_param.pipe_id, &ae_info);
				if (ret < 0) {
					tuning_log("get ae info failed");
					free(buffer);
					return -1;
				} else {
					// tuning_log("get ae info done");
					tuning_data->ae_head = 0xffffff01;
					tuning_data->ae_info[0] = ae_info.ae_exposure;
					tuning_data->ae_info[1] = ae_info.again;
					tuning_data->ae_info[2] = ae_info.dgain;
					tuning_data->ae_info[3] = ae_info.ispgain;
					tuning_data->ae_info[4] = ae_info.sys_exposure;
					tuning_data->ae_info[5] = ae_info.status_info_exp_log2;
					tuning_data->ae_info[6] = ae_info.cur_lux;
				}

				ret = hb_isp_get_awb_info(param->vpm_param.pipe_id, &awb_info);
				if (ret < 0) {
					tuning_log("get awb info failed");
					free(buffer);
					return -1;
				} else {
					// tuning_log("get awb info done");
					tuning_data->awb_head = 0xffffff02;
					tuning_data->awb_info[0] = awb_info.rgain;
					tuning_data->awb_info[1] = awb_info.bgain;
					tuning_data->awb_info[2] = awb_info.cct;
				}
				tuning_hbn_isp_hbplayer_show(g_vpm_isp_event, param->vpm_param.pipe_id, &out_img_group, buffer);
				free(buffer);
				ret = send_awb_stats_info(g_vpm_isp_event, param->vpm_param.pipe_id);
				if (ret < 0) {
					tuning_log("send awb stats failed");
					// return ret;
				}
				ret = send_ae_stats_info(g_vpm_isp_event, param->vpm_param.pipe_id);
				if (ret < 0) {
					tuning_log("send ae stats failed");
					// return ret;
				}
				send_meta_info(g_vpm_isp_event, param->vpm_param.pipe_id, (void *)(out_img_group.metadata),
						out_img_group.info.timestamps, out_img_group.info.frame_id);
		}
		ret = hbn_vnode_releaseframe_group(isp_vnode_fd, 0, &out_img_group);
		if (ret < 0) {
			tuning_log("free_ispbuf fail %d", ret);
			return ret;
		}
#endif
	}
	return 0;
}

static void *isp_get_data_thread(void *arg)
{
	tool_param_t param;
	int32_t ret;

	memcpy(&param, arg, sizeof(tool_param_t));

	while (1) {
		if (g_dump_count != 0) {
			ret = isp_dump_func(&param, g_dump_count);
			g_dump_count = 0;
		} else {
			ret = isp_get_data_func(&param);
		}

		if (ret < 0) {
			((tool_param_t*)arg)->isp_param.run_time = 0;
			return NULL;
		}
		usleep(10 * 1000);
	}
}
static int32_t get_2a_info(int32_t pipe_id, tuning_data_t *tuning_data)
{
	int32_t ret;
	ae_info_t ae_info;
	awb_info_t awb_info;
	ret = hb_isp_get_ae_info(pipe_id, &ae_info);
	if (ret < 0) {
		tuning_log("get ae info failed");
		return -1;
	} else {
		tuning_data->ae_head = 0xffffff01;
		tuning_data->ae_info[0] = ae_info.ae_exposure;
		tuning_data->ae_info[1] = ae_info.again;
		tuning_data->ae_info[2] = ae_info.dgain;
		tuning_data->ae_info[3] = ae_info.ispgain;
		tuning_data->ae_info[4] = ae_info.sys_exposure;
		tuning_data->ae_info[5] = ae_info.status_info_exp_log2;
		tuning_data->ae_info[6] = ae_info.cur_lux;
	}

	ret = hb_isp_get_awb_info(pipe_id, &awb_info);
	if (ret < 0) {
		tuning_log("get awb info failed");
		return -1;
	} else {
		tuning_data->awb_head = 0xffffff02;
		tuning_data->awb_info[0] = awb_info.rgain;
		tuning_data->awb_info[1] = awb_info.bgain;
		tuning_data->awb_info[2] = awb_info.cct;
	}
	return 0;
}

static int32_t isp_raw_fb_multi_dump(tool_param_t* param, char* raw_file_name)
{
	int32_t ret;
	hb_vio_buffer_t isp_buf;
	char output_file[MAX_PATH];
	char *path = param->isp_param.output_dirpath;
	char *raw_file = strrchr(raw_file_name, '/');

	param->isp_param.data_type = HB_VIO_ISP_YUV_DATA;
	if (param->isp_param.type == RGB || param->isp_param.type == RAW) {
		param->isp_param.data_type = HB_VIO_ISP_RAW_DATA;
	}

	ret = hb_vio_get_data(param->vpm_param.pipe_id, param->isp_param.data_type, &isp_buf);
	if (ret < 0) {
		tuning_log("get isp data fail %d", ret);
		return -1;
	}

	raw_file = (raw_file != NULL) ? (raw_file + 1) : raw_file;
	if (param->codec_param.enable != 0u) {
		snprintf(output_file, sizeof(output_file), "%s/%.*s.jpg", path, (int)(strlen(raw_file) - 4), raw_file);
		media_codec_buffer_t inputBuffer;
		memset(&inputBuffer, 0, sizeof(media_codec_buffer_t));
		media_codec_buffer_t outputBuffer;
		memset(&outputBuffer, 0, sizeof(media_codec_buffer_t));

		ret = hb_mm_mc_dequeue_input_buffer(context, &inputBuffer, 3000);
		if (ret < 0) {
			tuning_log("hb_mm_mc_dequeue_input_buffer failed");
			return ret;
		}
		inputBuffer.vframe_buf.phy_ptr[0] = isp_buf.img_addr.paddr[0];
		inputBuffer.vframe_buf.phy_ptr[1] = isp_buf.img_addr.paddr[1];
		inputBuffer.vframe_buf.vir_ptr[0] = (uint8_t *)isp_buf.img_addr.addr[0];
		inputBuffer.vframe_buf.vir_ptr[1] = (uint8_t *)isp_buf.img_addr.addr[1];
		ret = hb_mm_mc_queue_input_buffer(context, &inputBuffer, 100);
		if (ret < 0) {
			tuning_log("hb_mm_mc_queue_input_buffer failed");
			return ret;
		}
		ret = hb_mm_mc_dequeue_output_buffer(context, &outputBuffer, NULL, 1000);
		if (ret < 0) {
			tuning_log("hb_mm_mc_dequeue_output_buffer failed");
			return ret;
		}
		dumpToFile(output_file, (char *)outputBuffer.vframe_buf.vir_ptr[0], outputBuffer.vstream_buf.size);
		ret = hb_mm_mc_queue_output_buffer(context, &outputBuffer, 100);
		if (ret < 0) {
			tuning_log("hb_mm_mc_queue_output_buffer failed");
			return ret;
		}
	} else {
		if (param->isp_param.type == RGB) {
			snprintf(output_file, sizeof(output_file), "%s/%.*s.rgb", path, (int)(strlen(raw_file) - 4),
				 raw_file);
			dumpToFile(output_file, isp_buf.img_addr.addr[0], isp_buf.img_info.size[0]);
		} else if (param->isp_param.type == YUV) {
			snprintf(output_file, sizeof(output_file), "%s/%.*s.yuv", path, (int)(strlen(raw_file) - 4),
				 raw_file);
			dumpToFile2plane(output_file, isp_buf.img_addr.addr[0], isp_buf.img_addr.addr[1],
					 isp_buf.img_info.size[0], isp_buf.img_info.size[1]);
		} else if (param->isp_param.type == RAW) {
			if (param->isp_param.en_get_aeinfo) {
				tuning_data_t tuning_data;
				ret = get_2a_info(param->vpm_param.pipe_id, &tuning_data);
				if (ret < 0) {
					tuning_log("get 2a info failed");
					return ret;
				}
				snprintf(output_file, sizeof(output_file), "%s/%.*s.raw_2ainfo", path, (int)(strlen(raw_file) - 4),
					raw_file);
				dumpToFile(output_file, isp_buf.img_addr.addr[0], isp_buf.img_info.size[0]);
				dumpToFileAppend(output_file, (char *)&tuning_data, sizeof(tuning_data_t));
			} else {
				snprintf(output_file, sizeof(output_file), "%s/%.*s.raw", path, (int)(strlen(raw_file) - 4),
					raw_file);
				dumpToFile(output_file, isp_buf.img_addr.addr[0], isp_buf.img_info.size[0]);

			}
		}
		else { // raw+yuv only dump yuv
			snprintf(output_file, sizeof(output_file), "%s/%.*s.yuv", path, (int)(strlen(raw_file) - 4),
				 raw_file);
			dumpToFile2plane(output_file, isp_buf.img_addr.addr[0], isp_buf.img_addr.addr[1],
					 isp_buf.img_info.size[0], isp_buf.img_info.size[1]);
		}
	}
	ret = hb_vio_free_ispbuf(param->vpm_param.pipe_id, &isp_buf);
	if (ret < 0) {
		tuning_log("hb_vio_free_ispbuf failed");
		return ret;
	}
	return 0;
}

static int32_t isp_raw_fb_multi_func(tool_param_t *param)
{
	int32_t ret;
	int32_t i;
	int32_t proctime;
	struct timeval time_start = { 0 };
	struct timeval time_proc = { 0 };
	hb_vio_buffer_t fb_data;

	param->isp_param.raw_num = get_raw_files(param->isp_param.input_dirpath, g_raw_list);
	if (param->isp_param.raw_num == 0) {
		tuning_log("don't have raw file");
		return -1;
	}

	for (i = 0; i < param->isp_param.raw_num; i++) {
		gettimeofday(&time_start, NULL);
		ret = hb_vio_get_data(param->vpm_param.pipe_id, HB_VIO_SIF_FEEDBACK_SRC_DATA, &fb_data);
		if (ret < 0) {
			tuning_log("get isp raw buffer failed");
			return ret;
		}

		ret = load_raw_from_file(&fb_data, i, param);
		if (ret < 0) {
			tuning_log("load raw file fail %d", ret);
			return ret;
		}

		g_frameid++;
		fb_data.img_info.frame_id = g_frameid;
		ret = hb_vio_run_raw(param->vpm_param.pipe_id, &fb_data, 30000);
		if (ret < 0) {
			tuning_log("run raw fail %d", ret);
			return ret;
		}

		// tuning_log("run raw success");
		gettimeofday(&time_proc, NULL);
		proctime = time_cost_ms(&time_start, &time_proc);
		if (proctime < 33) {
			proctime = 33 - proctime;
			usleep(proctime * 1000);
		}

		ret = isp_raw_fb_multi_dump(param, g_raw_list[i]);
		if (ret < 0) {
			tuning_log("isp_raw_fb_multi_dump fail %d", ret);
			return ret;
		}
	}
	return ret;
}

static int32_t isp_raw_fb_func(tool_param_t *param)
{
	int32_t ret = 0;
	int32_t i;
	int32_t proctime;
	struct timeval time_start = { 0 };
	struct timeval time_proc = { 0 };
	hb_vio_buffer_t fb_data;

	for (i = 0; i < param->isp_param.raw_num; i++) {
		gettimeofday(&time_start, NULL);
		ret = hb_vio_get_data(param->vpm_param.pipe_id, HB_VIO_SIF_FEEDBACK_SRC_DATA, &fb_data);
		if (ret < 0) {
			tuning_log("get isp raw buffer failed");
			return ret;
		}

		ret = load_raw_from_file(&fb_data, i, param);
		if (ret < 0) {
			tuning_log("load raw file fail %d", ret);
			return ret;
		}

		if (param->isp_param.en_set_ctx) {
			ret = load_ctx_from_file(i, param);
			if (ret < 0) {
				tuning_log("load ctx file fail %d", ret);
				return ret;
			}

			ret = hb_isp_set_context(param->vpm_param.pipe_id, &param->isp_param.isp_ctx[i]);
			if (ret < 0) {
				tuning_log("set ctx failed %d", ret);
				return ret;
			}
		}

		g_frameid++;
		fb_data.img_info.frame_id = g_frameid;
		ret = hb_vio_run_raw(param->vpm_param.pipe_id, &fb_data, 30000);
		if (ret < 0) {
			tuning_log("run raw fail %d", ret);
			return ret;
		}

		// tuning_log("run raw success");
		gettimeofday(&time_proc, NULL);
		proctime = time_cost_ms(&time_start, &time_proc);
		if (proctime < 33) {
			proctime = 33 - proctime;
			usleep(proctime * 1000);
		}

		if (g_dump_count != 0) {
			ret = isp_dump_func(param, 1);
			g_dump_count--;
		} else {
			ret = isp_get_data_func(param);
		}
	}
	return ret;
}

static void *isp_raw_fb_thread(void *arg)
{
	int32_t ret;
	tool_param_t param;
	memcpy(&param, arg, sizeof(tool_param_t));

	param.isp_param.raw_num = get_raw_files(param.isp_param.input_dirpath, g_raw_list);
	if (param.isp_param.raw_num == 0) {
		tuning_log("don't have raw file");
		return NULL;
	}

	if (param.isp_param.en_set_ctx) {
		param.isp_param.ctx_num = get_ctx_files(param.isp_param.input_dirpath, g_ctx_list);
		if (param.isp_param.ctx_num == 0) {
			tuning_log("don't have ctx file");
			return NULL;
		} else {
			tuning_log("ctx file num = %d", param.isp_param.ctx_num);
		}
	}

	while (param.isp_param.fb_loop_cnt) {
		ret = isp_raw_fb_func(&param);
		if (ret < 0) {
			tuning_log("fb_func fail %d", ret);
			break;
		}
		param.isp_param.fb_loop_cnt--;
	}
	return NULL;
}

static int32_t isp_sensor_tool(tool_param_t *param)
{
	int32_t ret;
	pthread_t pid[2];
	tool_param_t param_dual[2];
	tool_param_t* p_param_dual[2];

	ret = hb_vio_init(param->vpm_param.vpm_file);
	if (ret < 0) {
		tuning_log("hb_vio_init fail ret %d", ret);
		return ret;
	}

	if (param->vin_param.vin_file) {
		ret = hb_cam_init(0, param->vin_param.vin_file);
		if (ret < 0) {
			tuning_log("hb_cam_init fail ret %d", ret);
			return ret;
		} else {
			tuning_log("hb_cam_init success");
		}
	}

	if (param->dual_sensor != 0) {
		p_param_dual[0] = &param_dual[0];
		p_param_dual[1] = &param_dual[1];
		memcpy(&param_dual[0], param, sizeof(tool_param_t));
		memcpy(&param_dual[1], param, sizeof(tool_param_t));
		param_dual[0].vpm_param.pipe_id = 0;
		param_dual[1].vpm_param.pipe_id = 1;
		ret = hb_vio_start_pipeline(p_param_dual[0]->vpm_param.pipe_id);
		if (ret < 0) {
			tuning_log("start pipeid:%d fail ret %d",p_param_dual[0]->vpm_param.pipe_id, ret);
			return ret;
		}
		ret = hb_vio_start_pipeline(p_param_dual[1]->vpm_param.pipe_id);
		if (ret < 0) {
			tuning_log("start pipeid:%d fail ret %d",p_param_dual[1]->vpm_param.pipe_id, ret);
			return ret;
		}
		ret = pthread_create(&pid[0], NULL, isp_get_data_thread, p_param_dual[0]);
		if (ret < 0) {
			tuning_log("isp get data thread create faided, ret =%d",
				   ret);
			return ret;
		}
		ret = pthread_create(&pid[1], NULL, isp_get_data_thread, p_param_dual[1]);
		if (ret < 0) {
			tuning_log("isp get data thread create faided, ret =%d",
				   ret);
			return ret;
		}
	} else {
		ret = hb_vio_start_pipeline(param->vpm_param.pipe_id);
		if (ret < 0) {
			tuning_log("start pipeid:%d fail ret %d",param->vpm_param.pipe_id, ret);
			return ret;
		}
		ret = pthread_create(&pid[0], NULL, isp_scanf_thread, param);
		if (ret < 0) {
			tuning_log("isp scanf thread create faided, ret =%d",
				   ret);
			return ret;
		}
		ret = pthread_create(&pid[1], NULL, isp_get_data_thread, param);
		if (ret < 0) {
			tuning_log("isp get data thread create faided, ret =%d",
				   ret);
			return ret;
		}
	}

	while (param->isp_param.run_time) {
		sleep(1);
		ret = pthread_kill(pid[0], 0) | pthread_kill(pid[1], 0);
		if (ret != 0) {
			tuning_log("get data or dump thread exited.");
			break;
		}
		if (param->isp_param.run_time != 0) {
			param->isp_param.run_time--;
		}
	}

	// if (param->vin_param.vin_file) {
	// 	hb_cam_stop(0);
	// }

	if (param->dual_sensor != 0) {
		hb_vio_stop_pipeline(p_param_dual[0]->vpm_param.pipe_id);
		hb_vio_stop_pipeline(p_param_dual[1]->vpm_param.pipe_id);
	} else {
		hb_vio_stop_pipeline(param->vpm_param.pipe_id);
	}

	if (param->vin_param.vin_file) {
		hb_cam_deinit(0);
	}

	hb_vio_deinit();
	return 0;
}

static int32_t isp_fd_tool(tool_param_t *param)
{
	int32_t ret;
	pthread_t pid[3];

	ret = hb_vio_init(param->vpm_param.vpm_file);
	if (ret < 0) {
		tuning_log("hb_vio_init fail ret %d", ret);
		return ret;
	}

	if (param->vin_param.vin_file) {
		ret = hb_cam_init(0, param->vin_param.vin_file);
		if (ret < 0) {
			tuning_log("hb_cam_init fail ret %d", ret);
			return ret;
		} else {
			tuning_log("hb_cam_init success");
		}
	}

	ret = hb_vio_start_pipeline(param->vpm_param.pipe_id);
	if (ret < 0) {
		tuning_log("hb_vio_start_pipeline pipeid:%d fail ret %d", param->vpm_param.pipe_id, ret);
		return ret;
	}

	ret = pthread_create(&pid[0], NULL, isp_raw_fb_thread, param);
	if (ret < 0) {
		tuning_log("isp feedback thread create faided, ret =%d", ret);
		return ret;
	}
	ret = pthread_create(&pid[1], NULL, isp_scanf_thread, param);
	if (ret < 0) {
		tuning_log("isp scanf thread create faided, ret =%d", ret);
		return ret;
	}
	usleep(30 * 1000);

	while (param->isp_param.run_time) {
		sleep(1);
		ret = pthread_kill(pid[0], 0) | pthread_kill(pid[1], 0);
		if (ret != 0) {
			tuning_log("raw feedback thread exited.");
			break;
		}
		param->isp_param.run_time--;
	}

	if (param->vin_param.vin_file) {
		hb_cam_stop(0);
	}
	hb_vio_stop_pipeline(param->vpm_param.pipe_id);
	if (param->vin_param.vin_file) {
		hb_cam_deinit(0);
	}
	hb_vio_deinit();
	return 0;
}

static int32_t isp_fd_multi_tool(tool_param_t *param)
{
	int32_t ret;

	ret = hb_vio_init(param->vpm_param.vpm_file);
	if (ret < 0) {
		tuning_log("hb_vio_init fail ret %d", ret);
		return ret;
	}

	if (param->vin_param.vin_file) {
		ret = hb_cam_init(0, param->vin_param.vin_file);
		if (ret < 0) {
			tuning_log("hb_cam_init fail ret %d", ret);
			return ret;
		} else {
			tuning_log("hb_cam_init success");
		}
	}

	ret = hb_vio_start_pipeline(param->vpm_param.pipe_id);
	if (ret < 0) {
		tuning_log("hb_vio_start_pipeline pipeid:%d fail ret %d", param->vpm_param.pipe_id, ret);
		return ret;
	}

	ret = parse_isp_attr(param);
	if ( ret < 0 )  {
		tuning_log("parse_isp_attr failed");
		return ret;
	}

	if (param->codec_param.enable != 0u) {
		ret = init_encoding_jpeg_nv12(param);
		if (ret < 0) {
			tuning_log("init encoder failed ret %d", param->vpm_param.pipe_id, ret);
			return ret;
		}
	}

	ret = isp_raw_fb_multi_func(param);
	if (ret < 0) {
		tuning_log("raw fb multi failed ret %d", param->vpm_param.pipe_id, ret);
		return ret;
	}

	if (param->codec_param.enable != 0u) {
		deinit_encoding_jpeg_nv12();
	}

	if (param->vin_param.vin_file) {
		hb_cam_stop(0);
	}

	hb_vio_stop_pipeline(param->vpm_param.pipe_id);

	if (param->vin_param.vin_file) {
		hb_cam_deinit(0);
	}
	hb_vio_deinit();
	return 0;
}

static int32_t cim_raw_fb_func(tool_param_t *param)
{
	int32_t ret = 0;
	int32_t i;
	int32_t proctime;
	struct timeval time_start = { 0 };
	struct timeval time_proc = { 0 };
	hb_vio_buffer_t fb_data;

	for (i = 0; i < param->isp_param.raw_num; i++) {
		gettimeofday(&time_start, NULL);
		ret = hb_vio_get_data(param->vpm_param.pipe_id, HB_VIO_CIM_FEEDBACK_SRC_DATA, &fb_data);
		if (ret < 0) {
			tuning_log("get isp raw buffer failed");
			return ret;
		}

		ret = load_raw_from_file(&fb_data, i, param);
		if (ret < 0) {
			tuning_log("load raw file fail %d", ret);
			return ret;
		}

		g_frameid++;
		fb_data.img_info.frame_id = g_frameid;
		ret = hb_vio_run_raw(param->vpm_param.pipe_id, &fb_data, 30000);
		if (ret < 0) {
			tuning_log("run raw fail %d", ret);
			return ret;
		}

		// tuning_log("run raw success");
		gettimeofday(&time_proc, NULL);
		proctime = time_cost_ms(&time_start, &time_proc);
		if (proctime < 33) {
			proctime = 33 - proctime;
			usleep(proctime * 1000);
		}

		if (g_dump_count != 0) {
			ret = isp_dump_func(param, 1);
			g_dump_count--;
		} else {
			ret = isp_get_data_func(param);
		}
	}
	return ret;
}

static void *cim_raw_fb_thread(void *arg)
{
	int32_t ret = 0;
	tool_param_t param;
	memcpy(&param, arg, sizeof(tool_param_t));

	param.isp_param.raw_num = get_raw_files(param.isp_param.input_dirpath, g_raw_list);
	if (param.isp_param.raw_num == 0) {
		tuning_log("don't have raw file");
		return NULL;
	}

	while (param.isp_param.fb_loop_cnt) {
		ret = cim_raw_fb_func(&param);
		if (ret < 0) {
			tuning_log("fb_func fail %d", ret);
			break;
		}
		param.isp_param.fb_loop_cnt--;
	}
	return NULL;
}

static int32_t cim_fb_tool(tool_param_t *param)
{
	int32_t ret;
	pthread_t pid[2];

	ret = hb_vio_init(param->vpm_param.vpm_file);
	if (ret < 0) {
		tuning_log("hb_vio_init fail ret %d", ret);
		return ret;
	}

	ret = hb_cam_init(0, param->vin_param.vin_file);
	if (ret < 0) {
		tuning_log("hb_cam_init fail ret %d", ret);
		return ret;
	} else {
		tuning_log("hb_cam_init success");
	}

	ret = hb_vio_start_pipeline(param->vpm_param.pipe_id);
	if (ret < 0) {
		tuning_log("hb_vio_start_pipeline pipeid:%d fail ret %d", param->vpm_param.pipe_id, ret);
		return ret;
	}

	ret = pthread_create(&pid[0], NULL, cim_raw_fb_thread, param);
	if (ret < 0) {
		tuning_log("isp feedback thread create faided, ret =%d", ret);
		return ret;
	}
	ret = pthread_create(&pid[1], NULL, isp_scanf_thread, param);
	if (ret < 0) {
		tuning_log("isp scanf thread create faided, ret =%d", ret);
		return ret;
	}
	usleep(30 * 1000);

	while (param->isp_param.run_time) {
		sleep(1);
		ret = pthread_kill(pid[0], 0) | pthread_kill(pid[1], 0);
		if (ret != 0) {
			tuning_log("raw feedback thread exited.");
			break;
		}
		param->isp_param.run_time--;
	}

	if (param->vin_param.vin_file) {
		hb_cam_stop(0);
	}
	hb_vio_stop_pipeline(param->vpm_param.pipe_id);
	if (param->vin_param.vin_file) {
		hb_cam_deinit(0);
	}
	hb_vio_deinit();
	return 0;
}

static void init_param(tool_param_t *param)
{
	param->isp_param.run_time = 2147483647;
	param->isp_param.input_dirpath = ".";
	param->isp_param.output_dirpath = ".";
	param->isp_param.raw_format = FORMAT_RAW16; //raw 16
}

static void print_usage(const char *prog)
{
	tuning_log("Usage: %s ", prog);
	puts(" -m       work mode\n"
	     "              0: ISP_TOOL \n"
	     "              1: ISP_FB_TOOL\n"
	     " -v       vpm_config path\n"
	     " -c       cam_config path\n"
	     " -p       pipe_id\n"
	     " -M       dual_sensor\n"
	     " -i       camera_index\n"
	     " -r       run time for isp tool (second)\n"
	     " -l       loop count for feedback mode\n"
	     " -E       enable hobotplayer\n"
	     " -b       enable get ae info\n"
	     " -B       enable set ae info\n"
	     " -z       enable get context\n"
	     " -Z       enable set context\n"
	     " -D       input path\n"
	     " -o       output path\n"
	     " -y       get yuv after ynr\n"
	     " -Y       enable ynr debug\n"
	     " -F       raw-format 1:raw8 2:raw12 3:raw16\n"
	     " -d       dump count brfore scanf\n"
	     " -q       codec quality factor\n"
	     " -e       enable codec\n"
	     " -h       usage help");
	exit(1);
}

static void parse_opts(int argc, char *argv[], tool_param_t *param)
{
	int cmd_ret;
	static const char short_options[] = "m:v:c:r:l:E:b:B:z:Z:D:y:Y:F:d:p:M:i:h:o:q:e:";
	while (1) {
		cmd_ret = getopt(argc, argv, short_options);
		if (cmd_ret == -1) {
			return;
		}
		switch (cmd_ret) {
		case 'm':
			param->work_mode = atoi(optarg);
			tuning_log("==== work_mode: %u", param->work_mode);
			break;
		case 'v':
			param->vpm_param.vpm_file = optarg;
			tuning_log("==== vpm_file: %s", param->vpm_param.vpm_file);
			break;
		case 'c':
			param->vin_param.vin_file = optarg;
			tuning_log("==== vin_file: %s", param->vin_param.vin_file);
			break;
		case 'r':
			param->isp_param.run_time = atoi(optarg);
			tuning_log("==== run_time: %lu", param->isp_param.run_time);
			break;
		case 'l':
			param->isp_param.fb_loop_cnt = atoi(optarg);
			tuning_log("==== fb_loop_cnt: %u", param->isp_param.fb_loop_cnt);
			break;
		case 'E':
			param->isp_param.en_hbplayer = atoi(optarg);
			tuning_log("==== en_hbplayer: %u", param->isp_param.en_hbplayer);
			break;
		case 'b':
			param->isp_param.en_get_aeinfo = atoi(optarg);
			tuning_log("==== en_get_aeinfo: %u", param->isp_param.en_get_aeinfo);
			break;
		case 'B':
			param->isp_param.en_set_aeinfo = atoi(optarg);
			tuning_log("==== en_set_aeinfo: %u", param->isp_param.en_set_aeinfo);
			break;
		case 'z':
			param->isp_param.en_get_ctx = atoi(optarg);
			tuning_log("==== en_get_ctx: %u", param->isp_param.en_get_ctx);
			break;
		case 'Z':
			param->isp_param.en_set_ctx = atoi(optarg);
			tuning_log("==== en_set_ctx: %u", param->isp_param.en_set_ctx);
			break;
		case 'D':
			param->isp_param.input_dirpath = optarg;
			tuning_log("==== input_dirpath: %s", param->isp_param.input_dirpath);
			break;
		case 'o':
			param->isp_param.output_dirpath = optarg;
			tuning_log("==== output_dirpath: %s", param->isp_param.output_dirpath);
			break;
		case 'y':
			param->isp_param.en_ynr = atoi(optarg);
			tuning_log("==== en_ynr: %u", param->isp_param.en_ynr);
			break;
		case 'Y':
			param->isp_param.en_ynr_debug = atoi(optarg);
			tuning_log("==== en_ynr_debug: %u", param->isp_param.en_ynr_debug);
			break;
		case 'F':
			param->isp_param.raw_format = atoi(optarg);
			tuning_log("==== raw_format: %u", param->isp_param.raw_format);
			break;
		case 'd':
			param->isp_param.dump_cnt = atoi(optarg);
			tuning_log("==== dump_cnt: %u", param->isp_param.dump_cnt);
			break;
		case 'p':
			param->vpm_param.pipe_id = atoi(optarg);
			tuning_log("==== pipe_id: %u", param->vpm_param.pipe_id);
			break;
		case 'M':
			param->dual_sensor = atoi(optarg);
			tuning_log("==== dual sensor: %u", param->dual_sensor);
			break;
		case 'i':
			param->vin_param.index = atoi(optarg);
			tuning_log("==== camera_index: %u", param->vin_param.index);
			break;
		case 'q':
			param->codec_param.quality_factor = atoi(optarg);
			tuning_log("==== codec quality_factor: %u", param->codec_param.quality_factor);
			break;
		case 'e':
			param->codec_param.enable = atoi(optarg);
			tuning_log("==== codec enable: %u", param->codec_param.enable);
			break;
		case 'h':
		default:
			print_usage(argv[0]);
			break;
		}
	}
}

int main(int argc, char *argv[])
{
	int32_t ret = 0;
	int32_t i;
	tool_param_t param = { 0 };
	init_param(&param);
	for (i = 0; i < MAX_DUMP_CNT; i++) {
		param.isp_param.isp_ctx[i].ptr = calloc(CTX_SIZE, 1);
		if (!param.isp_param.isp_ctx[i].ptr) {
			tuning_log("alloc context mem failed");
			return -1;
		}
	}

#ifdef ENABLE_HBPLAYER
	g_vpm_isp_event = hb_tool_start_transfer(0);
	hb_tool_event_setcb(g_vpm_isp_event, user_reg_ctrl_func, user_hb_api_ctrl_func,
			user_hb_calib_ctrl_func, user_common_ctrl_func, (void *)g_vpm_isp_event);
	hb_tool_event_enable(g_vpm_isp_event, EV_REG_FLAG);
	hb_tool_event_enable(g_vpm_isp_event, EV_API_FLAG);
	hb_tool_event_enable(g_vpm_isp_event, EV_CALIB_FLAG);
	hb_tool_event_enable(g_vpm_isp_event, EV_COMMON_FLAG);
#endif
	parse_opts(argc, argv, &param);
	if (argc < 2) {
		print_usage(argv[0]);
	}
	switch (param.work_mode) {
	case ISP_TOOL:
		g_format = "sensor";
		(void)isp_sensor_tool(&param);
		break;
	case ISP_FB_TOOL:
		g_format = "fb";
		(void)isp_fd_tool(&param);
		break;
	case ISP_FB_MULTI_TOOL:
		g_format = "fb";
		(void)isp_fd_multi_tool(&param);
		break;
	case CIM_FB_TOOL:
		g_format = "cim_fb";
		(void)cim_fb_tool(&param);
		break;
	default:
		ret = -1;
		tuning_log("work_mode %d not support", param.work_mode);
		break;
	}
	for (i = 0; i < MAX_DUMP_CNT; i++) {
		if (param.isp_param.isp_ctx[i].ptr) {
			free(param.isp_param.isp_ctx[i].ptr);
			param.isp_param.isp_ctx[i].ptr = NULL;
		}
	}
#ifdef ENABLE_HBPLAYER
	hb_tool_stop_transfer(g_vpm_isp_event);
#endif
	return ret;
}
