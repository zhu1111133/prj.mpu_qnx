/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

 #ifdef __linux__
#include <linux/clk.h>
#include <linux/clk-provider.h>
#endif

#include "osal.h"
#include "hb_mipi_tx_dphy_drv.h"
#include "hb_mipi_common.h"
#include "hb_mipi_dsi_host_ops.h"
#include "hb_mipi_dsi_host_hsi.h"
#include "hb_mipi_dsi_host_debug.h"
#include "mipi-dsi/hb_mipi_dsi_host.h"
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
#include "hobot_camsys_ops.h"
#include "hobot_j6p_rst.h"
#endif

#ifdef  MIPI_PRINT_INFO
#undef MIPI_PRINT_INFO
#endif
#define MIPI_PRINT_INFO "MIPI DSI OPS"

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
extern int32_t hb_reset_notify(uint32_t id, uint32_t event);
static struct mipi_dsi_host_priv_s dsi_priv[MIPI_DSI_HOST_DEV_NUM] = {0};

/* #define COMMAND_MODE */
/* #define DYNAMIC_CONFIG */
#define BUF_SIZE1						(200U)
#define BUF_SIZE2						(100U)
#define TEST_CODE_STEP						(16U)

#define DELAY_US						(1000U)
#define TIMEOUT_US						(20000U)
#define NO_TIMEOUT_US						(0xFFFFFFFFU)
#define PHY_STATUS_TIMEOUT_US					(3000000U)

#define MAX_BTA_CYCLES						(4095U)
#define BTA_TO_CNT						(0xd00U)

#define MAX_LENGTH						(128U)

//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern uint32_t mipi_dsi_host_nocheck;
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern uint32_t mipi_dsi_host_vpgmode;
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern uint32_t mipi_dsi_host_notimeout;
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern uint32_t mipi_dsi_host_vid_send_cmd;
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
extern uint32_t mipi_dsi_host_vid_lpcmd_en;

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
void mipi_dsi_host_cmm_ctrl(uint32_t id, uint32_t on_off)
{
	uint32_t cmm_reg[] = {RST_IDX_CMM_MIPI_TX0_LANEBYTE , RST_IDX_CMM_MIPI_TX1_LANEBYTE};

	hb_reset_notify(cmm_reg[id], on_off);
}
#endif

static int32_t mipi_dsi_host_stop(uint8_t id, void *regbase)
{
	if (BIT(MIPI_DSI_HOST_START) != dsi_priv[id].status) {
		MIPI_ERR("[P%d]mipi dsi can't stop, becaus status=0x%x\n", id, dsi_priv[id].status);
		return -EBUSY;
	}
	if (NULL == regbase) {
		MIPI_ERR("[P%d]invalid input\n", id);
		return -EINVAL;
	}

	if (dsi_priv[id].fusa_ops.fusa_stop != NULL)
		dsi_priv[id].fusa_ops.fusa_stop(id);

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	mipi_dsi_host_cmm_ctrl(id, 1U);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	hobot_mipi_tx_dphy_pll_fusa_ctrl(id, 0U);
#endif
	mipi_dsi_host_irq_enable(id, regbase, DISABLE);
	mipi_dsi_host_hsclk_ctrl(id, regbase, DISABLE);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	dsi_priv[id].status = BIT(MIPI_DSI_HOST_STOP);

	return 0;
}

#ifdef COMMAND_MODE
static int32_t mipi_dsi_host_config_edpi(uint8_t id, void *regbase, struct mipi_dsi_host_cfg_t* config)
{
	int32_t ret = 0;
	struct mipi_dsi_host_format_info_t info = {0};
	struct mipi_dsi_host_edpi_frame_t edpi_frame = {0};

	ret = mipi_dsi_host_dpi_get_format_info(id, config->color_coding, &info);
	if (ret < 0) {
		MIPI_ERR("[P%d]failed to get fmt info\n", id);
		return ret;
	}

	if ((!info.align_factor) || (config->width % info.align_factor)) {
		MIPI_ERR("[P%d]width should be multiple of %d for color coding %d\n", id,
				align_factor, config->color_coding);
		return -EINVAL;
	}

	mipi_dsi_host_dpi_video_vc(id, regbase, config->channel);
	ret = mipi_dsi_host_dpi_color_coding(id, regbase, config->color_coding);
	if (ret < 0) {
		MIPI_ERR("[P%d]failed to set color coding\n", id);
		return ret;
	}

	ret = mipi_dsi_host_config_mode(id, regbase, CMD_MODE);
	if (ret < 0) {
		MIPI_ERR("[P%d]set cmd mode failed\n", id);
		return ret;
	}
	/* define whether write memory commands will be sent in LP or HS */
	ret = mipi_dsi_host_config_command_mode(id, regbase, CMD_TRANS_LP, BTA_TO_CNT);
	if (ret < 0) {
		MIPI_ERR("[P%d]configure command mode failed\n", id);
		return ret;
	}

	if (config->edpi.send_setup_packets) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		MIPI_DBG("[P%d]send setup packets enabled\n", id);
		edpi_frame.h_start = config->edpi.h_start;
		edpi_frame.v_start = config->edpi.v_start;
		edpi_frame.width = config->width;
		edpi_frame.height = config->height;
		edpi_frame.cmd_vc = config->cmd_channel;
		ret = mipi_dsi_host_edpi_send_setup_packets(id, regbase, config->color_coding, &edpi_frame);
		if (ret < 0) {
			MIPI_ERR("[P%d]send setup packets failed\n", id);
			return ret;
		}
	}
	if (config->edpi.te) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		MIPI_DBG("[P%d]tear effect enabled\n", id);
		ret = mipi_dsi_host_config_te(id, regbase);
		if (ret < 0) {
			MIPI_ERR("[P%d]config te failed\n", id);
			return ret;
		}
	}
	if (config->edpi.bta) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		MIPI_DBG("[P%d]BTA enabled\n", id);
		mipi_dsi_host_en_bta(id, regbase);
	}

	mipi_dsi_host_edpi_cmd_size(id, regbase, config->width, info.bpp);

	return 0;
}
#endif
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t mipi_dsi_host_config_dpi(uint8_t id, void *regbase, struct mipi_dsi_host_cfg_t* config)
{
	int32_t ret = 0;
	struct mipi_dsi_host_format_info_t info = {0};
	struct mipi_dsi_host_pkt_cfg_t pkt = {0};
	struct mipi_dsi_host_lpcmd_trans_t lpcmd = {0};
	struct mipi_dsi_host_dpi_timing_t timing = {0};
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = mipi_dsi_host_dpi_get_format_info(id, config->color_coding, &info);
	if (ret < 0) {
		MIPI_ERR("[P%d]failed to get fmt info\n", id);
		return ret;
	}

	if ((0U == info.align_factor) || (0U != (config->width % info.align_factor))) {
		MIPI_ERR("[P%d]width should be multiple of %d for color_coding%d\n", id,
				info.align_factor, config->color_coding);
		return ret;
	}

	ret = mipi_dsi_host_config_mode(id, regbase, VIDEO_MODE);
	if (ret < 0) {
		MIPI_ERR("[P%d]set video mode failed\n", id);
		return ret;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = mipi_dsi_host_dpi_color_coding(id, regbase, config->color_coding);
	if (ret < 0) {
		MIPI_ERR("[P%d]failed to set color coding\n", id);
		return ret;
	}

	mipi_dsi_host_pck_handler(id, regbase, config->eotp_rx_en, config->eotp_tx_en);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = mipi_dsi_host_set_video_trans_mode(id, regbase, config->video_mode, mipi_dsi_host_vid_lpcmd_en);
	if (ret < 0) {
		MIPI_ERR("[P%d]set video trans mode to %d failed\n", id, config->video_mode);
		return ret;
	}
	if (mipi_dsi_host_vid_lpcmd_en) {
		lpcmd.mipiclk = config->mipiclk;
		lpcmd.lanes = config->lanes;
		lpcmd.width = config->width;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		lpcmd.video_mode = config->video_mode;
		lpcmd.hline = config->hline;
		lpcmd.hsa = config->hsa;
		lpcmd.hbp = config->hbp;
		lpcmd.bpp = info.bpp;
		mipi_dsi_host_config_lpcmd_trans(id, regbase, &lpcmd);
	}

	timing.mipiclk = config->mipiclk;
	timing.pixel_clock = config->pixel_clock;
	timing.lanes = config->lanes;
	timing.hline = config->hline;
	timing.hsa = config->hsa;
	timing.hbp = config->hbp;
	timing.height = config->height;
	timing.vsa = config->vsa;
	timing.vbp = config->vbp;
	timing.vfp = config->vfp;
	timing.bpp = info.bpp;
	mipi_dsi_host_config_dpi_timing(id, regbase, &timing);

	mipi_dsi_host_set_dpi_pol(id, regbase, config->hsync_low, config->vsync_low, config->dataen_low);
	mipi_dsi_host_tx_escape_divsion(id, regbase, (config->mipiclk / config->lanes));

	pkt.mipiclk = config->mipiclk;
	pkt.pixel_clock = config->pixel_clock;
	pkt.lanes = config->lanes;
	pkt.width = config->width;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	pkt.video_mode = config->video_mode;
	pkt.hline = config->hline;
	pkt.bpp = info.bpp;
	pkt.align_factor = info.align_factor;
	mipi_dsi_host_config_pkt(id, regbase, &pkt);

	mipi_dsi_host_dpi_video_vc(id, regbase, config->channel);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = mipi_dsi_host_config_vpg(id, regbase, config->vpg, mipi_dsi_host_vpgmode);
	if (ret < 0) {
		MIPI_ERR("[P%d]failed to config vpg\n", id);
		return ret;
	}

	ret = mipi_dsi_host_config_command_mode(id, regbase, CMD_TRANS_LP, BTA_TO_CNT);
	if (ret < 0) {
		MIPI_ERR("[P%d]configure command mode failed\n", id);
		return ret;
	}

	if (0U == mipi_dsi_host_vid_send_cmd) {
		ret = mipi_dsi_host_config_mode(id, regbase, CMD_MODE);
		if (ret < 0) {
			MIPI_ERR("[P%d]set cmd mode failed\n", id);
			return ret;
		}
	}
#ifdef DYNAMIC_CONFIG
	mipi_dsi_host_activate_shadow_reg(id, regbase);
#endif

	return 0;
}
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
//coverity[misra_c_2012_rule_8_4_violation:SUPPRESS], ## violation reason SYSSW_V_8.4_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
void mipi_dsi_host_dphy_dummy_testclk(uint8_t id, void *regbase)
{
	int i;
	for (i = 0; i < 10; i++) {
		mipi_dsi_host_dphy_test_clock(id, regbase, CLK_LOW);
		mipi_dsi_host_dphy_test_clock(id, regbase, CLK_HIGH);
	}
	return;
}
#endif

static int32_t mipi_dsi_host_dphy_init(uint8_t id, void *regbase, struct mipi_dsi_host_cfg_t *config)
{
	uint32_t val;
	int32_t ret = 0;
	uint32_t lane_rate = config->mipiclk / config->lanes;
	uint32_t phy_status_timeout = PHY_STATUS_TIMEOUT_US;

	if (mipi_dsi_host_notimeout)
		phy_status_timeout = NO_TIMEOUT_US;

	val = mipi_dsi_host_get_phy_status(id, regbase);
	MIPI_INFO("[P%d]PHY Status Before Reset: 0x%08X\n", id, val);

	/* bta config*/
	mipi_dsi_host_max_rd_time(id, regbase, MAX_BTA_CYCLES);

	/* Reset PHY */
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_01
	mipi_dsi_host_phy_enable(id, regbase, DISABLE);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	mipi_dsi_host_dphy_dummy_testclk(id, regbase);
#endif
	mipi_dsi_host_dphy_test_clear(id, regbase, TEST_CLEAR);
	mipi_dsi_host_dphy_test_clear(id, regbase, TEST_UNCLEAR);

	/* D-PHY Configuration*/
#ifndef CONFIG_DISP_SPARKLER_DEBUG

	ret = hobot_mipi_tx_dphy_configure(MIPI_DSI_TYPE, (int32_t)id, (int16_t)config->mipiclk, (int16_t)config->lanes, 0);
	if (ret < 0) {
		MIPI_ERR("[P%d]mipi tx dphy configure failed\n", id);
		return ret;
	}
#endif

	/* Enable PHY */
	mipi_dsi_host_phy_enable(id, regbase, ENABLE);

	if(0U == mipi_dsi_host_nocheck) {
		val = mipi_dsi_host_get_phy_status(id, regbase);
		MIPI_INFO("[P%d]PHY Status After Reset: 0x%08X\n", id, val);

		ret = mipi_dsi_host_wait_phy_lock(id, regbase, val, DELAY_US, phy_status_timeout);
		if (ret < 0)
			MIPI_ERR("[P%d]failed to wait phy lock state\n", id);

		ret = mipi_dsi_host_wait_phy_stop_state(id, regbase, val, DELAY_US, phy_status_timeout);
		if (ret < 0)
			MIPI_ERR("[P%d]failed to wait phy clk lane stop state\n", id);

		val = mipi_dsi_host_get_phy_status(id, regbase);
		MIPI_INFO("[P%d]PHY Status: 0x%08X\n", id, val);
	}
	/* Enable PHY Cal*/
	mipi_dsi_host_dphy_cal(id, regbase, lane_rate);

	return ret;
}

static int32_t mipi_dsi_host_init(uint8_t id, void *regbase, struct mipi_dsi_host_cfg_t *config)
{
	int32_t ret = 0;
	if (NULL == config || NULL == regbase) {
		MIPI_ERR("[P%d]invalid input\n", id);
		return -EINVAL;
	}

	if (BIT(MIPI_DSI_HOST_STOP) != dsi_priv[id].status && BIT(MIPI_DSI_HOST_DEINIT) != dsi_priv[id].status) {
		MIPI_ERR("[P%d]mipi dsi can't init, becaus status=0x%x\n", id, dsi_priv[id].status);
		return -EBUSY;
	}

	/* Reset dsi host */
	MIPI_INFO("[P%d]mipi host init begin\n", id);
	mipi_dsi_host_power_ctrl(id, regbase, DISABLE);
	/* Configure n_lanes*/
	mipi_dsi_host_set_lanes(id, regbase, config->lanes);
	/* Configure Interruption Masks*/
	mipi_dsi_host_irq_enable(id, regbase, ENABLE);
	/* eDPI/DPI configuration*/
#ifdef COMMAND_MODE
	ret = mipi_dsi_host_config_edpi(id, regbase, config);
#else
	ret = mipi_dsi_host_config_dpi(id, regbase, config);
#endif
	if (ret < 0) {
		MIPI_ERR("[P%d]failed to config dpi!\n", id);
		return ret;
	}
	ret = mipi_dsi_host_dphy_init(id, regbase, config);
	if (ret < 0) {
		MIPI_ERR("mipi dsi host dphy initialize error!!!");
		return ret;
	}

#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
	if (dsi_priv[id].gp_lanebyte_clk != NULL) {
		//coverity[misra_c_2012_rule_10_7_violation:SUPPRESS], ## violation reason SYSSW_V_10.7_01
		clk_set_rate(dsi_priv[id].gp_lanebyte_clk, (config->mipiclk  / config->lanes / 8UL) * 1000UL * 1000UL);
	}
#endif
	/* Controller power-up*/
	mipi_dsi_host_power_ctrl(id, regbase, ENABLE);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	dsi_priv[id].status = BIT(MIPI_DSI_HOST_INIT);

	return 0;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
int32_t mipi_dsi_host_long_cmd(uint8_t id, void *regbase, struct mipi_dsi_host_long_cmd_t *long_cmd)
{
	int32_t ret = 0;
	uint8_t temp_cmd[MAX_LENGTH] = {0};

	if (NULL == long_cmd || NULL == regbase) {
		MIPI_ERR("[P%d]invalid input\n", id);
		return -EINVAL;
	}

	if (long_cmd->length > MAX_LENGTH) {
		MIPI_ERR("[P%d]too long cmd!\n", id);
		return -EINVAL;
	}

	if (copy_from_user(temp_cmd, long_cmd->data, long_cmd->length)) {
		MIPI_ERR("[P%d]copy long cmd from user failed, len:%d\n", id, long_cmd->length);
		return -EFAULT;
	}
	ret = mipi_dsi_host_write_long_packet(id, regbase, long_cmd->vc, long_cmd->datatype, long_cmd->length, temp_cmd);
	if (ret < 0) {
		MIPI_ERR("[P%d]dsi host send long packet error:%d\n", id, ret);
	}

	return ret;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
int32_t mipi_dsi_host_short_cmd(uint8_t id, void *regbase, struct mipi_dsi_host_short_cmd_t *short_cmd)
{
	int32_t ret = 0;

	if (NULL == short_cmd || NULL == regbase) {
		MIPI_ERR("[P%d]invalid input\n", id);
		return -EINVAL;
	}

	ret = mipi_dsi_host_write_short_packet(id, regbase, short_cmd->vc, short_cmd->datatype,
			short_cmd->cmd, short_cmd->para);
	if (ret < 0) {
		MIPI_ERR("[P%d]dsi host send short packet error\n", id);

	}

	return ret;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
int32_t mipi_dsi_host_read_cmd(uint8_t id, void *regbase, struct mipi_dsi_host_read_cmd_t *read_cmd)
{
	int32_t ret = 0;
	uint8_t temp_data[MAX_LENGTH] = {0};

	if (NULL == read_cmd || NULL == regbase) {
		MIPI_ERR("[P%d]invalid input\n", id);

		return -EINVAL;
	}

	if (read_cmd->rd_length > MAX_LENGTH) {
		MIPI_ERR("[P%d]too long read data!\n", id);

		return -EINVAL;
	}

	ret = mipi_dsi_host_read_packet(id, regbase, read_cmd->cmd, read_cmd->para,
			read_cmd->vc, read_cmd->datatype, read_cmd->rd_length, temp_data);
	if (ret < 0) {
		MIPI_ERR("[P%d]dsi host read packet error\n", id);
		//coverity[misra_c_2012_rule_15_1_violation:SUPPRESS], ## violation reason SYSSW_V_15.1_02
		goto err;
	}
	if (copy_to_user(read_cmd->rd_data, temp_data, read_cmd->rd_length)) {
		MIPI_ERR("[P%d]copy read data failed. size=%d\n", id, read_cmd->rd_length);
		ret = -EFAULT;
	}

err:
	return ret;
}

static int32_t mipi_dsi_host_start(uint8_t id, void *regbase, struct mipi_dsi_host_cfg_t *config)
{
	int32_t ret = 0;

	if (NULL == config || NULL == regbase) {
		MIPI_ERR("[P%d]invalid input\n", id);

		return -EINVAL;
	}

	if (BIT(MIPI_DSI_HOST_INIT) != dsi_priv[id].status && BIT(MIPI_DSI_HOST_STOP) != dsi_priv[id].status) {
		MIPI_WARN("[P%d]mipi dsi can't start, because status=0x%x\n", id, dsi_priv[id].status);
		return -EBUSY;
	}

#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	hobot_mipi_tx_dphy_pll_fusa_ctrl(id, 1U);
	mipi_dsi_host_cmm_ctrl(id, 0U);
#endif

	if (0U == config->cntmode)
		mipi_dsi_host_set_non_cnt_mode(id, regbase);
	mipi_dsi_host_hsclk_ctrl(id, regbase, ENABLE);
	ret = mipi_dsi_host_config_mode(id, regbase, VIDEO_MODE);
	if (ret < 0) {
		MIPI_ERR("[P%d]set video mode failed\n", id);

		return -EFAULT;
	}
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	dsi_priv[id].status = BIT(MIPI_DSI_HOST_START);

	if (dsi_priv[id].fusa_ops.fusa_clear != NULL)
		dsi_priv[id].fusa_ops.fusa_clear(id);
	if (dsi_priv[id].fusa_ops.fusa_start != NULL)
		dsi_priv[id].fusa_ops.fusa_start(id);

	return 0;
}

static int32_t mipi_dsi_host_uninit(uint8_t id, void *regbase)
{
	int32_t ret = 0;

	if (NULL == regbase) {
		MIPI_ERR("[P%d]invalid input\n", id);
		return -EINVAL;
	}

	mipi_dsi_host_irq_enable(id, regbase, DISABLE);
	/* Stop mipi dsi host */
	ret = mipi_dsi_host_config_mode(id, regbase, VIDEO_MODE);
	if (ret < 0) {
		MIPI_ERR("[P%d]set video mode failed\n", id);
		return -EFAULT;
	}
	mipi_dsi_host_hsclk_ctrl(id, regbase, DISABLE);
	mipi_dsi_host_phy_enable(id, regbase, DISABLE);
	mipi_dsi_host_power_ctrl(id, regbase, DISABLE);
#ifdef CONFIG_ARCH_HOBOT_SOC_SIGIP
	camsys_set_tx_fun(id, 0x0);
	mipi_dsi_host_dphy_dummy_testclk(id, regbase);
#endif
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	dsi_priv[id].status = BIT(MIPI_DSI_HOST_DEINIT);

	return 0;
}

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
#define RECORD_IRQ(id, base, type, reg, irq) \
	st = mipi_dsi_host_get_irq((id), base, (reg));\
	if (st) {					\
		MIPI_DBG("[P%d]%s: 0x%x", (id), #type, st);\
		irq->irq[(type)] |= st;\
		mipi_dsi_host_save_curr_irq((id), (type), st);\
	}

/**
 * @brief mipi host interrupt handler
 *
 * @return void
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
 //coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void mipi_dsi_host_irq_func(uint8_t id, void *regbase, struct mipi_dsi_host_irq_t *irq)
{
	uint32_t st = 0;

	if (NULL == irq || NULL == regbase) {
		MIPI_ERR("[P%d]invalid input\n", id);
		return;
	}
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	RECORD_IRQ(id, regbase, MIPI_DSI_HOST_INT0, INT_ST0, irq);
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	RECORD_IRQ(id, regbase, MIPI_DSI_HOST_INT1, INT_ST1, irq);

	return;
}

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define DIAG_FAULTS(id, index, base, type, reg) \
	status = mipi_dsi_host_get_irq(id, base, reg); \
	if (status)									\
		mipi_dsi_host_save_irq(id, index, #type, status, type);


static void mipi_dsi_host_diag_faults(uint8_t id, void *regbase, int32_t index)
{
	uint32_t status = 0;

	if (NULL == regbase) {
		MIPI_ERR("[P%d]invalid input\n", id);
		return;
	}

	DIAG_FAULTS(id, (uint16_t)index, regbase, MIPI_DSI_HOST_INT_AP0, INT_ST0_AP);
	DIAG_FAULTS(id, (uint16_t)index, regbase, MIPI_DSI_HOST_INT_AP1, INT_ST1_AP);
	DIAG_FAULTS(id, (uint16_t)index, regbase, MIPI_DSI_HOST_INT_AP2, INT_ST2_AP);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
void mipi_dsi_host_fusa_clear(uint8_t id, void *regbase)
{
	if (NULL == regbase) {
		MIPI_ERR("[P%d]invalid input\n", id);
		return;
	}

	mipi_dsi_host_diag_faults(id, regbase, -1);
}
#if 0
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
void mipi_dsi_host_dphy_dump(uint8_t id, void *regbase, uint16_t testcode_start, uint16_t testcode_end)
{
	uint32_t val;
	uint32_t cnt;
	uint16_t i, j;
	char buf[BUF_SIZE1];
	char buf2[BUF_SIZE2];

	if (NULL == regbase) {
		MIPI_ERR("[P%d]invalid input\n", id);
		return;
	}

	MIPI_INFO("[P%d]=== dump mipi dsi host dphy %8.8x ~ %8.8x\n", id, testcode_start, testcode_end);
	for(i = testcode_start; i <= testcode_end; i += TEST_CODE_STEP) {
		cnt = 0;
		buf[0] = '\0';
		for(j = 0; j < TEST_CODE_STEP; j++) {
			val = mipi_dsi_host_dphy_testdata_read(id, regbase, i + j);
			snprintf(buf2, sizeof(buf2), "%2.2x ", val);
			strncat(buf, buf2, sizeof(buf2) - 1U);
			if (val != 0U) {
				cnt += 1U;
			}
		}
		if(cnt != 0U)
			MIPI_INFO("[P%d]mipi_dsi_host_phy0 %8.8x: %s", id, i, buf);
	}
}
#endif
struct mipi_dsi_host_priv_s* mipi_dsi_host_get_priv_data(int32_t port)
{
	if (port < 0 || port >= MIPI_DSI_HOST_DEV_NUM) {
		MIPI_ERR("Invalid port number %d, should be 0 or 1.\n", port);
		return NULL;
	}

	return &dsi_priv[port];
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(mipi_dsi_host_get_priv_data);

#ifdef HOBOT_MCU_CAMSYS
static void mipi_dsi_priv_init(int port)
{
	memset(&dsi_priv[port], 0, sizeof(dsi_priv[port]));
	osal_spin_init(&dsi_priv[port].hw_lock);
	dsi_priv[port].regs = camsys_get_dev(DEV_ID_MIPI_DSI_TX0 + port)->base_reg;
	dsi_priv[port].ops = hobot_mipi_dsi_host_hw_ops;
	osal_pr_info("dsi_priv[%d].regs=0x%x\n", port, dsi_priv[port].regs);
	osal_spin_init(get_dsi_io_lock());
}
#endif

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t mipi_dsi_host_fusa_register(int32_t port, struct mipi_dsi_host_fusa_ops *fusa_ops)
{
	struct mipi_dsi_host_priv_s *priv = NULL;

	if (port < 0 || port >= MAX_MIPI_TX) {
		MIPI_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	priv = &dsi_priv[port];
	priv->fusa_ops.fusa_start = fusa_ops->fusa_start;
	priv->fusa_ops.fusa_stop = fusa_ops->fusa_stop;
	priv->fusa_ops.fusa_clear = fusa_ops->fusa_clear;

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(mipi_dsi_host_fusa_register);

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t mipi_dsi_host_fusa_unregister(int32_t port)
{
	struct mipi_dsi_host_priv_s *priv = NULL;

	if (port < 0 || port >= MAX_MIPI_TX) {
		MIPI_ERR("Invalid port number.\n");
		return -EINVAL;
	}

	priv = &dsi_priv[port];
	priv->fusa_ops.fusa_start = NULL;
	priv->fusa_ops.fusa_stop = NULL;
	priv->fusa_ops.fusa_clear = NULL;

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
EXPORT_SYMBOL(mipi_dsi_host_fusa_unregister);


//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
struct mipi_dsi_host_priv_s* hb_mipi_dsi_host_register(int32_t port,
						struct device *dev)
{
	struct mipi_dsi_host_priv_s *priv;
	uint64_t flags = 0;

	if (port < 0 || port >= MAX_MIPI_TX) {
		MIPI_ERR("Invalid port number.\n");
		return NULL;
	}

#ifdef HOBOT_MCU_CAMSYS
	mipi_dsi_priv_init(port);
#endif

	priv = &dsi_priv[port];
	osal_spin_lock_irqsave(&priv->hw_lock, &flags);
	if (priv->hw_status & MIPI_DSI_HOST_USED) {
		MIPI_ERR("[P%d]This mipi dev is used.\n", port);
		osal_spin_unlock_irqrestore(&priv->hw_lock, &flags);
		return NULL;
	}
	priv->port = port;
	priv->hw_status = MIPI_DSI_HOST_USED;
	priv->cur_dev = dev;
	osal_spin_unlock_irqrestore(&priv->hw_lock, &flags);

	return priv;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hb_mipi_dsi_host_register);
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
int32_t hb_mipi_dsi_host_unregister(struct mipi_dsi_host_priv_s *priv)
{
	uint64_t flags = 0;

	if (IS_ERR_OR_NULL(priv)) {
		MIPI_ERR("mipi dsi host priv is NULL.\n");
		return -EINVAL;
	}

	osal_spin_lock_irqsave(&priv->hw_lock, &flags);
	priv->port = -1;
	priv->hw_status = MIPI_DSI_HOST_IDLE;
	priv->cur_dev = NULL;
	osal_spin_unlock_irqrestore(&priv->hw_lock, &flags);

	return 0;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(hb_mipi_dsi_host_unregister);
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
int32_t mipi_dsi_host_clock_configure(struct mipi_dsi_host_priv_s *priv, struct clk* dsi_clk, uint64_t freq)
{
	int32_t ret = 0;
	uint64_t orig_freq;
	//coverity[misra_c_2012_rule_11_2_violation:SUPPRESS], ## violation reason SYSSW_V_11.2_01
	if (IS_ERR_OR_NULL(dsi_clk)) {
		MIPI_ERR("[P%d]clk is invalid.\n", priv->port);
		return -ENOMEM;
	}

	if (freq == 0U) {
		clk_disable_unprepare(dsi_clk);
		return ret;
	}


	orig_freq = clk_get_rate(dsi_clk);
	if (orig_freq != freq) {
		clk_set_rate(dsi_clk, freq);
	}

	if (!__clk_is_enabled(dsi_clk)) {
		ret = clk_prepare_enable(dsi_clk);
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("New clk rate = %ld\n", clk_get_rate(dsi_clk));

	return ret;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(mipi_dsi_host_clock_configure);

int32_t dsi_color_coding_to_ide_format(uint32_t color_coding)
{
	enum rgb2yuv_output_dt_e fmt;

	switch (color_coding) {
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		case  MIPI_DSI_DPI_COLOR_CODE_16BIT_CONFIG1:
			fmt = RGB2YUV_OUT_DT_RGB565_CONFIG1;
			break;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		case  MIPI_DSI_DPI_COLOR_CODE_16BIT_CONFIG2:
			fmt = RGB2YUV_OUT_DT_RGB565_CONFIG2;
			break;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		case MIPI_DSI_DPI_COLOR_CODE_16BIT_CONFIG3:
			fmt = RGB2YUV_OUT_DT_RGB565_CONFIG3;
			break;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		case  MIPI_DSI_DPI_COLOR_CODE_18BIT_CONFIG1:
			fmt = RGB2YUV_OUT_DT_RGB666_CONFIG1;
			break;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		case  MIPI_DSI_DPI_COLOR_CODE_18BIT_CONFIG2:
			fmt = RGB2YUV_OUT_DT_RGB666_CONFIG2;
			break;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		case  MIPI_DSI_DPI_COLOR_CODE_24BIT:
			fmt = RGB2YUV_OUT_DT_RGB888;
			break;
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		case MIPI_DSI_DPI_COLOR_CODE_16BIT_YCC422:
			fmt = RGB2YUV_OUT_DT_YCC422_16BIT;
			break;
		default:
			fmt = RGB2YUV_OUT_DT_RGB888;
			MIPI_WARN("DSI color no match rgb2yuv out type[%d], use default[%d] \n", color_coding, fmt);
	}

	return (int32_t)fmt;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(dsi_color_coding_to_ide_format);

struct mipi_dsi_host_hw_ops hobot_mipi_dsi_host_hw_ops = {
	.init = mipi_dsi_host_init,	//int mipi_dsi_host_init(uint8_t id, void *regbase, void *phy_regbase, struct mipi_dsi_host_cfg_t *config)
	.deinit = mipi_dsi_host_uninit,	//int mipi_dsi_host_uninit(uint8_t id, void *regbase)
	.start = mipi_dsi_host_start,	//int mipi_dsi_host_start(uint8_t id, void *regbase, struct mipi_dsi_host_cfg_t *config)
	.stop = mipi_dsi_host_stop,	//int mipi_dsi_host_stop(uint8_t id, void *regbase)
};
