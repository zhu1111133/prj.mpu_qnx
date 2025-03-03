#include "hb_comm_isp.h"

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

typedef struct isp_test_context_t {
	VIO_DATA_TYPE_E data_type;
	isp_attr_t isp_attr;
	isp_module_ctrl_u unModCtrl;
	isp_log_level_e log_level;
	isp_reg_t isp_reg;
	isp_cmd_api_t cmd_api;
	isp_context_t ptx;
	isp_ae_statistics_attr_t ae_statistics_attr;
	isp_statistics_t ae_statistics;
	ae_info_t ae_info;
	isp_awb_statistics_attr_t awb_statistics_attr;
	isp_statistics_t awb_statistics;
	awb_info_t awb_info;
	isp_info_t isp_info;
	int pipeline_id;
	pthread_t thread;
	void *retval;
	uint32_t set_dir;
	uint32_t ptr_val;
	char *input_raw_file;
} isp_test_context_t;

typedef struct isp_pipeline_attr_t {
	int sched_mode;
	int hdr_mode;
	int width;
	int height;
	int frame_rate;
	int hw_id;
	int ctx_id;
	int stream_output_format;
	int dma_output_format;
	//int enable_pattern;
} isp_pipeline_attr;

typedef enum static_config_param_e {
	STATIC_NULL_SET = 0,
	NON = (1 << 0), // not use
	STATIC_SET_MODULE_CONTROL = (1 << 1),
	STATIC_SET_LOG_LEVEL = (1 << 2),
	STATIC_WRITE_REGISTER = (1 << 3),
	STATIC_CMD_COMMAND = (1 << 4),
	STATIC_SET_CONTEXT = (1 << 5),
	STATIC_SET_AE_STATISTICS_ATTR = (1 << 6),
	STATIC_SET_AWB_STATISTICS_ATTR = (1 << 7),
	STATIC_SET_AE_INFO = (1 << 8),
	STATIC_SET_AWB_INFO = (1 << 9),
} static_config_param_e;

typedef enum dynamic_config_param_e {
	DYNAMIC_NULL_SET = 0,
	DYNAMIC_SET_INPUT_CROP = (1 << 0), // not use
	DYNAMIC_SET_OUTPUT_CROP = (1 << 1), // not use
	DYNAMIC_SET_HDR_MODE = (1 << 2), // not use
	DYNAMIC_SET_WORK_MODE = (1 << 3), // not use
	DYNAMIC_SET_MODULE_CTRL = (1 << 4),
	DYNAMIC_SET_MODULE_CTRL_ALL = (1 << 5),
	DYNAMIC_RUN_ALGO = (1 << 6),
	DYNAMIC_SET_AE_STATISTICS_ATTR = (1 << 8),
	DYNAMIC_SET_AWB_STATISTICS_ATTR = (1 << 9),
	DYNAMIC_SET_AWB_INFO = (1 << 10),
	DYNAMIC_SET_AE_INFO = (1 << 11),
	DYNAMIC_WRITE_REG = (1 << 12),
	DYNAMIC_SET_SCHED_MODE = (1 << 13), // not use
	DYNAMIC_SET_CONTEXT = (1 << 14)
} dynamic_config_param_e;

/*int analysis_isp_json_file(const char* json_file, isp_test_context_t* isp_ctx);*/
//int dynamic_config_param(uint32_t pipeline_id,
//uint32_t dynamic_num, isp_test_context_t* isp_ctx);
/*void static_config_param(uint32_t pipeline_id, isp_test_context_t* isp_ctx);*/
int32_t static_config_param(uint32_t pipeline_id, uint32_t static_param);
int dynamic_config_param(uint32_t pipeline_id, uint32_t dynamic_num, uint32_t dynamic_param);
int isp_test_prepare(const char *cfg_file, uint32_t isp_static_param, uint32_t isp_dynamic_param, uint32_t pipelines);
#ifdef __cplusplus
}
#endif /* __cplusplus */
