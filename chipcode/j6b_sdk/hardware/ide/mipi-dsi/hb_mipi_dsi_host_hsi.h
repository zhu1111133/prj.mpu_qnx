/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/
#ifndef __MIPI_DSI_HOST_HSI_H__
#define __MIPI_DSI_HOST_HSI_H__

#ifdef __linux__
#include <linux/types.h>
#endif

#include "mipi_dsi_host_reg.h"

extern uint32_t mipi_dsi_host_vid_chunks_num;
extern uint32_t mipi_dsi_host_vid_null_size;

#define DSI_FMT_COMPRESS				(0x0b)
#define DSI_FMT_YCC422_20_LOOSELY_PACKED		(0x0c)
#define DSI_FMT_YCC422_24_PACKED			(0x1c)
#define DSI_FMT_YCC422_16_PACKED			(0x2c)
#define DSI_FMT_RGB101010_PACKED			(0x0d)
#define DSI_FMT_RGB121212_PACKED			(0x1d)
#define DSI_FMT_YCC420_PACKED				(0x3d)
#define DSI_FMT_RGB565_PACKED				(0x0e)
#define DSI_FMT_RGB666_PACKED				(0x1e)
#define DSI_FMT_RGB666_LOOSELY_PACKED			(0x2e)
#define DSI_FMT_RGB888_PACKED				(0x3e)

enum mipi_dsi_video_mode_e {
	MIPI_DSI_MODE_VIDEO_SYNC_PULSE_M,
	MIPI_DSI_MODE_VIDEO_SYNC_EVENT_M,
	MIPI_DSI_MODE_VIDEO_BURST_M,
	MIPI_DSI_HOST_VIDEO_MAX_M,
};

enum mipi_dsi_dpi_color_coding_e {
	MIPI_DSI_DPI_COLOR_CODE_16BIT_CONFIG1,
	MIPI_DSI_DPI_COLOR_CODE_16BIT_CONFIG2,
	MIPI_DSI_DPI_COLOR_CODE_16BIT_CONFIG3,
	MIPI_DSI_DPI_COLOR_CODE_18BIT_CONFIG1,
	MIPI_DSI_DPI_COLOR_CODE_18BIT_CONFIG2,
	MIPI_DSI_DPI_COLOR_CODE_24BIT,
	MIPI_DSI_DPI_COLOR_CODE_20BIT_YCC422_LOOSELY,
	MIPI_DSI_DPI_COLOR_CODE_24BIT_YCC422,
	MIPI_DSI_DPI_COLOR_CODE_16BIT_YCC422,
	MIPI_DSI_DPI_COLOR_CODE_30BIT,
	MIPI_DSI_DPI_COLOR_CODE_36BIT,
	MIPI_DSI_DPI_COLOR_CODE_12BIT_YCC420,
	MIPI_DSI_DPI_COLOR_CODE_DSC24,
	MIPI_DSI_DPI_COLOR_CODE_MAX
};

enum mipi_dsi_host_int_name_e {
	INT_ST0,
	INT_ST1,
	INT_ST0_AP,
	INT_ST1_AP,
	INT_ST2_AP,
	INT_NAME_MAX,
};

enum mipi_dsi_cmd_trans_type_e {
	CMD_TRANS_HS,
	CMD_TRANS_LP,
	CMD_TRANS_MAX,
};

enum mipi_dsi_work_mode_e {
	VIDEO_MODE,
	CMD_MODE,
	WORK_MODE_MAX,
};

enum mipi_dsi_test_clk_st_e {
	CLK_LOW,
	CLK_HIGH,
	CLK_MODE_MAX,
};

enum mipi_dsi_test_clr_st_e {
	TEST_UNCLEAR,
	TEST_CLEAR,
	CLR_MODE_MAX,
};

enum mipi_dsi_vpg_orien_e {
	VPG_ORIEN_VER,
	VPG_ORIEN_HOR,
	VPG_ORIEN_MAX,
};

struct mipi_dsi_host_pkt_cfg_t {
	uint32_t					width;
	uint32_t					hline;
	uint32_t					mipiclk;
	uint32_t					pixel_clock;
	uint16_t					lanes;
	uint32_t						bpp;
	uint32_t						align_factor;
	enum mipi_dsi_video_mode_e	video_mode;
};

struct mipi_dsi_host_edpi_frame_t {
	uint16_t					h_start;           /* Left most line position in the display*/
	uint16_t					v_start;           /* Top horizontal pixel position in the display */
	uint16_t					width;
	uint16_t					height;
	uint32_t						cmd_vc;
};

struct mipi_dsi_host_dpi_timing_t {
	uint32_t					mipiclk;
	uint32_t					pixel_clock;
	uint16_t					lanes;
	uint32_t					height;
	uint32_t					hbp;   /* pixels*/
	uint32_t					hsa;   /* pixels*/
	uint32_t					hline; /* pixels*/
	uint32_t					vfp;   /* lines*/
	uint32_t					vbp;   /* lines*/
	uint32_t					vsa;   /* lines*/
	uint32_t						bpp;
};

struct mipi_dsi_host_format_info_t {
	uint32_t format;
	uint32_t bpp;
	uint32_t align_factor;
};

struct mipi_dsi_host_lpcmd_trans_t {
	uint32_t					width;
	uint32_t					hline; /* pixels*/
	uint32_t					hsa;   /* pixels*/
	uint32_t					hbp;   /* pixels*/
	uint32_t					mipiclk;
	uint16_t					lanes;
	uint32_t						bpp;
	enum mipi_dsi_video_mode_e	video_mode;
};

void mipi_dsi_host_power_ctrl(uint32_t id, void *regbase, uint32_t enable);
void mipi_dsi_host_set_lanes(uint32_t id, void *regbase, uint16_t lanes);
void mipi_dsi_host_set_non_cnt_mode(uint32_t id, void *regbase);
void mipi_dsi_host_hsclk_ctrl(uint32_t id, void *regbase, uint32_t enable);
void mipi_dsi_host_irq_enable(uint32_t id, void *regbase, uint32_t enable);
uint32_t mipi_dsi_host_get_irq(uint32_t id, void *regbase, enum mipi_dsi_host_int_name_e name);
int32_t mipi_dsi_host_dpi_get_format_info(uint32_t id, enum mipi_dsi_dpi_color_coding_e color_coding,
		struct mipi_dsi_host_format_info_t *info);
void mipi_dsi_host_dpi_video_vc(uint32_t id, void *regbase, uint32_t vc);
int32_t mipi_dsi_host_dpi_color_coding(uint32_t id, void *regbase, enum mipi_dsi_dpi_color_coding_e color_coding);
void mipi_dsi_host_set_dpi_pol(uint32_t id, void *regbase, uint32_t hsync_low, uint32_t vsync_low, uint32_t dataen_low);
int32_t mipi_dsi_host_config_mode(uint32_t id, void *regbase, enum mipi_dsi_work_mode_e mode);
int32_t mipi_dsi_host_set_video_trans_mode(uint32_t id, void *regbase,
		enum mipi_dsi_video_mode_e trans_mode, uint32_t vid_lpcmd_en);
int32_t mipi_dsi_host_config_vpg(uint32_t id, void *regbase, uint32_t enable_vpg, enum mipi_dsi_vpg_orien_e orien);
void mipi_dsi_host_config_pkt(uint32_t id, void *regbase, struct mipi_dsi_host_pkt_cfg_t *cfg);
void mipi_dsi_host_config_lpcmd_trans(uint32_t id, void *regbase, struct mipi_dsi_host_lpcmd_trans_t *cfg);
void mipi_dsi_host_pck_handler(uint32_t id, void *regbase, uint32_t eotp_rx_en, uint32_t eotp_tx_en);
void mipi_dsi_host_config_dpi_timing(uint32_t id, void *regbase, struct mipi_dsi_host_dpi_timing_t *cfg);
void mipi_dsi_host_config_timeout(uint32_t id, void *regbase, uint32_t hline, uint32_t height, uint32_t bpp,
		enum mipi_dsi_video_mode_e trans_mode, uint16_t lanes);
void mipi_dsi_host_timeout_division(uint32_t id, void *regbase, uint32_t to_clk_division);
void mipi_dsi_host_timeout_counter(uint32_t id, void *regbase, uint32_t hstx_to_cnt, uint32_t lprx_to_cnt);
void mipi_dsi_host_tx_escape_divsion(uint32_t id, void *regbase, uint32_t lane_rate);
int32_t mipi_dsi_host_config_command_mode(uint32_t id, void *regbase,
		enum mipi_dsi_cmd_trans_type_e trans_type, uint16_t bta_to_cnt);
void mipi_dsi_host_dphy_test_clock(uint32_t id, void *regbase, enum mipi_dsi_test_clk_st_e state);
void mipi_dsi_host_dphy_test_clear(uint32_t id, void *regbase, enum mipi_dsi_test_clr_st_e state);
uint8_t mipi_dsi_host_dphy_testdata_read(uint32_t id, void *regbase, uint16_t testcode);
void mipi_dsi_host_dphy_testdata(uint32_t id, void *regbase, uint16_t testcode, uint8_t testdata);
void mipi_dsi_host_en_bta(uint32_t id, void *regbase);
int32_t mipi_dsi_host_write_short_packet(uint32_t id, void *regbase,
		uint32_t vc, uint32_t dt, uint32_t wc_lsb, uint32_t wc_msb);
int32_t mipi_dsi_host_write_long_packet(uint32_t id, void *regbase,
		uint32_t vc, uint32_t datatype, uint32_t len, const uint8_t *cmd);
int32_t mipi_dsi_host_read_packet(uint32_t id, void *regbase,
		uint32_t cmd, uint32_t para, uint32_t vc, uint32_t datatype, uint32_t len, uint8_t *data);
int32_t mipi_dsi_host_config_te(uint32_t id, void *regbase);
int32_t mipi_dsi_host_edpi_send_setup_packets(uint32_t id, void *regbase,
		uint32_t color_coding, struct mipi_dsi_host_edpi_frame_t *edpi_frame);
void mipi_dsi_host_edpi_cmd_size(uint32_t id, void *regbase, uint32_t width, uint32_t bpp);
int32_t mipi_dsi_host_request_reg_change(uint32_t id, void *regbase);
void mipi_dsi_host_activate_shadow_reg(uint32_t id, void *regbase);
void mipi_dsi_host_phy_enable(uint32_t id, void *regbase, uint32_t enable);
uint32_t mipi_dsi_host_get_phy_status(uint32_t id, void *regbase);
void mipi_dsi_host_lane_lphs_time(uint32_t id, void *regbase, uint32_t lane_rate);
void mipi_dsi_host_max_rd_time(uint32_t id, void *regbase, uint16_t max_rd_time);
int32_t mipi_dsi_host_wait_phy_lock(uint32_t id, void *regbase,
		uint32_t cur_status, uint32_t delay_us, uint32_t timeout_us);
int32_t mipi_dsi_host_wait_phy_stop_state(uint32_t id, void *regbase,
		uint32_t cur_status, uint32_t delay_us, uint32_t timeout_us);
void mipi_dsi_host_dphy_cal(uint32_t id, void *regbase, uint32_t lane_rate);
uint32_t mipi_dsi_read_reg(uint32_t id, void *regbase, enum mipi_dsi_host_reg_name reg);
void mipi_dsi_write_reg(uint32_t id, void *regbase, enum mipi_dsi_host_reg_name reg, uint32_t value);
uint32_t mipi_dsi_read_field(uint32_t id, void *regbase, enum mipi_dsi_host_field_name field);
void mipi_dsi_write_field(uint32_t id, void *regbase, enum mipi_dsi_host_field_name field, uint32_t field_value);
void dsi_io_lock_init(void);
#endif
