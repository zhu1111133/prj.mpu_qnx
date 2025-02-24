/**
 * Copyright 2023 <Copyright hobot>
 * @brief Test isp adjust parameter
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

#include "test_isp_adjust_parame.h"

void static_config_tuning(uint32_t pipe_id, test_isp_context_t *isp_ctx)
{
	int32_t		       ret = -1;
	isp_hist_thresh_info_t default_set_hist_thresh_info;
	isp_hist_thresh_info_t default_get_hist_thresh_info;

	// set_hist_thresh_info default
	default_set_hist_thresh_info.hist_01 = 16;
	default_set_hist_thresh_info.hist_12 = 32;
	default_set_hist_thresh_info.hist_34 = 48;
	default_set_hist_thresh_info.hist_45 = 240;
	ret = hb_isp_set_hist_thresh_info(pipe_id,
					  &default_set_hist_thresh_info);
	if (ret) {
		test_vio_err("pipe_id(%d) set_hist_thresh_info ret = %d !\n",
			      pipe_id, ret);
	} else {
		memset(&default_get_hist_thresh_info, 0x0,
		       sizeof(isp_hist_thresh_info_t));
		ret = hb_isp_get_hist_thresh_info(
			pipe_id, &default_get_hist_thresh_info);
		if (ret) {
			test_vio_err(
				"pipe_id(%d) get_hist_thresh_info ret = %d !\n",
				pipe_id, ret);
		} else {
			if (0u != memcmp((void *)&default_get_hist_thresh_info,
					 (void *)&default_set_hist_thresh_info,
					 sizeof(isp_hist_thresh_info_t))) {
				test_vio_err(
					"pipe_id(%d) hist_thresh_info inconformity ret = %d !\n",
					pipe_id, ret);
			}
		}
	}

	// set_module_control
	if (g_vio_ctx.static_param & STATIC_SET_MODULE_CTRL) {
		isp_module_ctrl_u get_module_ctrl_u;
		memset(&get_module_ctrl_u, 0x00, sizeof(isp_module_ctrl_u));
		ret = hb_isp_get_module_control(pipe_id, &get_module_ctrl_u);
		if (ret) {
			test_vio_err(
				"pipe_id(%d) get_module_control ret = %d !\n",
				pipe_id, ret);
			return;
		}
		test_vio_info("pipe_id(%d) get_module_control.isp_module_ctrl_reg1 u32Key %#x !get_module_control.isp_module_ctrl_reg2 u32Key %#x\n",
				pipe_id, get_module_ctrl_u.isp_module_ctrl_reg1.u32Key,
				get_module_ctrl_u.isp_module_ctrl_reg2.u32Key);
		isp_ctx->tuning_ctx->unModCtrl.isp_module_ctrl_reg1.u32Key |=
			get_module_ctrl_u.isp_module_ctrl_reg1.u32Key; // get default value
		isp_ctx->tuning_ctx->unModCtrl.isp_module_ctrl_reg2.u32Key |=
			get_module_ctrl_u.isp_module_ctrl_reg2.u32Key; // get default value

		test_vio_info("pipe_id(%d) set_module_control.isp_module_ctrl_reg1 u32Key %#x ! set_module_control.isp_module_ctrl_reg2 u32Key %#x !\n",
				pipe_id, isp_ctx->tuning_ctx->unModCtrl.isp_module_ctrl_reg1.u32Key ,isp_ctx->tuning_ctx->unModCtrl.isp_module_ctrl_reg2.u32Key);
		ret = hb_isp_set_module_control(
			pipe_id, &isp_ctx->tuning_ctx->unModCtrl);
		if (ret) {
			test_vio_err(
				"pipe_id(%d) set_module_control ret = %d !\n",
				pipe_id, ret);
		} else {
			memset(&get_module_ctrl_u, 0x00,
			       sizeof(isp_module_ctrl_u));
			ret = hb_isp_get_module_control(pipe_id,
							&get_module_ctrl_u);
			if (get_module_ctrl_u.isp_module_ctrl_reg1.u32Key !=
			    isp_ctx->tuning_ctx->unModCtrl.isp_module_ctrl_reg1.u32Key || get_module_ctrl_u.isp_module_ctrl_reg2.u32Key !=
			    isp_ctx->tuning_ctx->unModCtrl.isp_module_ctrl_reg2.u32Key) {
				test_vio_err(
					"pipe_id(%d) module_control_u invalid.\n",
					pipe_id);
			} else {
				test_vio_info(
					"pipe_id(%d) set_module_control ret 0\n",
					pipe_id);
			}
		}
	}

	// isp_command
	if (g_vio_ctx.static_param & STATIC_CMD_COMMAND) {
		if (isp_ctx->tuning_ctx->cmd_api.dir) {
			isp_ctx->tuning_ctx->cmd_api.dir = ISP_CMD_DIR_SET;
			ret = hb_isp_command(pipe_id,
					     &isp_ctx->tuning_ctx->cmd_api);
			if (ret) {
				test_vio_err(
					"pipe_id(%d) set_hb_isp_command ret = %d !\n",
					pipe_id, ret);
			}
		}
		isp_ctx->tuning_ctx->cmd_api.dir = ISP_CMD_DIR_GET;
		ret = hb_isp_command(pipe_id, &isp_ctx->tuning_ctx->cmd_api);
		if (ret) {
			test_vio_err(
				"pipe_id(%d) get_hb_isp_command ret = %d !\n",
				pipe_id, ret);
		} else {
			test_vio_info("pipe_id(%d) cmd ret_value: %#x\n",
					pipe_id,
					isp_ctx->tuning_ctx->cmd_api.ret_value);
		}

		// check ret_value
		if (isp_ctx->tuning_ctx->cmd_api.cmd_type ==
			    ISP_CMD_TYPE_TSELFTEST &&
		    isp_ctx->tuning_ctx->cmd_api.cmd == ISP_CMD_FW_REVISION) {
			if (isp_ctx->tuning_ctx->cmd_api.ret_value !=
			    0x5f41c6e4) {
				test_vio_err(
					"pipe_id(%d) cmd_api expect 0x5f41c6e4 actual %#x !\n",
					pipe_id,
					isp_ctx->tuning_ctx->cmd_api.ret_value);
			}
		} else if (isp_ctx->tuning_ctx->cmd_api.cmd_type ==
				   ISP_CMD_TYPE_TGENERAL &&
			   isp_ctx->tuning_ctx->cmd_api.cmd ==
				   ISP_CMD_ACTIVE_CONTEXT) {
			if (isp_ctx->tuning_ctx->cmd_api.ret_value != 0x7) {
				test_vio_err(
					"pipe_id(%d) cmd_api expect 0x7 actual %#x !\n",
					pipe_id,
					isp_ctx->tuning_ctx->cmd_api.ret_value);
			}
		} else if (isp_ctx->tuning_ctx->cmd_api.cmd_type ==
				   ISP_CMD_TYPE_TSENSOR &&
			   isp_ctx->tuning_ctx->cmd_api.cmd ==
				   ISP_CMD_SENSOR_EXPOSURES) {
			if (isp_ctx->tuning_ctx->cmd_api.ret_value != 0x1) {
				test_vio_err(
					"pipe_id(%d) cmd_api expect 0x1 actual %#x !\n",
					pipe_id,
					isp_ctx->tuning_ctx->cmd_api.ret_value);
			}
		} else if (isp_ctx->tuning_ctx->cmd_api.cmd_type ==
				   ISP_CMD_TYPE_TSYSTEM &&
			   isp_ctx->tuning_ctx->cmd_api.cmd ==
				   ISP_CMD_SYSTEM_MANUAL_EXPOSURE) {
			if (isp_ctx->tuning_ctx->cmd_api.ret_value != 0x1) {
				test_vio_err(
					"pipe_id(%d) cmd_api expect 0x1 actual %#x !\n",
					pipe_id,
					isp_ctx->tuning_ctx->cmd_api.ret_value);
			}
		} else if (isp_ctx->tuning_ctx->cmd_api.cmd_type ==
				   ISP_CMD_TYPE_TIMAGE &&
			   isp_ctx->tuning_ctx->cmd_api.cmd ==
				   ISP_CMD_OUTPUT_AXI1_FORMAT_ID) {
			if (isp_ctx->tuning_ctx->cmd_api.ret_value != 0xc) {
				test_vio_err(
					"pipe_id(%d) cmd_api expect 0xc actual %#x !\n",
					pipe_id,
					isp_ctx->tuning_ctx->cmd_api.ret_value);
			}
		} else if (isp_ctx->tuning_ctx->cmd_api.cmd_type ==
				   ISP_CMD_TYPE_TREGISTERS &&
			   isp_ctx->tuning_ctx->cmd_api.cmd ==
				   ISP_CMD_REGISTERS_SIZE_ID) {
			if (isp_ctx->tuning_ctx->cmd_api.ret_value != 0x20) {
				test_vio_err(
					"pipe_id(%d) cmd_api expect 0x20 actual %#x !\n",
					pipe_id,
					isp_ctx->tuning_ctx->cmd_api.ret_value);
			}
		} else if (isp_ctx->tuning_ctx->cmd_api.cmd_type ==
				   ISP_CMD_TYPE_TSTATUS &&
			   isp_ctx->tuning_ctx->cmd_api.cmd ==
				   ISP_CMD_STATUS_INFO_EXPOSURE_LOG2_ID) {
			if (!(isp_ctx->tuning_ctx->cmd_api.ret_value > 0x0)) {
				test_vio_err(
					"pipe_id(%d) cmd_api expect >0 actual %#x !\n",
					pipe_id,
					isp_ctx->tuning_ctx->cmd_api.ret_value);
			}
		} else if (isp_ctx->tuning_ctx->cmd_api.cmd_type ==
				   ISP_CMD_TYPE_TISP_MODULES &&
			   isp_ctx->tuning_ctx->cmd_api.cmd ==
				   ISP_CMD_ISP_MODULES_MANUAL_IRIDIX) {
			if (isp_ctx->tuning_ctx->cmd_api.ret_value != 0x1) {
				test_vio_err(
					"pipe_id(%d) cmd_api expect 0x1 actual %#x !\n",
					pipe_id,
					isp_ctx->tuning_ctx->cmd_api.ret_value);
			}
		}
	}

	// set_ae_info
	if (g_vio_ctx.static_param & STATIC_SET_AE_INFO) {
		ret = hb_isp_pause_algo(pipe_id);
		if (ret) {
			test_vio_err("pipe_id(%d) pause_algo ret = %d !\n",
				      pipe_id, ret);
		}

		ae_info_t get_ae_info;
		ae_info_t ae_info;

		test_vio_info("pipe_id(%d) ae_info.cur_lux %u.\n", pipe_id,
				ae_info.cur_lux);
		test_vio_info("pipe_id(%d) ae_info.ae_exposure %u.\n", pipe_id,
				ae_info.ae_exposure);
		test_vio_info("pipe_id(%d) ae_info.again %u.\n", pipe_id,
				ae_info.again);
		test_vio_info("pipe_id(%d) ae_info.dgain %u.\n", pipe_id,
				ae_info.dgain);
		test_vio_info("pipe_id(%d) ae_info.ispgain %u.\n", pipe_id,
				ae_info.ispgain);
		test_vio_info("pipe_id(%d) ae_info.sys_exposure %u.\n", pipe_id,
				ae_info.sys_exposure);
		test_vio_info("pipe_id(%d) ae_info.status_info_exp_log2 %u.\n",
			pipe_id, ae_info.status_info_exp_log2);

		if(g_vio_ctx.x3c60_dgain == 1){
			ae_info.dgain = 0;
		}else{
			ae_info.dgain = 10;
		}

		ae_info.ae_exposure = 10;
		ae_info.again = 10;
		//ae_info.dgain = 10;
		ae_info.ispgain = 10;
		ae_info.sys_exposure = 10;
		ae_info.status_info_exp_log2 = 10;
		ae_info.cur_lux = 10;


		test_vio_info("pipe_id(%d) ae_info.cur_lux %u.\n", pipe_id,
				ae_info.cur_lux);
		test_vio_info("pipe_id(%d) ae_info.ae_exposure %u.\n", pipe_id,
				ae_info.ae_exposure);
		test_vio_info("pipe_id(%d) ae_info.again %u.\n", pipe_id,
				ae_info.again);
		test_vio_info("pipe_id(%d) ae_info.dgain %u.\n", pipe_id,
				ae_info.dgain);
		test_vio_info("pipe_id(%d) ae_info.ispgain %u.\n", pipe_id,
				ae_info.ispgain);
		test_vio_info("pipe_id(%d) ae_info.sys_exposure %u.\n", pipe_id,
				ae_info.sys_exposure);
		test_vio_info("pipe_id(%d) ae_info.status_info_exp_log2 %u.\n",
			pipe_id, ae_info.status_info_exp_log2);


		//ret = hb_isp_set_ae_info(pipe_id,&isp_ctx->tuning_ctx->ae_info);
		ret = hb_isp_set_ae_info(pipe_id,&ae_info);
		if (ret)
			test_vio_err("pipe_id(%d) set_ae_info ret = %d !\n",
				      pipe_id, ret);
		memset(&get_ae_info, 0x00, sizeof(ae_info_t));
		ret = hb_isp_get_ae_info(pipe_id, &get_ae_info);
		if (ret)
			test_vio_err("pipe_id(%d) get_ae_info ret = %d !\n",
				      pipe_id, ret);
		//ret = cmp_ae_info(&get_ae_info, &isp_ctx->tuning_ctx->ae_info);
		ret = cmp_ae_info(&get_ae_info, &ae_info);
		if (ret) {
			test_vio_err("pipe_id(%d) ae_info invalid.\n",
				      pipe_id);
			dbg_ae_info(pipe_id, &get_ae_info);
		} else {
			test_vio_info("pipe_id(%d) ae_info ret 0\n", pipe_id);
		}
	}

	// set_awb_info
	if (g_vio_ctx.static_param & STATIC_SET_AWB_INFO) {
		ret = hb_isp_pause_algo(pipe_id);
		if (ret) {
			test_vio_err("pipe_id(%d) pause_algo ret = %d !\n",
				      pipe_id, ret);
		}

		awb_info_t awb_info;
		awb_info_t get_awb_info;

		test_vio_info("pipe_id(%d) awb_info.rgain = %u.\n", pipe_id,
			awb_info.rgain);
		test_vio_info("pipe_id(%d) awb_info.bgain = %u.\n", pipe_id,
			awb_info.bgain);
		test_vio_info("pipe_id(%d) awb_info.cct = %u.\n", pipe_id,
			awb_info.cct);

		awb_info.rgain = 50;
		awb_info.bgain = 50;
		awb_info.cct = 50;

		test_vio_info("pipe_id(%d) awb_info.rgain = %u.\n", pipe_id,
			awb_info.rgain);
		test_vio_info("pipe_id(%d) awb_info.bgain = %u.\n", pipe_id,
			awb_info.bgain);
		test_vio_info("pipe_id(%d) awb_info.cct = %u.\n", pipe_id,
			awb_info.cct);

		test_vio_warn("hb_isp_set_awb_info start\n");
		//ret = hb_isp_set_awb_info(pipe_id,&isp_ctx->tuning_ctx->awb_info);
		ret = hb_isp_set_awb_info(pipe_id,&awb_info);
		if (ret)
			test_vio_err("pipe_id(%d) set_awb_info ret = %d !\n",
				      pipe_id, ret);
		memset(&get_awb_info, 0x00, sizeof(awb_info_t));
		ret = hb_isp_get_awb_info(pipe_id, &get_awb_info);
		if (ret)
			test_vio_err("pipe_id(%d) get_awb_info ret = %d !\n",
				      pipe_id, ret);
		//if (0u != memcmp(&get_awb_info, &isp_ctx->tuning_ctx->awb_info,sizeof(awb_info_t))) {
		if (0u != memcmp(&get_awb_info, &awb_info,sizeof(awb_info_t))) {	
			//int32_t bgain_diff = get_awb_info.bgain - isp_ctx->tuning_ctx->awb_info.bgain;
			//int32_t rgain_diff = get_awb_info.rgain - isp_ctx->tuning_ctx->awb_info.rgain;
			int32_t bgain_diff = get_awb_info.bgain - awb_info.bgain;
			int32_t rgain_diff = get_awb_info.rgain - awb_info.rgain;

			if ((bgain_diff > 2 || bgain_diff < -2) ||
			    (rgain_diff > 2 || rgain_diff < -2)) {
				test_vio_err("pipe_id(%d) awb_info invalid.\n",
					      pipe_id);
				dbg_awb_info(pipe_id, &get_awb_info);
			}
		} else {
			test_vio_info("pipe_id(%d) awb_info ret 0\n",
					pipe_id);
		}
	}

	// set_hist_thresh_info
	if (g_vio_ctx.static_param & STATIC_HIST_THRESH_INFO) {
		isp_hist_thresh_info_t get_hist_thresh_info;
		isp_zone_info_t	       get_zone_info;

		ret = hb_isp_set_hist_thresh_info(
			pipe_id, &isp_ctx->tuning_ctx->hist_thresh_info);
		if (ret) {
			test_vio_err(
				"pipe_id(%d) set_hist_thresh_info ret = %d !\n",
				pipe_id, ret);
		} else {
			memset(&get_hist_thresh_info, 0x0,
			       sizeof(isp_hist_thresh_info_t));
			ret = hb_isp_get_hist_thresh_info(
				pipe_id, &get_hist_thresh_info);
			if (ret) {
				test_vio_err(
					"pipe_id(%d) get_hist_thresh_info ret = %d !\n",
					pipe_id, ret);
			} else {
				if (0u !=
				    memcmp((void *)&get_hist_thresh_info,
					   (void *)&isp_ctx->tuning_ctx
						   ->hist_thresh_info,
					   sizeof(isp_hist_thresh_info_t))) {
					test_vio_err(
						"pipe_id(%d) hist_thresh_info inconformity ret = %d !\n",
						pipe_id, ret);
				}
			}
			memset(&get_zone_info, 0x0, sizeof(isp_zone_info_t));
			ret = hb_isp_get_zone_info(pipe_id, ISP_AE_5BIN,
						   &get_zone_info);
			if (ret) {
				test_vio_err(
					"pipe_id(%d) get_zone_info ret = %d !\n",
					pipe_id, ret);
			} else {
				if (get_zone_info.h != 15 ||
				    get_zone_info.v != 15) {
					test_vio_err(
						"pipe_id(%d) get_zone_info h=%d v=%d !\n",
						pipe_id, get_zone_info.h,
						get_zone_info.v);
				}
			}
		}
	}

	return;
}

int32_t dynamic_config_tuning(uint32_t pipe_id, uint32_t dynamic_num,
			      test_isp_context_t *isp_ctx)
{
	awb_info_t *awb_info = &isp_ctx->tuning_ctx->awb_info;
	ae_info_t  *ae_info = &isp_ctx->tuning_ctx->ae_info;
	int32_t	    ret = 0;

	// set_module_control
	if (g_vio_ctx.dynamic_param & DYNAMIC_SET_MODULE_CTRL) {
		isp_module_ctrl_u get_unModCtrl;
		memset(&get_unModCtrl, 0x00, sizeof(isp_module_ctrl_u));
		ret = hb_isp_get_module_control(pipe_id, &get_unModCtrl);
		if (ret) {
			test_vio_err(
				"pipe_id(%d) dynamic %d get_module_control ret = %d !\n",
				pipe_id, dynamic_num, ret);
			return ret;
		}
		uint32_t u32Key = dynamic_num % 3;
		switch (u32Key) {
		case 0:
			u32Key = 0x3149189C; // gama demosaic
			break;
		case 1:
			u32Key = 0x3141989C; // balance
			break;
		case 2:
			u32Key = 0x3145189C; // iridix
			break;
		default:
			u32Key = 0x3141999C; // gama demosaic balance
			break;
		}
		get_unModCtrl.isp_module_ctrl_reg1.u32Key |= u32Key; // default value
		get_unModCtrl.isp_module_ctrl_reg2.u32Key |= u32Key;
		isp_ctx->tuning_ctx->unModCtrl = get_unModCtrl;
		test_vio_info("pipe_id(%d) dynamic %d control u32Key %#x control u32Key %#x\n",
				pipe_id, dynamic_num,
				isp_ctx->tuning_ctx->unModCtrl.isp_module_ctrl_reg1.u32Key,
				isp_ctx->tuning_ctx->unModCtrl.isp_module_ctrl_reg2.u32Key);
		ret = hb_isp_set_module_control(
			pipe_id, &isp_ctx->tuning_ctx->unModCtrl);
		if (ret)
			test_vio_err(
				"pipe_id(%d) dynamic %d set_module_control ret = %d !\n",
				pipe_id, dynamic_num, ret);
		memset(&get_unModCtrl, 0x00, sizeof(isp_module_ctrl_u));
		ret = hb_isp_get_module_control(pipe_id, &get_unModCtrl);
		if (ret) {
			test_vio_err(
				"pipe_id(%d) dynamic %d get_module_control ret = %d !\n",
				pipe_id, dynamic_num, ret);
		} else {
			if (0u != memcmp(&get_unModCtrl,
					 &isp_ctx->tuning_ctx->unModCtrl,
					 sizeof(isp_module_ctrl_u))) {
				test_vio_err(
					"pipe_id(%d) dynamic %d get_module_control !\n",
					pipe_id, dynamic_num);
			}
		}
	}
	// bypass all submodules
	if (g_vio_ctx.dynamic_param & DYNAMIC_SET_MODULE_CTRL_ALL) {
		memset(&isp_ctx->tuning_ctx->unModCtrl, 0x00,
		       sizeof(isp_module_ctrl_u));
		ret = hb_isp_get_module_control(
			pipe_id, &isp_ctx->tuning_ctx->unModCtrl);
		if (ret) {
			test_vio_err(
				"pipe_id(%d) dynamic %d get_module_control ret = %d !\n",
				pipe_id, dynamic_num, ret);
			return ret;
		}
		isp_ctx->tuning_ctx->unModCtrl.isp_module_ctrl_reg1.u32Key |=
			0xffffffff; // bypass output!!!
		isp_ctx->tuning_ctx->unModCtrl.isp_module_ctrl_reg2.u32Key |=
			0xffffffff; // bypass output!!!
		test_vio_info("pipe_id(%d) dynamic %d control isp_module_ctrl_reg1 u32Key %#x control isp_module_ctrl_reg2 u32Key %#x\n",
				pipe_id, dynamic_num,
				isp_ctx->tuning_ctx->unModCtrl.isp_module_ctrl_reg1.u32Key,
				isp_ctx->tuning_ctx->unModCtrl.isp_module_ctrl_reg2.u32Key);
		ret = hb_isp_set_module_control(
			pipe_id, &isp_ctx->tuning_ctx->unModCtrl);
		if (ret)
			test_vio_err(
				"pipe_id(%d) dynamic %d set_module_control ret = %d !\n",
				pipe_id, dynamic_num, ret);
	}
	// pause_algo
	if (g_vio_ctx.dynamic_param & DYNAMIC_RUN_ALGO) {
		if (dynamic_num % g_vio_ctx.dynamic_pause == 0 && dynamic_num % (2 * g_vio_ctx.dynamic_pause) != 0) {
            ret = hb_isp_pause_algo(pipe_id);
            if (ret) {
                test_vio_err("pipe_id %d dynamic %d pause_algo failed ret = %d !\n",
                                        pipe_id, dynamic_num, ret);
            } else {
                test_vio_info("pipe_id %d dynamic %d pause_algo done ret = %d !\n",
                                        pipe_id, dynamic_num, ret);
                        }
        }
        if(dynamic_num % (2 * g_vio_ctx.dynamic_pause) == 0){
            ret = hb_isp_run_algo(pipe_id);
            if (ret) {
                test_vio_err("pipe_id %d dynamic %d run_algo failed ret = %d !\n",
                    			pipe_id, dynamic_num, ret);
            } else {
                    test_vio_info("pipe_id %d dynamic %d run_algo done ret = %d !\n",
                                    pipe_id, dynamic_num, ret);
            }
        }
	}

	// set_awb_info
	if (g_vio_ctx.dynamic_param & DYNAMIC_SET_AWB_INFO) {
		uint32_t rgain = dynamic_num * 20; // 321
		uint32_t bgain = dynamic_num * 10; // 208
		uint32_t cct = dynamic_num * 240; // 7042
		//rgain = rgain % 4096;
		//bgain = bgain % 4096;
		rgain = rgain % 32;
		bgain = bgain % 32;
		cct = cct % 65536;
		awb_info->rgain = rgain;
		awb_info->bgain = bgain;
		awb_info->cct = cct;
		ret = hb_isp_pause_algo(pipe_id);
		if (ret) {
			test_vio_err(
				"pipe_id(%d) dynamic %d set_awb_info pause_algo ret = %d !\n",
				pipe_id, dynamic_num, ret);
		}
		test_vio_info(
			"pipe_id(%d) dynamic %d awb_info rgain %d, bgain %d\n",
			pipe_id, dynamic_num, awb_info->rgain, awb_info->bgain);
		ret = hb_isp_set_awb_info(pipe_id, awb_info);
		if (ret)
			test_vio_err(
				"pip_id %d dynamic %d set_awb_info ret = %d !\n",
				pipe_id, dynamic_num, ret);
		awb_info_t get_awb_info;
		memset(&get_awb_info, 0x00, sizeof(awb_info_t));
		ret = hb_isp_get_awb_info(pipe_id, &get_awb_info);
		if (ret)
			test_vio_err(
				"pipe_id(%d) dynamic %d get_awb_info ret = %d !\n",
				pipe_id, dynamic_num, ret);
		if (0u != memcmp(awb_info, &get_awb_info, sizeof(awb_info_t))) {
			int32_t bgain_diff =
				get_awb_info.bgain - awb_info->bgain;
			int32_t rgain_diff =
				get_awb_info.rgain - awb_info->rgain;
			if ((bgain_diff > 2 || bgain_diff < -2) ||
			    (rgain_diff > 2 || rgain_diff < -2)) {
				test_vio_err(
					"pipe_id(%d) dynamic %d awb_info invalid .\n",
					pipe_id, dynamic_num);
				test_vio_err(
					"bgain_diff=%d  rgain_diff =%d.\n",
					bgain_diff, rgain_diff);	
				dbg_awb_info(pipe_id, &get_awb_info);
				test_vio_info(
					"pipe_id(%d) dynamic %d awb_info rgain %d, bgain %d\n",
					pipe_id, dynamic_num, awb_info->rgain,
					awb_info->bgain);
			}
		}
	}
	// set_ae_info
	if (g_vio_ctx.dynamic_param & DYNAMIC_SET_AE_INFO) {
		uint32_t gain = dynamic_num * 20;
		uint32_t exposure = dynamic_num * 100;
		gain = gain % 32;
		exposure = exposure % 65536;
		ae_info->ae_exposure = exposure;
		if(g_vio_ctx.x3c60_dgain == 1){
			ae_info->dgain = 0;
		}else{
			ae_info->dgain = gain;
		}
		ae_info->again = gain;
		ae_info->ispgain = gain;
		ae_info->sys_exposure = exposure;
		ret = hb_isp_pause_algo(pipe_id);
		if (ret) {
			test_vio_err(
				"pipe_id(%d) dynamic %d set_ae_info pause_algo ret = %d !\n",
				pipe_id, dynamic_num, ret);
		}
		test_vio_info(
			"pipe_id(%d) dynamic %d ae_info again %d, dgain %d, ispgain %d ae_exposure %d\n",
			pipe_id, dynamic_num, ae_info->again, ae_info->dgain,
			ae_info->ispgain, ae_info->ae_exposure);
		ret = hb_isp_set_ae_info(pipe_id, ae_info);
		if (ret)
			test_vio_err("pipe_id(%d) dynamic %d set_ae_info.\n",
				      pipe_id, dynamic_num);
		ae_info_t get_ae_info;
		memset(&get_ae_info, 0x00, sizeof(ae_info_t));
		ret = hb_isp_get_ae_info(pipe_id, &get_ae_info);
		if (ret)
			test_vio_err(
				"pipe_id(%d) dynamic %d get_ae_info ret = %d !\n",
				pipe_id, dynamic_num, ret);
		ret = cmp_ae_info(&get_ae_info, ae_info);
		if (ret) {
			test_vio_err(
				"pipe_id(%d) dynamic %d ae_info invalid .\n",
				pipe_id, dynamic_num);
			dbg_ae_info(pipe_id, &get_ae_info);
		}
	}

	// set_hist_thresh_info
	if (g_vio_ctx.dynamic_param & DYNAMIC_HIST_THRESH_INFO) {
		uint32_t	       num = dynamic_num % 4;
		isp_hist_thresh_info_t set_hist_thresh_info;
		isp_hist_thresh_info_t get_hist_thresh_info;
		isp_zone_info_t	       get_zone_info;

		switch (num) {
		case 1:
			set_hist_thresh_info.hist_01 = 160;
			set_hist_thresh_info.hist_12 = 320;
			set_hist_thresh_info.hist_34 = 480;
			set_hist_thresh_info.hist_45 = 640;
			break;
		case 2:
			set_hist_thresh_info.hist_01 = 800;
			set_hist_thresh_info.hist_12 = 1200;
			set_hist_thresh_info.hist_34 = 1600;
			set_hist_thresh_info.hist_45 = 3200;
			break;
		case 3:
			set_hist_thresh_info.hist_01 = 16;
			set_hist_thresh_info.hist_12 = 1952;
			set_hist_thresh_info.hist_34 = 2560;
			set_hist_thresh_info.hist_45 = 3040;
			break;
		default:
			set_hist_thresh_info.hist_01 = 16;
			set_hist_thresh_info.hist_12 = 80;
			set_hist_thresh_info.hist_34 = 320;
			set_hist_thresh_info.hist_45 = 1600;
			break;
		}

		ret = hb_isp_set_hist_thresh_info(pipe_id,
						  &set_hist_thresh_info);
		if (ret) {
			test_vio_err(
				"pipe_id(%d) dynamic %d set_hist_thresh_info ret = %d !\n",
				pipe_id, dynamic_num, ret);
		} else {
			memset(&get_hist_thresh_info, 0x0,
			       sizeof(isp_hist_thresh_info_t));
			ret = hb_isp_get_hist_thresh_info(
				pipe_id, &get_hist_thresh_info);
			if (ret) {
				test_vio_err(
					"pipe_id(%d) dynamic %d get_hist_thresh_info ret = %d !\n",
					pipe_id, dynamic_num, ret);
			} else {
				if (0u !=
				    memcmp((void *)&get_hist_thresh_info,
					   (void *)&set_hist_thresh_info,
					   sizeof(isp_hist_thresh_info_t))) {
					test_vio_err(
						"pipe_id(%d) dynamic %d hist_thresh_info inconformity ret = %d !\n",
						pipe_id, dynamic_num, ret);
				}
			}
			memset(&get_zone_info, 0x0, sizeof(isp_zone_info_t));
			ret = hb_isp_get_zone_info(pipe_id, ISP_AE_5BIN,
						   &get_zone_info);
			if (ret) {
				test_vio_err(
					"pipe_id(%d) dynamic %d get_zone_info ret = %d !\n",
					pipe_id, dynamic_num, ret);
			} else {
				if (get_zone_info.h != 15 ||
				    get_zone_info.v != 15) {
					test_vio_err(
						"pipe_id(%d) dynamic %d get_zone_info h=%d v=%d !\n",
						pipe_id, dynamic_num,
						get_zone_info.h,
						get_zone_info.v);
				}
			}
		}
	}

	return ret;
}