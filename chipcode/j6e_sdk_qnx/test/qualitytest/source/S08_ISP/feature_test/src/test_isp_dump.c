/**
 * Copyright 2023 <Copyright hobot>
 * @brief Store isp image files
 * @date 28/11/2023
 * @author v-yuan.liu
 */

#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

#include "test_isp_dump.h"
#include "hb_tool_server.h"
#include "hbplay_vin_isp.h"

int32_t read_raw_file(char *filename, char *buf, int32_t size)
{
	int32_t count = 0;
	FILE   *fd;

	if (!filename) {
		test_vio_err("filename is null.\n");
		return -1;
	}

	fd = fopen(filename, "rb");
	if (fd == NULL) {
		test_vio_err("open file fd is null.\n");
		return -1;
	}

	// fill data into the input buffer
	count = fread(buf, 1, size, fd);
	if (count <= 0) {
		test_vio_err("read fb_buf size <= 0.\n");
		fclose(fd);
		return -1;
	}

	fclose(fd);
	return 0;
}

void dump_rgb_data(hb_vio_buffer_t *buf)
{
	char   *bgr_img;
	int32_t rgb_size = buf->img_addr.width * buf->img_addr.height * 3;
	char	filename_rgb[50];

	bgr_img = (char *)malloc(rgb_size * sizeof(char));
	snprintf(filename_rgb, sizeof(filename_rgb), "rgb_img.rgb");
	dumpToFile(filename_rgb, bgr_img, rgb_size);

	free(bgr_img);
	bgr_img = NULL;

	return;
}

void dump_pym_data(pym_buffer_v3_t *pym_buf, uint32_t pipeline_id,
		   char *output_dir, uint32_t frame_count, uint32_t dynamic_num,
		   int32_t layer)
{
	char		 filename_yuv[300];
	int32_t		 type_index;
	int32_t		 size = 0;
	PYM_LAYER_TYPE_E enable_layer = (PYM_LAYER_TYPE_E)layer;
	char		 output_prefix[100];
	uint32_t	 dump_tv = 0;

	snprintf(output_prefix, 100, "%s/", output_dir);

	dump_tv = (pym_buf->pym_img_info.tv.tv_usec / 1000) +
		  (pym_buf->pym_img_info.tv.tv_sec * 1000);

	if (enable_layer >= PYM_DS0_DATA && enable_layer <= PYM_DS5_DATA) {
		type_index = (uint32_t)(enable_layer - DS_TYPE_OFFSET);
		size = pym_buf->ds_out[type_index].height *
		       pym_buf->ds_out[type_index].stride_size;
		snprintf(
			filename_yuv, sizeof(filename_yuv),
			"%spipe%d_ds%d_frameid%d_count%u_dynamic%d_tv%u_%d_%d.yuv",
			output_prefix, pipeline_id, type_index,
			pym_buf->pym_img_info.frame_id, frame_count,
			dynamic_num, dump_tv, pym_buf->ds_out[type_index].width,
			pym_buf->ds_out[type_index].height);

		dumpToFile2plane(filename_yuv,
				 pym_buf->ds_out[type_index].addr[0],
				 pym_buf->ds_out[type_index].addr[1], size,
				 size / 2);
	}

	return;
}

void dump_isp_data(hb_vio_buffer_t *buf, uint32_t pipe_id, char *output_dir,
		   uint32_t frame_count, uint32_t dynamic_num)
{
	char	 filename_rgb[300];
	char	 filename_raw[300];
	char	 filename_yuv[300];
	char	*nv12_img = NULL;
	uint32_t nv12_size = 0;
	char	 output_prefix[100];
	uint32_t dump_tv = (buf->img_info.tv.tv_usec / 1000) +
			   (buf->img_info.tv.tv_sec * 1000);

	snprintf(output_prefix, 100, "%s/", output_dir);
	if (buf->img_info.img_format == HB_RGB) {
		nv12_size = buf->img_addr.width * buf->img_addr.height * 3 / 2;
		nv12_img = (char *)malloc(
			(uint32_t)nv12_size); /*PRQA S 2707,5118*/
		// Convert to nv12 for easy conversion to jpg using ffmpeg
		pixel_format_rgb_to_nv12((RGBpixel *)buf->img_addr.addr[0],
					 nv12_img, buf->img_addr.width,
					 buf->img_addr.height);
		snprintf(
			filename_rgb, sizeof(filename_rgb),
			"%spipe%d_format%d_to_nv12_frameid%u_dynamic%d_count%d_tv%u_%d_%d.yuv",
			output_prefix, pipe_id, buf->img_info.img_format,
			buf->img_info.frame_id, dynamic_num, frame_count,
			dump_tv, buf->img_addr.width, buf->img_addr.height);
		dumpToFile(filename_rgb, nv12_img, nv12_size);
		free(nv12_img);
		nv12_img = NULL;
		return;
	} else if ((buf->img_info.img_format >= HB_RAW &&
		    buf->img_info.img_format <= HB_RAW24) ||
		   buf->img_info.img_format == HB_DECOMP_RAW) {
		snprintf(
			filename_raw, sizeof(filename_raw),
			"%spipe%d_format%d_frameid%u_dynamic%d_count%d_tv%u_%d_%d.raw",
			output_prefix, pipe_id, buf->img_info.img_format,
			buf->img_info.frame_id, dynamic_num, frame_count,
			dump_tv, buf->img_addr.width, buf->img_addr.height);

		dumpToFile(filename_raw, buf->img_addr.addr[0],
			   buf->img_info.size[0]);
	} else if (buf->img_info.img_format == HB_YUV422 ||
		   buf->img_info.img_format == HB_YUV444) {
		nv12_size = buf->img_addr.width * buf->img_addr.height * 3 / 2;
		nv12_img = (char *)malloc(
			(uint32_t)nv12_size); /*PRQA S 2707,5118*/
		if (buf->img_info.img_format == HB_YUV422) {
			pixel_format_nv16_to_nv12(buf->img_addr.addr[0],
						  buf->img_addr.addr[1],
						  nv12_img, buf->img_addr.width,
						  buf->img_addr.height);
		}
		if (buf->img_info.img_format == HB_YUV444) {
			pixel_format_nv24_to_nv12(buf->img_addr.addr[0],
						  buf->img_addr.addr[1],
						  nv12_img, buf->img_addr.width,
						  buf->img_addr.height);
		}
		snprintf(
			filename_yuv, sizeof(filename_yuv),
			"%spipe%d_format%d_to_nv12_frameid%u_dynamic%d_count%d_tv%u_%d_%d.yuv",
			output_prefix, pipe_id, buf->img_info.img_format,
			buf->img_info.frame_id, dynamic_num, frame_count,
			dump_tv, buf->img_addr.width, buf->img_addr.height);
		dumpToFile(filename_yuv, nv12_img, nv12_size);
		free(nv12_img);
		nv12_img = NULL;
		return;
	} else if (buf->img_info.img_format == HB_YUV420SP) {
		snprintf(
			filename_yuv, sizeof(filename_yuv),
			"%spipe%d_format%d_frameid%u_dynamic%d_count%d_tv%u_%d_%d.yuv",
			output_prefix, pipe_id, buf->img_info.img_format,
			buf->img_info.frame_id, dynamic_num, frame_count,
			dump_tv, buf->img_addr.width, buf->img_addr.height);
		dumpToFile2plane(filename_yuv, buf->img_addr.addr[0],
				 buf->img_addr.addr[1], buf->img_info.size[0],
				 buf->img_info.size[1]);
	} else {
		// Data includes yuv data and raw data
		snprintf(
			filename_raw, sizeof(filename_raw),
			"%spipe%d_format%d_frameid%u_dynamic%d_count%d_tv%u_%d_%d.raw",
			output_prefix, pipe_id, buf->img_info.img_format,
			buf->img_info.frame_id, dynamic_num, frame_count,
			dump_tv, buf->img_addr.width, buf->img_addr.height);
		// dump raw data
		dumpToFile(filename_raw, buf->img_addr.addr[2],
			   buf->img_info.size[2]);
		// dump yuv data
		if (buf->img_info.img_format == HB_YUV422_RAW12 ||
		    buf->img_info.img_format == HB_YUV422_RAW16) {
			nv12_size = buf->img_addr.width * buf->img_addr.height *
				    3 / 2;
			nv12_img = (char *)malloc(
				(uint32_t)nv12_size); /*PRQA S 2707,5118*/
			pixel_format_nv16_to_nv12(buf->img_addr.addr[0],
						  buf->img_addr.addr[1],
						  nv12_img, buf->img_addr.width,
						  buf->img_addr.height);
			snprintf(
				filename_yuv, sizeof(filename_yuv),
				"%spipe%d_format%d_to_nv12_frameid%u_dynamic%d_count%d_tv%u_%d_%d.yuv",
				output_prefix, pipe_id,
				buf->img_info.img_format,
				buf->img_info.frame_id, dynamic_num,
				frame_count, dump_tv, buf->img_addr.width,
				buf->img_addr.height);
			dumpToFile(filename_yuv, nv12_img, nv12_size);
			free(nv12_img);
			nv12_img = NULL;
			return;
		}
		snprintf(
			filename_yuv, sizeof(filename_yuv),
			"%spipe%d_format%d_frameid%u_dynamic%d_count%d_tv%u_%d_%d.yuv",
			output_prefix, pipe_id, buf->img_info.img_format,
			buf->img_info.frame_id, dynamic_num, frame_count,
			dump_tv, buf->img_addr.width, buf->img_addr.height);
		dumpToFile2plane(filename_yuv, buf->img_addr.addr[0],
				 buf->img_addr.addr[1], buf->img_info.size[0],
				 buf->img_info.size[1]);
	}
	return;
}

void pym_data_psnr(pym_buffer_v3_t *pym_buf_src, pym_buffer_v3_t *pym_buf_re,
		   test_isp_context_t *isp_ctx, uint32_t frame_count,
		   uint32_t dynamic_num, int32_t layer)
{
	int32_t		 type_index;
	PYM_LAYER_TYPE_E enable_layer = (PYM_LAYER_TYPE_E)layer;
	double		 data = 0;
	double		 data_rb = 0;
	int32_t		 width = 0;
	int32_t		 height = 0;
	int32_t		 stride_size = 0;
	char		*imgc_y = NULL;
	char		*imgc_uv = NULL;
	char		*imgp_y = NULL;
	char		*imgp_uv = NULL;
	uint32_t	 size = 0;
	char		 reference_img_name[100] = { 0 };
	FILE		*reference_fd;
	int32_t		 read_count = 0;

	if (pym_buf_src == NULL) {
		test_vio_err("pipe_id(%d) frame_count=%d buf is NULL.\n",
			      isp_ctx->pipe_id, frame_count);
		return;
	}

	if (enable_layer >= PYM_DS0_DATA && enable_layer <= PYM_DS5_DATA) {
		type_index = (uint32_t)(enable_layer - DS_TYPE_OFFSET);
		width = pym_buf_src->ds_out[type_index].width;
		height = pym_buf_src->ds_out[type_index].height;
		stride_size = pym_buf_src->ds_out[type_index].stride_size;
		imgc_y = pym_buf_src->ds_out[type_index].addr[0];
		imgc_uv = pym_buf_src->ds_out[type_index].addr[1];
		// optional
		if (pym_buf_re != NULL) {
			imgp_y = pym_buf_re->ds_out[type_index].addr[0];
			imgp_uv = pym_buf_re->ds_out[type_index].addr[1];
		}
	}
	// optional，Read the reference file locally
	if (pym_buf_re == NULL) {
		size = width * height;
		snprintf(reference_img_name, 100, "%s/yuv_%04u_pipe%d.yuv",
			 g_vio_ctx.output_dir, frame_count, isp_ctx->pipe_id);
		// First, find a file that matches the criteria under output dir
		if (access(reference_img_name, F_OK) != 0) {
			snprintf(reference_img_name, 100,
				 "/map/raw_reference/caseid_%d/pipe%d.yuv",
				 g_vio_ctx.raw_caseid, isp_ctx->pipe_id);
			// There's no file on it, Find matching files in a fixed directory
			if (access(reference_img_name, F_OK) != 0) {
				test_vio_err(
					"reference_img_name %s inexistence.\n",
					reference_img_name);
				return;
			}
		}
		reference_fd = fopen(reference_img_name, "r");
		if (reference_fd != NULL) {
			imgp_y = (char *)malloc(size);
			read_count = fread(
				imgp_y, 1, size,
				reference_fd); // The file is in nv12 format
			if (read_count <= 0) {
				test_vio_err("read %s size=0.\n",
					      reference_img_name);
				fclose(reference_fd);
				goto FREE_MEM;
			}
			imgp_uv = (char *)malloc(size / 2);
			read_count = fread(
				imgp_uv, 1, size / 2,
				reference_fd); // The file is in nv12 format
			if (read_count <= 0) {
				test_vio_err("read %s size=0.\n",
					      reference_img_name);
				fclose(reference_fd);
				goto FREE_MEM;
			}
			fclose(reference_fd);
		} else {
			test_vio_err("reference_fd is NULL.\n");
			return;
		}
	}
	// yuv structure similarity was compared
	data = ssim_pic(width, height, stride_size, (uint8_t *)imgc_y,
			(uint8_t *)imgp_y); // Y & luma contrast structure
	data_rb =
		ssim_pic_rb(width, height, stride_size, (uint8_t *)imgc_uv,
			    (uint8_t *)imgp_uv); // UV & luma contrast structure
	if ((data < 0.75 || data_rb < 0.75) &&
	    pym_buf_src->pym_img_info.frame_id > 15) {
		test_vio_err(
			"error pipe_id(%d) frameid %d layer %d pic psnr %lf\n",
			isp_ctx->pipe_id, pym_buf_src->pym_img_info.frame_id,
			enable_layer, data);
		test_vio_err(
			"error pipe_id(%d) frameid %d layer %d pic psnr rb %lf\n",
			isp_ctx->pipe_id, pym_buf_src->pym_img_info.frame_id,
			enable_layer, data_rb);
		dump_pym_data(pym_buf_src, isp_ctx->pipe_id,
			      g_vio_ctx.output_dir, frame_count, dynamic_num,
			      layer);
		if (pym_buf_re != NULL) {
			dump_pym_data(pym_buf_re, isp_ctx->pipe_id,
				      g_vio_ctx.output_dir, frame_count,
				      dynamic_num, layer);
		}
	} else {
		test_vio_info(
			"pipe_id(%d) frameid %d layer %d pic psnr %lf  %lf\n",
			isp_ctx->pipe_id, pym_buf_src->pym_img_info.frame_id,
			enable_layer, data, data_rb);
	}

FREE_MEM:
	// optional，Read the reference file locally
	if (pym_buf_re == NULL) {
		if (imgp_y) {
			free(imgp_y);
			imgp_y = NULL;
		}
		if (imgp_uv) {
			free(imgp_uv);
			imgp_uv = NULL;
		}
	}

	return;
}

void isp_data_psnr(hb_vio_buffer_t *buf_src, hb_vio_buffer_t *buf_re,
		   test_isp_context_t *isp_ctx, uint32_t frame_count,
		   uint32_t dynamic_num)
{
	double	 data = 0;
	double	 data_rb = 0;
	int32_t	 read_count = 0;
	uint32_t nv12_size = 0;
	char	*nv12_img_src = NULL;
	char	*nv12_img_re = NULL;
	char	 reference_img_name[100] = { 0 };
	FILE	*reference_fd;

	if (buf_src == NULL) {
		test_vio_err("pipe_id(%d) frame_count=%d buf is NULL.\n",
			      isp_ctx->pipe_id, frame_count);
		return;
	}

	if ((buf_src->img_info.img_format >= HB_RAW &&
	     buf_src->img_info.img_format <= HB_RAW24) ||
	    buf_src->img_info.img_format >= HB_IR8) {
		test_alog_warn("pipe_id(%d) img_format not support.\n",
			       isp_ctx->pipe_id);
		return;
	}

	if (buf_src->img_addr.width * buf_src->img_addr.height <= 0) {
		test_vio_err("pipe_id(%d) frameid(%d) width*height=0.\n",
			      isp_ctx->pipe_id, buf_src->img_info.frame_id);
		return;
	}

	nv12_size = buf_src->img_addr.width * buf_src->img_addr.height * 3 / 2;
	// Read the reference file locally
	if (buf_re == NULL) {
		snprintf(reference_img_name, 100, "%s/yuv_%04u_pipe%d.yuv",
			 g_vio_ctx.output_dir, frame_count, isp_ctx->pipe_id);
		// First, find a file that matches the criteria under output dir
		if (access(reference_img_name, F_OK) != 0) {
			snprintf(reference_img_name, 100,
				 "/map/raw_reference/caseid_%d/pipe%d.yuv",
				 g_vio_ctx.raw_caseid, isp_ctx->pipe_id);
			// There's no file on it, Find matching files in a fixed directory
			if (access(reference_img_name, F_OK) != 0) {
				test_vio_err(
					"reference_img_name %s inexistence.\n",
					reference_img_name);
				return;
			}
		}
		reference_fd = fopen(reference_img_name, "r");
		if (reference_fd != NULL) {
			nv12_img_re = (char *)malloc(nv12_size);
			read_count = fread(
				nv12_img_re, 1, nv12_size,
				reference_fd); // The file is in nv12 format
			if (read_count <= 0) {
				test_vio_err("read %s size=0.\n",
					      reference_img_name);
				free(nv12_img_re);
				nv12_img_re = NULL;
				fclose(reference_fd);
				return;
			}
			fclose(reference_fd);
		} else {
			test_vio_err("reference_fd is NULL.\n");
			return;
		}
	}

	if (buf_src->img_info.img_format == HB_YUV422 ||
	    buf_src->img_info.img_format == HB_YUV444 ||
	    buf_src->img_info.img_format == HB_YUV422_RAW12 ||
	    buf_src->img_info.img_format == HB_YUV422_RAW16 ||
	    buf_src->img_info.img_format == HB_RGB) {
		nv12_img_src = (char *)malloc(
			(uint32_t)nv12_size); /*PRQA S 2707,5118*/
		// Direct transmission of buf parameters
		if (buf_re != NULL) {
			nv12_img_re = (char *)malloc(
				(uint32_t)nv12_size); /*PRQA S 2707,5118*/
		}
		// Convert to nv12 and compare the structural similarity of nv12
		if (buf_src->img_info.img_format == HB_YUV422 ||
		    buf_src->img_info.img_format == HB_YUV422_RAW12 ||
		    buf_src->img_info.img_format == HB_YUV422_RAW16) {
			pixel_format_nv16_to_nv12(buf_src->img_addr.addr[0],
						  buf_src->img_addr.addr[1],
						  nv12_img_src,
						  buf_src->img_addr.width,
						  buf_src->img_addr.height);
			if (buf_re != NULL) {
				pixel_format_nv16_to_nv12(
					buf_re->img_addr.addr[0],
					buf_re->img_addr.addr[1], nv12_img_re,
					buf_re->img_addr.width,
					buf_re->img_addr.height);
			}
		} else if (buf_src->img_info.img_format == HB_YUV444) {
			pixel_format_nv24_to_nv12(buf_src->img_addr.addr[0],
						  buf_src->img_addr.addr[1],
						  nv12_img_src,
						  buf_src->img_addr.width,
						  buf_src->img_addr.height);
			if (buf_re != NULL) {
				pixel_format_nv24_to_nv12(
					buf_re->img_addr.addr[0],
					buf_re->img_addr.addr[1], nv12_img_re,
					buf_re->img_addr.width,
					buf_re->img_addr.height);
			}
		} else if (buf_src->img_info.img_format == HB_RGB) {
			pixel_format_rgb_to_nv12(
				(RGBpixel *)buf_src->img_addr.addr[0],
				nv12_img_src, buf_src->img_addr.width,
				buf_src->img_addr.height);
			if (buf_re != NULL) {
				pixel_format_rgb_to_nv12(
					(RGBpixel *)buf_re->img_addr.addr[0],
					nv12_img_re, buf_re->img_addr.width,
					buf_re->img_addr.height);
			}
		}
		// y structure similarity was compared
		// nv12 format stride=width
		data = ssim_pic(buf_src->img_addr.width,
				buf_src->img_addr.height,
				buf_src->img_addr.width,
				(uint8_t *)nv12_img_src,
				(uint8_t *)nv12_img_re);
		// uv structure similarity was compared
		data_rb = ssim_pic_rb(
			buf_src->img_addr.width, buf_src->img_addr.height,
			buf_src->img_addr.width,
			(uint8_t *)(nv12_img_src +
				    buf_src->img_addr.width *
					    buf_src->img_addr.height),
			(uint8_t *)(nv12_img_re +
				    buf_src->img_addr.width *
					    buf_src->img_addr.height));
	} else {
		// YUV420SP
		if (buf_re != NULL) {
			data = ssim_pic(buf_src->img_addr.width,
					buf_src->img_addr.height,
					buf_src->img_addr.stride_size,
					(uint8_t *)(buf_src->img_addr.addr[0]),
					(uint8_t *)(buf_re->img_addr.addr[0]));
			data_rb = ssim_pic_rb(
				buf_src->img_addr.width,
				buf_src->img_addr.height,
				buf_src->img_addr.stride_size,
				(uint8_t *)(buf_src->img_addr.addr[1]),
				(uint8_t *)(buf_re->img_addr.addr[1]));
		} else {
			data = ssim_pic(buf_src->img_addr.width,
					buf_src->img_addr.height,
					buf_src->img_addr.stride_size,
					(uint8_t *)(buf_src->img_addr.addr[0]),
					(uint8_t *)nv12_img_re);
			data_rb = ssim_pic_rb(
				buf_src->img_addr.width,
				buf_src->img_addr.height,
				buf_src->img_addr.stride_size,
				(uint8_t *)(buf_src->img_addr.addr[1]),
				(uint8_t *)(nv12_img_re +
					    (buf_src->img_addr.width *
					     buf_src->img_addr.height)));
		}
	}
	// Tentative threshold = 0.75
	// The first 10 frames may not converge completely
	if ((data < 0.75 || data_rb < 0.75) &&
	    buf_src->img_info.frame_id > 10) {
		test_vio_err("pipe_id(%d) frameid(%d) pic psnr %lf\n",
			      isp_ctx->pipe_id, buf_src->img_info.frame_id,
			      data);
		test_vio_err("pipe_id(%d) frameid(%d) pic psnr rb %lf\n",
			      isp_ctx->pipe_id, buf_src->img_info.frame_id,
			      data_rb);
		dump_isp_data(buf_src, isp_ctx->pipe_id, g_vio_ctx.output_dir,
			      frame_count, dynamic_num);
		if (buf_re != NULL) {
			dump_isp_data(buf_re, isp_ctx->pipe_id,
				      g_vio_ctx.output_dir, frame_count,
				      dynamic_num);
		}
	}

	if (nv12_img_src != NULL) {
		free(nv12_img_src);
		nv12_img_src = NULL;
	}
	if (nv12_img_re != NULL) {
		free(nv12_img_re);
		nv12_img_re = NULL;
	}

	return;
}