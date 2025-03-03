/**
 * Copyright 2023 <Copyright hobot>
 * @brief Capture and recharge images
 * @date 28/11/2023
 * @author v-yuan.liu
 */

#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <pthread.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>

#include "test_isp_collect_fb.h"
#include "test_isp_src.h"

#define FILE_NAME_CACHE 10240
#define MAX_RAW_PIPELINE 8


static void print_vio(hb_vio_buffer_t *vio_buf)
{
    test_vio_info("============= sensor_id: %d\n", vio_buf->img_info.sensor_id);
    test_vio_info("============= pipeline_id: %d\n", vio_buf->img_info.pipeline_id);
    test_vio_info("============= frame_id: %d\n", vio_buf->img_info.frame_id);
    test_vio_info("============= time_stamp: %ld\n", vio_buf->img_info.time_stamp);
    test_vio_info("============= buf_index: %d\n", vio_buf->img_info.buf_index);
    test_vio_info("============= img_format: %d\n", vio_buf->img_info.img_format);
    test_vio_info("============= width: %d\n", vio_buf->img_addr.width);
    test_vio_info("============= height: %d\n", vio_buf->img_addr.height);
    test_vio_info("============= stride_size: %d\n", vio_buf->img_addr.stride_size);
    test_vio_info("============= addr[0]: %p\n", vio_buf->img_addr.addr[0]);
    test_vio_info("============= addr[1]: %p\n", vio_buf->img_addr.addr[1]);
    test_vio_info("============= paddr[0]: %ld\n", vio_buf->img_addr.paddr[0]);
    test_vio_info("============= paddr[1]: %ld\n", vio_buf->img_addr.paddr[1]);
}

static void print_context(isp_context_t *isp_ctx)
{
    test_vio_info("============= ctx_frame_id: %d\n", isp_ctx->frame_id);
    test_vio_info("============= ctx_timestamp: %lu\n", isp_ctx->timestamp);
    if (isp_ctx->timestamp == 0)
    {
        test_vio_info("fail============= ctx_timestamp: %lu\n", isp_ctx->timestamp);
    }
}

int32_t test_isp_feedback_raw_ae(test_isp_context_t *isp_ctx)
{
	int32_t		ret;
	int32_t		count = 0;
	int32_t		time_cost;
	uint32_t	frame_count = 0;
	uint32_t	i;
	//uint32_t frame_id;
	hb_vio_buffer_t fb_buf;
	hb_vio_buffer_t buf;
	ae_info_t	ae_info;
	struct timespec dump_begin = { 0 };
	struct timespec dump_end = { 0 };
	struct timespec raw_fd_begin = { 0 };
	struct timespec raw_fd_end = { 0 };
	struct timespec write_buf = { 0 };
	uint32_t	time_out = 20000;
	FILE	       *fd;
	//int32_t ret_fd;
	char		dst_yuv_file[50] = { 0 };
	char		yuv_file[50] = { 0 };
	char		raw_file[50] = { 0 };
	char		ae_file[50] = { 0 };
	//struct timeval time_start = {0};
	//struct timeval read_ctx_time_start = {0};
	//char file_name[100] = {0};
	//struct stat statbuf;

	// manual 2a
	ret = hb_isp_pause_algo(isp_ctx->pipe_id);
	if (ret) {
		test_vio_err("pipe_id(%d) pause_algo ret = %d !\n",
			      isp_ctx->pipe_id, ret);
	}

	clock_gettime(CLOCK_MONOTONIC, &raw_fd_begin);
	for (uint32_t j = 0; j < g_vio_ctx.feedback_loop; j++) {
	for (i = 0; i < GET_RAW_CONTEXT_AE_CNT; i++) {
		/*if (img_path_multi[isp_ctx->pipe_id][i] == NULL)
        {
            test_vio_err("raw file name is null\n");
            ret = -1;
            return -1;
        }
        if (ctx_path_multi[isp_ctx->pipe_id][i] == NULL)
        {
            test_vio_err("ctx file name is null\n");
            ret = -1;
            return -1;
        }

		frame_id = vcs_get_frame_id_multi(img_path_multi[isp_ctx->pipe_id][i]);
        test_vio_info("find frame_id:%d\n", frame_id);
        gettimeofday(&time_start, NULL);

        gettimeofday(&read_ctx_time_start, NULL); //
        strcpy(file_name, ctx_path_multi[isp_ctx->pipe_id][i]);
        test_vio_info("ctx file name %s\n", file_name);
        ret_fd = open(img_path_multi[isp_ctx->pipe_id][i], O_RDWR);
        if (ret_fd < 0)
        {
            test_vio_err("open file %s fail\n", img_path_multi[isp_ctx->pipe_id][i]);
            continue;
        }
        // strcpy(raw_file, img_path_multi[pipe_id][i]);
        test_vio_info("raw file name %s\n", img_path_multi[isp_ctx->pipe_id][i]);
        stat(img_path_multi[isp_ctx->pipe_id][i], &statbuf);*/

		//dst yuv name
		snprintf(dst_yuv_file, sizeof(yuv_file),
			 "%s/dst_yuv_%04d_pipe%d.yuv", g_vio_ctx.output_dir,
			 frame_count, isp_ctx->pipe_id);
		//src yuv name
		snprintf(yuv_file, sizeof(yuv_file), "%s/yuv_%04d_pipe%d.yuv",
			 g_vio_ctx.output_dir, frame_count, isp_ctx->pipe_id);
		//raw name
		snprintf(raw_file, sizeof(raw_file), "%s/raw_%04d_pipe%d.raw",
			 g_vio_ctx.output_dir, frame_count, isp_ctx->pipe_id);
		//ae name
		snprintf(ae_file, sizeof(ae_file), "%s/ae_%04d_pipe%d.ae",
			 g_vio_ctx.output_dir, frame_count, isp_ctx->pipe_id);

		memset(&fb_buf, 0x00, sizeof(hb_vio_buffer_t));
		// get input buffer
		ret = hb_vio_get_data(isp_ctx->pipe_id,
				      HB_VIO_SIF_FEEDBACK_SRC_DATA, &fb_buf);
		if (ret) {
			test_vio_err("pipe_id(%d) raw feedback ret = %d !\n",
				      isp_ctx->pipe_id, ret);
			return -1;
		} else {
			test_vio_info("fb_buf.img_info.size[0]: %u\n",
					fb_buf.img_info.size[0]);
			test_vio_info("fb_buf.img_info.img_format: %u\n",
					fb_buf.img_info.img_format);

			// Read the file and fill it with buf,raw
			ret = read_raw_file(raw_file, fb_buf.img_addr.addr[0], fb_buf.img_info.size[0]);
			if (ret) {
				test_vio_err(
					"pipe_id(%d) read file fill buf ret=%d.\n",
					isp_ctx->pipe_id, ret);
				return -1;
			}
			// Read the file and fill it with buf,ae
			fd = fopen(ae_file, "rb");
			if (fd == NULL) {
				test_vio_err(
					"pipe_id(%d) open file fd is null.\n",
					isp_ctx->pipe_id);
				return -1;
			}
			// fill data into the input buffer
			count = fread(&ae_info, 1, sizeof(ae_info_t), fd);
			if (count <= 0) {
				test_vio_err(
					"pipe_id(%d) read fd size <= 0.\n",isp_ctx->pipe_id);
				fclose(fd);
				return -1;
			}
			fclose(fd);
			// read end
			clock_gettime(CLOCK_MONOTONIC, &write_buf);
			time_cost = time_cost_ms(&raw_fd_begin, &write_buf);
			test_vio_info("fb_buf write_buf(%d) time_cost=%d.\n",
					isp_ctx->pipe_id, time_cost);
			// set_ae
			ret = hb_isp_set_ae_info(isp_ctx->pipe_id, &ae_info);
			if (ret) {
				test_vio_err(
					"pipe_id(%d) hb_isp_set_ae_info ret=%d.\n",
					isp_ctx->pipe_id, ret);
				return -1;
			}
			fb_buf.img_info.frame_id = frame_count;
			// Input buffer feed back to isp
			ret = hb_vio_run_raw(isp_ctx->pipe_id, &fb_buf,
					     time_out);
			if (ret < 0) {
				test_vio_err(
					"pipe_id(%d) raw feedback ret=%d.\n",
					isp_ctx->pipe_id, ret);
				return -1;
			} else {
				test_vio_info(
					"pipe_id(%d) hb_vio_run_raw ret=%d\n",
					isp_ctx->pipe_id, ret);
				memset(&buf, 0x00, sizeof(hb_vio_buffer_t));
				// get isp data
				ret = hb_vio_get_data(isp_ctx->pipe_id,
						      isp_ctx->data_type, &buf);
				if (ret) {
					test_vio_err(
						"pipe_id(%d) hb_vio_get_data ret = %d !\n",
						isp_ctx->pipe_id, ret);
					return -1;
				} else {
					frame_count++;
					// buf info
					dbg_buf_info(isp_ctx->pipe_id, &buf);
					// dump isp data
					if (g_vio_ctx.need_dump) {
						clock_gettime(CLOCK_MONOTONIC,
							      &dump_begin);
						dumpToFile2plane(
							dst_yuv_file,
							buf.img_addr.addr[0],
							buf.img_addr.addr[1],
							buf.img_info.size[0],
							buf.img_info.size[1]);
						clock_gettime(CLOCK_MONOTONIC,
							      &dump_end);
						time_cost = time_cost_ms(
							&dump_begin, &dump_end);
						test_vio_info(
							"pipe_id(%d) dump file time_cost %d ms\n",
							isp_ctx->pipe_id,
							time_cost);
					}
					// Compare two adjacent frames
					// The automated test reads the files locally and compares them
					if (g_vio_ctx.image_compare) {
						isp_data_psnr(&buf, NULL,
							      isp_ctx,
							      frame_count, 0);
					}
					ret = hb_vio_free_ispbuf(
						isp_ctx->pipe_id, &buf);
					if (ret) {
						test_vio_err(
							"pipe_id(%d) hb_vio_free_ispbuf ret = %d.\n",
							isp_ctx->pipe_id, ret);
						return -1;
					}
					// Keep the call interval greater than 33ms
					clock_gettime(CLOCK_MONOTONIC,
						      &raw_fd_end);
					time_cost = time_cost_ms(&raw_fd_begin,
								 &raw_fd_end);
					if (time_cost < 33) {
						time_cost = 33 - time_cost;
						usleep(time_cost * 1000);
					}
				}
			}
		}
	}
	frame_count = 0;
	}

	return ret;
}

int32_t test_isp_get_raw_ae(test_isp_context_t *isp_ctx)
{
	int32_t		ret = -1;
	int32_t		time_cost = -1;
	uint32_t	frame_count = 0;
	int32_t		frame_id = 0;
	uint32_t	i;
	hb_vio_buffer_t buf;
	ae_info_t	ae_info;
	isp_buf_t	isp_buf[GET_RAW_CONTEXT_AE_CNT];
	struct timespec dump_frame_begin = { 0 };
	struct timespec dump_frame_end = { 0 };
	struct timespec get_frame_begin = { 0 };
	char		filename_raw[50] = { 0 };
	char		filename_yuv[50] = { 0 };
	char		filename_ae[50] = { 0 };

	clock_gettime(CLOCK_MONOTONIC, &get_frame_begin);
	for (i = 0; i < GET_RAW_CONTEXT_AE_CNT; i++) {
		memset(&buf, 0x00, sizeof(hb_vio_buffer_t));
		ret = hb_vio_get_data(isp_ctx->pipe_id, isp_ctx->data_type,
				      &buf);
		if (ret) {
			test_vio_err(
				"pipe_id(%d) hb_vio_get_data ret = %d !\n",
				isp_ctx->pipe_id, ret);
			goto FREE_BUF;

		} else {
			if (g_vio_ctx.need_dump != 1) {
			if ((buf.img_info.frame_id - frame_id) != 1) {
				test_vio_err(
					"pipe_id(%d) lost frame frame_id %d cur_frame_id %d\n",
					isp_ctx->pipe_id, frame_id,
					buf.img_info.frame_id);
			}
			}
			frame_id = buf.img_info.frame_id;
			// buf info
			dbg_buf_info(isp_ctx->pipe_id, &buf);
			//get ae
			memset(&ae_info, 0x00, sizeof(ae_info_t));
			ret = hb_isp_get_ae_info(isp_ctx->pipe_id, &ae_info);
			if (ret) {
				test_vio_err(
					"pipe_id(%d) hb_isp_get_ae_info ret = %d !\n",
					isp_ctx->pipe_id, ret);
				hb_vio_free_ispbuf(isp_ctx->pipe_id, &buf);
				goto FREE_BUF;
			}
			// Save it first to avoid the delay caused by dump files
			isp_buf[frame_count].addr_y =
				(char *)malloc(buf.img_info.size[0]);
			if (isp_buf[frame_count].addr_y != NULL) {
				memcpy(isp_buf[frame_count].addr_y,
				       buf.img_addr.addr[0],
				       buf.img_info.size[0]);
			} else {
				test_vio_err(
					"pipe_id(%d) malloc addr_y ret = %d !\n",
					isp_ctx->pipe_id, ret);
				hb_vio_free_ispbuf(isp_ctx->pipe_id, &buf);
				goto FREE_BUF;
			}
			isp_buf[frame_count].addr_uv =
				(char *)malloc(buf.img_info.size[1]);
			if (isp_buf[frame_count].addr_uv != NULL) {
				memcpy(isp_buf[frame_count].addr_uv,
				       buf.img_addr.addr[1],
				       buf.img_info.size[1]);
			} else {
				test_vio_err(
					"pipe_id(%d) malloc addr_uv ret = %d !\n",
					isp_ctx->pipe_id, ret);
				hb_vio_free_ispbuf(isp_ctx->pipe_id, &buf);
				goto FREE_BUF;
			}
			isp_buf[frame_count].addr_raw =
				(char *)malloc(buf.img_info.size[2]);
			if (isp_buf[frame_count].addr_raw != NULL) {
				memcpy(isp_buf[frame_count].addr_raw,
				       buf.img_addr.addr[2],
				       buf.img_info.size[2]);
			} else {
				test_vio_err(
					"pipe_id(%d) malloc addr_raw ret = %d !\n",
					isp_ctx->pipe_id, ret);
				hb_vio_free_ispbuf(isp_ctx->pipe_id, &buf);
				goto FREE_BUF;
			}
			isp_buf[frame_count].ae_info =
				(char *)malloc(sizeof(ae_info_t));
			if (isp_buf[frame_count].ae_info != NULL) {
				memcpy((void *)isp_buf[frame_count].ae_info,
				       (void *)&ae_info, sizeof(ae_info_t));
			} else {
				test_vio_err(
					"pipe_id(%d) malloc ae_info ret = %d !\n",
					isp_ctx->pipe_id, ret);
				hb_vio_free_ispbuf(isp_ctx->pipe_id, &buf);
				goto FREE_BUF;
			}
			isp_buf[frame_count].addr_size[0] =
				buf.img_info.size[0];
			isp_buf[frame_count].addr_size[1] =
				buf.img_info.size[1];
			isp_buf[frame_count].addr_size[2] =
				buf.img_info.size[2];
			// Save end
			
			// free buf
			ret = hb_vio_free_ispbuf(isp_ctx->pipe_id, &buf);
			if (ret) {
				test_vio_err(
					"pipe_id(%d) hb_vio_free_ispbuf ret = %d.\n",
					isp_ctx->pipe_id, ret);
				goto FREE_BUF;
			}
			frame_count++;
			// Calculate the frame rate
			cal_frame_rate(isp_ctx->pipe_id, frame_count,
				       &get_frame_begin);
		}
	
	//dump
	if (g_vio_ctx.need_dump) {
		clock_gettime(CLOCK_MONOTONIC, &dump_frame_begin);
		//for (i = 0; i < GET_RAW_CONTEXT_AE_CNT; i++) {
			// dump raw
			snprintf(filename_raw, sizeof(filename_raw),
				"%s/raw_%04d_pipe%d.raw", g_vio_ctx.output_dir, i,
				isp_ctx->pipe_id);
			dumpToFile(filename_raw, isp_buf[i].addr_raw,
				isp_buf[i].addr_size[2]);
			// dump ae
			snprintf(filename_ae, sizeof(filename_ae),
				"%s/ae_%04d_pipe%d.ae", g_vio_ctx.output_dir, i,
				isp_ctx->pipe_id);
			dumpAEToFile(filename_ae, isp_buf[i].ae_info,
					sizeof(ae_info_t));
			// dump yuv
			snprintf(filename_yuv, sizeof(filename_yuv),
				"%s/yuv_%04d_pipe%d.yuv", g_vio_ctx.output_dir, i,
				isp_ctx->pipe_id);
			dumpToFile2plane(filename_yuv, isp_buf[i].addr_y,
					isp_buf[i].addr_uv, isp_buf[i].addr_size[0],
					isp_buf[i].addr_size[1]);

		//dump end
		clock_gettime(CLOCK_MONOTONIC, &dump_frame_end);
		time_cost = time_cost_ms(&dump_frame_begin, &dump_frame_end);
		test_vio_info("pipe_id(%d) dump file time_cost %d ms\n",
				isp_ctx->pipe_id, time_cost);
		}
	}
	
	

FREE_BUF:
	for (i = 0; i < GET_RAW_CONTEXT_AE_CNT; i++) {
		if (isp_buf[i].addr_y != NULL) {
			free(isp_buf[i].addr_y);
			isp_buf[i].addr_y = NULL;
		}
		if (isp_buf[i].addr_uv != NULL) {
			free(isp_buf[i].addr_uv);
			isp_buf[i].addr_uv = NULL;
		}
		if (isp_buf[i].addr_raw != NULL) {
			free(isp_buf[i].addr_raw);
			isp_buf[i].addr_raw = NULL;
		}
	}

	return ret;
}

int32_t test_isp_feedback_raw_context(test_isp_context_t *isp_ctx)
{
	int32_t		ret = 0;
	int32_t		count = 0;
	int32_t		time_cost;
	uint32_t	frame_count = 0;
	uint32_t	frame_count_id = 0;
	hb_vio_buffer_t fb_buf;
	hb_vio_buffer_t buf;
	uint32_t	i;
	isp_context_t	ptx_t;
	struct timespec dump_begin = { 0 };
	struct timespec dump_end = { 0 };
	struct timespec raw_fd_begin = { 0 };
	struct timespec raw_fd_end = { 0 };
	struct timespec write_buf = { 0 };
	uint32_t	time_out = 20000;
	FILE	       *fd;
	char		yuv_file[50] = { 0 };
	char		dst_yuv_file[50] = { 0 };
	char		raw_file[50] = { 0 };
	char		ctx_file[50] = { 0 };
	char		src_md5[33] = { 0 };
	char		dst_md5[33] = { 0 };

	ptx_t.ptr = (void *)calloc(LEN_ADDR_ISP, 1);

	clock_gettime(CLOCK_MONOTONIC, &raw_fd_begin);
	for (uint32_t j = 0; j < g_vio_ctx.feedback_loop; j++) {
	for (i = 0; i < GET_RAW_CONTEXT_AE_CNT; i++) {

		fb_buf.img_info.frame_id = frame_count;
		frame_count_id = frame_count % 40;
		
		//dst yuv name
		snprintf(dst_yuv_file, sizeof(yuv_file),
			 "%s/dst_yuv_%04d_pipe%d.yuv", g_vio_ctx.output_dir,
			 frame_count_id, isp_ctx->pipe_id);
		//src yuv name
		snprintf(yuv_file, sizeof(yuv_file), "%s/yuv_%04d_pipe%d.yuv",
			 g_vio_ctx.output_dir, frame_count_id, isp_ctx->pipe_id);
		//raw name
		snprintf(raw_file, sizeof(raw_file), "%s/raw_%04d_pipe%d.raw",
			 g_vio_ctx.output_dir, frame_count_id, isp_ctx->pipe_id);
		//ctx name
		snprintf(ctx_file, sizeof(ctx_file), "%s/ctx_%04d_pipe%d.ctx",
			 g_vio_ctx.output_dir, frame_count_id, isp_ctx->pipe_id);

		memset(&fb_buf, 0x00, sizeof(hb_vio_buffer_t));
		// get input buffer
		ret = hb_vio_get_data(isp_ctx->pipe_id,
				      HB_VIO_SIF_FEEDBACK_SRC_DATA, &fb_buf);
		if (ret) {
			test_vio_err("pipe_id(%d) raw feedback ret = %d !\n",
				      isp_ctx->pipe_id, ret);
			goto FREE_BUF;
		} else {
			test_vio_info("fb_buf.img_info.size[0]: %u\n",
					fb_buf.img_info.size[0]);
			test_vio_info("fb_buf.img_info.img_format: %u\n",
					fb_buf.img_info.img_format);

			// Read the file and fill it with buf,raw
			ret = read_raw_file(raw_file, fb_buf.img_addr.addr[0],
					    fb_buf.img_info.size[0]);
			if (ret) {
				test_vio_err(
					"pipe_id(%d) read file fill buf ret=%d.\n",
					isp_ctx->pipe_id, ret);
				goto FREE_BUF;
			}
			// Read the file and fill it with buf,ctx
			fd = fopen(ctx_file, "rb");
			if (fd == NULL) {
				test_vio_err(
					"pipe_id(%d) open file fd is null.\n",
					isp_ctx->pipe_id);
				goto FREE_BUF;
			}
			// fill data into the input buffer
			count = fread(&ptx_t.crc16, 1, sizeof(ptx_t.crc16), fd);
			if (count <= 0) {
				test_vio_err(
					"pipe_id(%d) read fd size <= 0.\n",isp_ctx->pipe_id);
				fclose(fd);
				goto FREE_BUF;
			}
			// Continue reading according to the current offset of the file pointer
			count = fread(ptx_t.ptr, 1, LEN_ADDR_ISP, fd);
			if (count <= 0) {
				test_vio_err(
					"pipe_id(%d) read fd size <= 0.\n",isp_ctx->pipe_id);
				fclose(fd);
				goto FREE_BUF;
			}
			fclose(fd);
			// read end
			clock_gettime(CLOCK_MONOTONIC, &write_buf);
			time_cost = time_cost_ms(&raw_fd_begin, &write_buf);
			test_vio_info("fb_buf write_buf(%d) time_cost=%d.\n",
					isp_ctx->pipe_id, time_cost);

			// set_context
			ptx_t.len = LEN_ADDR_ISP;
			ret = hb_isp_set_context(isp_ctx->pipe_id, &ptx_t);
			if (ret) {
				test_vio_err(
					"pipe_id(%d) hb_isp_set_context ret=%d.\n",
					isp_ctx->pipe_id, ret);
				goto FREE_BUF;
			}
			
			// Refresh cached after writing
			ret = hb_mem_flush_buf_with_vaddr(
				(uint64_t)fb_buf.img_addr.addr[0],
				fb_buf.img_info.size[0]);
			if (ret != 0) {
				test_vio_err(
					"fb_buf hb_mem_flush_buf_with_vaddr(%d) ret=%d.\n",
					isp_ctx->pipe_id, ret);
				//fclose(fd);
				goto FREE_BUF;
			}
			// Input buffer feed back to isp
			ret = hb_vio_run_raw(isp_ctx->pipe_id, &fb_buf,
					     time_out);
			if (ret < 0) {
				test_vio_err(
					"pipe_id(%d) raw feedback ret=%d.\n",
					isp_ctx->pipe_id, ret);
				goto FREE_BUF;
			} else {
				test_vio_info(
					"pipe_id(%d) hb_vio_run_raw ret=%d\n",
					isp_ctx->pipe_id, ret);
				memset(&buf, 0x00, sizeof(hb_vio_buffer_t));
				// get isp data
				ret = hb_vio_get_data(isp_ctx->pipe_id,
						      isp_ctx->data_type, &buf);
				if (ret) {
					test_vio_err(
						"pipe_id(%d) hb_vio_get_data ret = %d !\n",
						isp_ctx->pipe_id, ret);
					goto FREE_BUF;
				} else {
					
					// buf info
					dbg_buf_info(isp_ctx->pipe_id, &buf);
					// dump isp data
					if (g_vio_ctx.need_dump) {
						// Refresh cached before reading
						ret = hb_mem_invalidate_buf_with_vaddr(
							(uint64_t)buf.img_addr
								.addr[0],
							buf.img_info.size[0]);
						clock_gettime(CLOCK_MONOTONIC,
							      &dump_begin);
						dumpToFile2plane(
							dst_yuv_file,
							buf.img_addr.addr[0],
							buf.img_addr.addr[1],
							buf.img_info.size[0],
							buf.img_info.size[1]);
						clock_gettime(CLOCK_MONOTONIC,
							      &dump_end);
						time_cost = time_cost_ms(
							&dump_begin, &dump_end);
						test_vio_info(
							"pipe_id(%d) dump file time_cost %d ms\n",
							isp_ctx->pipe_id,
							time_cost);
					}
					ret = hb_vio_free_ispbuf(
						isp_ctx->pipe_id, &buf);
					if (ret) {
						test_vio_err(
							"pipe_id(%d) hb_vio_free_ispbuf ret = %d.\n",
							isp_ctx->pipe_id, ret);
						goto FREE_BUF;
					}
					// md5sum
					if(g_vio_ctx.diff_md5 == 1){
						ret = calculate_md5sum_file(
						(const char *)yuv_file,
						src_md5);
						src_md5[32]='\0';
					if (ret) {
						test_vio_err(
							"pipe_id(%d) calculate_md5sum  ret = %d.\n",
							isp_ctx->pipe_id, ret);
						goto FREE_BUF;
					}
					ret = calculate_md5sum_file(
						(const char *)dst_yuv_file,
						dst_md5);
						dst_md5[32]='\0';
						test_vio_info("652:dst_md5: %s\n",dst_md5);
					if (ret) {
						test_vio_err(
							"pipe_id(%d) calculate_md5sum  ret = %d.\n",
							isp_ctx->pipe_id, ret);
						goto FREE_BUF;
					}
					test_vio_info("659:src_md5=%s,dst_md5=%s \n",src_md5,dst_md5);
					if (strcmp(src_md5, dst_md5) != 0) {
						test_vio_err(
							"pipe_id(%d) calculate_md5sum  ret = %d.\n",
							isp_ctx->pipe_id, ret);
						//goto FREE_BUF;
					}
					}
					
					// Keep the call interval greater than 33ms
					clock_gettime(CLOCK_MONOTONIC,
						      &raw_fd_end);
					time_cost = time_cost_ms(&raw_fd_begin,
								 &raw_fd_end);
					if (time_cost < 33) {
						time_cost = 33 - time_cost;
						usleep(time_cost * 1000);
					}
				}
			}
		}
		frame_count++;
	}
	//frame_count = 0;
	}

FREE_BUF:
	if (ptx_t.ptr != NULL) {
		free(ptx_t.ptr);
		ptx_t.ptr = NULL;
	}

	return ret;
}



int32_t test_isp_get_raw_context(test_isp_context_t *isp_ctx)
{
	int32_t		ret = -1;
	int32_t		time_cost = -1;
	uint32_t	frame_count = 0;
	hb_vio_buffer_t buf;
	isp_context_t	ptx_t;
	uint32_t	i;
	struct timespec dump_frame_begin = { 0 };
	struct timespec dump_frame_end = { 0 };
	struct timespec get_frame_begin = { 0 };
	char		filename_raw[50] = { 0 };
	char		filename_yuv[50] = { 0 };
	char		filename_ctx[50] = { 0 };
	char command[100];
	FILE *fp;
	//isp_context_info_t isp_context_info;

	ptx_t.ptr = (void *)calloc(LEN_ADDR_ISP, 1);
	// notify kernel to start dump context
	//ret = hb_isp_get_context(isp_ctx->pipe_id, &ptx_t);//不关注第一帧
	//usleep(500 * 1000);
	clock_gettime(CLOCK_MONOTONIC, &get_frame_begin);
	for (i = 0; i < GET_RAW_CONTEXT_AE_CNT; i++) {
		memset(&buf, 0x00, sizeof(hb_vio_buffer_t));
		ret = hb_vio_get_data(isp_ctx->pipe_id, isp_ctx->data_type,
				      &buf);
		if (ret) {
			test_vio_err(
				"pipe_id(%d) hb_vio_get_data ret = %d !\n",
				isp_ctx->pipe_id, ret);
			goto FREE_BUF;

		} else {
			// buf info
			dbg_buf_info(isp_ctx->pipe_id, &buf);
			// raw-->frameid--->context
			ptx_t.frame_id = buf.img_info.frame_id;
			ret = hb_isp_get_context(isp_ctx->pipe_id, &ptx_t);
			if (ret < 0) {
				test_vio_err(
					"pipe_id(%d) get_context ret=%d!\n",
					isp_ctx->pipe_id, ret);
				hb_vio_free_ispbuf(isp_ctx->pipe_id, &buf);
				goto FREE_BUF;
			}
			test_vio_info("ptx_t frame id = %d\n",
					ptx_t.frame_id);
			if(g_vio_ctx.isp_printf_check){
				print_vio(&buf);
            	print_context(&ptx_t);
			}

			//isp_context_info.isp_context.frame_id = ptx_t.frame_id;
			//check_context(isp_ctx->pipe_id, &ptx_t, &isp_context_info);

			if (ptx_t.ptr == NULL) {
        		test_vio_err("ISP context pointer is NULL.\n");
       			return -1;
    		}

			test_alog_info("CRC value: %x\n", ptx_t.crc16);
    		if (ptx_t.crc16 != crc16(0xffff, (const uint8_t*)ptx_t.ptr, LEN_ADDR_ISP)) {
        		test_vio_err("CRC check failed for ISP context.\n");
        		return -1;
    		}
    		if (ptx_t.frame_id < 0) {
        		test_vio_err("Invalid frame ID in ISP context.\n");
        		return -1;
    		}
    		test_alog_info("Frame ID: %d\n", ptx_t.frame_id);
    		if (ptx_t.len != LEN_ADDR_ISP) {
        		test_vio_err("Invalid length in ISP context.\n");
        		return -1;
    }
    		test_alog_info("Length: %d\n", ptx_t.len);
			test_alog_info("Timestamp: 0x%lx\n", ptx_t.timestamp);

			// dump
			clock_gettime(CLOCK_MONOTONIC, &dump_frame_begin);
			// dump raw
			snprintf(filename_raw, sizeof(filename_raw),
				 "%s/raw_%04d_pipe%d.raw", g_vio_ctx.output_dir,
				 frame_count, isp_ctx->pipe_id);
			dumpToFile(filename_raw, buf.img_addr.addr[2],
				   buf.img_info.size[2]);
			// dump context
			snprintf(filename_ctx, sizeof(filename_ctx),
				 "%s/ctx_%04d_pipe%d.ctx", g_vio_ctx.output_dir,
				 frame_count, isp_ctx->pipe_id);
			dumpCtxToFile(filename_ctx, (char *)&ptx_t.crc16,
				      sizeof(ptx_t.crc16));
			dumpCtxToFile(filename_ctx, (char *)ptx_t.ptr,
				      LEN_ADDR_ISP);
			// dump yuv
			snprintf(filename_yuv, sizeof(filename_yuv),
				 "%s/yuv_%04d_pipe%d.yuv", g_vio_ctx.output_dir,
				 frame_count, isp_ctx->pipe_id);
			dumpToFile2plane(filename_yuv, buf.img_addr.addr[0],
					 buf.img_addr.addr[1],
					 buf.img_info.size[0],
					 buf.img_info.size[1]);
			clock_gettime(CLOCK_MONOTONIC, &dump_frame_end);
			time_cost = time_cost_ms(&dump_frame_begin,
						 &dump_frame_end);
			test_vio_info(
				"pipe_id(%d) dump file time_cost %d ms\n",
				isp_ctx->pipe_id, time_cost);
			// dump end
			ret = hb_vio_free_ispbuf(isp_ctx->pipe_id, &buf);
			if (ret) {
				test_vio_err(
					"pipe_id(%d) hb_vio_free_ispbuf ret = %d.\n",
					isp_ctx->pipe_id, ret);
				goto FREE_BUF;
			}
			frame_count++;
			// Calculate the frame rate
			cal_frame_rate(isp_ctx->pipe_id, frame_count,
				       &get_frame_begin);
			if (buf.img_info.frame_id != ptx_t.frame_id)
        	{
            	test_vio_err("%s[%d] pipe_id %d frame_id diff buf frameid=%d ctx frameid=%d!\n",
                          	__func__, __LINE__, isp_ctx->pipe_id, buf.img_info.frame_id, ptx_t.frame_id);
            	snprintf(command, sizeof(command), "rm -rf %s", filename_ctx);
            	fp = popen(command, "r");
            	snprintf(command, sizeof(command), "rm -rf %s", filename_raw);
            	fp = popen(command, "r");
            	pclose(fp);
            	continue;
        	}
		}
	}

FREE_BUF:
	if (ptx_t.ptr != NULL) {
		free(ptx_t.ptr);
		ptx_t.ptr = NULL;
	}

	return ret;
}

/*static int vcs_file_name_collect(char *path, int pipe_id)
{
    struct dirent **namelist;
    int n, i;
    char pipe_num[20] = {
        0,
    };

    // snprintf(raw_suffix, 20, "pipe%d.raw", pipe_id);

    // snprintf(ctx_suffix, 20, "pipe%d.ctx", pipe_id);

    n = scandir(path, &namelist, NULL, alphasort);
    if (n == -1)
    {
        perror("scandir fail");
        exit(EXIT_FAILURE);
    }
    if (n > FILE_NAME_CACHE)
    {
        for (i = n - 1; i > FILE_NAME_CACHE - 1; i--)
        {
            free(namelist[i]);
        }
        n = FILE_NAME_CACHE;
    }
    snprintf(pipe_num, 20, "%s%d", "pipe", pipe_id);
    for (i = 0; i < n; i++)
    {

        if (!strstr(namelist[i]->d_name, ".raw") && !strstr(namelist[i]->d_name, ".ctx") && !strstr(namelist[i]->d_name, ".yuv"))
        {
            free(namelist[i]);
            continue;
        }
        if (strstr(namelist[i]->d_name, ".raw"))
        {
            if (strstr(namelist[i]->d_name, pipe_num))
            {
                strcpy(img_path_multi[pipe_id][img_num_multi[pipe_id]], path);
                img_path_multi[pipe_id][img_num_multi[pipe_id]][strlen(img_path_multi[pipe_id][img_num_multi[pipe_id]])] = '/';
                strcat(img_path_multi[pipe_id][img_num_multi[pipe_id]++], namelist[i]->d_name);
            }
        }

        if (strstr(namelist[i]->d_name, ".yuv"))
        {
            if (strstr(namelist[i]->d_name, pipe_num))
            {
                strcpy(yuv_path_multi[pipe_id][yuv_num_multi[pipe_id]], path);
                yuv_path_multi[pipe_id][yuv_num_multi[pipe_id]][strlen(yuv_path_multi[pipe_id][yuv_num_multi[pipe_id]])] = '/';
                strcat(yuv_path_multi[pipe_id][yuv_num_multi[pipe_id]++], namelist[i]->d_name);
            }
        }

        if (strstr(namelist[i]->d_name, ".ctx"))
        {
            if (strstr(namelist[i]->d_name, pipe_num))
            {
                strcpy(ctx_path_multi[pipe_id][ctx_count_multi[pipe_id]], path);
                ctx_path_multi[pipe_id][ctx_count_multi[pipe_id]][strlen(ctx_path_multi[pipe_id][ctx_count_multi[pipe_id]])] = '/';
                strcat(ctx_path_multi[pipe_id][ctx_count_multi[pipe_id]++], namelist[i]->d_name);
            }
        }
        free(namelist[i]);
    }
    free(namelist);
    return 0;
}*/

void *test_isp_collect_fb_thread(void *arg)
{
	int		    ret = 0;
	test_isp_context_t *isp_ctx = (test_isp_context_t *)arg;

	test_vio_info("pipe_id(%d) test_isp_thread(%lu)---runing.\n",
			isp_ctx->pipe_id, isp_ctx->thread);

	// Select the execution method based on parameter passing
	if (g_vio_ctx.func_type & RUN_FUNC_GET_RAW_CONTEXT) {
		ret = test_isp_get_raw_context(isp_ctx);
	} else if (g_vio_ctx.func_type & RUN_FUNC_FB_RAW_CONTEXT) {
		ret = test_isp_feedback_raw_context(isp_ctx);
	} else if (g_vio_ctx.func_type & RUN_FUNC_GET_RAW_AE) {
		ret = test_isp_get_raw_ae(isp_ctx);
	} else if (g_vio_ctx.func_type & RUN_FUNC_FB_RAW_AE) {
		ret = test_isp_feedback_raw_ae(isp_ctx);
	}

	if (ret == 0) {
		test_vio_info("pipe_id(%d) test_isp_thread(%lu)---end.\n",
				isp_ctx->pipe_id, isp_ctx->thread);
	} else {
		isp_ctx->error_num = ret;
		test_vio_err("pipe_id(%d) test_isp_thread(%lu)---error.\n",
			      isp_ctx->pipe_id, isp_ctx->thread);
	}

	pthread_exit(NULL);
}