/**
 * Copyright 2023 <Copyright hobot>
 * @brief The main process of testing the isp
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

#include "test_isp_src.h"
#include "test_isp_tuning.h"
#include "hb_vpm_data_info.h"
#include "hb_vin_data_info.h"
#include "hb_vio_interface.h"
#include "hbplay_vin_isp.h"


#define TIME_TOLERANCE 100000
#define FRAME_DELAY_TOLERANCE 120
#define NO_CHECK_FPS 0

static calc_fps_flag_e get_frame_flag(uint32_t index){
    calc_fps_flag_e result = MIDDLE_FRAME;
    if(index == 0){
        result = FIRST_FRAME;
    } else if (index == g_vio_ctx.get_data_loops - 1){
        result = LAST_FRAME;
    } else {
        result = MIDDLE_FRAME;
    }
    return result;

}

int32_t test_isp_raw_feedback_to_pym(test_isp_context_t *isp_ctx)
{
	int32_t	 ret;
	int32_t	 time_cost_bak;
	uint32_t frame_count = 0;
	int64_t	 flags = HB_MEM_USAGE_CPU_READ_OFTEN |
			HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_vio_buffer_t	    fb_buf;
	hb_vio_buffer_t	    buf;
	pym_buffer_v3_t	    pym_buf;
	hb_mem_common_buf_t ctx_ptr = { 0 };
	hb_mem_common_buf_t ae_5bin_ptr = { 0 };
	struct timespec	    dump_begin = { 0 };
	struct timespec	    dump_end = { 0 };
	struct timespec	    raw_fd_begin = { 0 };
	struct timespec	    raw_fd_end = { 0 };
	struct timespec	    write_buf = { 0 };
	uint32_t	    dynamic_num = 0;
	uint32_t	    time_out = 20000;
	int32_t		    count = 0;
	isp_info_t	    isp_info;
	isp_ae5bin_stats_t  ae5bin_stats;
	FILE		   *fd;
	VIO_DATA_TYPE_E	    pym_data_type = HB_VIO_PYM_DATA_V3;
	isp_ae5bin_stats_t  ae5bin_stats_mp = {0};
	isp_statistics_t get_ae_statistics;
	isp_statistics_t get_awb_statistics;
	ae_info_t	 get_ae_info = {0};
	awb_info_t	 get_awb_info = {0};

	if (isp_ctx->raw_file[0] == '\0') {
		test_vio_err("pipe_id(%d) isp_raw_file is null\n",
			      isp_ctx->pipe_id);
		return -1;
	} else {
		test_vio_info("pipe_id(%d) isp_raw_file is %s\n",
				isp_ctx->pipe_id, isp_ctx->raw_file);
	}

	ctx_ptr.virt_addr = NULL;
	ae_5bin_ptr.virt_addr = NULL;

	// Apply for recycling only once
	if (g_vio_ctx.get_tuning) {
		if (g_vio_ctx.tuning_2a & 0x01) {
		memset(&isp_info, 0x00, sizeof(isp_info_t));
		ret = hb_mem_alloc_com_buf(LEN_ADDR_ISP, flags, &ctx_ptr);
		if (ret) {
			test_vio_err("pipe_id(%d) alloc_com_buf ret = %d !\n",
				      isp_ctx->pipe_id, ret);
			return -1;
		}
		isp_info.isp_context.ptr = (void *)ctx_ptr.virt_addr;
		/*ae5bin*/
		memset(&ae5bin_stats, 0x0, sizeof(isp_ae5bin_stats_t));
		ret = hb_mem_alloc_com_buf(ISP_AE_5BIN_LEN, flags,
					   &ae_5bin_ptr);
		if (ret) {
			test_vio_err("pipe_id(%d) alloc_com_buf ret = %d !\n",
				      isp_ctx->pipe_id, ret);
			return -1;
		}
		ae5bin_stats.ae_5bin_ptr = (void *)ae_5bin_ptr.virt_addr;
		}
		if (g_vio_ctx.tuning_2a & 0x02) {
			memset(&get_awb_statistics, 0x00, sizeof(isp_statistics_t));
		}
		if (g_vio_ctx.tuning_2a & 0x04) {
			memset(&get_ae_statistics, 0x00, sizeof(isp_statistics_t));
		}
		if (g_vio_ctx.tuning_2a & 0x08) {
			memset(&get_ae_info, 0x00, sizeof(ae_info_t));
		}
		if (g_vio_ctx.tuning_2a & 0x10) {
			memset(&get_awb_info, 0x00, sizeof(awb_info_t));
		}
		if (g_vio_ctx.tuning_2a & 0x20) {
			ae5bin_stats_mp.ae_5bin_ptr = (void *)malloc(ISP_AE_5BIN_LEN);
		}

	}

	//while (check_end(g_vio_ctx.end_time, g_vio_ctx.run_time)) {
	for(uint32_t i = 0; i < g_vio_ctx.get_data_loops; i++){
		g_vio_ctx.check_frame_loops = i;
		clock_gettime(CLOCK_MONOTONIC, &raw_fd_begin);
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
			fd = fopen(isp_ctx->raw_file, "rb");
			if (fd == NULL) {
				test_vio_err(
					"pipe_id(%d) open isp_raw_file fd is null.\n",
					isp_ctx->pipe_id);
				goto FREE_BUF;
			}
			// fill data into the input buffer
			count = fread(fb_buf.img_addr.addr[0], 1,
				      fb_buf.img_info.size[0], fd);
			if (count <= 0) {
				test_vio_err(
					"pipe_id(%d) read fb_buf size < 0.\n",
					isp_ctx->pipe_id);
				fclose(fd);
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
				fclose(fd);
				goto FREE_BUF;
			}
			clock_gettime(CLOCK_MONOTONIC, &write_buf);
			time_cost_bak = time_cost_ms(&raw_fd_begin, &write_buf);
			test_vio_info("fb_buf write_buf(%d) time_cost_bak=%d.\n",
					isp_ctx->pipe_id, time_cost_bak);
			fclose(fd);

			fb_buf.img_info.frame_id = frame_count;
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
				// isp-offline-pym
				// The isp needs to be fed back into pym
				if (!(isp_ctx->isp_online_pym)) {
					memset(&buf, 0x00,
					       sizeof(hb_vio_buffer_t));
					// get isp data
					ret = hb_vio_get_data(
						isp_ctx->pipe_id,
						isp_ctx->data_type, &buf);
					if (ret) {
						test_vio_err(
							"pipe_id(%d) hb_vio_get_data type %d ret = %d !\n",
							isp_ctx->pipe_id,
							isp_ctx->data_type,
							ret);
						goto FREE_BUF;
					}
					// fed back into pym
					ret = hb_vio_run_pym(isp_ctx->pipe_id,
							     &buf);
					if (ret < 0) {
						hb_vio_free_ispbuf(
							isp_ctx->pipe_id, &buf);
						test_vio_err(
							"pipe_id(%d) hb_vio_pym_process ret = %d !\n",
							isp_ctx->pipe_id, ret);
						goto FREE_BUF;
					}
					ret = hb_vio_free_ispbuf(
						isp_ctx->pipe_id, &buf);
					if (ret < 0) {
						test_vio_err(
							"pipe_id(%d) hb_vio_free_ispbuf data_type %d ret %d\n",
							isp_ctx->pipe_id,
							isp_ctx->data_type,
							ret);
						goto FREE_BUF;
					}
				}
				// get pym data
				ret = hb_vio_get_data(isp_ctx->pipe_id,
						      pym_data_type, &pym_buf);
				if (ret) {
					test_vio_err(
						"pipe_id(%d) hb_vio_get_data ret = %d !\n",
						isp_ctx->pipe_id, ret);
					goto FREE_BUF;
				} else {
					frame_count++;
					if (g_vio_ctx.get_tuning) {
						if (g_vio_ctx.tuning_2a & 0x01) {
								test_isp_get_isp_tuning(isp_ctx, &buf,&isp_info,&ae5bin_stats,g_vio_ctx.check_frame_loops);
							}else{
								test_isp_get_isp_tuning(isp_ctx, &buf,&isp_info,&ae5bin_stats_mp,g_vio_ctx.check_frame_loops);
							}
					}
					// buf info
					dbg_pym_info(isp_ctx->pipe_id,
						     &pym_buf);

					if (g_vio_ctx.hbplayer_show_pym) {
						test_vio_info(
							"send Pipe(%u) data type(%d) to hbplayer\n",
							isp_ctx->pipe_id,
							pym_buf.pym_img_info
								.img_format);
						for (int32_t i = 0;
						     i < PYM_LAYER_MAX; i++) {
							if (g_vio_ctx.pym_show_layer &
							    BIT(i)) {
								PYM_LAYER_TYPE_E enable_layer =
									(PYM_LAYER_TYPE_E)
										i;
								pym_img_hbplayer_show(
									vpm_isp_event,
									&pym_buf,
									enable_layer);
							}
						}
					}
					// dump pym data
					if (g_vio_ctx.need_dump) {
						clock_gettime(CLOCK_MONOTONIC,
							      &dump_begin);
						for (int32_t i = 0;
						     i < PYM_LAYER_MAX; i++) {
							if (g_vio_ctx.pym_show_layer &
							    BIT(i)) {
								dump_pym_data(
									&pym_buf,
									isp_ctx->pipe_id,
									g_vio_ctx
										.output_dir,
									frame_count,
									dynamic_num,
									i);
							}
						}
						clock_gettime(CLOCK_MONOTONIC,
							      &dump_end);
						time_cost_bak = time_cost_ms(
							&dump_begin, &dump_end);
						test_vio_info(
							"pipe_id(%d) dump file time_cost_bak %d ms\n",
							isp_ctx->pipe_id,
							time_cost_bak);
					}

					// Compare two adjacent frames
					// The automated test reads the files locally and compares them
					if (g_vio_ctx.image_compare) {
						for (int32_t i = 0;
						     i < PYM_LAYER_MAX; i++) {
							if (g_vio_ctx.pym_show_layer &
							    BIT(i)) {
								pym_data_psnr(
									&pym_buf,
									NULL,
									isp_ctx,
									frame_count,
									dynamic_num,
									i);
							}
						}
					}
					ret = hb_vio_free_pymbuf(
						isp_ctx->pipe_id, pym_data_type,
						&pym_buf);
					if (ret) {
						test_vio_err(
							"pipe_id(%d) hb_vio_free_pymbuf ret = %d.\n",
							isp_ctx->pipe_id, ret);
						goto FREE_BUF;
					}
					// Gets the specified number of frames
					if (g_vio_ctx.get_data_loops &&
					    frame_count >=
						    g_vio_ctx.get_data_loops)
						break;
					// Keep the call interval greater than 33ms
					clock_gettime(CLOCK_MONOTONIC,
						      &raw_fd_end);
					time_cost_bak = time_cost_ms(&raw_fd_begin,
								 &raw_fd_end);
					if (time_cost_bak < 33) {
						time_cost_bak = 33 - time_cost_bak;
						usleep(time_cost_bak * 1000);
					}
				}
			}
		}
	}

	if (g_vio_ctx.get_tuning) {
		if (g_vio_ctx.tuning_2a & 0x20) { 
			free(ae5bin_stats_mp.ae_5bin_ptr);
		}
	}

FREE_BUF:
	if (g_vio_ctx.get_tuning) {
		if (g_vio_ctx.tuning_2a & 0x01) {
			if (ctx_ptr.virt_addr != NULL) {
				hb_mem_free_buf_with_vaddr((uint64_t)ctx_ptr.virt_addr);
			}
			if (ae_5bin_ptr.virt_addr != NULL) {
				hb_mem_free_buf_with_vaddr(
					(uint64_t)ae_5bin_ptr.virt_addr);
			}
		}
	}
	return ret;
}

int32_t test_isp_raw_feedback(test_isp_context_t *isp_ctx) {
    int32_t ret;
    int32_t time_cost_bak;
    uint32_t frame_count = 0;
    hb_vio_buffer_t fb_buf;
    hb_vio_buffer_t buf;
    int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
    hb_mem_common_buf_t ctx_ptr = { 0 };
    hb_mem_common_buf_t ae_5bin_ptr = { 0 };
    struct timespec dump_begin = { 0 };
    struct timespec dump_end = { 0 };
    struct timespec raw_fd_begin = { 0 };
    //struct timespec raw_fd_end = { 0 };
    struct timespec write_buf = { 0 };
    uint32_t dynamic_num = 0;
    uint32_t time_out = 20000;
    int32_t count = 0;
    isp_info_t isp_info;
    isp_ae5bin_stats_t ae5bin_stats;
    FILE *fd;
	isp_ae5bin_stats_t  ae5bin_stats_mp = {0};
	isp_statistics_t get_ae_statistics;
	isp_statistics_t get_awb_statistics;
	ae_info_t	 get_ae_info = {0};
	awb_info_t	 get_awb_info = {0};

    if (isp_ctx->raw_file[0] == '\0') {
        test_vio_err("pipe_id(%d) isp_raw_file is null\n", isp_ctx->pipe_id);
        return -1;
    } else {
        test_vio_info("pipe_id(%d) isp_raw_file is %s\n", isp_ctx->pipe_id, isp_ctx->raw_file);
    }

    ctx_ptr.virt_addr = NULL;
    ae_5bin_ptr.virt_addr = NULL;


    fd = fopen(isp_ctx->raw_file, "rb");
    if (!fd) {
        test_vio_err("pipe_id(%d) open isp_raw_file fd is null.\n", isp_ctx->pipe_id);
        return -1;
    } else {
        test_vio_info("pipe_id(%d) opened isp_raw_file successfully.\n", isp_ctx->pipe_id);
    }

    if (g_vio_ctx.get_tuning) {
		if (g_vio_ctx.tuning_2a & 0x01) {
        memset(&isp_info, 0x00, sizeof(isp_info_t));
        ret = hb_mem_alloc_com_buf(LEN_ADDR_ISP, flags, &ctx_ptr);
        if (ret) {
            test_vio_err("pipe_id(%d) alloc_com_buf ret = %d !\n", isp_ctx->pipe_id, ret);
            fclose(fd);
            return -1;
        }
        isp_info.isp_context.ptr = (void *)ctx_ptr.virt_addr;

        memset(&ae5bin_stats, 0x0, sizeof(isp_ae5bin_stats_t));
        ret = hb_mem_alloc_com_buf(ISP_AE_5BIN_LEN, flags, &ae_5bin_ptr);
        if (ret) {
            test_vio_err("pipe_id(%d) alloc_com_buf ret = %d !\n", isp_ctx->pipe_id, ret);
            fclose(fd);
            return -1;
        }
        ae5bin_stats.ae_5bin_ptr = (void *)ae_5bin_ptr.virt_addr;
		}
		if (g_vio_ctx.tuning_2a & 0x02) {
			memset(&get_awb_statistics, 0x00, sizeof(isp_statistics_t));
		}
		if (g_vio_ctx.tuning_2a & 0x04) {
			memset(&get_ae_statistics, 0x00, sizeof(isp_statistics_t));
		}
		if (g_vio_ctx.tuning_2a & 0x08) {
			memset(&get_ae_info, 0x00, sizeof(ae_info_t));
		}
		if (g_vio_ctx.tuning_2a & 0x10) {
			memset(&get_awb_info, 0x00, sizeof(awb_info_t));
		}
		if (g_vio_ctx.tuning_2a & 0x20) {
			ae5bin_stats_mp.ae_5bin_ptr = (void *)malloc(ISP_AE_5BIN_LEN);
		}
    }

    for (uint32_t i = 0; i < g_vio_ctx.get_data_loops; i++) {
		g_vio_ctx.check_frame_loops = i;
        clock_gettime(CLOCK_MONOTONIC, &raw_fd_begin);
        memset(&fb_buf, 0x00, sizeof(hb_vio_buffer_t));


        ret = hb_vio_get_data(isp_ctx->pipe_id, HB_VIO_SIF_FEEDBACK_SRC_DATA, &fb_buf);
        if (ret) {
            test_vio_err("pipe_id(%d) raw feedback ret = %d !\n", isp_ctx->pipe_id, ret);
            goto FREE_BUF;
        } else {
            test_vio_info("fb_buf.img_info.size[0]: %u\n", fb_buf.img_info.size[0]);
            test_vio_info("fb_buf.img_info.img_format: %u\n", fb_buf.img_info.img_format);

			fseek(fd, 0, SEEK_SET);

            count = fread(fb_buf.img_addr.addr[0], 1, fb_buf.img_info.size[0], fd);
            if (count <= 0) {
                test_vio_err("pipe_id(%d) read fb_buf size < 0. fread returned %d.\n", isp_ctx->pipe_id, count);
                goto FREE_BUF;
            } else {
                test_vio_info("pipe_id(%d) successfully read fb_buf. Size: %d bytes.\n", isp_ctx->pipe_id, count);
            }


            ret = hb_mem_flush_buf_with_vaddr((uint64_t)fb_buf.img_addr.addr[0], fb_buf.img_info.size[0]);
            if (ret != 0) {
                test_vio_err("fb_buf hb_mem_flush_buf_with_vaddr(%d) ret=%d.\n", isp_ctx->pipe_id, ret);
                goto FREE_BUF;
            }

            clock_gettime(CLOCK_MONOTONIC, &write_buf);
            time_cost_bak = time_cost_ms(&raw_fd_begin, &write_buf);
            test_vio_info("fb_buf write_buf(%d) time_cost_bak=%d.\n", isp_ctx->pipe_id, time_cost_bak);
            fb_buf.img_info.frame_id = frame_count;


            ret = hb_vio_run_raw(isp_ctx->pipe_id, &fb_buf, time_out);
            if (ret < 0) {
                test_vio_err("pipe_id(%d) raw feedback ret=%d.\n", isp_ctx->pipe_id, ret);
                goto FREE_BUF;
            } else {
                test_vio_info("pipe_id(%d) hb_vio_run_raw ret=%d\n", isp_ctx->pipe_id, ret);
                memset(&buf, 0x00, sizeof(hb_vio_buffer_t));


                ret = hb_vio_get_data(isp_ctx->pipe_id, isp_ctx->data_type, &buf);
                if (ret) {
                    test_vio_err("pipe_id(%d) hb_vio_get_data ret = %d !\n", isp_ctx->pipe_id, ret);
                    goto FREE_BUF;
                } else {
                    if (g_vio_ctx.check_fps == 0) {
                        calc_fps_flag_e flag = get_frame_flag(i);
                        int check_fps_2 = ((g_vio_ctx.need_dump == 0) && (g_vio_ctx.hbplayer_show_isp)) ? g_vio_ctx.fps[isp_ctx->pipe_id] : NO_CHECK_FPS;
                        calc_fps(isp_ctx->pipe_id, flag, check_fps_2);
                    }
                    frame_count++;
                    if (g_vio_ctx.get_tuning) {
						if (g_vio_ctx.tuning_2a & 0x01) {
								test_isp_get_isp_tuning(isp_ctx, &buf,&isp_info,&ae5bin_stats,g_vio_ctx.check_frame_loops);
							}else{
								test_isp_get_isp_tuning(isp_ctx, &buf, &isp_info, &ae5bin_stats_mp, g_vio_ctx.check_frame_loops);
							}
                    }


                    dbg_buf_info(isp_ctx->pipe_id, &buf);

                    if (g_vio_ctx.hbplayer_show_isp) {
                        test_vio_info("send Pipe(%u) data type(%d) to hbplayer\n", isp_ctx->pipe_id, buf.img_info.img_format);
                        if ((buf.img_info.img_format >= HB_RAW && buf.img_info.img_format <= HB_RAW24) || buf.img_info.img_format == HB_RGB) {
                            raw_img_hbplayer_show(vpm_isp_event, &buf);
                        } else if (buf.img_info.img_format >= HB_YUV422 && buf.img_info.img_format <= HB_YUV444) {
                            yuv_img_hbplayer_show(vpm_isp_event, &buf);
                        } else {
                            yuv_img_hbplayer_show(vpm_isp_event, &buf);
                            raw_img_hbplayer_show(vpm_isp_event, &buf);
                        }
                    }


                    if (g_vio_ctx.need_dump) {
                        ret = hb_mem_invalidate_buf_with_vaddr((uint64_t)buf.img_addr.addr[0], buf.img_info.size[0]);
                        clock_gettime(CLOCK_MONOTONIC, &dump_begin);
                        dump_isp_data(&buf, isp_ctx->pipe_id, g_vio_ctx.output_dir, frame_count, dynamic_num);
                        clock_gettime(CLOCK_MONOTONIC, &dump_end);
                        time_cost_bak = time_cost_ms(&dump_begin, &dump_end);
                        test_vio_info("pipe_id(%d) dump file time_cost_bak %d ms\n", isp_ctx->pipe_id, time_cost_bak);
                    }

                    if (frame_count == 1) {
                        test_vio_info("send Pipe(%u) data type(%d) to hbplayer\n", isp_ctx->pipe_id, buf.img_info.img_format);
                        if ((buf.img_info.img_format >= HB_RAW && buf.img_info.img_format <= HB_RAW24) || buf.img_info.img_format == HB_RGB) {
                            raw_img_hbplayer_show(vpm_isp_event, &buf);
                        } else if (buf.img_info.img_format >= HB_YUV422 && buf.img_info.img_format <= HB_YUV444) {
                            yuv_img_hbplayer_show(vpm_isp_event, &buf);
                        } else {
                            yuv_img_hbplayer_show(vpm_isp_event, &buf);
                            raw_img_hbplayer_show(vpm_isp_event, &buf);
                        }
                    }


                    ret = hb_vio_free_ispbuf(isp_ctx->pipe_id, &buf);
                    if (ret) {
                        test_vio_err("pipe_id(%d) hb_vio_free ret = %d !\n", isp_ctx->pipe_id, ret);
                        goto FREE_BUF;
                    }
                }
            }
        }
    }
	if (g_vio_ctx.tuning_2a & 0x01) {
    	if (ctx_ptr.virt_addr != NULL) {
        	hb_mem_free_buf_with_vaddr((uint64_t)ctx_ptr.virt_addr);
    	}
    	if (ae_5bin_ptr.virt_addr != NULL) {
       	 hb_mem_free_buf_with_vaddr((uint64_t)ae_5bin_ptr.virt_addr);
    	}
	}
	if (g_vio_ctx.get_tuning) {
		if (g_vio_ctx.tuning_2a & 0x20) {
			free(ae5bin_stats_mp.ae_5bin_ptr);
		}
	}
    fclose(fd);
    return 0;

FREE_BUF:
	if (g_vio_ctx.tuning_2a & 0x01) {
    	if (ctx_ptr.virt_addr != NULL) {
        	hb_mem_free_buf_with_vaddr((uint64_t)ctx_ptr.virt_addr);
    	}
    	if (ae_5bin_ptr.virt_addr != NULL) {
        	hb_mem_free_buf_with_vaddr((uint64_t)ae_5bin_ptr.virt_addr);
    	}
	}
    if (fd) {
        fclose(fd);
    }
    return -1;
}



static void get_frameinfo_check_mask(int* mask){
    int dump_check = FRAME_DIFF_LE_ZERO | TS_DIFF_LE_ZERO | 
                        TV_DIFF_LE_ZERO;
    int nodump_check = FRAME_DIFF_LE_ZERO | FRAME_DROP | 
                        TS_DIFF_LE_ZERO | TS_JUMP | 
                        TV_DIFF_LE_ZERO | TV_JUMP | FRAME_DELAY;

    if (g_vio_ctx.info_check == -1){
        *mask = ((g_vio_ctx.need_dump > 0) || 
                    (g_vio_ctx.hbplayer_show_isp > 0 || g_vio_ctx.hbplayer_show_pym > 0)) ? dump_check : nodump_check;
    } else {
        *mask = g_vio_ctx.info_check;
    }
}


int32_t test_isp_get_isp_frame(test_isp_context_t *isp_ctx)
{
	int32_t		ret = -1;
	int32_t		time_cost_bak = -1;
	uint32_t	frame_count = 0;
	int32_t		frame_id = 0;
	int32_t		frameid_diff = 0;
	uint32_t	dynamic_num = 0;
	uint64_t	time_stamp = 0;
	pym_buffer_v3_t pym_buf;
	hb_vio_buffer_t buf;
	hb_vio_buffer_t previous_buf;
	isp_info_t	isp_info;
	int64_t		flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
	hb_mem_common_buf_t ctx_ptr = { 0 };
	hb_mem_common_buf_t ae_5bin_ptr = { 0 };
	struct timespec	    dump_frame_begin = { 0 };
	struct timespec	    dump_frame_end = { 0 };
	struct timespec	    get_frame_begin = { 0 };
	uint32_t	    frame_drop_counter[30] = { 0 };
	float		    luma_mean_first = 0;
	float		    luma_mean_last = 0;
	float		    rg_mean_first = 0;
	float		    bg_mean_first = 0;
	float		    rg_mean_last = 0;
	float		    bg_mean_last = 0;
	isp_ae5bin_stats_t  ae5bin_stats;
	char		    get_isp_ver[100] = { 0 };
	char		    get_algo_ver[100] = { 0 };
	char		    get_calib_ver[100] = { 0 };
	//int64_t time_tolerance = 5000;
	static int fail_cnt[MAX_PIPE] = {0};
	struct timespec tp1, tp2, tp3, tp4;
	int pid = getpid();
	static image_info_t former_frame_info_isp[MAX_PIPE][HB_VIO_DATA_TYPE_MAX] = {0};
	static image_info_t former_frame_info[MAX_PIPE] = {0};
	int data_type_index = 0;
	const char* api_name = (g_vio_ctx.get_data_api == 1) ? "hb_vio_get_data_conditional" : "hb_vio_get_data";
	int frameinfo_check_mask = 0;
    get_frameinfo_check_mask(&frameinfo_check_mask);
	int64_t frame_delay = 0;
	uint64_t get_data_time = 0;
	isp_ae5bin_stats_t  ae5bin_stats_mp = {0};
	isp_statistics_t get_ae_statistics;
	isp_statistics_t get_awb_statistics;
	ae_info_t	 get_ae_info = {0};
	awb_info_t	 get_awb_info = {0};

	if(g_vio_ctx.isp_yuv_sensor != 1){
		// get_version
		ret = hb_isp_get_version(isp_ctx->pipe_id, get_isp_ver, get_algo_ver, get_calib_ver);
		if (ret) {
			test_vio_err("pipe_id(%d) get_version ret = %d !\n",
			isp_ctx->pipe_id, ret);
		} else {
			test_vio_info("pipe_id(%d) get_isp_ver: %s\n",
					isp_ctx->pipe_id, get_isp_ver);
			test_vio_info("pipe_id(%d) get_algo_ver: %s\n",
					isp_ctx->pipe_id, get_algo_ver);
			test_vio_info("pipe_id(%d) get_calib_ver: %s\n",
				isp_ctx->pipe_id, get_calib_ver);
		}
	}
	ctx_ptr.virt_addr = NULL;
    ae_5bin_ptr.virt_addr = NULL;
	// Apply for recycling only once
	if (g_vio_ctx.get_tuning) {
		if (g_vio_ctx.tuning_2a & 0x01) {
		memset(&isp_info, 0x00, sizeof(isp_info_t));
		ret = hb_mem_alloc_com_buf(LEN_ADDR_ISP, flags, &ctx_ptr);
		if (ret) {
			test_vio_err("pipe_id(%d) alloc_com_buf ret = %d !\n",
			isp_ctx->pipe_id, ret);
			return -1;
		}
		isp_info.isp_context.ptr = (void *)ctx_ptr.virt_addr;
		/*ae5bin*/
		memset(&ae5bin_stats, 0x0, sizeof(isp_ae5bin_stats_t));
		ret = hb_mem_alloc_com_buf(ISP_AE_5BIN_LEN, flags,
				&ae_5bin_ptr);
		if (ret) {
			test_vio_err("pipe_id(%d) alloc_com_buf ret = %d !\n",
				    	isp_ctx->pipe_id, ret);
			return -1;
		}
		ae5bin_stats.ae_5bin_ptr = (void *)ae_5bin_ptr.virt_addr;
		}

		if (g_vio_ctx.tuning_2a & 0x02) {
			memset(&get_awb_statistics, 0x00, sizeof(isp_statistics_t));
		}
		if (g_vio_ctx.tuning_2a & 0x04) {
			memset(&get_ae_statistics, 0x00, sizeof(isp_statistics_t));
		}
		if (g_vio_ctx.tuning_2a & 0x08) {
			memset(&get_ae_info, 0x00, sizeof(ae_info_t));
		}
		if (g_vio_ctx.tuning_2a & 0x10) {
			memset(&get_awb_info, 0x00, sizeof(awb_info_t));
		}
		if (g_vio_ctx.tuning_2a & 0x20) {
			ae5bin_stats_mp.ae_5bin_ptr = (void *)malloc(ISP_AE_5BIN_LEN);
			//memset(&ae5bin_stats_mp, 0x0, sizeof(isp_ae5bin_stats_t));
		}

	}

	memset(&buf, 0x00, sizeof(hb_vio_buffer_t));
	memset(&previous_buf, 0x00, sizeof(hb_vio_buffer_t));
	clock_gettime(CLOCK_MONOTONIC, &get_frame_begin);
	// Run specified time
	//while (check_end(g_vio_ctx.end_time, g_vio_ctx.run_time)) {
	for(uint32_t i = 1; i < g_vio_ctx.get_data_loops; i++){
        memset(&pym_buf, 0, sizeof(pym_buf));
		memset(&buf, 0x00, sizeof(hb_vio_buffer_t));
		g_vio_ctx.check_frame_loops = i;
		for(data_type_index = 10; data_type_index < HB_VIO_DATA_TYPE_MAX; data_type_index++){
			if(g_vio_ctx.data_type_mask & BIT(data_type_index)){
				if(data_type_index == HB_VIO_PYM_DATA_V3){
                    clock_gettime(CLOCK_MONOTONIC_RAW, &tp1);
                    for(int k = 0; k < 100; k++){
                        if(g_vio_ctx.get_data_api == 1){
                        	ret = hb_vio_get_data_conditional(isp_ctx->pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf, g_vio_ctx.cond_time);
                        } else {
                        	ret = hb_vio_get_data(isp_ctx->pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
                        }
                        if(ret == -24){
                            test_vio_info("%s pipe %d return code -24, try again", api_name, isp_ctx->pipe_id);
                            usleep(20 * 1000);
                            continue;
                        }
                        break;
                    }
                    clock_gettime(CLOCK_MONOTONIC_RAW, &tp2);
					get_data_time = (tp2.tv_sec * 1000 * 1000 * 1000) + tp2.tv_nsec;
    				frame_delay = (get_data_time - pym_buf.pym_img_info.time_stamp) / (1000 * 1000);
   
                    if(ret != 0){
                        test_vio_err("%s pipe %d failed, ret=%d", api_name, isp_ctx->pipe_id, ret);
						if(g_vio_ctx.trace_enable == 1){
                    		extract_trace();
                		}
                		if (g_vio_ctx.exit_on_error == 0){
                    		endless_loop();
                		} else {
                    		exit(1);
                		}
                        fail_cnt[isp_ctx->pipe_id]++;
                    } else {
                        if ((i > 3)&&(g_vio_ctx.check_frameinfo == 0)) {
                            check_frame_info_usr(former_frame_info[isp_ctx->pipe_id], 
							pym_buf.pym_img_info, g_vio_ctx.fps[isp_ctx->pipe_id], 
							TIME_TOLERANCE,frameinfo_check_mask); 
						if((frameinfo_check_mask & FRAME_DELAY) && 
                			((frame_delay < 0) || (frame_delay > FRAME_DELAY_TOLERANCE))){
                			test_vio_warn("pipe %d frame id %d frame delay (%ld ms) is too long", 
                                isp_ctx->pipe_id, pym_buf.pym_img_info.frame_id, frame_delay);
            			}
                        
                        former_frame_info[isp_ctx->pipe_id] = pym_buf.pym_img_info;
                        (void)print_frame_info(HB_VIO_PYM_DATA_V3, &pym_buf);
						}
						if(g_vio_ctx.check_fps == 0){
							calc_fps_flag_e flag = get_frame_flag(i);
							int check_fps_1 = ((g_vio_ctx.need_dump == 0) && 
                                    (g_vio_ctx.hbplayer_show_pym)) ? g_vio_ctx.fps[isp_ctx->pipe_id] : NO_CHECK_FPS;
            				calc_fps(isp_ctx->pipe_id, flag ,check_fps_1);
						}
                		if(g_vio_ctx.need_dump && (i % g_vio_ctx.need_dump == 0)){
                    		dump_pym_v3(pym_buf, i, pid);  
                		}
                		if(pym_buf.pym_img_info.water_mark_line == 8){
                    		clock_gettime(CLOCK_MONOTONIC_RAW, &tp3);
							if(g_vio_ctx.isp_free_buf != 1){
								ret = hb_vio_free_pymbuf(isp_ctx->pipe_id, HB_VIO_PYM_DATA_V3, &pym_buf);
								if (ret != 0){
                        			test_vio_err("hb_vio_free_pymbuf pipe %d failed, ret=%d", isp_ctx->pipe_id, ret);
                    			}
							}
                    		clock_gettime(CLOCK_MONOTONIC_RAW, &tp4);  
                    		test_vio_info("pipe %d frame_id %d get %s cost %ld ms (get data %ld ms, free data %ld ms)", 
                    						isp_ctx->pipe_id, pym_buf.pym_img_info.frame_id, vio_buf_name[data_type_index], 
                                			time_cost(tp1, tp4, MILLISECOND), time_cost(tp1, tp2, MILLISECOND), time_cost(tp3, tp4, MILLISECOND));
                        }
                    }
					if (g_vio_ctx.hbplayer_show_pym) {
						test_vio_info(
							"send Pipe(%u) data type(%d) to hbplayer\n",
							isp_ctx->pipe_id,
							pym_buf.pym_img_info
								.img_format);
						for (int32_t i = 0;
						     i < PYM_LAYER_MAX; i++) {
							if (g_vio_ctx.pym_show_layer &
							    BIT(i)) {
								PYM_LAYER_TYPE_E enable_layer =
									(PYM_LAYER_TYPE_E)
										i;
								pym_img_hbplayer_show(
									vpm_isp_event,
									&pym_buf,
									enable_layer);
							}
						}
					}
                }else {
                    clock_gettime(CLOCK_MONOTONIC_RAW, &tp1);
					if(data_type_index <= HB_VIO_PYM_DATA_V3){
                        ret = hb_vio_get_data(isp_ctx->pipe_id, (VIO_DATA_TYPE_E)data_type_index, &buf);
                    } else {
                        CAM_DATA_TYPE_E cam_data_type = HB_CAM_RAW_DATA;
                        trans_vio_cam_type((VIO_DATA_TYPE_E)data_type_index, &cam_data_type);
                        ret = hb_cam_get_data(isp_ctx->pipe_id, cam_data_type, &buf);
                        test_vio_info("isp_ctx->pipe_id=%d cam_data_type = %d\n",isp_ctx->pipe_id,cam_data_type);
                    }

                    clock_gettime(CLOCK_MONOTONIC_RAW, &tp2);
					get_data_time = (tp2.tv_sec * 1000 * 1000 * 1000) + tp2.tv_nsec;
    				frame_delay = (get_data_time - buf.img_info.time_stamp) / (1000 * 1000);
                    if(ret != 0){
                        test_vio_err("hb_vio_get_data pipe %d failed, ret=%d", isp_ctx->pipe_id, ret);
						if(g_vio_ctx.trace_enable == 1){
                    		extract_trace();
                		}
                		if (g_vio_ctx.exit_on_error == 0){
                    		endless_loop();
                		} else {
                    		exit(1);
                		}
                        fail_cnt[isp_ctx->pipe_id]++;
						goto FREE_BUF;
                    }else { 
							if ((i > 3) && (g_vio_ctx.check_frameinfo == 0)){
            				check_frame_info_usr(former_frame_info_isp[isp_ctx->pipe_id][data_type_index], 
                                    buf.img_info,g_vio_ctx.fps[isp_ctx->pipe_id], 
                                    TIME_TOLERANCE, frameinfo_check_mask);
            				if ((frameinfo_check_mask & FRAME_DELAY) && 
                			((frame_delay < 0) || (frame_delay > FRAME_DELAY_TOLERANCE))){
                			test_vio_warn("pipe %d frame id %d frame delay (%ld ms) is too long", 
                                isp_ctx->pipe_id, buf.img_info.frame_id, frame_delay);
            				}
        					
							former_frame_info_isp[isp_ctx->pipe_id][data_type_index] = buf.img_info;
                        (void)print_frame_info((VIO_DATA_TYPE_E)data_type_index, &buf);
						if(g_vio_ctx.check_fps == 0){
                        	calc_fps_flag_e flag = get_frame_flag(i);
							int check_fps_2 = ((g_vio_ctx.need_dump == 0) && 
                                    (g_vio_ctx.hbplayer_show_isp)) ? g_vio_ctx.fps[isp_ctx->pipe_id] : NO_CHECK_FPS;
                        	calc_fps(isp_ctx->pipe_id, flag ,check_fps_2);
						}
                        }
                        clock_gettime(CLOCK_MONOTONIC_RAW, &tp3);
						/*if(g_vio_ctx.isp_free_buf != 1){
							free_vio_buf((VIO_DATA_TYPE_E)data_type_index, &buf);
						}*/
                        clock_gettime(CLOCK_MONOTONIC_RAW, &tp4);
                        test_vio_info("pipe %d frame_id %d get %s cost %ld ms (get data %ld ms, free data %ld ms)", 
                        isp_ctx->pipe_id, buf.img_info.frame_id, vio_buf_name[data_type_index], 
                        time_cost(tp1, tp4, MILLISECOND), time_cost(tp1, tp2, MILLISECOND), time_cost(tp3, tp4, MILLISECOND));
                    
					if (g_vio_ctx.hbplayer_show_isp) {
						test_vio_info(
							"send Pipe(%u) data type(%d) to hbplayer\n",
							isp_ctx->pipe_id,
							buf.img_info.img_format);
						if ((buf.img_info.img_format >= HB_RAW &&
							buf.img_info.img_format <= HB_RAW24) ||
							buf.img_info.img_format == HB_RGB) {
							raw_img_hbplayer_show(vpm_isp_event,
										&buf);
						} else if (buf.img_info.img_format >=
								HB_YUV422 &&
							buf.img_info.img_format <=
								HB_YUV444) {
							yuv_img_hbplayer_show(vpm_isp_event,
										&buf);
						} else {
							yuv_img_hbplayer_show(vpm_isp_event,
										&buf);
							raw_img_hbplayer_show(vpm_isp_event,
										&buf);
						}
					}

						frame_count++;
						
						if (!g_vio_ctx.need_dump) {
							if (frame_count > 2) {
								/*Check frameid*/
								frameid_diff = check_frameid(
									isp_ctx->pipe_id,
									buf.img_info.frame_id, frame_id,
									frame_drop_counter);
								/*Check stamp*/
								check_time_stamp(
									isp_ctx->pipe_id,
									buf.img_info.time_stamp,
									time_stamp,
									buf.img_info.frame_id);
							}
							frame_id = buf.img_info.frame_id;
							time_stamp = buf.img_info.time_stamp;
						}
						// buf info
						dbg_buf_info(isp_ctx->pipe_id, &buf);

						// Calculate the frame rate
						cal_frame_rate(isp_ctx->pipe_id, frame_count,
								&get_frame_begin);
						// dump isp data
						if(g_vio_ctx.need_dump && (i % g_vio_ctx.need_dump == 0)){
							clock_gettime(CLOCK_MONOTONIC,
									&dump_frame_begin);
							dump_isp_data(&buf, isp_ctx->pipe_id,
									g_vio_ctx.output_dir, frame_count,
									dynamic_num);
							clock_gettime(CLOCK_MONOTONIC, &dump_frame_end);
							time_cost_bak = time_cost_ms(&dump_frame_begin,
										&dump_frame_end);
							test_vio_info(
								"pipe_id(%d) dump file time_cost_bak %d ms\n",
								isp_ctx->pipe_id, time_cost_bak);
						}
					if(g_vio_ctx.solt_2a_info != 1){
						// Record the brightness before the parameter is adjusted
						if ((g_vio_ctx.static_param ||
							g_vio_ctx.dynamic_param) &&
							frame_count == 16) {
							luma_calculate(buf.img_addr.addr[0],
									buf.img_addr.width,
									buf.img_addr.height,
									&luma_mean_first);
							test_vio_info(
								"pipe_id(%d) frameid(%d) luma_mean %.2f\n",
								isp_ctx->pipe_id, buf.img_info.frame_id,
								luma_mean_first);
							if(g_vio_ctx.chroma_calculate != 1){
								chroma_calculate(buf.img_addr.addr[0],
									buf.img_addr.addr[1],
									buf.img_addr.width,
									buf.img_addr.height,
									&rg_mean_first, &bg_mean_first,
									NULL);
								test_vio_info(
								"pipe_id(%d) frameid(%d) mean r/g %.2f b/g %.2f\n",
								isp_ctx->pipe_id, buf.img_info.frame_id,
								rg_mean_first, bg_mean_first);
							}
						}
						// Adjust the parameters once
						if (frame_count == 20) {
							if (g_vio_ctx.static_param) {
								static_config_tuning(isp_ctx->pipe_id,
											isp_ctx);
							}
							if (g_vio_ctx.auto_tuning == 1) {
								isp_auto_tuning_calib_func(
									isp_ctx->calib_parame,
									isp_ctx->pipe_id);
							} else if (g_vio_ctx.auto_tuning == 2) {
								isp_auto_tuning_command_func(
									isp_ctx->command_parame,
									isp_ctx->pipe_id);
							} else if (g_vio_ctx.auto_tuning == 3) {
								isp_auto_tuning_hardware_func(
									isp_ctx->hardware_parame,
									isp_ctx->pipe_id);
							}
						}
						// Record brightness after adjusting parameters and compare
						if (frame_count == 28) {
							if (g_vio_ctx.static_param &
								STATIC_SET_AE_INFO) {
								luma_calculate(buf.img_addr.addr[0],
										buf.img_addr.width,
										buf.img_addr.height,
										&luma_mean_last);
								test_vio_info(
									"pipe_id(%d) frameid(%d) luma_mean %.2f\n",
									isp_ctx->pipe_id,
									buf.img_info.frame_id,
									luma_mean_last);
							}
							if (g_vio_ctx.static_param &
								STATIC_SET_AWB_INFO) {
								chroma_calculate(buf.img_addr.addr[0],
										buf.img_addr.addr[1],
										buf.img_addr.width,
										buf.img_addr.height,
										&rg_mean_last,
										&bg_mean_last, NULL);
								test_vio_info(
									"pipe_id(%d) frameid(%d) mean r/g %.2f b/g %.2f\n",
									isp_ctx->pipe_id,
									buf.img_info.frame_id,
									rg_mean_last, bg_mean_last);
							}
						}
					}
						// Compare two adjacent frames
						if (g_vio_ctx.image_compare) {
							if (frameid_diff == 1 &&
								previous_buf.img_addr.addr[0]) {
								// Only adjacent frames are not empty
								isp_data_psnr(&buf, &previous_buf,
										isp_ctx, frame_count,
										dynamic_num);
								if(g_vio_ctx.isp_free_buf != 1){
								ret = hb_vio_free_ispbuf(
									isp_ctx->pipe_id,
									&previous_buf);
								}
							} else if (previous_buf.img_addr.addr[0]) {
								// Non-adjacent frames are released
								if(g_vio_ctx.isp_free_buf != 1){
								ret = hb_vio_free_ispbuf(
									isp_ctx->pipe_id,
									&previous_buf);
							}
							}
							memset(&previous_buf, 0x00,
								sizeof(hb_vio_buffer_t));
							// Refresh the previous frame
							previous_buf = buf;
						} else {
							if(g_vio_ctx.isp_free_buf != 1){
							ret = hb_vio_free_ispbuf(isp_ctx->pipe_id,
										&buf);
							}
							if (ret) {
							test_vio_err(
								"pipe_id(%d) hb_vio_free_ispbuf ret = %d.\n",
								isp_ctx->pipe_id, ret);
							goto FREE_BUF;
						}
						}

						if (g_vio_ctx.get_tuning) {
							if (g_vio_ctx.tuning_2a & 0x01) {
								test_isp_get_isp_tuning(isp_ctx, &buf,&isp_info,&ae5bin_stats,g_vio_ctx.check_frame_loops);
							}else{
								test_isp_get_isp_tuning(isp_ctx, &buf,&isp_info,&ae5bin_stats_mp,g_vio_ctx.check_frame_loops);
							}
						}

						if(g_vio_ctx.solt_2a_info != 1){
						// dynamic set
						if (g_vio_ctx.dynamic_param) {
							if ((frame_count > 29) &&
								(frame_count % 15 == 0)) {
								dynamic_num++;
								ret = dynamic_config_tuning(
									isp_ctx->pipe_id, dynamic_num,
									isp_ctx);
								if (ret) {
									test_vio_err(
										"pipe_id(%d) dynamic_config_tuning ret = %d !\n",
										isp_ctx->pipe_id, ret);
								}
							}
						}
						}
						// Gets the specified number of frames
						if (g_vio_ctx.get_data_loops &&
							frame_count >= g_vio_ctx.get_data_loops) {
							break;
						}

					}
				
				}
			}
		}
		}
		if (g_vio_ctx.tuning_2a & 0x01) {
			if (ctx_ptr.virt_addr != NULL) {
				hb_mem_free_buf_with_vaddr((uint64_t)ctx_ptr.virt_addr);
				ctx_ptr.virt_addr = NULL;
			}
			if (ae_5bin_ptr.virt_addr != NULL) {
				hb_mem_free_buf_with_vaddr((uint64_t)ae_5bin_ptr.virt_addr);
				ae_5bin_ptr.virt_addr = NULL;
			}
		}
		if (g_vio_ctx.get_tuning) {
			if (g_vio_ctx.tuning_2a & 0x20) {
				free(ae5bin_stats_mp.ae_5bin_ptr);
			}
		}

FREE_BUF:
	if (g_vio_ctx.image_compare && previous_buf.img_addr.addr[0]) {
		hb_vio_free_ispbuf(isp_ctx->pipe_id, &previous_buf);
	}
	if (g_vio_ctx.tuning_2a & 0x01) {
		if (g_vio_ctx.get_tuning) {
			if (ctx_ptr.virt_addr != NULL) {
				hb_mem_free_buf_with_vaddr((uint64_t)ctx_ptr.virt_addr);
			}
			if (ae_5bin_ptr.virt_addr != NULL) {
				hb_mem_free_buf_with_vaddr(
					(uint64_t)ae_5bin_ptr.virt_addr);
			}
		}
	}
	return ret;
}

void *test_isp_src_thread(void *arg)
{
	int	ret = 0;
	test_isp_context_t *isp_ctx = (test_isp_context_t *)arg;
	test_vio_info("pipe_id(%d) test_isp_thread(%lu)---runing.\n",
			isp_ctx->pipe_id, isp_ctx->thread);

	// Select the execution method based on parameter passing
	if (g_vio_ctx.func_type & RUN_FUNC_GET_ISP) {
		ret = test_isp_get_isp_frame(isp_ctx);
	} else if (g_vio_ctx.func_type & RUN_FUNC_ISP_FB_GET_ISP) {
		ret = test_isp_raw_feedback(isp_ctx);
	} else if (g_vio_ctx.func_type & RUN_FUNC_ISP_FB_GET_PYM) {
		ret = test_isp_raw_feedback_to_pym(isp_ctx);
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