#ifndef __ISP_API_SRC_TEST_H__
#define __ISP_API_SRC_TEST_H__

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#include "hb_vpm_data_info.h"
#include "hb_vin_data_info.h"
#include "hb_vio_interface.h"

#define ISP_MAX_PIPE_NUM 8
#define MAX_LOOP_NUM 1000

#if (_WIN32 || WIN64)
#define MYFILE(x) strrchr(x, '\\') ? strrchr(x, '\\') + 1 : x
#else
#define MYFILE(x) strrchr(x, '/') ? strrchr(x, '/') + 1 : x
#endif

#define ISP_TEST_LOGD(format, ...)                                                           \
	{                                                                                    \
		printf("\n[%s:%d] " format "\n", MYFILE(__FILE__), __LINE__, ##__VA_ARGS__); \
	}

#define BIT(i) (1UL << (i))

typedef struct IspAttrList {
	uint32_t hw_id;
	uint32_t pipeline_id;
	// isp_dev_sched_mode_e  dev_sched_mode;
	//isp_pub_attr_t pub_attr;
	int need_loop;
} IspAttrList;

const float ae_table_up[15][15] = { {
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
				    },
				    {
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
				    },
				    {
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
				    },
				    {
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
				    },
				    {
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
				    },
				    {
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
				    },
				    {
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
					    1.0f,
				    },
				    {
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
				    },
				    {
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
				    },
				    {
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
				    },
				    {
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
				    },
				    {
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
				    },
				    {
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
				    },
				    {
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
				    },
				    {
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
					    0.0f,
				    } };

extern uint32_t pipeline;
extern uint32_t need_run_vps;
extern uint32_t needCamera;
extern uint32_t need_isp_init;
extern time_t run_time;
extern uint32_t pause_2a;
extern uint32_t bypass_isp;
extern uint32_t need_dump_isp;
extern uint32_t static_param; // enable static set
extern uint32_t dynamic_param; // enable dynamic set
extern const char *vpm_cfg_file;
extern const char *vin_cfg_file;
extern char *idu_cfg_file;
extern uint32_t cam_index;
extern uint32_t isp_cfg_index;
extern uint32_t need_display;
extern uint32_t api_loop_test;
extern uint32_t raw_feedback;
extern char *isp_cfg_file;
extern const char *isp_raw_file;
extern uint32_t hb_player_enable;
extern int32_t debug_info;
extern int32_t need_run_pym;
extern int32_t isp_ddr_pym;
extern int32_t pym_show_layer;
extern int32_t isp_stability;
extern time_t start_time;
extern time_t end_time;
extern int32_t entry_num;

void isp_work_pub_init(IspAttrList *isp_attr);
//void set_pub_attr_cfg(isp_pub_attr_t* pub_attr);
extern int startVIO();
extern int stopVIO();

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif // !__ISP_API_TEST_H__
