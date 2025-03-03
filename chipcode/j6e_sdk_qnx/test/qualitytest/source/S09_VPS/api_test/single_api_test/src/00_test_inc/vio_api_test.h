#ifndef __VIO_API_TEST_H__
#define __VIO_API_TEST_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "hb_vpm_data_info.h"

#define BIT(n) (1UL << (n))
#define MAX_PIPE 24

extern const char *vio_cfg_file;
extern const char *cam_cfg_file;
extern const char *gdc_cfg_file;
extern uint32_t vio_pipe_mask;
extern uint32_t cam_index;
extern uint32_t cam_index_isp1;
extern uint32_t cam_port_mask;
extern uint32_t ddr_pym;
extern uint32_t api_loop_times;
extern uint32_t sensor_type; // 0:feedback, 1:1080P yuv, 2:1080P raw, 3:4k raw
extern int get_loops; // get data times
extern int loop_times; // 10_api_loops_test loop times

extern uint32_t is_cim_input; // 0:cimdma_input; 1:cim_input
extern uint32_t gdc_id;
extern int rotate;

extern void *g_config_buffer;

extern const char *vio_cfg_pipe_1;
extern const char *vio_cfg_pipes_24;
extern const char *vio_cfg_pipes_1_ddr_gdc_1080p;
extern const char *vio_cfg_pipes_1_ddr_gdc_1080p_pipe1;
extern const char *vio_cfg_ddr_gdc_1080p_adv_user;
extern const char *vio_cfg_ddr_gdc_1080p_adv_user_90;
extern const char *vio_cfg_ddr_gdc_1080p_adv_service;
extern const char *vio_cfg_ddr_gdc_1080p_adv_service_90;

extern const char *vio_cfg_pipes_1_ddr_gdc_1080p_pipe2;
extern const char *vio_cfg_pipes_1_ddr_gdc_1080p_90;
extern const char *vio_cfg_pipes_1_ddr_isp_1080p;
extern const char *vio_cfg_pipes_1_ddr_isp_1080p_raw_out;
extern const char *cimdma_isp0_raw_out;
extern const char *cimdma_ddr_yuv_ddr_pym0;
extern const char *sensor_isp_pym_vpm;
extern const char *sensor_isp_pym_hb_j6dev;
extern const char *dummy_sensor_cimdma_ddr_isp_vpm;
extern const char *dummy_sensor_cimdma_ddr_isp_hb_j6dev;


extern const char *gdc_cfg_file_0;
extern const char *gdc_cfg_file_90;
extern const char *gdc_cfg_file_180;
extern const char *gdc_cfg_file_270;

extern const char *cim_isp0_otf_pym0;
extern const char *cim_isp0_otf_pym1;
extern const char *cim_isp1_otf_pym0;
extern const char *cim_isp1_otf_pym1;
extern const char *cim_isp0_ddr_pym0;
extern const char *cim_isp0_ddr_pym0_1;
extern const char *cim_isp0_ddr_pym1;
extern const char *cim_isp0_ddr_pym1_1;
extern const char *cim_isp0_ddr_pym2;
extern const char *cim_isp0_ddr_pym2_1;
extern const char *cim_isp1_ddr_pym0;
extern const char *cim_isp1_ddr_pym0_1;
extern const char *cim_isp1_ddr_pym1;
extern const char *cim_isp1_ddr_pym1_1;
extern const char *cim_isp1_ddr_pym2;
extern const char *cim_isp1_ddr_pym2_1;
extern const char *gdc_ddr_cim;
extern const char *gdc_ddr_cimdma;

extern const char *cimdma_isp0_otf_pym0;
extern const char *cimdma_isp0_otf_pym1;
extern const char *cimdma_isp1_otf_pym0;
extern const char *cimdma_isp1_otf_pym1;
extern const char *cimdma_isp0_ddr_pym0;
extern const char *cimdma_isp0_ddr_pym1;
extern const char *cimdma_isp0_ddr_pym2;
extern const char *cimdma_isp1_ddr_pym0;
extern const char *cimdma_isp1_ddr_pym1;
extern const char *cimdma_isp1_ddr_pym2;

extern const char *cim_pym0;
extern const char *cim_pym1;
extern const char *cimdma_pym0;
extern const char *cimdma_pym1;
extern const char *cimdma_pym2;

extern const char *fb_8m_yuv;
extern const char *fb_2m_yuv;
extern const char *fb_1m_yuv;

// test vio cfg
extern const char *pym0_fb_8m_cfg;
extern const char *pym1_fb_8m_cfg;
extern const char *pym2_fb_8m_cfg;

extern const char *pym0_fb_2m_cfg;
extern const char *pym1_fb_2m_cfg;
extern const char *pym2_fb_2m_cfg;

extern const char *pym0_fb_1m_cfg;
extern const char *pym1_fb_1m_cfg;
extern const char *pym2_fb_1m_cfg;

//test gdc cfg
extern const char *gdc_affine_720_0;
extern const char *gdc_affine_720_90;
extern const char *gdc_affine_720_180;
extern const char *gdc_affine_720_270;
extern const char *gdc_affine_1080_0;
extern const char *gdc_affine_1080_90;
extern const char *gdc_affine_1080_180;
extern const char *gdc_affine_1080_270;
extern const char *gdc_affine_2160_0;
extern const char *gdc_affine_2160_90;
extern const char *gdc_affine_2160_180;
extern const char *gdc_affine_2160_270;

extern const char *gdc_custom_720_0;
extern const char *gdc_custom_720_90;
extern const char *gdc_custom_720_180;
extern const char *gdc_custom_720_270;
extern const char *gdc_custom_1080_0;
extern const char *gdc_custom_1080_90;
extern const char *gdc_custom_1080_180;
extern const char *gdc_custom_1080_270;
extern const char *gdc_custom_2160_0;
extern const char *gdc_custom_2160_90;
extern const char *gdc_custom_2160_180;
extern const char *gdc_custom_2160_270;
extern const char *vio_cfg_pipe_1_wrong_format;

enum VIO_API_ORDER {
	BEFORE_VIO_INIT = 0,
	VIO_INIT,
	VIO_START,
	VIO_STOP,
	VIO_DEINIT,
};

enum SENSOR_TYPE {
	FEEDBACK = 0,
	YUV_1080P,
	RAW_1080P,
	RAW_4K,
	RAW_2160P,
	YUV_720P,
	RAW_720P,
	YUV_2160P,
};

enum PYM_TYPE {
	PYM0 = 0,
	PYM1,
	PYM2,
};

enum ISP_TYPE {
	ISP0 = 0,
	ISP1,
};

extern param_t gdc_parm;
extern window_t wnds;
extern uint32_t wnd_num;

#ifdef __cplusplus
}
#endif
#endif
