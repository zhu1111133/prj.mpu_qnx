// Copyright 2022, Inc.
// All rights reserved.

#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <pthread.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <sys/time.h>
#include <stdlib.h>
#include <getopt.h>
#include <pthread.h>
#include <stdlib.h>
#include <string.h>

#include "hb_api_isp.h"
#include "hb_comm_isp.h"
#include "common_utils.h"

#include "hb_vpm_data_info.h"
#include "hb_vin_data_info.h"
#include "hb_vio_interface.h"
#include "hb_vpm_interface.h"
#include "vpm_test.h"
#include "isp_test.h"

#include "cJSON.h"

#ifdef ENABLE_HBPLAYER
#include "hb_tool_server.h"
tool_event_t *isp_test_event;
#endif
#define vio_test_pr_fmt(fmt) "[VIO TEST UTIL ISP]:[%s][%d]" fmt, __func__, __LINE__

#define TAG "[ISPTest]"
#define HBPLAYER_TEST_CFG_PATH "/app/testcase/S09_VPS/testsuite/cfg/vio_tool_cfg/vio_tool_server_lite.json"

#define BIT(i) (1UL << (i))

isp_test_context_t g_isp_ctx[ISP_SOC_SLOTS_MAX];
uint32_t debug_info = 1;

static int cmp_ae_info(ae_info_t *info1, ae_info_t *info2)
{
	int ret = 0;
	if (info1->again != info2->again || info1->dgain != info2->dgain ||
	    info1->sys_exposure != info2->sys_exposure) {
		ret = -1;
	}
	return ret;
}

static int cmp_context_info(isp_context_t *context1, isp_context_t *context2, uint32_t pipe_id)
{
	int ret = 0;
	if (context1->crc16 != context2->crc16 || context1->frame_id != context2->frame_id ||
	    context1->len != context2->len) {
		ret = -1;
	}
	for (int i = 0; i < 200; i++) {
		if (*(((uint32_t *)context1->ptr) + i) != *(((uint32_t *)context2->ptr) + i)) {
			vio_gtest_dbg("pipe_id(%d) [%p]:%#x.\n", pipe_id, ((uint32_t *)context2->ptr) + i,
				      *(((uint32_t *)context2->ptr) + i));
			ret = -1;
			break;
		}
	}
	return ret;
}

static int cmp_ae_static_attr(isp_ae_statistics_attr_t *get_ae_statistics_attr,
			      isp_ae_statistics_attr_t *ae_statistics_attr)
{
	if (get_ae_statistics_attr->ae_roi.bits.roi_x1 != ae_statistics_attr->ae_roi.bits.roi_x1 ||
	    get_ae_statistics_attr->ae_roi.bits.roi_x2 != ae_statistics_attr->ae_roi.bits.roi_x2 ||
	    get_ae_statistics_attr->ae_roi.bits.roi_y1 != ae_statistics_attr->ae_roi.bits.roi_y1 ||
	    get_ae_statistics_attr->ae_roi.bits.roi_y2 != ae_statistics_attr->ae_roi.bits.roi_y2) {
		return -1;
	}
	return 0;
}

static int cmp_awb_static_attr(isp_awb_statistics_attr_t *get_awb_statistics_attr,
			       isp_awb_statistics_attr_t *awb_statistics_attr)
{
	if (get_awb_statistics_attr->awb_roi.bits.roi_x1 != awb_statistics_attr->awb_roi.bits.roi_x1 ||
	    get_awb_statistics_attr->awb_roi.bits.roi_x2 != awb_statistics_attr->awb_roi.bits.roi_x2 ||
	    get_awb_statistics_attr->awb_roi.bits.roi_y1 != awb_statistics_attr->awb_roi.bits.roi_y1 ||
	    get_awb_statistics_attr->awb_roi.bits.roi_y2 != awb_statistics_attr->awb_roi.bits.roi_y2) {
		return -1;
	}
	return 0;
}

void dbg_ae_info(uint32_t pipeline_id, ae_info_t *get_ae_info)
{
	vio_gtest_dbg("pipe_id(%d) ae_info.ae_exposure %d.\n", pipeline_id, get_ae_info->ae_exposure);
	vio_gtest_dbg("pipe_id(%d) ae_info.again %d.\n", pipeline_id, get_ae_info->again);
	vio_gtest_dbg("pipe_id(%d) ae_info.dgain %d.\n", pipeline_id, get_ae_info->dgain);
	vio_gtest_dbg("pipe_id(%d) ae_info.ispgain %d.\n", pipeline_id, get_ae_info->ispgain);
	vio_gtest_dbg("pipe_id(%d) ae_info.sys_exposure %d.\n", pipeline_id, get_ae_info->sys_exposure);
	vio_gtest_dbg("pipe_id(%d) ae_info.status_info_exp_log2 %d.\n", pipeline_id, get_ae_info->status_info_exp_log2);
	vio_gtest_dbg("pipe_id(%d) ae_info.cur_lux %d.\n", pipeline_id, get_ae_info->cur_lux);
}

void dbg_awb_info(uint32_t pipeline_id, awb_info_t *get_awb_info)
{
	vio_gtest_dbg("pipe_id(%d) awb_info.rgain = %d.\n", pipeline_id, get_awb_info->rgain);
	vio_gtest_dbg("pipe_id(%d) awb_info.bgain = %d.\n", pipeline_id, get_awb_info->bgain);
	vio_gtest_dbg("pipe_id(%d) awb_info.cct = %d.\n", pipeline_id, get_awb_info->cct);
}

void dbg_ae_stat(uint32_t pipeline_id, isp_statistics_t *ae_statistics)
{
	for (uint32_t i = 0; i < ae_statistics->len; i += 4) {
		vio_gtest_dbg("pipe_id(%d) AeStat get[%p]:%#x\n", pipeline_id,
			      (uint32_t *)((uint64_t)ae_statistics->data + i),
			      *(uint32_t *)((uint64_t)ae_statistics->data + i));
	}
}

void dbg_awb_stat(uint32_t pipeline_id, isp_statistics_t *awb_statistics)
{
	for (uint32_t i = 0; i < awb_statistics->len; i += 4) {
		vio_gtest_dbg("pipe_id(%d) AwbStat get[%p]:%#x\n", pipeline_id,
			      (uint32_t *)((uint64_t)awb_statistics->data + i),
			      *(uint32_t *)((uint64_t)awb_statistics->data + i));
	}
}

void dbg_context(uint32_t pipeline_id, isp_context_t *ptx)
{
	vio_gtest_dbg("pipe_id(%d) ptx.crc16: %d\n", pipeline_id, ptx->crc16);
	vio_gtest_dbg("pipe_id(%d) ptx.len: %d\n", pipeline_id, ptx->len);
	for (uint32_t i = 0; i < 200; i++) {
		vio_gtest_dbg("pipe_id(%d) [%p]:%#x.\n", pipeline_id, ((uint32_t *)ptx->ptr) + i,
			      *(((uint32_t *)ptx->ptr) + i));
	}
}

void dbg_buf_info(uint32_t pipeline_id, hb_vio_buffer_t *buf)
{
	vio_gtest_dbg("pipe_id(%d) buf.img_info.img_format = %d\n", pipeline_id, buf->img_info.img_format);
	vio_gtest_dbg("pipe_id(%d) buf.img_info.planeCount = %d\n", pipeline_id, buf->img_info.planeCount);
	for (uint32_t i = 0; i < buf->img_info.planeCount; i++) {
		vio_gtest_dbg("pipe_id(%d) img_addr.paddr[%d] = 0x%x\n", pipeline_id, i, buf->img_addr.paddr[i]);
		//vio_gtest_dbg("pipe_id(%d) img_addr.addr[%d] = 0x%x, value = %#x\n",
		//    pipeline_id, i, buf->img_addr.addr[i],
		//    *(uint64_t*)(buf->img_addr.addr[i]));
		vio_gtest_dbg("pipe_id(%d) img_addr.addr[%d] = 0x%x\n", pipeline_id, i, buf->img_addr.addr[i]);
		vio_gtest_dbg("pipe_id(%d) img_info.size[%d] = %d\n", pipeline_id, i, buf->img_info.size[i]);
	}
	vio_gtest_dbg("pipe_id(%d) buf.img_addr(width, height) = (%d, %d)\n", pipeline_id, buf->img_addr.width,
		      buf->img_addr.height);
	vio_gtest_dbg("pipe_id(%d) buf.img_addr.stride_size = %d\n", pipeline_id, buf->img_addr.stride_size);
	vio_gtest_dbg("pipe_id(%d) buf.img_info.frame_id = %d\n", pipeline_id, buf->img_info.frame_id);
	vio_gtest_dbg("pipe_id(%d) buf.img_info.pipeline_id = %d\n", pipeline_id, buf->img_info.pipeline_id);
	vio_gtest_dbg("pipe_id(%d) buf.img_info.buf_index = %d\n", pipeline_id, buf->img_info.buf_index);
	vio_gtest_dbg("pipe_id(%d) buf.img_info.time_stamp = 0x%lx\n", pipeline_id, buf->img_info.time_stamp);
}

int analysis_isp_json_file(const char *json_file, isp_test_context_t *isp_ctx, uint32_t pipelines)
{
	isp_ochn_attr_t ochn_attr;
	isp_module_ctrl_u module_ctrl;
	isp_cmd_api_t cmd_api;
	isp_ae_statistics_attr_t ae_statistics_attr;
	isp_awb_statistics_attr_t awb_statistics_attr;
	ae_info_t ae_info;
	awb_info_t awb_info;
	isp_reg_t isp_reg;
	isp_log_level_e log_level;
	uint32_t set_dir;

	FILE *fp = NULL;
	cJSON *json;
	char *out;
	char *json_str;
	int size;
	int i;
	char config_index[10];

	if (NULL != (fp = fopen(json_file, "r"))) {
		fseek(fp, 0, SEEK_END);
		size = ftell(fp);
		fseek(fp, 0, SEEK_SET);
		if (size == 0) {
			vio_gtest_dbg("isp_josn size(0) \n");
			return -1;
		}
		vio_gtest_dbg("isp_josn size = %d\n", size);
		json_str = (char *)malloc(1 * size);
		fread(json_str, size, 1, fp);
		// vio_gtest_dbg("json_str: \n %s \n", json_str);
	} else {
		vio_gtest_dbg("isp_cfg json_file is null.\n");
		return -1;
	}
	json = cJSON_Parse(json_str);
	//out = cJSON_Print(json);

	snprintf(config_index, sizeof(char) * 10, "%s_%d", "config", isp_cfg_index);

	cJSON *first_item = cJSON_GetObjectItem(json, config_index);
#if 0
	// set_module_level
	cJSON* sub_item = cJSON_GetObjectItem(first_item, "set_module_level");

	cJSON* item = cJSON_GetObjectItem(sub_item, "ae_stats_level");
	module_level.ae_stats_level = (isp_ae_stats_level_e)item->valueint;
	item = cJSON_GetObjectItem(sub_item, "awb_stats_level");
	module_level.awb_stats_level = (isp_awb_stats_level_e)item->valueint;
	item = cJSON_GetObjectItem(sub_item, "output_raw_level");
	module_level.output_raw_level = (isp_output_raw_level_e)item->valueint;
#endif
	//module_ctrl
	memset(&module_ctrl, 0x00, sizeof(isp_module_ctrl_u));
	cJSON *sub_item = cJSON_GetObjectItem(first_item, "module_ctrl");
	module_ctrl.u32Key = strtol(sub_item->valuestring, NULL, 16);

	//log_level
	sub_item = cJSON_GetObjectItem(first_item, "log_level");
	log_level = (isp_log_level_e)sub_item->valueint;

	// cmd_api
	sub_item = cJSON_GetObjectItem(first_item, "cmd_api");

	cJSON *item = cJSON_GetObjectItem(sub_item, "set_dir");
	set_dir = item->valueint;
	item = cJSON_GetObjectItem(sub_item, "cmd_type");
	cmd_api.cmd_type = (isp_cmd_type_e)item->valueint;
	item = cJSON_GetObjectItem(sub_item, "cmd");
	cmd_api.cmd = (isp_cmd_e)strtol(item->valuestring, NULL, 16);
	item = cJSON_GetObjectItem(sub_item, "set_value");
	cmd_api.set_value = strtol(item->valuestring, NULL, 16);

	//write_reg
	sub_item = cJSON_GetObjectItem(first_item, "write_reg");

	item = cJSON_GetObjectItem(sub_item, "addr");
	isp_reg.addr = strtol(item->valuestring, NULL, 16);
	item = cJSON_GetObjectItem(sub_item, "value");
	isp_reg.value = strtol(item->valuestring, NULL, 16);

	// set_ae_statistics_attr
	memset(&ae_statistics_attr, 0x00, sizeof(isp_ae_statistics_attr_t));
	sub_item = cJSON_GetObjectItem(first_item, "set_ae_statistics_attr");

	item = cJSON_GetObjectItem(sub_item, "roi");
	ae_statistics_attr.ae_roi.roi = item->valueint;

	cJSON *sun_item = cJSON_GetObjectItem(sub_item, "bits");

	item = cJSON_GetObjectItem(sun_item, "roi_x1");
	ae_statistics_attr.ae_roi.bits.roi_x1 = item->valueint;
	item = cJSON_GetObjectItem(sun_item, "roi_y1");
	ae_statistics_attr.ae_roi.bits.roi_y1 = item->valueint;
	item = cJSON_GetObjectItem(sun_item, "roi_x2");
	ae_statistics_attr.ae_roi.bits.roi_x2 = item->valueint;
	item = cJSON_GetObjectItem(sun_item, "roi_y2");
	ae_statistics_attr.ae_roi.bits.roi_y2 = item->valueint;

	item = cJSON_GetObjectItem(sub_item, "ae_compensation");
	ae_statistics_attr.ae_compensation = item->valueint;

	// set_awb_statistics_attr
	memset(&awb_statistics_attr, 0x00, sizeof(isp_awb_statistics_attr_t));
	sub_item = cJSON_GetObjectItem(first_item, "set_awb_statistics_attr");

	item = cJSON_GetObjectItem(sub_item, "roi");
	awb_statistics_attr.awb_roi.roi = item->valueint;

	sun_item = cJSON_GetObjectItem(sub_item, "bits");

	item = cJSON_GetObjectItem(sun_item, "roi_x1");
	awb_statistics_attr.awb_roi.bits.roi_x1 = item->valueint;
	item = cJSON_GetObjectItem(sun_item, "roi_y1");
	awb_statistics_attr.awb_roi.bits.roi_y1 = item->valueint;
	item = cJSON_GetObjectItem(sun_item, "roi_x2");
	awb_statistics_attr.awb_roi.bits.roi_x2 = item->valueint;
	item = cJSON_GetObjectItem(sun_item, "roi_y2");
	awb_statistics_attr.awb_roi.bits.roi_y2 = item->valueint;

	// set_ae_info
	memset(&ae_info, 0x00, sizeof(ae_info_t));
	sub_item = cJSON_GetObjectItem(first_item, "set_ae_info");

	item = cJSON_GetObjectItem(sub_item, "ae_exposure");
	ae_info.ae_exposure = item->valueint;
	item = cJSON_GetObjectItem(sub_item, "again");
	ae_info.again = item->valueint;
	item = cJSON_GetObjectItem(sub_item, "dgain");
	ae_info.dgain = item->valueint;
	item = cJSON_GetObjectItem(sub_item, "ispgain");
	ae_info.ispgain = item->valueint;
	item = cJSON_GetObjectItem(sub_item, "sys_exposure");
	ae_info.sys_exposure = item->valueint;
	item = cJSON_GetObjectItem(sub_item, "status_info_exp_log2");
	ae_info.status_info_exp_log2 = item->valueint;
	item = cJSON_GetObjectItem(sub_item, "cur_lux");
	ae_info.cur_lux = item->valueint;

	// set_awb_info
	memset(&awb_info, 0x00, sizeof(awb_info_t));
	sub_item = cJSON_GetObjectItem(first_item, "set_awb_info");

	item = cJSON_GetObjectItem(sub_item, "rgain");
	awb_info.rgain = item->valueint;
	item = cJSON_GetObjectItem(sub_item, "bgain");
	awb_info.bgain = item->valueint;
	item = cJSON_GetObjectItem(sub_item, "cct");
	awb_info.cct = item->valueint;

	//set_context
	sub_item = cJSON_GetObjectItem(first_item, "set_context");
	item = cJSON_GetObjectItem(sub_item, "ptr_val");
	uint32_t ptr_val = strtol(item->valuestring, NULL, 16);

	vio_gtest_dbg("-----------------------------------\n");
	vio_gtest_dbg("module_ctrl.u32Key: %#x\n", module_ctrl.u32Key);
	vio_gtest_dbg("log_level: %d\n", log_level);
	vio_gtest_dbg("set_dir: %d\n", set_dir);
	vio_gtest_dbg("cmd_api.cmd_type: %d\n", cmd_api.cmd_type);
	vio_gtest_dbg("cmd_api.cmd: 0x%08X\n", cmd_api.cmd);
	vio_gtest_dbg("cmd_api.set_value: %#x\n", cmd_api.set_value);
	vio_gtest_dbg("isp_reg.value %#x\n", isp_reg.value);
	vio_gtest_dbg("isp_reg.addr %#x\n", isp_reg.addr);
	vio_gtest_dbg("ae_statistics_attr.roi: %d\n", ae_statistics_attr.ae_roi.roi);
	vio_gtest_dbg("ae_statistics_attr.bits.roi_x1: %d\n", ae_statistics_attr.ae_roi.bits.roi_x1);
	vio_gtest_dbg("ae_statistics_attr.bits.roi_x2: %d\n", ae_statistics_attr.ae_roi.bits.roi_x2);
	vio_gtest_dbg("ae_statistics_attr.bits.roi_y1: %d\n", ae_statistics_attr.ae_roi.bits.roi_y1);
	vio_gtest_dbg("ae_statistics_attr.bits.roi_y2: %d\n", ae_statistics_attr.ae_roi.bits.roi_y2);
	vio_gtest_dbg("ae_statistics_attr.ae_compensation: %d\n", ae_statistics_attr.ae_compensation);
	vio_gtest_dbg("awb_statistics_attr.roi: %d\n", awb_statistics_attr.awb_roi.roi);
	vio_gtest_dbg("awb_statistics_attr.bits.roi_x1: %d\n", awb_statistics_attr.awb_roi.bits.roi_x1);
	vio_gtest_dbg("awb_statistics_attr.bits.roi_x2: %d\n", awb_statistics_attr.awb_roi.bits.roi_x2);
	vio_gtest_dbg("awb_statistics_attr.bits.roi_y1: %d\n", awb_statistics_attr.awb_roi.bits.roi_y1);
	vio_gtest_dbg("awb_statistics_attr.bits.roi_y2: %d\n", awb_statistics_attr.awb_roi.bits.roi_y2);
	vio_gtest_dbg("ae_info.ae_exposure: %d\n", ae_info.ae_exposure);
	vio_gtest_dbg("ae_info.again: %d\n", ae_info.again);
	vio_gtest_dbg("ae_info.dgain: %d\n", ae_info.dgain);
	vio_gtest_dbg("ae_info.ispgain: %d\n", ae_info.ispgain);
	vio_gtest_dbg("ae_info.sys_exposure: %d\n", ae_info.sys_exposure);
	vio_gtest_dbg("ae_info.status_info_exp_log2: %d\n", ae_info.status_info_exp_log2);
	vio_gtest_dbg("ae_info.cur_lux: %d\n", ae_info.cur_lux);
	vio_gtest_dbg("awb_info.rgain: %d\n", awb_info.rgain);
	vio_gtest_dbg("awb_info.bgain: %d\n", awb_info.bgain);
	vio_gtest_dbg("awb_info.cct: %d\n", awb_info.cct);
	vio_gtest_dbg("ptr_val: %#x\n", ptr_val);

	for (i = 0; i < ISP_SOC_SLOTS_MAX; i++) {
		if (pipelines & BIT(i)) {
			memset(&isp_ctx[i], 0x00, sizeof(isp_test_context_t));
			isp_ctx[i].unModCtrl = module_ctrl;
			isp_ctx[i].log_level = log_level;
			isp_ctx[i].set_dir = set_dir;
			memcpy(&isp_ctx[i].cmd_api, &cmd_api, sizeof(isp_cmd_api_t));
			memcpy(&isp_ctx[i].isp_reg, &isp_reg, sizeof(isp_reg_t));
			memcpy(&isp_ctx[i].ae_statistics_attr, &ae_statistics_attr, sizeof(isp_ae_statistics_attr_t));
			memcpy(&isp_ctx[i].awb_statistics_attr, &awb_statistics_attr,
			       sizeof(isp_awb_statistics_attr_t));
			memcpy(&isp_ctx[i].ae_info, &ae_info, sizeof(ae_info_t));
			memcpy(&isp_ctx[i].awb_info, &awb_info, sizeof(awb_info_t));
			isp_ctx[i].ptr_val = ptr_val;
		}
	}
	if (fp) {
		free(json_str);
		vio_gtest_dbg("isp_cfg json_str free.\n");
		//free(out);
		//vio_gtest_dbg("isp_cfg out free.\n");
		fclose(fp);
	}
	if (json)
		cJSON_Delete(json);
	vio_gtest_dbg("---------------isp_cfg done--------------------\n");
	return 0;
}

// Dynamic configuration of related parameters
int32_t dynamic_config_param(uint32_t pipeline_id, uint32_t dynamic_num, uint32_t dynamic_param)
{
	isp_test_context_t *isp_ctx = &g_isp_ctx[pipeline_id];
	isp_attr_t *isp_attr = &isp_ctx->isp_attr;
	isp_ae_statistics_attr_t *ae_statistics_attr = &isp_ctx->ae_statistics_attr;
	isp_awb_statistics_attr_t *awb_statistics_attr = &isp_ctx->awb_statistics_attr;
	awb_info_t *awb_info = &isp_ctx->awb_info;
	ae_info_t *ae_info = &isp_ctx->ae_info;
	isp_reg_t *isp_reg = &isp_ctx->isp_reg;
	uint32_t time_out = 3000;
	int i;
	int ret = 0;
	int err = 0;

	vio_gtest_dbg("-----------------------------------------err%d\n", err);
	// set_module_control
	if (dynamic_param & DYNAMIC_SET_MODULE_CTRL) {
		isp_module_ctrl_u get_unModCtrl;
		uint32_t u32Key = dynamic_num % 32;
		isp_ctx->unModCtrl.u32Key = 1 << u32Key;
		vio_gtest_dbg("pipe_id(%d) dynamic %d control u32Key %#x\n", pipeline_id, dynamic_num,
			      isp_ctx->unModCtrl.u32Key);
		ret = hb_isp_set_module_control(pipeline_id, &isp_ctx->unModCtrl);
		if (ret) {
			err |= DYNAMIC_SET_MODULE_CTRL;
			printf("pipe_id(%d) dynamic %d set_module_control failed ret = %d !\n", pipeline_id,
			       dynamic_num, ret);
		}
		memset(&get_unModCtrl, 0x00, sizeof(isp_module_ctrl_u));
		ret = hb_isp_get_module_control(pipeline_id, &get_unModCtrl);
		if (ret) {
			printf("pipe_id(%d) dynamic %d get_module_control failed ret = %d !\n", pipeline_id,
			       dynamic_num, ret);
		} else {
			if (0u != memcmp(&get_unModCtrl, &isp_ctx->unModCtrl, sizeof(isp_module_ctrl_u))) {
				vio_gtest_dbg("pipe_id(%d) dynamic %d get_module_control failed !\n", pipeline_id,
					      dynamic_num);
			}
		}
	}
	// bypass all submodules
	if (dynamic_param & DYNAMIC_SET_MODULE_CTRL_ALL) {
		isp_ctx->unModCtrl.u32Key = 0xffffffff;
		vio_gtest_dbg("pipe_id(%d) dynamic %d control u32Key %#x\n", pipeline_id, dynamic_num,
			      isp_ctx->unModCtrl.u32Key);
		ret = hb_isp_set_module_control(pipeline_id, &isp_ctx->unModCtrl);
		if (ret) {
			err |= DYNAMIC_SET_MODULE_CTRL_ALL;
			printf("pipe_id(%d) dynamic %d set_module_control failed ret = %d !\n", pipeline_id,
			       dynamic_num, ret);
		}
	}
	// pause_algo
	if (dynamic_param & DYNAMIC_RUN_ALGO) {
		if (dynamic_num % 2) {
			ret = hb_isp_pause_algo(pipeline_id);
			if (ret) {
				err |= DYNAMIC_RUN_ALGO;
				printf("pipe_id(%d) dynamic %d pause_algo failed ret = %d !\n", pipeline_id,
				       dynamic_num, ret);
			}
			vio_gtest_dbg("pipe_id(%d) dynamic %d pause_algo awb_info rgain %d, bgain %d\n", pipeline_id,
				      dynamic_num, isp_ctx->awb_info.rgain, isp_ctx->awb_info.bgain);
			ret = hb_isp_set_awb_info(pipeline_id, &isp_ctx->awb_info);
			if (ret) {
				err |= DYNAMIC_RUN_ALGO;
				printf("pipe_id(%d) dynamic %d pause_algo -- set_awb failed ret = %d !\n", pipeline_id,
				       dynamic_num, ret);
			}
		} else {
			ret = hb_isp_run_algo(pipeline_id);
			if (ret) {
				err |= DYNAMIC_RUN_ALGO;
				printf("pipe_id(%d) dynamic %d run_algo failed ret = %d !\n", pipeline_id, dynamic_num,
				       ret);
			}
			ret = hb_isp_set_awb_info(pipeline_id, &isp_ctx->awb_info);
			if (!ret) {
				err |= DYNAMIC_RUN_ALGO;
				printf("pipe_id(%d) dynamic %d run_algo -- set_awb failed ret = %d !\n", pipeline_id,
				       dynamic_num, ret);
				ret = -1;
			} else {
				ret = 0;
			}
		}
	}

	// set_ae_statistics_attr
	if (dynamic_param & DYNAMIC_SET_AE_STATISTICS_ATTR) {
		uint32_t num = dynamic_num % 6;
		switch (num) {
		case 1:
			ae_statistics_attr->ae_roi.bits.roi_x1 = 0;
			ae_statistics_attr->ae_roi.bits.roi_y1 = 0;
			ae_statistics_attr->ae_roi.bits.roi_x2 = 128;
			ae_statistics_attr->ae_roi.bits.roi_y2 = 128;
			ae_statistics_attr->ae_compensation = 30;
			break;
		case 2:
			ae_statistics_attr->ae_roi.bits.roi_x1 = 100;
			ae_statistics_attr->ae_roi.bits.roi_y1 = 0;
			ae_statistics_attr->ae_roi.bits.roi_x2 = 128;
			ae_statistics_attr->ae_roi.bits.roi_y2 = 128;
			ae_statistics_attr->ae_compensation = 0;
			break;
		case 3:
			ae_statistics_attr->ae_roi.bits.roi_x1 = 0;
			ae_statistics_attr->ae_roi.bits.roi_y1 = 100;
			ae_statistics_attr->ae_roi.bits.roi_x2 = 128;
			ae_statistics_attr->ae_roi.bits.roi_y2 = 128;
			ae_statistics_attr->ae_compensation = 255;
			break;
		case 4:
			ae_statistics_attr->ae_roi.bits.roi_x1 = 100;
			ae_statistics_attr->ae_roi.bits.roi_y1 = 100;
			ae_statistics_attr->ae_roi.bits.roi_x2 = 128;
			ae_statistics_attr->ae_roi.bits.roi_y2 = 128;
			ae_statistics_attr->ae_compensation = 128;
			break;
		case 5:
			ae_statistics_attr->ae_roi.bits.roi_x1 = 60;
			ae_statistics_attr->ae_roi.bits.roi_y1 = 60;
			ae_statistics_attr->ae_roi.bits.roi_x2 = 128;
			ae_statistics_attr->ae_roi.bits.roi_y2 = 128;
			ae_statistics_attr->ae_compensation = 152;
			break;
		default:
			ae_statistics_attr->ae_roi.bits.roi_x1 = 0;
			ae_statistics_attr->ae_roi.bits.roi_y1 = 0;
			ae_statistics_attr->ae_roi.bits.roi_x2 = 255;
			ae_statistics_attr->ae_roi.bits.roi_y2 = 255;
			ae_statistics_attr->ae_compensation = 0;
			break;
		}
		vio_gtest_dbg("pipe_id(%d) dynamic %d ae_stat_attr rx1(%d) ry1(%d) rx2(%d) ry2(%d)\n", pipeline_id,
			      dynamic_num, ae_statistics_attr->ae_roi.bits.roi_x1,
			      ae_statistics_attr->ae_roi.bits.roi_y1, ae_statistics_attr->ae_roi.bits.roi_x2,
			      ae_statistics_attr->ae_roi.bits.roi_y2);
		ret = hb_isp_set_ae_statistics_attr(pipeline_id, ae_statistics_attr);
		if (ret) {
			err |= DYNAMIC_SET_AE_STATISTICS_ATTR;
			printf("pipe_id(%d) dynamic %d set_ae_statistics_attr failed ret = %d !\n", pipeline_id,
			       dynamic_num, ret);
		}
		isp_ae_statistics_attr_t get_ae_statistics_attr;
		memset(&get_ae_statistics_attr, 0x00, sizeof(isp_ae_statistics_attr_t));
		ret = hb_isp_get_ae_statistics_attr(pipeline_id, &get_ae_statistics_attr);
		if (ret) {
			err |= DYNAMIC_SET_AE_STATISTICS_ATTR;
			printf("pipe_id(%d) dynamic %d get_ae_statistics_attr failed ret = %d !\n", pipeline_id,
			       dynamic_num, ret);
		} else {
			if (cmp_ae_static_attr(&get_ae_statistics_attr, ae_statistics_attr)) {
				err |= DYNAMIC_SET_AE_STATISTICS_ATTR;
				printf("failed pipe_id(%d) dynamic %d ae_statistics_attr invalid.\n", pipeline_id,
				       dynamic_num);
				printf("pipe_id(%d) dynamic %d get_ae_statistics_attr rx1(%d) ry1(%d) rx2(%d) ry2(%d)\n",
				       pipeline_id, dynamic_num, get_ae_statistics_attr.ae_roi.bits.roi_x1,
				       get_ae_statistics_attr.ae_roi.bits.roi_y1,
				       get_ae_statistics_attr.ae_roi.bits.roi_x2,
				       get_ae_statistics_attr.ae_roi.bits.roi_y2);
			}
		}
		isp_statistics_t get_ae_statistics;
		memset(&get_ae_statistics, 0x00, sizeof(isp_statistics_t));
		ret = hb_isp_get_ae_statistics(pipeline_id, &get_ae_statistics, time_out);
		if (ret) {
			err |= DYNAMIC_SET_AE_STATISTICS_ATTR;
			printf("pipe_id(%d) dynamic_num %d get_ae_statistics failed ret = %d !\n", pipeline_id,
			       dynamic_num, ret);
		}
		if (debug_info) {
			dbg_ae_stat(pipeline_id, &get_ae_statistics);
		}
		vio_gtest_dbg("pipe_id(%d) dynamic_num %d get_ae_statistics.frame_id = %d\n", pipeline_id, dynamic_num,
			      get_ae_statistics.frame_id);
		vio_gtest_dbg("pipe_id(%d) dynamic_num %d get_ae_statistics.timestamp = 0x%lx\n", pipeline_id,
			      dynamic_num, get_ae_statistics.timestamp);
		ret = hb_isp_release_ae_statistics(pipeline_id, &get_ae_statistics);
		if (ret)
			printf("pipe_id(%d) dynamic_num %d release_ae_statistics failed ret = %d !\n", pipeline_id,
			       dynamic_num, ret);
	}
	// set_awb_statistics_attr
	if (dynamic_param & DYNAMIC_SET_AWB_STATISTICS_ATTR) {
		uint32_t num = dynamic_num % 6;
		switch (num) {
		case 1:
			awb_statistics_attr->awb_roi.bits.roi_x1 = 1;
			awb_statistics_attr->awb_roi.bits.roi_y1 = 1;
			awb_statistics_attr->awb_roi.bits.roi_x2 = 128;
			awb_statistics_attr->awb_roi.bits.roi_y2 = 128;
			break;
		case 2:
			awb_statistics_attr->awb_roi.bits.roi_x1 = 100;
			awb_statistics_attr->awb_roi.bits.roi_y1 = 1;
			awb_statistics_attr->awb_roi.bits.roi_x2 = 128;
			awb_statistics_attr->awb_roi.bits.roi_y2 = 128;
			break;
		case 3:
			awb_statistics_attr->awb_roi.bits.roi_x1 = 1;
			awb_statistics_attr->awb_roi.bits.roi_y1 = 100;
			awb_statistics_attr->awb_roi.bits.roi_x2 = 128;
			awb_statistics_attr->awb_roi.bits.roi_y2 = 128;
			break;
		case 4:
			awb_statistics_attr->awb_roi.bits.roi_x1 = 100;
			awb_statistics_attr->awb_roi.bits.roi_y1 = 100;
			awb_statistics_attr->awb_roi.bits.roi_x2 = 128;
			awb_statistics_attr->awb_roi.bits.roi_y2 = 128;
			break;
		case 5:
			awb_statistics_attr->awb_roi.bits.roi_x1 = 60;
			awb_statistics_attr->awb_roi.bits.roi_y1 = 60;
			awb_statistics_attr->awb_roi.bits.roi_x2 = 128;
			awb_statistics_attr->awb_roi.bits.roi_y2 = 128;
			break;
		default:
			awb_statistics_attr->awb_roi.bits.roi_x1 = 60;
			awb_statistics_attr->awb_roi.bits.roi_y1 = 60;
			awb_statistics_attr->awb_roi.bits.roi_x2 = 128;
			awb_statistics_attr->awb_roi.bits.roi_y2 = 128;
			break;
		}
		vio_gtest_dbg("pipe_id(%d) dynamic %d awb_stat_attr rx1(%d) ry1(%d) rx2(%d) ry2(%d)\n", pipeline_id,
			      dynamic_num, awb_statistics_attr->awb_roi.bits.roi_x1,
			      awb_statistics_attr->awb_roi.bits.roi_y1, awb_statistics_attr->awb_roi.bits.roi_x2,
			      awb_statistics_attr->awb_roi.bits.roi_y2);
		ret = hb_isp_set_awb_statistics_attr(pipeline_id, awb_statistics_attr);
		if (ret) {
			err |= DYNAMIC_SET_AWB_STATISTICS_ATTR;
			printf("pipe_id(%d) dynamic %d set_awb_statistics_attr failed ret = %d !\n", pipeline_id,
			       dynamic_num, ret);
		}
		isp_awb_statistics_attr_t get_awb_statistics_attr;
		memset(&get_awb_statistics_attr, 0x00, sizeof(isp_awb_statistics_attr_t));
		ret = hb_isp_get_awb_statistics_attr(pipeline_id, &get_awb_statistics_attr);
		if (ret) {
			err |= DYNAMIC_SET_AWB_STATISTICS_ATTR;
			printf("pipe_id(%d) dynamic %d get_awb_statistics_attr failed ret = %d !\n", pipeline_id,
			       dynamic_num, ret);
		} else {
			if (cmp_awb_static_attr(&get_awb_statistics_attr, awb_statistics_attr)) {
				err |= DYNAMIC_SET_AWB_STATISTICS_ATTR;
				printf("pipe_id(%d) dynamic %d get_awb_statistics_attr failed !\n", pipeline_id,
				       dynamic_num);
				printf("pipe_id(%d) dynamic %d get_awb_statistics_attr rx1(%d) ry1(%d) rx2(%d) ry2(%d)\n",
				       pipeline_id, dynamic_num, get_awb_statistics_attr.awb_roi.bits.roi_x1,
				       get_awb_statistics_attr.awb_roi.bits.roi_y1,
				       get_awb_statistics_attr.awb_roi.bits.roi_x2,
				       get_awb_statistics_attr.awb_roi.bits.roi_y2);
			}
		}
		isp_statistics_t get_awb_statistics;
		memset(&get_awb_statistics, 0x00, sizeof(isp_statistics_t));
		ret = hb_isp_get_awb_statistics(pipeline_id, &get_awb_statistics, time_out);
		if (ret) {
			err |= DYNAMIC_SET_AWB_STATISTICS_ATTR;
			printf("pipe_id(%d) dynamic %d hb_isp_get_awb_statistics failed ret = %d !\n", pipeline_id,
			       dynamic_num, ret);
		}
		if (debug_info) {
			dbg_awb_stat(pipeline_id, &get_awb_statistics);
		}
		vio_gtest_dbg("pipe_id(%d) dynamic %d get_awb_statistics.frame_id = %d\n", pipeline_id, dynamic_num,
			      get_awb_statistics.frame_id);
		vio_gtest_dbg("pipe_id(%d) dynamic %d get_awb_statistics.timestamp = 0x%lx\n", pipeline_id, dynamic_num,
			      get_awb_statistics.timestamp);
		ret = hb_isp_release_awb_statistics(pipeline_id, &get_awb_statistics);
		if (ret)
			printf("pipe_id(%d) dynamic %d release_awb_statistics failed ret = %d !\n", pipeline_id,
			       dynamic_num, ret);
	}
	// set_awb_info
	if (dynamic_param & DYNAMIC_SET_AWB_INFO) {
		uint32_t gain = dynamic_num % 65536;
		awb_info->rgain = gain;
		awb_info->bgain = gain;
		awb_info->cct = gain;
		ret = hb_isp_pause_algo(pipeline_id);
		if (ret) {
			printf("pipe_id(%d) dynamic %d set_awb_info pause_algo failed ret = %d !\n", pipeline_id,
			       dynamic_num, ret);
		}
		vio_gtest_dbg("pipe_id(%d) dynamic %d awb_info rgain %d, bgain %d\n", pipeline_id, dynamic_num,
			      awb_info->rgain, awb_info->bgain);
		ret = hb_isp_set_awb_info(pipeline_id, awb_info);
		if (ret) {
			err |= DYNAMIC_SET_AWB_INFO;
			printf("pip_id %d dynamic %d set_awb_info failed ret = %d !\n", pipeline_id, dynamic_num, ret);
		}
		awb_info_t get_awb_info;
		memset(&get_awb_info, 0x00, sizeof(awb_info_t));
		ret = hb_isp_get_awb_info(pipeline_id, &get_awb_info);
		if (ret) {
			err |= DYNAMIC_SET_AWB_INFO;
			printf("pipe_id(%d) dynamic %d get_awb_info failed ret = %d !\n", pipeline_id, dynamic_num,
			       ret);
		}
		if (0u != memcmp(awb_info, &get_awb_info, sizeof(awb_info_t))) {
			err |= DYNAMIC_SET_AWB_INFO;
			printf("failed pipe_id(%d) dynamic %d awb_info invalid .\n", pipeline_id, dynamic_num);
			dbg_awb_info(pipeline_id, &get_awb_info);
		}
	}
	// set_ae_info
	if (dynamic_param & DYNAMIC_SET_AE_INFO) {
		uint32_t gain = dynamic_num % 256;
		uint32_t exposure = dynamic_num % 65536;
		ae_info->ae_exposure = exposure;
		ae_info->again = gain;
		ae_info->dgain = gain;
		ae_info->ispgain = gain;
		ae_info->sys_exposure = exposure;
		ret = hb_isp_pause_algo(pipeline_id);
		if (ret) {
			err |= DYNAMIC_SET_AE_INFO;
			printf("pipe_id(%d) dynamic %d set_ae_info pause_algo failed ret = %d !\n", pipeline_id,
			       dynamic_num, ret);
		}
		vio_gtest_dbg("pipe_id(%d) dynamic %d ae_info again %d, dgain %d, ispgain %d ae_exposure %d\n",
			      pipeline_id, dynamic_num, ae_info->again, ae_info->dgain, ae_info->ispgain,
			      ae_info->ae_exposure);
		ret = hb_isp_set_ae_info(pipeline_id, ae_info);
		if (ret) {
			err |= DYNAMIC_SET_AE_INFO;
			printf("pipe_id(%d) dynamic %d set_ae_info failed ret %d\n", pipeline_id, dynamic_num, ret);
		}
		ae_info_t get_ae_info;
		memset(&get_ae_info, 0x00, sizeof(ae_info_t));
		ret = hb_isp_get_ae_info(pipeline_id, &get_ae_info);
		if (ret) {
			err |= DYNAMIC_SET_AE_INFO;
			printf("pipe_id(%d) dynamic %d get_ae_info failed ret = %d !\n", pipeline_id, dynamic_num, ret);
		}
		ret = cmp_ae_info(&get_ae_info, ae_info);
		if (ret) {
			err |= DYNAMIC_SET_AE_INFO;
			printf("failed pipe_id(%d) dynamic %d ae_info invalid .\n", pipeline_id, dynamic_num);
			dbg_ae_info(pipeline_id, &get_ae_info);
		}
	}
#if 0
	// write_reg unuse
	if (dynamic_param & DYNAMIC_WRITE_REG) {
		switch (dynamic_num) {
			case 1:
				isp_reg->addr = 0x404;
				isp_reg->value = 0xc8;
				break;
			case 2:
				isp_reg->addr = 0x408;
				isp_reg->value = 0x01;
				break;
			case 3:
				isp_reg->addr = 0x408;
				isp_reg->value = 0x3FE6;
				break;
			case 4:
				isp_reg->addr = 0x40c;
				isp_reg->value = 0xffffffff;
				break;
			case 5:
				isp_reg->addr = 0x40c;
				isp_reg->value = 0x3FE6;
				break;
			default:
				isp_reg->addr = 0x410;
				isp_reg->value = 0x3FE6;
				break;
		}
		if (isp_ctx->isp_attr.channel.hw_id == 0) {
			isp_reg->addr += 0x470c0000;
		} else {
			isp_reg->addr += 0x47110000;
		}
		vio_gtest_dbg("pipe_id(%d) dynamic %d addr %#x, value %#x\n",
				pipeline_id, dynamic_num, isp_reg->addr, isp_reg->value);
		ret = hb_isp_write_reg(pipeline_id, isp_reg);
		if (ret) {
			vio_gtest_dbg("pipe_id(%d) dynamic %d write_reg failed ret = %d !\n",
					pipeline_id, dynamic_num, ret);
		}
		isp_reg_t get_isp_reg;
		memset(&get_isp_reg, 0x00, sizeof(isp_reg_t));
		get_isp_reg.addr = isp_reg->addr;
		ret = hb_isp_read_reg(pipeline_id, &get_isp_reg);
		if (ret) {
			vio_gtest_dbg("pipe_id(%d) dynamic %d read_reg failed ret = %d !\n",
					pipeline_id, dynamic_num, ret);
		}
		if (0u != memcmp(&get_isp_reg, isp_reg, sizeof(isp_reg_t))) {
			vio_gtest_dbg("failed pipe_id(%d) dynamic %d read_reg invalid.\n", pipeline_id, dynamic_num);
			vio_gtest_dbg("pipe_id(%d) dynamic %d addr %#x: [%#x]\n",
			pipeline_id, dynamic_num, get_isp_reg.addr, get_isp_reg.value);
		}
	}
#endif
	// set_context
	if (dynamic_param & DYNAMIC_SET_CONTEXT) {
		uint32_t ptr_val;
		isp_context_t get_ptx_b;
		uint32_t num = dynamic_num % 5;
		switch (dynamic_num) {
		case 1:
			ptr_val = 0xFFFFF80;
			break;
		case 2:
			ptr_val = 0x1FFFFF;
			break;
		case 3:
			ptr_val = 0x0;
			break;
		case 4:
			ptr_val = 0x1E1E1;
			break;
		default:
			ptr_val = 0x78787;
			break;
		}
		vio_gtest_dbg("pipe_id(%d) dynamic %d context +ptr_val %#x\n", pipeline_id, dynamic_num, ptr_val);
		isp_ctx->ptx.ptr = malloc(LEN_ADDR_ISP);
		get_ptx_b.ptr = malloc(LEN_ADDR_ISP);
		ret = hb_isp_get_context(pipeline_id, &isp_ctx->ptx);
		if (ret) {
			err |= DYNAMIC_SET_CONTEXT;
			printf("pipe_id(%d) dynamic %d hb_isp_get_context --0 failed ret = %d !\n", pipeline_id,
			       dynamic_num, ret);
		}
		memcpy(get_ptx_b.ptr, isp_ctx->ptx.ptr, LEN_ADDR_ISP);
		if (debug_info) {
			dbg_context(pipeline_id, &isp_ctx->ptx);
		}
		for (int i = 0; i < 200; i++) {
			*(((uint32_t *)isp_ctx->ptx.ptr) + i) += ptr_val;
		}
		ret = hb_isp_set_context(pipeline_id, &isp_ctx->ptx);
		if (ptr_val > 0) {
			if (!ret) {
				err |= DYNAMIC_SET_CONTEXT;
				printf("pipe_id(%d) dynamic %d set_context failed ret = %d !\n", pipeline_id,
				       dynamic_num, ret);
				ret = -1;
			} else {
				ret = 0;
			}
		} else {
			if (ret) {
				err |= DYNAMIC_SET_CONTEXT;
				printf("pipe_id(%d) dynamic %d set_context failed ret = %d !\n", pipeline_id,
				       dynamic_num, ret);
			}
		}

		isp_context_t get_ptx;
		get_ptx.ptr = malloc(LEN_ADDR_ISP);
		memset(get_ptx.ptr, 0x00, LEN_ADDR_ISP);
		ret = hb_isp_get_context(pipeline_id, &get_ptx);
		if (ret) {
			err |= DYNAMIC_SET_CONTEXT;
			printf("pipe_id(%d) dynamic %d get_context failed ret = %d !\n", pipeline_id, dynamic_num, ret);
		}
		//ret = cmp_context_info(&get_ptx, &get_ptx_b, pipeline_id);
		//if (ret) {
		//    vio_gtest_dbg("pipe_id(%d) dynamic %d cmp_context failed ret = %d !\n",
		//        pipeline_id, dynamic_num, ret);
		//    vio_gtest_dbg("pipe_id(%d) dynamic %d get_ptx.frame_id: %d\n",
		//        pipeline_id, dynamic_num, get_ptx.frame_id);
		//    vio_gtest_dbg("pipe_id(%d) dynamic %lu get_ptx.timestamp: 0x%lx\n",
		//        pipeline_id, dynamic_num, get_ptx.timestamp);
		//    dbg_context(pipeline_id, &get_ptx);
		//}
		free(get_ptx.ptr);
		free(isp_ctx->ptx.ptr);
		free(get_ptx_b.ptr);
		vio_gtest_dbg("pipe_id(%d) dynamic %d free ptx.ptr.\n", pipeline_id, dynamic_num);
	}
	vio_gtest_dbg("-----------------------------------------err %d \n", err);
	return err;
}

// Static configuration parameters
int32_t static_config_param(uint32_t pipeline_id, uint32_t static_param)
{
	uint32_t time_out = 3000;
	int i;
	int ret = -1;
	char get_isp_ver[100] = { 0 };
	char get_algo_ver[100] = { 0 };
	char get_calib_ver[100] = { 0 };
	int32_t err = 0;

	isp_test_context_t *isp_ctx = &g_isp_ctx[pipeline_id];

	// get_version
	ret = hb_isp_get_version(pipeline_id, get_isp_ver, get_algo_ver, get_calib_ver);
	if (ret) {
		printf("pipe_id(%d) get_version failed ret = %d !\n", pipeline_id, ret);
	} else {
		vio_gtest_dbg("pipe_id(%d) get_isp_ver: %s\n", pipeline_id, get_isp_ver);
		vio_gtest_dbg("pipe_id(%d) get_algo_ver: %s\n", pipeline_id, get_algo_ver);
		vio_gtest_dbg("pipe_id(%d) get_calib_ver: %s\n", pipeline_id, get_calib_ver);
	}

	//set_module_control
	if (static_param & STATIC_SET_MODULE_CONTROL) {
		isp_module_ctrl_u get_module_ctrl_u;
		ret = hb_isp_set_module_control(pipeline_id, &isp_ctx->unModCtrl);
		if (ret) {
			printf("pipe_id(%d) set_module_control failed ret = %d !\n", pipeline_id, ret);
			err |= STATIC_SET_MODULE_CONTROL;
		} else {
			memset(&get_module_ctrl_u, 0x00, sizeof(isp_module_ctrl_u));
			ret = hb_isp_get_module_control(pipeline_id, &get_module_ctrl_u);
			if (get_module_ctrl_u.u32Key != isp_ctx->unModCtrl.u32Key) {
				printf("failed pipe_id(%d) module_control_u invalid.\n", pipeline_id);
			} else {
				vio_gtest_dbg("pipe_id(%d) set_module_control ret 0\n", pipeline_id);
			}
		}
	}

	// set_log_level
	if (static_param & STATIC_SET_LOG_LEVEL) {
		isp_log_level_e log_level;
		ret = hb_isp_set_log_level(pipeline_id, &isp_ctx->log_level);
		if (ret) {
			printf("pipe_id(%d) set_log_level failed ret = %d !\n", pipeline_id, ret);
			err |= STATIC_SET_LOG_LEVEL;
		} else {
			ret = hb_isp_get_log_level(pipeline_id, &log_level);
			if (log_level != isp_ctx->log_level) {
				printf("failed pipe_id(%d) log_level invalid.\n", pipeline_id);
			} else {
				vio_gtest_dbg("pipe_id(%d) log_level ret 0\n", pipeline_id);
			}
		}
	}

	// write_reg
	if (static_param & STATIC_WRITE_REGISTER) {
		isp_reg_t get_isp_reg;
		if (isp_ctx->isp_attr.channel.hw_id == 0) {
			isp_ctx->isp_reg.addr += 0x470c0000;
		} else {
			isp_ctx->isp_reg.addr += 0x47110000;
		}
		ret = hb_isp_write_reg(pipeline_id, &isp_ctx->isp_reg);
		if (ret) {
			printf("pipe_id(%d) write_reg failed ret = %d !\n", pipeline_id, ret);
			err |= STATIC_WRITE_REGISTER;
		}
		memset(&get_isp_reg, 0x00, sizeof(isp_reg_t));
		get_isp_reg.addr = isp_ctx->isp_reg.addr;
		ret = hb_isp_read_reg(pipeline_id, &get_isp_reg);
		if (0u != memcmp(&get_isp_reg, &isp_ctx->isp_reg, sizeof(isp_reg_t))) {
			printf("failed pipe_id(%d) read_reg invalid.\n", pipeline_id);
			printf("addr %#x: [%#x]\n", get_isp_reg.addr, get_isp_reg.value);
			err |= STATIC_WRITE_REGISTER;
		} else {
			vio_gtest_dbg("pipe_id(%d) isp_reg ret 0\n", pipeline_id);
		}
	}

	// isp_command
	if (static_param & STATIC_CMD_COMMAND) {
		int i = 0;

		if (isp_ctx->set_dir) {
			isp_ctx->cmd_api.dir = ISP_CMD_DIR_SET;
			ret = hb_isp_command(pipeline_id, &isp_ctx->cmd_api);
			if (ret) {
				printf("pipe_id(%d) set_hb_isp_command failed ret = %d !\n", pipeline_id, ret);
				err |= STATIC_CMD_COMMAND;
			}
		}
		isp_ctx->cmd_api.dir = ISP_CMD_DIR_GET;
		ret = hb_isp_command(pipeline_id, &isp_ctx->cmd_api);
		if (ret) {
			printf("pipe_id(%d) get_hb_isp_command failed ret = %d !\n", pipeline_id, ret);
			err |= STATIC_CMD_COMMAND;
		} else {
			vio_gtest_dbg("pipe_id(%d) cmd ret_value: %#x\n", pipeline_id, isp_ctx->cmd_api.ret_value);
		}
	}

	// set_ae_info
	if (static_param & STATIC_SET_AE_INFO) {
		ret = hb_isp_pause_algo(pipeline_id);
		if (ret) {
			printf("pipe_id(%d) pause_algo failed ret = %d !\n", pipeline_id, ret);
		}
		ae_info_t get_ae_info;
		ret = hb_isp_set_ae_info(pipeline_id, &isp_ctx->ae_info);
		if (ret) {
			err |= STATIC_SET_AE_INFO;
			printf("pipe_id(%d) set_ae_info failed ret = %d !\n", pipeline_id, ret);
		}
		memset(&get_ae_info, 0x00, sizeof(ae_info_t));
		ret = hb_isp_get_ae_info(pipeline_id, &get_ae_info);
		if (ret) {
			err |= STATIC_SET_AE_INFO;
			printf("pipe_id(%d) get_ae_info failed ret = %d !\n", pipeline_id, ret);
		}
		ret = cmp_ae_info(&get_ae_info, &isp_ctx->ae_info);
		if (ret) {
			err |= STATIC_SET_AE_INFO;
			printf("failed pipe_id(%d) ae_info invalid.\n", pipeline_id);
			dbg_ae_info(pipeline_id, &get_ae_info);
		} else {
			vio_gtest_dbg("pipe_id(%d) ae_info ret 0\n", pipeline_id);
		}
	}

	// set_awb_info
	if (static_param & STATIC_SET_AWB_INFO) {
		ret = hb_isp_pause_algo(pipeline_id);
		if (ret) {
			printf("pipe_id(%d) pause_algo failed ret = %d !\n", pipeline_id, ret);
		}

		awb_info_t get_awb_info;
		ret = hb_isp_set_awb_info(pipeline_id, &isp_ctx->awb_info);
		if (ret) {
			err |= STATIC_SET_AWB_INFO;
			printf("pipe_id(%d) set_awb_info failed ret = %d !\n", pipeline_id, ret);
		}
		memset(&get_awb_info, 0x00, sizeof(awb_info_t));
		ret = hb_isp_get_awb_info(pipeline_id, &get_awb_info);
		if (ret)
			vio_gtest_dbg("pipe_id(%d) get_awb_info failed ret = %d !\n", pipeline_id, ret);
		if (0u != memcmp(&get_awb_info, &isp_ctx->awb_info, sizeof(awb_info_t))) {
			err |= STATIC_SET_AWB_INFO;
			printf("failed pipe_id(%d) awb_info invalid.\n", pipeline_id);
			dbg_awb_info(pipeline_id, &get_awb_info);
		} else {
			vio_gtest_dbg("pipe_id(%d) awb_info ret 0\n", pipeline_id);
		}
	}

	// set_ae_statistics_attr
	if (static_param & STATIC_SET_AE_STATISTICS_ATTR) {
		isp_ae_statistics_attr_t get_ae_statistics_attr;
		ret = hb_isp_pause_algo(pipeline_id);
		if (ret) {
			err |= STATIC_SET_AE_STATISTICS_ATTR;
			printf("pipe_id(%d) pause_algo failed ret = %d !\n", pipeline_id, ret);
		}
		ret = hb_isp_set_ae_statistics_attr(pipeline_id, &isp_ctx->ae_statistics_attr);
		if (ret) {
			err |= STATIC_SET_AE_STATISTICS_ATTR;
			printf("pipe_id(%d) set_ae_statistics_attr failed ret = %d !\n", pipeline_id, ret);
		}
		memset(&get_ae_statistics_attr, 0x00, sizeof(isp_ae_statistics_attr_t));
		ret = hb_isp_get_ae_statistics_attr(pipeline_id, &get_ae_statistics_attr);
		if (ret) {
			err |= STATIC_SET_AE_STATISTICS_ATTR;
			printf("pipe_id(%d) get_ae_statistics_attr failed ret = %d !\n", pipeline_id, ret);
		} else {
			if (cmp_ae_static_attr(&get_ae_statistics_attr, &isp_ctx->ae_statistics_attr)) {
				err |= STATIC_SET_AE_STATISTICS_ATTR;
				printf("failed pipe_id(%d) ae_statistics_attr invalid.\n", pipeline_id);
			}
		}
		ret = hb_isp_get_ae_statistics(pipeline_id, &isp_ctx->ae_statistics, time_out);
		if (ret) {
			err |= STATIC_SET_AE_STATISTICS_ATTR;
			printf("pipe_id(%d) get_ae_statistics failed ret = %d !\n", pipeline_id, ret);
		}
		if (debug_info) {
			dbg_ae_stat(pipeline_id, &isp_ctx->ae_statistics);
		}
		vio_gtest_dbg("pipe_id(%d) ae_statistics.timestamp = 0x%lx\n", pipeline_id,
			      isp_ctx->ae_statistics.timestamp);
		vio_gtest_dbg("pipe_id(%d) ae_statistics.frame_id: %d\n", pipeline_id, isp_ctx->ae_statistics.frame_id);
		ret = hb_isp_release_ae_statistics(pipeline_id, &isp_ctx->ae_statistics);
		if (ret) {
			printf("pipe_id(%d) release_ae_statistics failed ret = %d !\n", pipeline_id, ret);
			err |= STATIC_SET_AE_STATISTICS_ATTR;
		}
	}

	// set_awb_statistics_attr
	if (static_param & STATIC_SET_AWB_STATISTICS_ATTR) {
		isp_awb_statistics_attr_t get_awb_statistics_attr;
		ret = hb_isp_pause_algo(pipeline_id);
		if (ret) {
			err |= STATIC_SET_AWB_STATISTICS_ATTR;
			printf("pipe_id(%d) pause_algo failed ret = %d !\n", pipeline_id, ret);
		}
		ret = hb_isp_set_awb_statistics_attr(pipeline_id, &isp_ctx->awb_statistics_attr);
		if (ret) {
			err |= STATIC_SET_AWB_STATISTICS_ATTR;
			printf("pipe_id(%d) set_awb_statistics_attr failed ret = %d !\n", pipeline_id, ret);
		}
		memset(&get_awb_statistics_attr, 0x00, sizeof(isp_awb_statistics_attr_t));
		ret = hb_isp_get_awb_statistics_attr(pipeline_id, &get_awb_statistics_attr);
		if (ret) {
			err |= STATIC_SET_AWB_STATISTICS_ATTR;
			printf("pipe_id(%d) get_awb_statistics_attr failed ret = %d !\n", pipeline_id, ret);
		} else {
			if (cmp_awb_static_attr(&get_awb_statistics_attr, &isp_ctx->awb_statistics_attr)) {
				printf("failed pipe_id(%d) awb_statistics_attr invalid.\n", pipeline_id);
			}
		}

		ret = hb_isp_get_awb_statistics(pipeline_id, &isp_ctx->awb_statistics, time_out);
		if (ret)
			printf("pipe_id(%d) get_awb_statistics failed ret = %d !\n", pipeline_id, ret);
		if (debug_info) {
			dbg_awb_stat(pipeline_id, &isp_ctx->awb_statistics);
		}
		vio_gtest_dbg("pipe_id(%d) awb_statistics.frame_id: %d\n", pipeline_id,
			      isp_ctx->awb_statistics.frame_id);
		ret = hb_isp_release_awb_statistics(pipeline_id, &isp_ctx->awb_statistics);
		if (ret)
			printf("pipe_id(%d) release_awb_statistics failed ret = %d !\n", pipeline_id, ret);
	}

	// set_context
	if (static_param & STATIC_SET_CONTEXT) {
		isp_context_t get_ptx_b;
		isp_ctx->ptx.ptr = malloc(LEN_ADDR_ISP); // need free
		get_ptx_b.ptr = malloc(LEN_ADDR_ISP);

		ret = hb_isp_get_context(pipeline_id, &isp_ctx->ptx);
		if (ret) {
			printf("pipe_id(%d) get_context --0 failed ret = %d !\n", pipeline_id, ret);
		}
		memcpy(get_ptx_b.ptr, isp_ctx->ptx.ptr, LEN_ADDR_ISP);
		if (debug_info) {
			dbg_context(pipeline_id, &isp_ctx->ptx);
		}
		for (int i = 0; i < 200; i++) {
			*(((uint32_t *)isp_ctx->ptx.ptr) + i) += isp_ctx->ptr_val;
		}
		vio_gtest_dbg("pipe_id(%d) ptx.frame_id: %d\n", pipeline_id, isp_ctx->ptx.frame_id);
		vio_gtest_dbg("pipe_id(%d) ptx.timestamp: 0x%lx\n", pipeline_id, isp_ctx->ptx.timestamp);
		ret = hb_isp_set_context(pipeline_id, &isp_ctx->ptx);
		if (isp_ctx->ptr_val > 0) {
			if (!ret) {
				err |= STATIC_SET_CONTEXT;
				printf("pipe_id(%d) set_context failed ret = %d !\n", pipeline_id, ret);
			}
		} else {
			if (ret) {
				err |= STATIC_SET_CONTEXT;
				printf("pipe_id(%d) set_context failed ret = %d !\n", pipeline_id, ret);
			}
		}

		isp_context_t get_ptx;
		get_ptx.ptr = malloc(LEN_ADDR_ISP);
		memset(get_ptx.ptr, 0x00, LEN_ADDR_ISP);
		ret = hb_isp_get_context(pipeline_id, &get_ptx);
		if (ret) {
			vio_gtest_dbg("pipe_id(%d) get_context failed ret = %d !\n", pipeline_id, ret);
		}
		//ret = cmp_context_info(&get_ptx, &get_ptx_b, pipeline_id);
		//if (ret) {
		//    vio_gtest_dbg("pipe_id(%d) cmp_context failed ret = %d !\n", pipeline_id);
		//    vio_gtest_dbg("pipe_id(%d) get_ptx.frame_id: %d\n",
		//        pipeline_id, get_ptx.frame_id);
		//    vio_gtest_dbg("pipe_id(%d) get_ptx.timestamp: 0x%lx\n",
		//        pipeline_id, get_ptx.timestamp);
		//    if (debug_info) {
		//        dbg_context(pipeline_id, &get_ptx);
		//    }
		//}
		// free
		free(get_ptx.ptr);
		free(isp_ctx->ptx.ptr);
		free(get_ptx_b.ptr);
		vio_gtest_dbg("pipe_id(%d) free ptx.ptr.\n", pipeline_id);
	}
	return err;
}

int isp_test_prepare(const char *cfg_file, uint32_t isp_static_param, uint32_t isp_dynamic_param, uint32_t pipelines)
{
	int ret;

	if (cfg_file != NULL /*&& (isp_static_param || isp_dynamic_param)*/) {
		ret = analysis_isp_json_file(isp_cfg_file, g_isp_ctx, pipelines);
		if (ret) {
			return -1;
		}
	}

	return 0;
}
