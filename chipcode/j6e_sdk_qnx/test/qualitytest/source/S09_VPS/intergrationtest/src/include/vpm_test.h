#ifndef __VPM_TEST_H__
#define __VPM_TEST_H__

#include "hb_vpm_data_info.h"
#include "buf_queue.h"
// #include "hbdk_hbrt.h"
// #include "plat_cnn.h"
#include "hb_mem_mgr.h"
#include "hbn_vpf_interface.h"
#ifdef ENABLE_HBPLAYER
#include "hb_tool_server.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

extern const char *const buf_name[HB_VIO_DATA_TYPE_MAX];
extern const char *const buf_format[MEM_PIX_FMT_TOTAL];

typedef struct work_info_s {
	uint32_t pipe_id;
	int32_t priv_fd;
	pthread_t thid;
	pthread_t thid_second;
	int32_t running;
	int32_t work_count;
	VIO_DATA_TYPE_E data_type;
	int32_t get_data_retry_count;
} work_info_t;

typedef struct vpm_test_context_s {
	int32_t pym_id;
	int32_t gdc_id;
	//int32_t data_type;
	uint32_t run_time;
	int32_t loop_cnt;
	int32_t condition_time;
	int32_t need_dump;
	int32_t need_gdc_process; //-1 disable, rotate 0,90,180,270
	int32_t need_gdc_fb;
	int32_t need_pym_process;
	int32_t need_pym_fb;
	int32_t need_cim_fb;
	int32_t need_isp_fb;
	int32_t need_pause;
	int32_t hbm_type;
	int32_t vin_dynamic;
	int32_t iar_display;
	int32_t pym_show_layer;
	int32_t isp_show;
	int32_t hbplayer_show;
	int32_t codec_skip;
	int32_t read_file_once;
	uint32_t error[HB_VIO_DATA_TYPE_MAX];
	buf_trans_controler *buf_ctl[HB_VIO_DATA_TYPE_MAX];
	const char *vpm_cfg;
	const char *camera_cfg;
	const char *gdc_cfg;
	const char *stitch_cfg;
	const char *gdc_src_pic;
	const char *pym_src_pic;
	const char *isp_src_pic;
	const char *cim_src_pic;
	const char *iar_display_cfg;
	work_info_t work_info;
	//bpu info
	int32_t need_bpu_process;
	//isp info
	const char *isp_cfg_file;
	uint32_t isp_cfg_index;
	uint32_t isp_static_param; // enable static set
	uint32_t isp_dynamic_param; // enable dynamic set
	uint32_t isp_dynamic_num;
	uint32_t md5_check;
	uint8_t *md5_data;
	const char *md5_str;
	uint32_t cam_start_stop;
	uint32_t vio_start_stop;
	uint32_t isp_freeze_firmware;
	uint32_t isp_get_context;
	uint32_t use_gpu;
	uint32_t timeout_period;
	hbn_vnode_handle_t vnode_fd;
#ifdef ENABLE_HBPLAYER
	tool_event_t * hb_event;
#endif
	uint32_t sleep_time;

} vpm_test_context;

#define BIT_VALUE(n) (1UL << (n))

#define ISP_YUV_DATA_ENABLE BIT_VALUE(HB_VIO_ISP_YUV_DATA)
#define ISP_RAW_DATA_ENABLE BIT_VALUE(HB_VIO_ISP_RAW_DATA)
#define PYM_ADV_DATA_ENABLE BIT_VALUE(HB_VIO_PYM_ADV_DATA)
#define PYM_ADV2_DATA_ENABLE BIT_VALUE(HB_VIO_PYM_ADV1_DATA)
#define PYM_OPT_DATA_ENABLE BIT_VALUE(HB_VIO_PYM_OPT_DATA)
#define GDC_DATA_ENABLE BIT_VALUE(HB_VIO_GDC_DATA)

extern const char *vio_cfg_file;
extern const char *cam_cfg_file;
extern const char *iar_cfg_file;
extern const char *gdc_cfg;
extern const char *gdc_fb_pic;
extern const char *raw_dir;
extern const char *pym_fb_pic;
extern const char *isp_fb_pic;
extern const char *cim_fb_pic;
extern const char *isp_cfg_file;
extern const char *stitch_cfg;
extern const char *video_file;
extern const char *md5_str;
extern const char *bpu_hbm_file;

extern uint32_t codec_enable_mask;
extern uint32_t bpu_enable_mask;
extern int32_t pipe_id;
extern uint32_t pipe_mask;
extern int32_t data_type;
extern int32_t loop;
extern int32_t run_time;
extern int32_t cam_index;
//extern int32_t port_index;
extern int32_t need_dump;
extern int32_t need_pym_fb;
extern int32_t need_cim_fb;
extern int32_t need_isp_fb;
extern int32_t need_pause;
extern uint32_t sleep_time;
extern uint32_t stop_get_data;
extern int32_t need_gdc_process;
extern int32_t need_pym_process;
extern int32_t condition_time;
extern int32_t need_callback;
extern int32_t need_bypass;
extern int32_t hbm_type;
extern int32_t iar_display;
extern int32_t pym_show_layer;
extern int32_t isp_show;
extern int32_t hbplayer_show;
extern int32_t frame_info_check_enable;
extern uint32_t isp_cfg_index;
extern uint32_t isp_static_param; // enable static set
extern uint32_t isp_dynamic_param; // enable dynamic set
extern uint32_t isp_freeze_firmware;
extern uint32_t isp_get_context;
extern uint32_t md5_check;
extern uint32_t cam_start_stop;
extern uint32_t vio_start_stop;
extern uint32_t use_gpu;
extern uint32_t timeout_period;
extern int32_t vin_dynamic;
extern int32_t cam_diag_inj;
extern uint32_t soc_version;

extern int32_t measure_fps_start[HB_VIO_PIPELINE_MAX];

typedef enum PYM_LAYER_TYPE_S {
	PYM_DS0_DATA,
	PYM_DS1_DATA,
	PYM_DS2_DATA,
	PYM_DS3_DATA,
	PYM_DS4_DATA,
	PYM_DS5_DATA,
	PYM_INVAILD_DATA
} PYM_LAYER_TYPE;

#ifdef __cplusplus
}
#endif /* __cplusplus */

#endif
