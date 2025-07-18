#include "hb_isp_internal.h"
#include "hb_tool_server.h"
#include "tuning_tool.h"
#include "calib_info.h"


extern int32_t hb_isp_get_calibration_param(uint32_t pipeline_id, const char *name, uint32_t param_type,
		uint32_t param_size, void *ptr);

int32_t user_reg_ctrl_func(uint32_t pipeline, uint32_t plugin_id, uint32_t offset,
		uint32_t *data, uint32_t size, uint32_t direction, uint32_t type, void *arg)
{
	printf("%s----%d, user func-------------------------success!\n", __func__, __LINE__);
	return 0;
}

int32_t user_hb_api_ctrl_func(uint32_t pipeline, uint32_t plugin_id, uint32_t direction,
		uint32_t cmd, uint32_t id, uint32_t *value, void *arg)
{
	printf("%s----%d, user func-------------------------success!\n", __func__, __LINE__);
	return 0;
}


static uint32_t calib_data[4096*8*20];
int32_t user_hb_calib_ctrl_func(uint32_t pipeline, uint32_t plugin_id, uint32_t direction, uint32_t type, uint32_t id,
		uint32_t width, uint32_t rows, uint32_t cols, void *data, uint32_t size, void *arg)
{
	int32_t ret = 0;
	tool_event_t *t_event = (tool_event_t *)arg;
	uint32_t cmd_data = id;
	uint32_t t_width = 0;
	uint32_t t_rows = 0;
	uint32_t t_cols = 0;
	struct calibration_check_s * calib_info = get_calib_info(id);

	cmd_header_new_t tsg;

	if (calib_info) {
		if (direction == COMMAND_SET) {
			ret = hb_isp_set_calibration_param(pipeline, calib_info->name, width, rows * cols, (void*)data);
			printf("%s----%d, plugin_id %d, calib[%d]: %s is set, pipeline %d width %d, rows %d, cols %d, ret:%d!\n",
					__func__, __LINE__, plugin_id, id, calib_info->name, pipeline, width, rows, cols, ret);
			// arc data
		} else if (direction == COMMAND_GET) {
			ret = hb_isp_get_command_param(pipeline, 3, 29, &cmd_data);
			if (ret == 0) {
				t_width = ((cmd_data >> 30) & 0x3) + 1;
				t_rows = (cmd_data >> 15) & 0x7fff;
				t_cols = (cmd_data >> 0) & 0x7fff;
				ret = hb_isp_get_calibration_param(pipeline, calib_info->name, t_width, t_rows * t_cols, (void*)&calib_data);
				// return data
				tsg.type = ACT_CTL_ACK;
				tsg.len = t_rows * t_cols * t_width;
				tsg.plugin_id = plugin_id;
				tsg.format = ACT_SOFTWARE_CALIB;
				tsg.metadata.calib_rw.id = id;
				tsg.metadata.calib_rw.width = t_width;
				tsg.metadata.calib_rw.type = type;
				tsg.metadata.calib_rw.rows = t_rows;
				tsg.metadata.calib_rw.cols = t_cols;
				if (ret == 0) {
					hb_tool_used_define_pic(t_event, &tsg, (void*)&calib_data, t_rows * t_cols * t_width);
				}
				printf("%s----%d, plugin_id %d, calib[%d]: %s is get, pipeline %d width %d, rows %d, cols %d, ret:%d.\n",
					__func__, __LINE__, plugin_id, id, calib_info->name, pipeline, t_width, t_rows, t_cols, ret);
			}
		}
	} else {
		printf("%s----%d, id[%d] is not find!\n", __func__, __LINE__, id);
	}

	return ret;
}

int32_t user_common_ctrl_func(cmd_header_new_t *message, void *ptr, uint32_t size, void *arg)
{
	printf("%s----%d, user func-------------------------success!\n", __func__, __LINE__);
	return 0;
}

