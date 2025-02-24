/**
 * Copyright 2023 <Copyright hobot>
 * @brief Test the flow of the isp tuning api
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
#include "test_isp_tuning.h"
#include "test_isp_src.h"


int32_t test_isp_get_isp_tuning(test_isp_context_t *isp_ctx,
				hb_vio_buffer_t *buf, isp_info_t *my_isp_info,
				isp_ae5bin_stats_t *ae5bin_stats_mp ,uint32_t check_frame_loops)
{

	//isp_info_t	 my_isp_info;
	uint32_t	 time_out = 3000;
	int32_t		 ret;
	int32_t		 get_runing_ret = 0;
	uint32_t	frame_count = 0;
	uint32_t	 dynamic_num = 0;
	//isp_ae5bin_stats_t  ae5bin_stats_mp = {0};
	isp_statistics_t get_ae_statistics;
	isp_statistics_t get_awb_statistics;
	ae_info_t	 get_ae_info = {0};
	awb_info_t	 get_awb_info = {0};

	frame_count = check_frame_loops;
	
	if (!isp_ctx || !my_isp_info) {
		test_vio_err("get_isp_tuning isp_ctx|buf is NULL\n");
		return -1;
	}

	if (g_vio_ctx.tuning_2a & 0x01) {
		// get 2a info
		//memset(&my_isp_info, 0x00, sizeof(isp_info_t));

		my_isp_info->isp_context.ptr = malloc(LEN_ADDR_ISP);
        memset(my_isp_info->isp_context.ptr, 0x00, LEN_ADDR_ISP);
		
        my_isp_info->ae_5bin_ptr = malloc(ISP_AE_5BIN_LEN);
        memset(my_isp_info->ae_5bin_ptr, 0x00, ISP_AE_5BIN_LEN);

        my_isp_info->awb_ptr = malloc(AWB_BUFFER_SIZE_BYTES);
        memset(my_isp_info->awb_ptr, 0x00, AWB_BUFFER_SIZE_BYTES);

        my_isp_info->ae_ptr = malloc(HISTOGRAM_BUFFER_SIZE_BYTES);
        memset(my_isp_info->ae_ptr, 0x00, HISTOGRAM_BUFFER_SIZE_BYTES);

		//test_alog_info("test_isp_get_isp_tuning %p\n", (void *)my_isp_info->ae_ptr);

		if (my_isp_info->isp_context.ptr == NULL || my_isp_info->ae_5bin_ptr == NULL || my_isp_info->awb_ptr == NULL || my_isp_info->ae_ptr == NULL) {
        	test_vio_err("memset_err !!!\n");

        	free(my_isp_info->isp_context.ptr);
        	free(my_isp_info->ae_5bin_ptr);
        	free(my_isp_info->awb_ptr);
        	free(my_isp_info->ae_ptr);
        	return -1;
    	}

			test_alog_info("isp_ctx->pipe_id = %d,&my_isp_info=%p,time_out=%d\n",isp_ctx->pipe_id, &my_isp_info, time_out);
			test_vio_info("hb_isp_get_2a_info hb_isp_get_2a_info front\n");
			ret = hb_isp_get_2a_info(isp_ctx->pipe_id, my_isp_info, time_out);
			test_vio_info("hb_isp_get_2a_info hb_isp_get_2a_info queen\n");
			if (ret) {
				test_vio_err("pipe_id(%d) get_2a_info ret = %d.\n",
						isp_ctx->pipe_id, ret);
			}

	}
		if (g_vio_ctx.tuning_2a & 0x02) {
			//memset(&get_awb_statistics, 0x00, sizeof(isp_statistics_t));
			ret = hb_isp_get_awb_statistics(isp_ctx->pipe_id, &get_awb_statistics,time_out);
			//test_vio_info("pipeid=%d Address of get_awb_statistics: %p\n", isp_ctx->pipe_id,(void *)&get_awb_statistics.data);
			if (ret) {
				test_vio_err("pipe_id(%d) get_awb_statistics ret = %d.\n",isp_ctx->pipe_id, ret);
				get_runing_ret = 1 << 0;
			}
		}
		if (g_vio_ctx.tuning_2a & 0x04) {
			// get ae statistics
			//memset(&get_ae_statistics, 0x00, sizeof(isp_statistics_t));
			ret = hb_isp_get_ae_statistics(isp_ctx->pipe_id, &get_ae_statistics,time_out);
			//test_vio_info(" pipeid = %d Address of get_ae_statistics: %p\n",isp_ctx->pipe_id, (void *)&get_ae_statistics.data);
			if (ret) {
				test_vio_err("pipe_id(%d) get_ae_statistics ret = %d.\n",isp_ctx->pipe_id, ret);
				get_runing_ret |= 0x2;
			}
		}

		if (g_vio_ctx.tuning_2a & 0x08) {
			// get ae info
			//memset(&get_ae_info, 0x00, sizeof(ae_info_t));
			ret = hb_isp_get_ae_info(isp_ctx->pipe_id, &get_ae_info);
			if (ret) {
				test_vio_info("pipe_id(%d) get_ae_info ret = %d !\n",isp_ctx->pipe_id, ret);
			}
		}
		if (g_vio_ctx.tuning_2a & 0x10) {
			// get awb info
			//memset(&get_awb_info, 0x00, sizeof(awb_info_t));
			ret = hb_isp_get_awb_info(isp_ctx->pipe_id, &get_awb_info);
			if (ret) {
				test_vio_err("pipe_id(%d) get_awb_info ret = %d !\n",isp_ctx->pipe_id, ret);
			}
		}
		if (g_vio_ctx.tuning_2a & 0x20) {
			//memset(&ae5bin_stats_mp, 0x0, sizeof(isp_ae5bin_stats_t));
			if (ae5bin_stats_mp->ae_5bin_ptr == NULL) {
             test_vio_err("Failed to allocate memory for ae5bin_stats_mp.ae_5bin_ptr!\n");
            return -1;
        }
			ret = hb_isp_get_ae5bin_statistics(isp_ctx->pipe_id, ae5bin_stats_mp);
			if (ret) {
				test_vio_err("pipe_id(%d) get_ae5bin_statistics ret = %d !\n",isp_ctx->pipe_id, ret);
				free(ae5bin_stats_mp->ae_5bin_ptr);
			}

		}

	/*Check frameid*/
	if(g_vio_ctx.tuning_2a & 0x20 && g_vio_ctx.check_frameid == 1 ){
		if (!g_vio_ctx.need_dump && buf != NULL) {
			if (get_awb_statistics.frame_id != get_ae_statistics.frame_id ||
				get_ae_statistics.frame_id != buf->img_info.frame_id ||
				buf->img_info.frame_id != my_isp_info->frame_id ||
				my_isp_info->frame_id != my_isp_info->isp_context.frame_id)
			{
				test_vio_info("!g_vio_ctx.need_dump && buf != NULL\n");
				test_vio_err(
					"pipe_id(%d) ae|awb|ctx & my_isp_info frame_id atypism.get_awbframe_id =%d get_aeframe_id = %d img_info.frame_id = %d isp_infoframe_id =%d isp_context.frame_id =%d \n",
					isp_ctx->pipe_id,get_awb_statistics.frame_id,get_ae_statistics.frame_id,
					buf->img_info.frame_id,my_isp_info->frame_id,my_isp_info->isp_context.frame_id);
			}
			if (buf->img_info.time_stamp != get_awb_statistics.timestamp ||
				get_awb_statistics.timestamp !=
					get_ae_statistics.timestamp ||
				get_ae_statistics.timestamp != my_isp_info->timestamp ||
				my_isp_info->timestamp != my_isp_info->isp_context.timestamp) {
				test_vio_err(
					"pipe_id(%d) ae|awb|ctx & my_isp_info timestamp atypism.,get_awb_statistics.timestamp = %ld get_ae_statistics.timestamp = %ld my_isp_info->timestamp = %ld my_isp_info->isp_context.timestamp = %ld\n",
					isp_ctx->pipe_id,get_awb_statistics.timestamp,get_ae_statistics.timestamp,my_isp_info->timestamp,my_isp_info->isp_context.timestamp);
			}
			if ((my_isp_info->frame_id - ae5bin_stats_mp->frame_id) > 10) {
				test_vio_info("my_isp_info.frame_id - ae5bin_stats_mp->frame_id > 10\n");
				test_vio_err(
					"pipe_id(%d) ae5bin_stats_mp & my_isp_info frame_id atypism.\n",
					isp_ctx->pipe_id);
			}
			if (ae5bin_stats_mp->timestamp == 0) {
				test_vio_info("ae5bin_stats_mp->timestamp == 0\n");
				test_vio_err(
					"pipe_id(%d) ae5bin_stats_mp & my_isp_info timestamp atypism.\n",
					isp_ctx->pipe_id);
			}
		}
	}

	// Check tuning
		if (frame_count > 10){
			dbg_check_tuning_all(isp_ctx->pipe_id, &get_ae_info, &get_awb_info,
					&get_ae_statistics, &get_awb_statistics,
					ae5bin_stats_mp, my_isp_info);
		}

		if(g_vio_ctx.tuning_2a & 0x02) {
			
			if (!(get_runing_ret & (1 << 0))) {
				ret = hb_isp_release_awb_statistics(isp_ctx->pipe_id,
									&get_awb_statistics);
				//test_vio_info("pipeid=%d Address of get_awb_statistics: %p\n", isp_ctx->pipe_id,(void *)&get_awb_statistics.data);					
				if (ret)
					test_vio_info(
						"pipe_id(%d) hb_isp_release_awb_statistics ret = %d !\n",
						isp_ctx->pipe_id, ret);
			}
		}
		if(g_vio_ctx.tuning_2a & 0x04) {
			if (!(get_runing_ret & (1 << 1))) {
				ret = hb_isp_release_ae_statistics(isp_ctx->pipe_id,
								&get_ae_statistics);
				//test_vio_info("pipeid=%d Address of get_ae_statistics: %p\n", isp_ctx->pipe_id,(void *)&get_ae_statistics.data);	
				if (ret)
					test_vio_info(
						"pipe_id(%d) hb_isp_release_ae_statistics ret = %d !\n",
						isp_ctx->pipe_id, ret);
			}
		}
					
		if(g_vio_ctx.solt_2a_info == 1){
			// Adjust the parameters once
			if (frame_count % 20 == 0) {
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
			// dynamic set
			if (g_vio_ctx.dynamic_param) {
				if ((frame_count > 29) &&(frame_count % 15 == 0)) {
					dynamic_num++;
					ret = dynamic_config_tuning(isp_ctx->pipe_id, dynamic_num,isp_ctx);
					if (ret) {
						test_vio_err("pipe_id(%d) dynamic_config_tuning ret = %d !\n",
								isp_ctx->pipe_id, ret);
					}
				}
			}
		}

		/*if ((g_vio_ctx.tuning_2a & 0x20) && ae5bin_stats_mp->ae_5bin_ptr != NULL) {
        		free(ae5bin_stats_mp->ae_5bin_ptr);
        		ae5bin_stats_mp->ae_5bin_ptr = NULL;
				
		}*/
		
	return 0;
}

int32_t isp_auto_tuning_calib_func(calib_parameter_t *calib_cfg, uint32_t pipe_id) {
    int32_t ret = -1;
    uint32_t param_size = calib_cfg->rows * calib_cfg->cols;
    hb_mem_common_buf_t common_buf = { 0 };
    int64_t flags = HB_MEM_USAGE_CPU_READ_OFTEN | HB_MEM_USAGE_CPU_WRITE_OFTEN;
    void *calib_cfg_get_value = NULL;

    size_t elem_size = 0;
    switch (calib_cfg->width) {
        case 1:
            elem_size = sizeof(uint8_t);
            break;
        case 2:
            elem_size = sizeof(uint16_t);
            break;
        case 4:
            elem_size = sizeof(uint32_t);
            break;
        default:
            return ret;
    }

    ret = hb_mem_alloc_com_buf((uint64_t)(param_size * elem_size), flags, &common_buf);
    if (ret) {
        test_vio_err("pipe_id(%d) alloc_com_buf ret=%d.\n", pipe_id, ret);
        goto FREE_CALIB;
    }

    calib_cfg_get_value = common_buf.virt_addr;

    // get default
    ret = hb_isp_get_calibration_param(pipe_id, calib_cfg->name, calib_cfg->width, param_size, calib_cfg_get_value);
    if (ret) {
        test_vio_err("pipe_id(%d) get_calibration_param ret=%d.\n", pipe_id, ret);
        goto FREE_CALIB;
    }

    // set
    switch (calib_cfg->width) {
        case 1:
            ret = hb_isp_set_calibration_param(pipe_id, calib_cfg->name, calib_cfg->width, param_size, calib_cfg->value_u8);
            break;
        case 2:
            ret = hb_isp_set_calibration_param(pipe_id, calib_cfg->name, calib_cfg->width, param_size, calib_cfg->value_u16);
            break;
        case 4:
            ret = hb_isp_set_calibration_param(pipe_id, calib_cfg->name, calib_cfg->width, param_size, calib_cfg->value_u32);
            break;
    }

    if (ret) {
        test_vio_err("pipe_id(%d) set_calibration_param ret=%d.\n", pipe_id, ret);
        goto FREE_CALIB;
    }

    // get and verify
    memset(calib_cfg_get_value, 0x00, param_size * elem_size);
    ret = hb_isp_get_calibration_param(pipe_id, calib_cfg->name, calib_cfg->width, param_size, calib_cfg_get_value);
    if (ret) {
        test_vio_err("pipe_id(%d) get_calibration_param ret=%d.\n", pipe_id, ret);
        goto FREE_CALIB;
    }

    switch (calib_cfg->width) {
        case 1:
            for (uint32_t i = 0; i < param_size; i++) {
                if (((uint8_t *)calib_cfg_get_value)[i] != calib_cfg->value_u8[i]) {
                    test_vio_err("pipe_id(%d) calib mismatch set value[%d]=%u, get value[%d]=%u.\n",
                                 pipe_id, i, calib_cfg->value_u8[i], i, ((uint8_t *)calib_cfg_get_value)[i]);
                }
            }
            break;
        case 2:
            for (uint32_t i = 0; i < param_size; i++) {
                if (((uint16_t *)calib_cfg_get_value)[i] != calib_cfg->value_u16[i]) {
                    test_vio_err("pipe_id(%d) calib mismatch set value[%d]=%u, get value[%d]=%u.\n",
                                 pipe_id, i, calib_cfg->value_u16[i], i, ((uint16_t *)calib_cfg_get_value)[i]);
                }
            }
            break;
        case 4:
            for (uint32_t i = 0; i < param_size; i++) {
                if (((uint32_t *)calib_cfg_get_value)[i] != calib_cfg->value_u32[i]) {
                    test_vio_err("pipe_id(%d) calib mismatch set value[%d]=%u, get value[%d]=%u.\n",
                                 pipe_id, i, calib_cfg->value_u32[i], i, ((uint32_t *)calib_cfg_get_value)[i]);
                }
            }
            break;
    }

FREE_CALIB:
    if (common_buf.virt_addr) {
        hb_mem_free_buf_with_vaddr((uint64_t)common_buf.virt_addr);
    }

    return ret;
}




int32_t isp_auto_tuning_command_func(command_parameter_t *command_cfg,
				     uint32_t		  pipe_id)
{
	int32_t	 ret = -1;
	uint32_t value_get = 0;

	// get default
	ret = hb_isp_get_command_param(pipe_id, command_cfg->section,
				       command_cfg->command, &value_get);
	if (ret) {
		test_vio_err("pipe_id(%d) get_command_param ret=%d.\n",
			      pipe_id, ret);
		return -1;
	} else {
		test_vio_info("pipe_id(%d) command default data=%d.\n",
				pipe_id, value_get);
	}
	// set
	ret = hb_isp_set_command_param(pipe_id, command_cfg->section,
				       command_cfg->command,
				       command_cfg->value);
	if (ret) {
		test_vio_err("pipe_id(%d) set_command_param ret=%d.\n",
			      pipe_id, ret);
		return -1;
	}
	// get
	ret = hb_isp_get_command_param(pipe_id, command_cfg->section,
				       command_cfg->command, &value_get);
	if (ret) {
		test_vio_err("pipe_id(%d) get_command_param ret=%d.\n",
			      pipe_id, ret);
		return -1;
	} else {
		test_vio_info("pipe_id(%d) command data=%d.\n", pipe_id,
				value_get);
		if (value_get != command_cfg->value) {
			test_vio_err(
				"pipe_id(%d) command mismatch set data=%d, get data=%d.\n",
				pipe_id, command_cfg->value, value_get);
		}
	}
	return 0;
}

int32_t isp_auto_tuning_hardware_func(hardware_parameter_t *hardware_cfg,
				      uint32_t		    pipe_id)
{
	int32_t		    ret = -1;
	uint32_t	    value_get = 0;
	uint32_t	    values_get[hardware_cfg->rows]; 

	memset(values_get, 0, sizeof(values_get));
	

	// get default
	if (hardware_cfg->rows == 1) {
		ret = hb_isp_get_hardware_param(pipe_id, hardware_cfg->name,
						hardware_cfg->rows, &value_get);
		if (ret) {
			test_vio_err("pipe_id(%d) get_hardware_param ret=%d.\n",
				      pipe_id, ret);
			return ret;
		}
		test_vio_info("pipe_id(%d) hardware get default data=%u.\n",
			      pipe_id, value_get);
	} else {
		ret = hb_isp_get_hardware_param(pipe_id, hardware_cfg->name,
						hardware_cfg->rows, values_get);
		if (ret) {
			test_vio_err("pipe_id(%d) get_hardware_param ret=%d.\n",
				      pipe_id, ret);
			return ret;
		}
		for (uint32_t i = 0; i < hardware_cfg->rows; i++) {
			test_vio_info(
				"pipe_id(%d) hardware get default data=%u.\n",
				pipe_id, values_get[i]);
		}
	}

	//test_vio_info("pipe_id(%d) hardware_cfg->name=%s, hardware_cfg->rows=%u.\n",
	              //pipe_id, hardware_cfg->name, hardware_cfg->rows);
	// set
	//test_vio_info("pipe_id(%d) calling hb_isp_set_hardware_param.\n", pipe_id);
	if (hardware_cfg->rows == 1) {
		ret = hb_isp_set_hardware_param(pipe_id, hardware_cfg->name,
						hardware_cfg->rows,
						&hardware_cfg->value);
	} else {
		ret = hb_isp_set_hardware_param(pipe_id, hardware_cfg->name,
						hardware_cfg->rows,
						hardware_cfg->value_s);
	}
	if (ret) {
		test_vio_err("pipe_id(%d) set_hardware_param ret=%d.\n",
			      pipe_id, ret);
		return ret;
	}

	// get
	//test_vio_info("pipe_id(%d) calling hb_isp_get_hardware_param.\n", pipe_id);
	if (hardware_cfg->rows == 1) {
		ret = hb_isp_get_hardware_param(pipe_id, hardware_cfg->name,
						hardware_cfg->rows, &value_get);
		if (ret) {
			test_vio_err("pipe_id(%d) get_hardware_param ret=%d.\n",
				      pipe_id, ret);
			return ret;
		}
		if (value_get != hardware_cfg->value) {
			test_vio_err(
				"pipe_id(%d) hardware mismatch set data=%u, get data=%u.\n",
				pipe_id, hardware_cfg->value, value_get);
		}
	} else {
		memset(values_get, 0x00, sizeof(values_get));
		ret = hb_isp_get_hardware_param(pipe_id, hardware_cfg->name,
						hardware_cfg->rows, values_get);
		if (ret) {
			test_vio_err("pipe_id(%d) get_hardware_param ret=%d.\n",
				      pipe_id, ret);
			return ret;
		}
		for (uint32_t i = 0; i < hardware_cfg->rows; i++) {
			if (values_get[i] != hardware_cfg->value_s[i]) {
				test_vio_err(
					"pipe_id(%d) hardware mismatch set data=%u, get data=%u.\n",
					pipe_id, hardware_cfg->value_s[i],
					values_get[i]);
			}
		}
	}

	return ret;
}



void *test_isp_tuning_thread(void *arg)
{
	int		    ret = 0;
	isp_info_t	    isp_info;
	isp_ae5bin_stats_t  ae5bin_stats = {0};
	test_isp_context_t *isp_ctx = (test_isp_context_t *)arg;
	isp_ae5bin_stats_t  ae5bin_stats_mp = {0};
	isp_statistics_t get_ae_statistics;
	isp_statistics_t get_awb_statistics;
	ae_info_t	 get_ae_info = {0};
	awb_info_t	 get_awb_info = {0};
	//test_vio_info("pipe_id(%d) test_isp_thread(%lu)---runing.\n",
			//isp_ctx->pipe_id, isp_ctx->thread);

	// Select the execution method based on parameter passing
	if (g_vio_ctx.func_type & RUN_FUNC_GET_ISP_TUNING) {

		if (g_vio_ctx.tuning_2a & 0x01) {
			memset(&isp_info, 0x00, sizeof(isp_info_t));
			isp_info.isp_context.ptr = malloc(LEN_ADDR_ISP);
			if (isp_info.isp_context.ptr == NULL) {
        		test_vio_err("Failed to allocate memory for isp_context.ptr\n");
				pthread_exit(NULL);
    		}
			/*ae5bin*/
			ae5bin_stats.ae_5bin_ptr = (void *)malloc(ISP_AE_5BIN_LEN);
			if (ae5bin_stats.ae_5bin_ptr == NULL) {
        		test_vio_err("Failed to allocate memory for ae_5bin_ptr\n");
        		free(isp_info.isp_context.ptr); 
				pthread_exit(NULL);
    		}
			memset(&ae5bin_stats, 0x0, sizeof(isp_ae5bin_stats_t));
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

		for(uint32_t i = 0; i < g_vio_ctx.get_data_loops; i++){
			g_vio_ctx.check_frame_loops = i;
			if (g_vio_ctx.tuning_2a & 0x01) {
				ret = test_isp_get_isp_tuning(isp_ctx, NULL, &isp_info,
					      &ae5bin_stats,g_vio_ctx.check_frame_loops);
			}else{
				ret = test_isp_get_isp_tuning(isp_ctx, NULL, &isp_info,
					      &ae5bin_stats_mp,g_vio_ctx.check_frame_loops);
			}

		}
		if (g_vio_ctx.tuning_2a & 0x20) {
			free(ae5bin_stats_mp.ae_5bin_ptr);
		}
		if (g_vio_ctx.tuning_2a & 0x01) {
			free(isp_info.isp_context.ptr);
			free(ae5bin_stats.ae_5bin_ptr);
		}
	} else if (g_vio_ctx.func_type & RUN_FUNC_AUTO_TUNING) {
		if (g_vio_ctx.auto_tuning == 1) {
			ret = isp_auto_tuning_calib_func(isp_ctx->calib_parame,
							 isp_ctx->pipe_id);
		} else if (g_vio_ctx.auto_tuning == 2) {
			ret = isp_auto_tuning_command_func(
				isp_ctx->command_parame, isp_ctx->pipe_id);
		} else if (g_vio_ctx.auto_tuning == 3) {
			ret = isp_auto_tuning_hardware_func(
				isp_ctx->hardware_parame, isp_ctx->pipe_id);
		}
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