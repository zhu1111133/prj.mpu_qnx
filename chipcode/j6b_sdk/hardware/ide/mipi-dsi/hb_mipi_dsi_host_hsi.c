/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#include "osal.h"

#include "hb_mipi_common.h"
#include "hb_mipi_tx_dphy_drv.h"
#include "hb_mipi_dsi_host_hsi.h"

#ifdef  MIPI_PRINT_INFO
#undef MIPI_PRINT_INFO
#endif
#define MIPI_PRINT_INFO "MIPI DSI HSI"


/* CMD datatype*/
#define DCS_SHORT_WRITE_NO_PARAM			(0x05U)
#define DCS_SHORT_WRITE_ONE_PARAM			(0x15U)
#define DCS_LONG_WRITE					(0x39U)
#define DCS_READ_NO_PARAM				(0x06U)
#define GENERIC_SHORT_WRITE_NO_PARAM			(0x03U)
#define GENERIC_SHORT_WRITE_ONE_PARAM			(0x13U)
#define GENERIC_SHORT_WRITE_TWO_PARAM			(0x23U)
#define GENERIC_LONG_WRITE				(0x29U)
#define GENERIC_READ_NO_PARAM				(0x04U)
#define GENERIC_READ_ONE_PARAM				(0x14U)
#define GENERIC_READ_TWO_PARAM				(0x24U)

#define HSA_TIME					(16U)
#define HBP_TIME					(100U)
#define VSA_LINES					(16U)
#define VBP_LINES					(100U)
#define VFP_LINES					(100U)

#define PRECISION_FACTOR				(1000U)
#define VIDEO_PACKET_OVERHEAD				(6U) /* HEADER (4 bytes) + CRC (2 bytes) */
#define NULL_PACKET_OVERHEAD 				(6U) /* HEADER (4 bytes) + CRC (2 bytes) */
#define MAX_NULL_SIZE					(1023U)
#define FIFO_DEPTH					(1096U)
#define WORD_LENGTH					(4U) /* bytes (32bit registers) */

#define MAX_CLK_LP2HS_CYCLES				(181U)
#define MAX_CLK_HS2LP_CYCLES				(66U)
#define MAX_LP2HS_CYCLES				(153U)
#define MAX_HS2LP_CYCLES				(50U)
#define MAX_TIMEOUT_DIV					(0x80U)
#define MIN_TIMEOUT_DIV					(2U)

#define MAX_TX_ESC_CLOCK				(20U) // TX_ESC_CLOCK must be less than 20MHz

#define SET_COLUMN_ADDRESS				(0x2AU)
#define SET_PAGE_ADDRESS				(0x2BU)
#define SET_TEAR_ON					(0x35U)
#define SET_PIXEL_FORMAT				(0x3AU)

#define PIXEL_FORMAT_16BPP				(0x5U)
#define PIXEL_FORMAT_18BPP				(0x6U)
#define PIXEL_FORMAT_24BPP				(0x7U)

#define PACKET_SIZE					(7U)
#define INTR_NAME_LENGTH				(100U)
#define INT_MSK						(0xffffffff)
#define PHY_CAL_THR					(1500U)
#define DSI_TOLERANCE_PERCENT				(10U)
#define DSI_100_PERCENT					(100U)
#ifndef BITS_PER_BYTE
#define BITS_PER_BYTE					(8U)
#endif

#define DELAY_US					(1000U)
#define TIMEOUT_US					(20000U)
#define NO_TIMEOUT_US					(0xFFFFFFFFU)
#define SHADOW_UPDATE_TIMEOUT_US			(60000U)

#define MIN_LONG_PKT_SIZE				(3U)

#define CONFIG_BY_DISPLAY_TIMING			(1U)

#define mipi_dsi_set_field_val(rv, f, fv) {\
	mipi_set_field_val(rv, (uint32_t)fv, mipi_dsi_host_fields[f].field_offset, mipi_dsi_host_fields[f].field_length);\
}

#define mipi_dsi_get_field_val(v, f) \
	mipi_get_field_val(v, mipi_dsi_host_fields[f].field_offset, mipi_dsi_host_fields[f].field_length)

//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
#define mipi_read_poll_timeout(id, regbase, reg, val, cond, delay_us, timeout_us)	\
({																			\
	bool notimeout = 0;												\
	uint32_t t = (timeout_us);												\
	if (t == NO_TIMEOUT_US) {												\
		notimeout = 1;												\
	}																		\
	(val) = mipi_dsi_read_reg((id), (regbase), (reg));								\
	MIPI_DBG("[P%d]Polling Value: 0x%08X\n", (id), (val));				\
	while (!(cond) && (t > 0U || notimeout)) {								\
		(val) = mipi_dsi_read_reg((id), (regbase), (reg));							\
		MIPI_DBG("[P%d]Waiting Value: 0x%08X\n", (id), (val));			\
		osal_usleep((delay_us));								\
		t -= (delay_us);														\
	}																		\
	(cond) ? 0 : -EPERM;													\
})

//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define _IRQ_NAME_REG(reg) #reg, reg
//coverity[misra_c_2012_rule_20_10_violation:SUPPRESS], ## violation reason SYSSW_V_20.10_01
#define IRQ_REG(name) MIPI_DSI_HOST_R_##name

struct dsi_intr_mask_t {
	char	 name[INTR_NAME_LENGTH];
	enum mipi_dsi_host_reg_name reg;
	uint32_t unmask;
};

static osal_spinlock_t dsi_io_lock;

//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static struct dsi_intr_mask_t g_intr_mask[] =
{
	{_IRQ_NAME_REG(MIPI_DSI_HOST_R_INT_MSK0), 0x001fffff},
	{_IRQ_NAME_REG(MIPI_DSI_HOST_R_INT_MSK1), 0x001bffff},
};


struct mipi_dsi_fmt_map_t {
	enum mipi_dsi_dpi_color_coding_e color_coding;
	struct mipi_dsi_host_format_info_t info;
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
static struct mipi_dsi_fmt_map_t  fmt_info_map[] =
{	/* dpi_color_coding                             format                         bpp align*/
	{ MIPI_DSI_DPI_COLOR_CODE_16BIT_CONFIG1,        { DSI_FMT_RGB565_PACKED,            16, 1 }},
	{ MIPI_DSI_DPI_COLOR_CODE_16BIT_CONFIG2,        { DSI_FMT_RGB565_PACKED,            16, 1 }},
	{ MIPI_DSI_DPI_COLOR_CODE_16BIT_CONFIG3,        { DSI_FMT_RGB565_PACKED,            16, 1 }},
	{ MIPI_DSI_DPI_COLOR_CODE_18BIT_CONFIG1,        { DSI_FMT_RGB666_PACKED,            18, 4 }},
	{ MIPI_DSI_DPI_COLOR_CODE_18BIT_CONFIG2,        { DSI_FMT_RGB666_LOOSELY_PACKED,    18, 1 }},
	{ MIPI_DSI_DPI_COLOR_CODE_24BIT,                { DSI_FMT_RGB888_PACKED,            24, 2 }},
	{ MIPI_DSI_DPI_COLOR_CODE_20BIT_YCC422_LOOSELY, { DSI_FMT_YCC422_20_LOOSELY_PACKED, 20, 2 }},
	{ MIPI_DSI_DPI_COLOR_CODE_24BIT_YCC422,         { DSI_FMT_YCC422_24_PACKED,         24, 2 }},
	{ MIPI_DSI_DPI_COLOR_CODE_16BIT_YCC422,         { DSI_FMT_YCC422_16_PACKED,         16, 2 }},
	{ MIPI_DSI_DPI_COLOR_CODE_30BIT,                { DSI_FMT_RGB101010_PACKED,         30, 1 }},
	{ MIPI_DSI_DPI_COLOR_CODE_36BIT,                { DSI_FMT_RGB121212_PACKED,         36, 1 }},
	{ MIPI_DSI_DPI_COLOR_CODE_12BIT_YCC420,         { DSI_FMT_YCC420_PACKED,            12, 2 }},
	{ MIPI_DSI_DPI_COLOR_CODE_DSC24,                { DSI_FMT_COMPRESS,                 24, 1 }},
};
//coverity[misra_c_2012_rule_8_9_violation:SUPPRESS],  ## violation reason SYSSW_V_8.9_03
//coverity[misra_c_2012_rule_9_3_violation:SUPPRESS],  ## violation reason SYSSW_V_9.3_01
static enum mipi_dsi_host_reg_name irq_reg[INT_NAME_MAX] = {
	IRQ_REG(INT_ST0),
	IRQ_REG(INT_ST1),
};

void dsi_io_lock_init(void)
{
	osal_spin_init(&dsi_io_lock);
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
uint32_t mipi_dsi_read_reg(uint32_t id, void *regbase, enum mipi_dsi_host_reg_name reg)
{
	if (NULL == regbase) {
		MIPI_ERR("[P%d]regbase is NULL, cannot read reg!!\n", id);

		return 0;
	}
	if (reg >= MIPI_DSI_HOST_REG_CNT) {
		MIPI_ERR("[P%d]Unsupported reg enum: %d\n", id, reg);

		return 0;
	}
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
	return mipi_read_reg(regbase, mipi_dsi_host_regs[reg].offset);
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
void mipi_dsi_write_reg(uint32_t id, void *regbase, enum mipi_dsi_host_reg_name reg, uint32_t value)
{
	if (NULL == regbase) {
		MIPI_ERR("[P%d]regbase is NULL, cannot write reg!!\n", id);

		return;
	}
	if (reg >= MIPI_DSI_HOST_REG_CNT) {
		MIPI_ERR("[P%d]Unsupported reg enum: %d\n", id, reg);

		return;
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]Set register [0x%x]: 0x%x\n", id, mipi_dsi_host_regs[reg].offset, value);
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
	mipi_write_reg(regbase, mipi_dsi_host_regs[reg].offset, value);
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
uint32_t mipi_dsi_read_field(uint32_t id, void *regbase, enum mipi_dsi_host_field_name field)
{
	uint32_t val = 0;
	const struct mipi_reg_field_info_t *info = NULL;

	if (NULL == regbase) {
		MIPI_ERR("[P%d]regbase is NULL, cannot read field!!\n", id);
		return 0;
	}
	if (field >= MIPI_DSI_HOST_REG_FIELD_CNT) {
		MIPI_ERR("[P%d]Unsupported field enum: %d\n", id, field);
		return 0;
	}

	info = &mipi_dsi_host_fields[field];
	osal_spin_lock(&dsi_io_lock);
	switch (info->access) {
		case ACC_WO:
		case ACC_WC:
		case ACC_NONE:
		case ACC_MAX:
			break;
		default:
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
			mipi_read_field(regbase, info->reg_offset, info->field_offset, info->field_length);
			break;
	}
	osal_spin_unlock(&dsi_io_lock);

	return val;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
void mipi_dsi_write_field(uint32_t id, void *regbase, enum mipi_dsi_host_field_name field, uint32_t field_value)
{
#ifndef DEBUG_ONLY
	uint32_t val = 0;
#endif
	const struct mipi_reg_field_info_t *info = NULL;

	if (NULL == regbase) {
		MIPI_ERR("[P%d]regbase is NULL, cannot write field!!\n", id);
		return;
	}
	if (field >= MIPI_DSI_HOST_REG_FIELD_CNT) {
		MIPI_ERR("[P%d]Unsupported field enum: %d\n", id, field);
		return;
	}

	info = &mipi_dsi_host_fields[field];
	osal_spin_lock(&dsi_io_lock);
	switch (info->access) {
		case ACC_RO:
		case ACC_RC:
		case ACC_NONE:
		case ACC_MAX:
			break;
		default:
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
			MIPI_DBG("[P%d]Set register field [0x%x][%d:%d]: 0x%x\n", id,
					info->reg_offset, info->field_offset + info->field_length - 1U, info->field_offset, field_value);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
			mipi_write_field(regbase, info->reg_offset, info->field_offset, info->field_length, field_value);
			break;
	}
	osal_spin_unlock(&dsi_io_lock);
}

void mipi_dsi_host_irq_enable(uint32_t id, void *regbase, uint32_t enable)
{
	uint32_t i;
	uint32_t temp = 0;

	for (i = 0; i < sizeof(g_intr_mask) / sizeof(struct dsi_intr_mask_t); i++) {
		temp = mipi_dsi_read_reg(id, regbase, g_intr_mask[i].reg);
		temp &= ~(INT_MSK);
		if (enable)
			temp |= g_intr_mask[i].unmask;
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		MIPI_DBG("[P%d]Mask %s to 0x%x\n", id, g_intr_mask[i].name, g_intr_mask[i].reg);
		mipi_dsi_write_reg(id, regbase, g_intr_mask[i].reg, temp);
	}

	return;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
void mipi_dsi_host_config_pkt(uint32_t id, void *regbase, struct mipi_dsi_host_pkt_cfg_t *cfg)
{
	uint32_t vid_null_size = 0;
	uint32_t vid_num_chunks = 1;
	uint32_t bytes_left = 0;
	uint32_t width = cfg->width;
	uint32_t vid_pkt_size = width;
	uint32_t hline = cfg->hline;
	uint32_t pixel_clock = cfg->pixel_clock;
	uint32_t mipiclk = cfg->mipiclk;
	uint32_t align_factor = cfg->align_factor;
	uint32_t bpp = cfg->bpp;
	uint32_t remained = 0, more_than_total = 0;
	uint32_t total_bits = hline * bpp;
	uint32_t chunks_bits = 0;

	/* known conditions:
	 * (1) lanebyteclkperiod = 1 / (mipiclk * PRECISION_FACTOR / number_of_lanes / BITS_PER_BYTE)
	 * = BITS_PER_BYTE * number_of_lanes / (mipiclk * PRECISION_FACTOR)
	 * (2) dpipclkperiod = 1 / pixel_clock
	 * (3) pixels_per_line = width
	 * (4) vid_pkt_size * vid_num_chunks = pixels_per_line
	 * (5) VIDEO_PACKET_OVERHEAD = 6
	 * (6) NULL_PACKET_OVERHEAD = 6
	 * (7) BITS_PER_BYTE = 8
	 * (8) vid_pkt_size should be multiple of align_factor
	 * 1. disable null packet:
	 * lanebyteclkperiod * vid_num_chunks * (vid_pkt_size * bytes_per_pixel + VIDEO_PACKET_OVERHEAD) / number_of_lanes
	 * = pixels_per_line * dpipclkperiod
	 * lanebyteclkperiod * vid_num_chunks * (vid_pkt_size * bytes_per_pixel + VIDEO_PACKET_OVERHEAD) / number_of_lanes
	 * <= hline * dpipclkperiod
	 * ==>
	 * vid_pkt_size >= width * VIDEO_PACKET_OVERHEAD * pixel_clock * BITS_PER_BYTE / \
	 * (hline * mipiclk * PRECISION_FACTOR  - width * bpp * pixel_clock)
	 * 2. Enable null packet:
	 * lanebyteclkperiod * vid_num_chunks * \
	 * (vid_pkt_size * bytes_per_pixel + VIDEO_PACKET_OVERHEAD + vid_null_size + NULL_PACKET_OVERHEAD) / number_of_lanes
	 * = pixels_per_line * dpipclkperiod
	 * (vid_pkt_size * bytes_per_pixel + VIDEO_PACKET_OVERHEAD + vid_null_size + NULL_PACKET_OVERHEAD) / number_of_lanes
	 * <= hline * dpipclkperiod
	 * ==>
	 * vid_pkt_size >= (width * pixel_clock * BITS_PER_BYTE *
	 * (VIDEO_PACKET_OVERHEAD + vid_null_size + NULL_PACKET_OVERHEAD)) / \
	 * (hline * mipiclk * PRECISION_FACTOR - width * bpp * pixel_clock)
	 * */

	if (cfg->video_mode != MIPI_DSI_MODE_VIDEO_BURST_M) {
		/* Assume no null packets*/
		vid_pkt_size = (width * VIDEO_PACKET_OVERHEAD * pixel_clock * (uint32_t)BITS_PER_BYTE)
			/ (hline * mipiclk * PRECISION_FACTOR  - width * bpp * pixel_clock);
		if (vid_pkt_size <= width) {
			if (0U == vid_pkt_size)
				vid_pkt_size = 1;
			vid_num_chunks = cfg->width / vid_pkt_size;
			chunks_bits = (vid_pkt_size * bpp + VIDEO_PACKET_OVERHEAD * (uint32_t)BITS_PER_BYTE) * vid_num_chunks;
			remained = ((vid_pkt_size % align_factor != 0U) || (cfg->width % vid_pkt_size != 0U)) ? 1u : 0u;
			more_than_total = (chunks_bits > total_bits) ? 1u : 0u;

			while (more_than_total != 0U || remained != 0U) {
				vid_pkt_size++;
				vid_num_chunks = cfg->width / vid_pkt_size;
				chunks_bits = (vid_pkt_size * bpp + VIDEO_PACKET_OVERHEAD * (uint32_t)BITS_PER_BYTE) * vid_num_chunks;
				remained = ((vid_pkt_size % align_factor != 0U) || (cfg->width % vid_pkt_size != 0U)) ? 1u : 0u;
				more_than_total = (chunks_bits > total_bits) ? 1u : 0u;
			}

			bytes_left = (total_bits - chunks_bits) / (uint32_t)BITS_PER_BYTE;
			if (bytes_left > (NULL_PACKET_OVERHEAD * vid_num_chunks)) {
				vid_null_size = bytes_left / vid_num_chunks - NULL_PACKET_OVERHEAD;
				vid_null_size = vid_null_size > MAX_NULL_SIZE ? MAX_NULL_SIZE : vid_null_size;
			}
		} else {
			vid_pkt_size = width;
		}
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]video mode:%d, pkt_size:%d, chunk_num:%d, null_size:%d\n", id,
			cfg->video_mode, vid_pkt_size, vid_num_chunks, vid_null_size);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_VID_PKT_SIZE, vid_pkt_size);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_VID_NUM_CHUNKS, vid_num_chunks);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_VID_NULL_SIZE, vid_null_size);
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
int32_t mipi_dsi_host_set_video_trans_mode(uint32_t id, void *regbase,
		enum mipi_dsi_video_mode_e trans_mode, uint32_t vid_lpcmd_en)
{
	uint32_t val = 0;

	if (trans_mode >= MIPI_DSI_HOST_VIDEO_MAX_M) {
		MIPI_ERR("[P%d]Unsupported trans mode: %d\n", id, trans_mode);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]video trans mode:%d\n", id, trans_mode);
	val = mipi_dsi_read_reg(id, regbase, MIPI_DSI_HOST_R_VID_MODE_CFG);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_VID_MODE_CFG_F_LP_HFP_EN, ENABLE);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_VID_MODE_CFG_F_LP_HBP_EN, ENABLE);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_VID_MODE_CFG_F_LP_VACT_EN, ENABLE);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_VID_MODE_CFG_F_LP_VFP_EN, ENABLE);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_VID_MODE_CFG_F_LP_VBP_EN, ENABLE);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_VID_MODE_CFG_F_LP_VSA_EN, ENABLE);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_VID_MODE_CFG_F_VID_MODE_TYPE, trans_mode);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_VID_MODE_CFG_F_LP_CMD_EN, (uint32_t)vid_lpcmd_en);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_VID_MODE_CFG, val);

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t mipi_dsi_host_config_vpg(uint32_t id, void *regbase, uint32_t enable_vpg, enum mipi_dsi_vpg_orien_e orien)
{
	uint32_t val = 0;

	if (orien >= VPG_ORIEN_MAX) {
		MIPI_ERR("[P%d]Unsupported color bar orien: %d\n", id, orien);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]enable_vpg:%d, orien:%d\n", id, enable_vpg, orien);
	val = mipi_dsi_read_reg(id, regbase, MIPI_DSI_HOST_R_VID_MODE_CFG);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_VID_MODE_CFG_F_VPG_MODE, VPG_MODE_COLORBAR);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_VID_MODE_CFG_F_VPG_ORIENTATION, orien);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_VID_MODE_CFG_F_VPG_EN, enable_vpg);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_VID_MODE_CFG, val);

	return 0;
}

static int32_t mipi_dsi_host_ensure_cmd_mode(uint32_t id, void *regbase)
{
	int32_t ret = 0;

	if ((uint32_t)CMD_MODE != mipi_dsi_read_reg(id, regbase, MIPI_DSI_HOST_R_MODE_CFG)) {
		ret = mipi_dsi_host_config_mode(id, regbase, CMD_MODE);
		if (ret < 0) {
			MIPI_ERR("[P%d]failed to set cmd mode", id);
			return ret;
		}
	}

	return ret;
}

int32_t mipi_dsi_host_config_mode(uint32_t id, void *regbase, enum mipi_dsi_work_mode_e mode)
{
	if (mode >= WORK_MODE_MAX) {
		MIPI_ERR("[P%d]Unsupported mode: %d\n", id, mode);
		return -EINVAL;
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]set to mode:%d", id ,mode);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_MODE_CFG, (uint32_t)mode);

	return 0;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
void mipi_dsi_host_dphy_test_clock(uint32_t id, void *regbase, enum mipi_dsi_test_clk_st_e state)
{
	if (state >= CLK_MODE_MAX) {
		MIPI_ERR("[P%d]Unsupported clk state: %d\n", id, state);
		return;
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]set test clock:%d", id, state);
	mipi_dsi_write_field(id, regbase, MIPI_DSI_HOST_R_PHY_TST_CTRL0_F_PHY_TESTCLK, (uint32_t)state);
}

void mipi_dsi_host_dphy_test_clear(uint32_t id, void *regbase, enum mipi_dsi_test_clr_st_e state)
{
	if (state >= CLR_MODE_MAX) {
		MIPI_ERR("[P%d]Unsupported clear state: %d\n", id, state);
		return;
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]set test clear:%d\n", id, state);
	mipi_dsi_write_field(id, regbase, MIPI_DSI_HOST_R_PHY_TST_CTRL0_F_PHY_TESTCLR, (uint32_t)state);
}

static void mipi_dsi_host_dphy_test_en(uint32_t id, void *regbase, uint32_t type)
{
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]dphy testen:%d\n", id, type);
	mipi_dsi_write_field(id, regbase, MIPI_DSI_HOST_R_PHY_TST_CTRL1_F_PHY_TESTEN, type);
}

static void mipi_dsi_host_dphy_test_datain(uint32_t id, void *regbase, uint32_t value)
{
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]dphy test datain:0x%x\n", id, value);
	mipi_dsi_write_field(id, regbase, MIPI_DSI_HOST_R_PHY_TST_CTRL1_F_PHY_TESTDIN, value);
}

static uint32_t mipi_dsi_host_dphy_test_dataout(uint32_t id, void *regbase)
{
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]dphy test dataout\n", id);

	return mipi_dsi_read_field(id, regbase, MIPI_DSI_HOST_R_PHY_TST_CTRL1_F_PHT_TESTDOUT);
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
uint8_t mipi_dsi_host_dphy_testdata_read(uint32_t id, void *regbase, uint16_t testcode)
{
	uint32_t regv = 0;
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]start to read dphy testcode:0x%x\n", id, testcode);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_PHY_TST_CTRL0, DPHY_TEST_CLK_RESETN);	/*set testclk to low*/
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_PHY_TST_CTRL1, DPHY_TEST_EN_RESETN);	/*set testen to low*/
	mipi_dsi_host_dphy_test_en(id, regbase, EN_WRITEADDR);							/*set testen to high*/
	mipi_dsi_host_dphy_test_clock(id, regbase, CLK_HIGH);							/*set testclk to high*/
	mipi_dsi_host_dphy_test_datain(id, regbase, 0x00);								/*place 0x00 in testdin*/
	mipi_dsi_host_dphy_test_clock(id, regbase, CLK_LOW);							/*set testclk to low*/
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_PHY_TST_CTRL1, DPHY_TEST_EN_RESETN);	/*set testen to low*/
	mipi_dsi_host_dphy_test_datain(id, regbase, (uint32_t)BIT_15_8((uint32_t)testcode));				/*place the testcode MSBs in testdin*/
	mipi_dsi_host_dphy_test_clock(id, regbase, CLK_HIGH);							/*set testclk to high*/

	mipi_dsi_host_dphy_test_clock(id, regbase, CLK_LOW);							/*set testclk to low*/
	mipi_dsi_host_dphy_test_en(id, regbase, EN_WRITEADDR);							/*set testen to high*/
	mipi_dsi_host_dphy_test_clock(id, regbase, CLK_HIGH);							/*set testclk to high*/
	mipi_dsi_host_dphy_test_datain(id, regbase, (uint32_t)BIT_7_0((uint32_t)testcode));					/*place the testcode LSBs in testdin*/
	mipi_dsi_host_dphy_test_clock(id, regbase, CLK_LOW);							/*set testclk to low*/
	mipi_dsi_host_dphy_test_en(id, regbase, EN_WRITEDATA);							/*set testen to low*/

	regv = mipi_dsi_host_dphy_test_dataout(id, regbase);
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]finish to read dphy test code:0x%x, regv: 0x%x\n", id, testcode, regv);

	return (uint8_t)regv;
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(mipi_dsi_host_dphy_testdata_read);
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
void mipi_dsi_host_dphy_testdata(uint32_t id, void *regbase, uint16_t testcode, uint8_t testdata)
{
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]start to write dphy testcode:0x%04x 0x%02x\n", id, testcode, testdata);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_PHY_TST_CTRL0, DPHY_TEST_CLK_RESETN);	/*set testclk to low*/
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_PHY_TST_CTRL1, DPHY_TEST_EN_RESETN);	/*set testen to low*/
	mipi_dsi_host_dphy_test_en(id, regbase, EN_WRITEADDR);							/*set testen to high*/
	mipi_dsi_host_dphy_test_clock(id, regbase, CLK_HIGH);							/*set testclk to high*/
	mipi_dsi_host_dphy_test_datain(id, regbase, 0x00);								/*place 0x00 in testdin*/
	mipi_dsi_host_dphy_test_clock(id, regbase, CLK_LOW);							/*set testclk to low*/
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_PHY_TST_CTRL1, DPHY_TEST_EN_RESETN);	/*set testen to low*/
	mipi_dsi_host_dphy_test_datain(id, regbase, (uint32_t)BIT_15_8((uint32_t)testcode));				/*place the testcode MSBs in testdin*/
	mipi_dsi_host_dphy_test_clock(id, regbase, CLK_HIGH);							/*set testclk to high*/

	mipi_dsi_host_dphy_test_clock(id, regbase, CLK_LOW);							/*set testclk to low*/
	mipi_dsi_host_dphy_test_en(id, regbase, EN_WRITEADDR);							/*set testen to high*/
	mipi_dsi_host_dphy_test_clock(id, regbase, CLK_HIGH);							/*set testclk to high*/
	mipi_dsi_host_dphy_test_datain(id, regbase, (uint32_t)BIT_7_0((uint32_t)testcode));					/*place the testcode LSBs in testdin*/
	mipi_dsi_host_dphy_test_clock(id, regbase, CLK_LOW);							/*set testclk to low*/
	mipi_dsi_host_dphy_test_en(id, regbase, EN_WRITEDATA);							/*set testen to low*/

	mipi_dsi_host_dphy_test_datain(id, regbase, (uint32_t)BIT_7_0((uint32_t)testdata));					/*place the testdata in testdin*/
	mipi_dsi_host_dphy_test_clock(id, regbase, CLK_HIGH);							/*set testclk to high*/
	mipi_dsi_host_dphy_test_clock(id, regbase, CLK_LOW);							/*set testclk to low*/
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]finish to write dphy test code:0x%x, data: 0x%x\n", id, testcode, testdata);
}
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
//coverity[misra_c_2012_rule_5_1_violation:SUPPRESS], ## violation reason SYSSW_V_5.1_01
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
EXPORT_SYMBOL(mipi_dsi_host_dphy_testdata);

/* @brief: Get lane byte clock cycles
 *
 */
static uint32_t mipi_dsi_host_get_h_time(int32_t mipiclk, uint16_t lanes,
		uint32_t pixel_clock, uint32_t h_pixels, uint32_t bpp)
{
#if CONFIG_BY_DISPLAY_TIMING
	/* h_pixels refer to display timing requirement
	 * time = h_pixels * bpp / mipiclk
	 * lanebyteclk = mipiclk / lanes / BITS_PER_BYTE
	 * h_time = time / lanebyteclkperiod = time * lanebyteclk
	 * = pixels * bpp / mipiclk * (mipiclk / lanes / BITS_PER_BYTE)
	 * = pixels * bpp / (lanes * BITS_PER_BYTE)
	 */
	return h_pixels * bpp / (lanes * (uint32_t)BITS_PER_BYTE);
#else
	/* h_pixels refer to dpi pixels from display controller*/
	uint32_t frac, time;

	time = h_pixels * mipiclk * PRECISION_FACTOR / lanes / BITS_PER_BYTE;

	frac = time % pixel_clock;
	time = time / pixel_clock;
	if (frac)
		time++;

	return time;
#endif
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
void mipi_dsi_host_en_bta(uint32_t id, void *regbase)
{
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]enable bta\n", id);
	mipi_dsi_write_field(id, regbase, MIPI_DSI_HOST_R_PCKHDL_CFG_F_BTA_EN, ENABLE);
}

static void mipi_dsi_host_gen_rx_ecc(uint32_t id, void *regbase)
{
	mipi_dsi_write_field(id, regbase, MIPI_DSI_HOST_R_PCKHDL_CFG_F_ECC_RX_EN, ENABLE);
}

static void mipi_dsi_host_gen_rx_crc(uint32_t id, void *regbase)
{
	mipi_dsi_write_field(id, regbase, MIPI_DSI_HOST_R_PCKHDL_CFG_F_CRC_RX_EN, ENABLE);
}

static void mipi_dsi_host_gen_eotp_rx_en(uint32_t id, void *regbase, uint16_t eotp_rx_en)
{
	mipi_dsi_write_field(id, regbase, MIPI_DSI_HOST_R_PCKHDL_CFG_F_EOTP_RX_EN, eotp_rx_en);
}

static void mipi_dsi_host_gen_eotp_tx_en(uint32_t id, void *regbase, uint16_t eotp_tx_en)
{
	mipi_dsi_write_field(id, regbase, MIPI_DSI_HOST_R_PCKHDL_CFG_F_EOTP_TX_EN, eotp_tx_en);
}

void mipi_dsi_host_tx_escape_divsion(uint32_t id, void *regbase, uint32_t lane_rate)
{
	/*lane_rate / BITS_PER_BYTE / esc_clk_division < MAX_TX_ESC_CLOCK
	 * -> esc_clk_division > lane_rate / BITS_PER_BYTE / MAX_TX_ESC_CLOCK*/
	uint32_t esc_clk_division = (lane_rate / (uint32_t)BITS_PER_BYTE) / MAX_TX_ESC_CLOCK;
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]lane rate:%d, set tx esc_clk_division:%d\n", id, lane_rate, esc_clk_division);
	mipi_dsi_write_field(id, regbase, MIPI_DSI_HOST_R_CLKMGR_CFG_F_TX_ESC_CLK_DIVISION, esc_clk_division);
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
void mipi_dsi_host_timeout_division(uint32_t id, void *regbase, uint32_t to_clk_division)
{
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]set to_clk_division:%d\n", id, to_clk_division);
	mipi_dsi_write_field(id, regbase, MIPI_DSI_HOST_R_CLKMGR_CFG_F_TO_CLK_DIVISION, to_clk_division);
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
void mipi_dsi_host_timeout_counter(uint32_t id, void *regbase, uint32_t hstx_to_cnt, uint32_t lprx_to_cnt)
{
	uint32_t val = 0;
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]set hstx_to_cnt:%d, lprx_to_cnt:%d\n", id, hstx_to_cnt, lprx_to_cnt);
	val = mipi_dsi_read_reg(id, regbase, MIPI_DSI_HOST_R_TO_CNT_CFG);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_TO_CNT_CFG_F_HSTX_TO_CNT, hstx_to_cnt);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_TO_CNT_CFG_F_LPRX_TO_CNT, lprx_to_cnt);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_TO_CNT_CFG, val);
}

void mipi_dsi_host_config_dpi_timing(uint32_t id, void *regbase, struct mipi_dsi_host_dpi_timing_t *cfg)
{
	/* Horizontal Time */
	uint32_t hsa_time, hbp_time, hline_time;
	/* Virtual Lines */
	uint32_t vactive, vsa, vfp, vbp;


	hsa_time = cfg->hsa != 0U ?
		mipi_dsi_host_get_h_time((int32_t)cfg->mipiclk, cfg->lanes, cfg->pixel_clock, cfg->hsa, cfg->bpp) : HSA_TIME;
	hbp_time = cfg->hbp != 0U ?
		mipi_dsi_host_get_h_time((int32_t)cfg->mipiclk, cfg->lanes, cfg->pixel_clock, cfg->hbp, cfg->bpp) : HBP_TIME;
	hline_time = mipi_dsi_host_get_h_time((int32_t)cfg->mipiclk, cfg->lanes, cfg->pixel_clock, cfg->hline, cfg->bpp);
	vactive = cfg->height;
	vsa = cfg->vsa != 0U ? cfg->vsa : VSA_LINES;
	vbp = cfg->vbp != 0U ? cfg->vbp : VBP_LINES;
	vfp = cfg->vfp != 0U ? cfg->vfp : VFP_LINES;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]hsa:%d, hbp:%d, hline:%d, vsa:%d, vbp:%d, vfp:%d\n", id,
			hsa_time, hbp_time, hline_time, vsa, vbp, vfp);

	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_VID_HSA_TIME, hsa_time);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_VID_HBP_TIME, hbp_time);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_VID_HLINE_TIME, hline_time);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_VID_VACTIVE_LINES, vactive);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_VID_VSA_LINES, vsa);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_VID_VFP_LINES, vfp);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_VID_VBP_LINES, vbp);
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
static void mipi_dsi_host_cmd_trans_type(uint32_t id, void *regbase, enum mipi_dsi_cmd_trans_type_e trans_type)
{
	uint32_t val = 0;
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]cmd trans_type:%d\n", id, trans_type);
	val = mipi_dsi_read_reg(id, regbase, MIPI_DSI_HOST_R_CMD_MODE_CFG);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_CMD_MODE_CFG_F_MAX_RD_PKT_SIZE, trans_type);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_CMD_MODE_CFG_F_DCS_LW_TX, trans_type);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_CMD_MODE_CFG_F_DCS_SR_0P_TX, trans_type);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_CMD_MODE_CFG_F_DCS_SW_1P_TX, trans_type);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_CMD_MODE_CFG_F_DCS_SW_0P_TX, trans_type);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_CMD_MODE_CFG_F_GEN_LW_TX, trans_type);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_CMD_MODE_CFG_F_GEN_SR_2P_TX, trans_type);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_CMD_MODE_CFG_F_GEN_SR_1P_TX, trans_type);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_CMD_MODE_CFG_F_GEN_SR_0P_TX, trans_type);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_CMD_MODE_CFG_F_GEN_SW_2P_TX, trans_type);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_CMD_MODE_CFG_F_GEN_SW_1P_TX, trans_type);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_CMD_MODE_CFG_F_GEN_SW_0P_TX, trans_type);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_CMD_MODE_CFG, val);
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
void mipi_dsi_host_config_timeout(uint32_t id, void *regbase, uint32_t hline, uint32_t height, uint32_t bpp,
		enum mipi_dsi_video_mode_e trans_mode, uint16_t lanes)
{
	uint32_t hs_timeout = 0;
	uint32_t counter = 0;

	if (trans_mode == MIPI_DSI_MODE_VIDEO_BURST_M) {
		/* hstx_to_cnt * lanebyteclkperiod * TO_CLK_DIVISION >= the time of one LINE data transmission * (1 + 10%)
		 * hstx_to_cnt * TO_CLK_DIVISION >= hline * height * bpp / BITS_PER_BYTE / lanes * (1 + 10%)*/
		hs_timeout = (hline + hline * DSI_TOLERANCE_PERCENT / DSI_100_PERCENT) * bpp / (uint32_t)BITS_PER_BYTE/ lanes;
	} else {
		/* hstx_to_cnt * lanebyteclkperiod * TO_CLK_DIVISION >= the time of one FRAME data transmission * (1 + 10%)
		 * hstx_to_cnt * TO_CLK_DIVISION >= hline * height * bpp / BITS_PER_BYTE / lanes * (1 + 10%)*/
		hs_timeout = (hline * height + hline * height * DSI_TOLERANCE_PERCENT / DSI_100_PERCENT) * bpp
			/ (uint32_t)BITS_PER_BYTE / lanes;
	}
	for (counter = MAX_TIMEOUT_DIV; (counter < hs_timeout) && (counter > MIN_TIMEOUT_DIV); counter--) {
		if ((hs_timeout % counter) == 0U)
			break;
	}
	mipi_dsi_host_timeout_division(id, regbase, counter + 1U);
	mipi_dsi_host_timeout_counter(id, regbase, (uint32_t)(hs_timeout / counter), (uint32_t)(hs_timeout / counter));
}

static void mipi_dsi_host_bta_timeout(uint32_t id, void *regbase, uint16_t cnt)
{
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]bta timeout cnt:%d\n", id, cnt);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_BTA_TO_CNT, cnt);
}

int32_t mipi_dsi_host_config_command_mode(uint32_t id, void *regbase,
		enum mipi_dsi_cmd_trans_type_e trans_type, uint16_t bta_to_cnt)
{
	if (trans_type >= CMD_TRANS_MAX) {
		MIPI_ERR("[P%d]Unsupported cmd trans type: %d\n", id, trans_type);
		return -EINVAL;
	}

	mipi_dsi_host_bta_timeout(id, regbase, bta_to_cnt);
	mipi_dsi_host_cmd_trans_type(id, regbase, trans_type);

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
static int32_t mipi_dsi_host_write_gen_header(uint32_t id, void *regbase,
		uint32_t vc, uint32_t dt, uint32_t wc_lsb, uint32_t wc_msb)
{
	int32_t ret = 0;
	uint32_t val = 0;
	uint32_t gen_hdr = 0;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]vc:%d, dt:%d, wc_lsb:0x%x, wc_msb:0x%x\n", id, vc, dt, wc_lsb, wc_msb);
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	ret = mipi_read_poll_timeout(id, regbase, MIPI_DSI_HOST_R_CMD_PKT_STATUS,
			val, 0U == (mipi_dsi_get_field_val(val, MIPI_DSI_HOST_R_CMD_PKT_STATUS_F_GEN_CMD_FULL)),
			DELAY_US, TIMEOUT_US);
	if (ret < 0) {
		MIPI_ERR("[P%d]failed to get available command FIFO\n", id);
		return ret;
	}

	mipi_dsi_set_field_val(gen_hdr, MIPI_DSI_HOST_R_GEN_HDR_F_GEN_DT, dt);
	mipi_dsi_set_field_val(gen_hdr, MIPI_DSI_HOST_R_GEN_HDR_F_GEN_VC, vc);
	mipi_dsi_set_field_val(gen_hdr, MIPI_DSI_HOST_R_GEN_HDR_F_GEN_WC_LSBYTE, wc_lsb);
	mipi_dsi_set_field_val(gen_hdr, MIPI_DSI_HOST_R_GEN_HDR_F_GEN_WC_MSBYTE, wc_msb);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_GEN_HDR, gen_hdr);

	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	ret = mipi_read_poll_timeout(id, regbase, MIPI_DSI_HOST_R_CMD_PKT_STATUS,
			val, 0U != (mipi_dsi_get_field_val(val, MIPI_DSI_HOST_R_CMD_PKT_STATUS_F_GEN_CMD_EMPTY)
				& mipi_dsi_get_field_val(val, MIPI_DSI_HOST_R_CMD_PKT_STATUS_F_GEN_PLD_W_EMPTY)),
			DELAY_US, TIMEOUT_US);
	if (ret < 0) {
		MIPI_ERR("[P%d]failed to write command FIFO\n", id);
		return ret;
	}

	return ret;
}

int32_t mipi_dsi_host_write_short_packet(uint32_t id, void *regbase,
		uint32_t vc, uint32_t dt, uint32_t wc_lsb, uint32_t wc_msb)
{
	int32_t ret = 0;

	// Unnecessary to enter command mode before sending short packet because it's possible to send cmd in video mode
	ret = mipi_dsi_host_write_gen_header(id, regbase, vc, dt, wc_lsb, wc_msb);
	if (ret < 0) {
		MIPI_ERR("[P%d]failed to write gen header\n", id);
		return ret;
	}

	return 0;
}
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t mipi_dsi_host_write_long_packet(uint32_t id, void *regbase,
		uint32_t vc, uint32_t datatype, uint32_t len, const uint8_t *cmd)
{
	uint32_t pld_data_bytes = (uint32_t)sizeof(uint32_t);
	int32_t ret = 0;
	uint32_t remainder = 0;
	uint32_t val = 0, len_tmp = len;
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]vc:%d, datatype:0x%x\n", id, vc, datatype);
	if (len < MIN_LONG_PKT_SIZE) {
		MIPI_ERR("[P%d]wrong tx buf length %u for long write\n", id, len);
		return -EINVAL;
	}

	// Unnecessary to enter command mode before sending long packet because it's possible to send cmd in video mode
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	while (DIV_ROUND_UP(len, pld_data_bytes)) {
		if (len < pld_data_bytes) {
			remainder = 0;
			memcpy((uint8_t *)&remainder, cmd, len);
			mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_GEN_PLD_DATA, remainder);
			len = 0;
		} else {
			memcpy((uint8_t *)&remainder, cmd, pld_data_bytes);
			mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_GEN_PLD_DATA, remainder);
			//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18_4_02
			cmd += pld_data_bytes;
			len -= pld_data_bytes;
		}
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		MIPI_DBG("[P%d]long_packet data: 0x%x\n", id, remainder);
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		ret = mipi_read_poll_timeout(id, regbase, MIPI_DSI_HOST_R_CMD_PKT_STATUS,
				val, 0U == (mipi_dsi_get_field_val(val, MIPI_DSI_HOST_R_CMD_PKT_STATUS_F_GEN_PLD_W_FULL)),
				DELAY_US, TIMEOUT_US);
		if (ret < 0) {
			MIPI_ERR("[P%d]failed to get available write payload FIFO\n", id);
			return ret;
		}
	}

	ret = mipi_dsi_host_write_gen_header(id, regbase, vc, datatype, BIT_7_0(len_tmp), BIT_15_8(len_tmp));
	if (ret < 0) {
		MIPI_ERR("[P%d]write short packet 0x%x failed\n", id, len_tmp);
	}

	return 0;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
//coverity[HIS_CCM:SUPPRESS], ## violation reason SYSSW_V_CCM_01
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_STMT:SUPPRESS], ## violation reason SYSSW_V_STMT_01
int32_t mipi_dsi_host_read_packet(uint32_t id, void *regbase,
		uint32_t cmd, uint32_t para, uint32_t vc, uint32_t datatype, uint32_t len, uint8_t *data)
{
	uint32_t pld_data_bytes = (uint32_t)sizeof(uint32_t);
	int32_t ret = 0;
	uint32_t val = 0;
	uint32_t i = 0, j = 0;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]]vc:%d, dt:0x%x, cmd:0x%x%x, expect to read %d bytes\n",
			 id, vc, datatype, cmd, para, len);
	if (len == 0U) {
		MIPI_WARN("[P%d]data size expected to read is zero, skip!", id);
		return 0;
	}

	if (data == NULL) {
		MIPI_ERR("[P%d]read buffer is NULL!", id);
		return -EINVAL;
	}

	ret = mipi_dsi_host_ensure_cmd_mode(id, regbase);
	if (ret < 0) {
		MIPI_ERR("[P%d]Cannot make sure it's cmd mode before sending cmds\n", id);
		return ret;
	}

	mipi_dsi_host_en_bta(id, regbase); // Make sure receiving is enabled

	ret = mipi_dsi_host_write_gen_header(id, regbase, vc, datatype, cmd, para);
	if (ret < 0) {
		MIPI_ERR("[P%d]dsi host send short packet error\n", id);
		return ret;
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	ret = mipi_read_poll_timeout(id, regbase, MIPI_DSI_HOST_R_CMD_PKT_STATUS,
			val, 0U == (mipi_dsi_get_field_val(val, MIPI_DSI_HOST_R_CMD_PKT_STATUS_F_GEN_RD_CMD_BUSY)),
			DELAY_US, TIMEOUT_US);
	if (ret < 0) {
		MIPI_ERR("[P%d]timeout during read operation\n", id);
		return ret;
	}

	for (i = 0; i < len; i+= pld_data_bytes) {
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		ret = mipi_read_poll_timeout(id, regbase, MIPI_DSI_HOST_R_CMD_PKT_STATUS,
				val, 0U == (mipi_dsi_get_field_val(val, MIPI_DSI_HOST_R_CMD_PKT_STATUS_F_GEN_PLD_R_EMPTY)),
				DELAY_US, TIMEOUT_US);
		if (ret < 0) {
			MIPI_ERR("[P%d]failed to get available read payload FIFO\n", id);
			return ret;
		}

		val = mipi_dsi_read_reg(id, regbase, MIPI_DSI_HOST_R_GEN_PLD_DATA);
		for (j = 0; j < pld_data_bytes && j + i < len; j++) {
			data[i + j] = (uint8_t)(val >> (j * (uint32_t)BITS_PER_BYTE));
			//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
			//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
			//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
			MIPI_DBG("[P%d]read data[%d]: 0x%x\n", id, i + j, data[i + j]);
		}
	}

	return 0;
}

void mipi_dsi_host_dpi_video_vc(uint32_t id, void *regbase, uint32_t vc)
{
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]set dpi vc:%d\n", id, vc);
	mipi_dsi_write_field(id, regbase, MIPI_DSI_HOST_R_DPI_VCID_F_DPI_VCID, vc);
}

int32_t mipi_dsi_host_dpi_get_format_info(uint32_t id, enum mipi_dsi_dpi_color_coding_e color_coding,
		struct mipi_dsi_host_format_info_t *info)
{
	uint32_t i = 0;

	if (color_coding >= MIPI_DSI_DPI_COLOR_CODE_DSC24) {
		MIPI_ERR("[P%d]unsupported color code:%d\n", id, color_coding);
		return -EINVAL;
	}

	for (i = 0; i < (uint32_t)MIPI_DSI_DPI_COLOR_CODE_MAX; i++) {
		if (fmt_info_map[i].color_coding == color_coding) {
			memcpy(info, &fmt_info_map[i].info, sizeof(struct mipi_dsi_host_format_info_t));
			break;
		}
	}
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]color_coding(%d): fmt(0x%x), bpp(%d), align(%d)\n", id,
			color_coding, info->format, info->bpp, info->align_factor);

	return 0;
}

int32_t  mipi_dsi_host_dpi_color_coding(uint32_t id, void *regbase,
		enum mipi_dsi_dpi_color_coding_e color_coding)
{
	uint32_t val = 0;
	uint32_t en18_loosely = 0;

	if (color_coding >= MIPI_DSI_DPI_COLOR_CODE_DSC24) {
		MIPI_ERR("[P%d]unsupported color code:%d\n", id, color_coding);
		return -EINVAL;
	}

	if (color_coding == MIPI_DSI_DPI_COLOR_CODE_18BIT_CONFIG2)
		en18_loosely = 1;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]set color_coding:%d, en18_loosely:%d\n", id, color_coding, en18_loosely);
	val = mipi_dsi_read_reg(id, regbase, MIPI_DSI_HOST_R_DPI_COLOR_CODING);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_DPI_COLOR_CODING_F_DPI_COLOR_CODING, color_coding);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_DPI_COLOR_CODING_F_LOOSELY18_EN, en18_loosely);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_DPI_COLOR_CODING, val);

	return 0;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
int32_t mipi_dsi_host_config_te(uint32_t id, void *regbase)
{
	int32_t ret = 0;

	mipi_dsi_write_field(id, regbase, MIPI_DSI_HOST_R_CMD_MODE_CFG_F_TEAR_FX_EN, ENABLE);
	mipi_dsi_host_en_bta(id, regbase);
	ret = mipi_dsi_host_write_short_packet(id, regbase, 0, DCS_SHORT_WRITE_ONE_PARAM, SET_TEAR_ON, 0x00);
	if (ret < 0) {
		MIPI_ERR("[P%d]write short packet 0x%x failed\n", id, SET_TEAR_ON);
	}

	return ret;
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
int32_t mipi_dsi_host_edpi_send_setup_packets(uint32_t id, void *regbase,
		uint32_t color_coding, struct mipi_dsi_host_edpi_frame_t *edpi_frame)
{
	int32_t ret = 0;
	uint8_t buf[PACKET_SIZE] = {0};

	/* define pixel packing format - 1 param */
	buf[0] = SET_PIXEL_FORMAT;
	/*
	 * colour depth: table 6 DCS spec
	 * 3:1| 8:2| 12:3| 16:5| 18:6| 24:7
	 */
	switch (color_coding & 0xfU) {
	case (int32_t)MIPI_DSI_DPI_COLOR_CODE_16BIT_CONFIG1:
	case (int32_t)MIPI_DSI_DPI_COLOR_CODE_16BIT_CONFIG2:
	case (int32_t)MIPI_DSI_DPI_COLOR_CODE_16BIT_CONFIG3:
		buf[1] = PIXEL_FORMAT_16BPP;
		break;
	case (int32_t)MIPI_DSI_DPI_COLOR_CODE_18BIT_CONFIG1:
	case (int32_t)MIPI_DSI_DPI_COLOR_CODE_18BIT_CONFIG2:
		buf[1] = PIXEL_FORMAT_18BPP;
		break;
	default:
		buf[1] = PIXEL_FORMAT_24BPP;
		break;
	}
	ret = mipi_dsi_host_write_short_packet(id, regbase, edpi_frame->cmd_vc, DCS_SHORT_WRITE_ONE_PARAM, buf[0], buf[1]);
	if (ret < 0) {
		MIPI_ERR("[P%d]SET_PIXEL_FORMAT failed!\n", id);
		return ret;
	}

	/* set column address (left to right) - 4 param */
	buf[0] = 0x05; /* cmd length */
	buf[1] = 0x00;
	buf[2] = SET_COLUMN_ADDRESS;					/* cmd opcode */
	buf[3] = (uint8_t)(edpi_frame->h_start >> 8); /* payload start */
	buf[4] = (uint8_t)(edpi_frame->h_start);
	buf[5] = (uint8_t)(edpi_frame->width >> 8);
	buf[6] = (uint8_t)(edpi_frame->width);
	ret = mipi_dsi_host_write_long_packet(id, regbase, edpi_frame->cmd_vc, DCS_LONG_WRITE, ((uint32_t)buf[1] << (uint32_t)8 | (uint32_t)buf[0]), &buf[2]);
	if (ret < 0) {
		MIPI_ERR("[P%d]SET_COLUMN_ADDRESS failed!\n", id);
		return ret;
	}

	/* set page address (top to bottom)  - 4 param*/
	buf[0] = 0x05; /* cmd length */
	buf[1] = 0x00;
	buf[2] = SET_PAGE_ADDRESS;						/* cmd opcode */
	buf[3] = (uint8_t)(edpi_frame->v_start >> 8); /* payload start */
	buf[4] = (uint8_t)(edpi_frame->v_start);
	buf[5] = (uint8_t)(edpi_frame->height >> 8);
	buf[6] = (uint8_t)(edpi_frame->height);
	ret = mipi_dsi_host_write_long_packet(id, regbase, edpi_frame->cmd_vc, DCS_LONG_WRITE, ((uint32_t)buf[1] << (uint32_t)8 | (uint32_t)buf[0]), &buf[2]);
	if (ret < 0) {
		MIPI_ERR("[P%d]SET_PAGE_ADDRESS failed!\n", id);
		return ret;
	}

	return ret;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
void mipi_dsi_host_edpi_cmd_size(uint32_t id, void *regbase, uint32_t width, uint32_t bpp)
{
	uint32_t max_allowed_size = 0;

	max_allowed_size = (WORD_LENGTH * FIFO_DEPTH * (uint32_t)BITS_PER_BYTE) / bpp;
	max_allowed_size = max_allowed_size > width ? width : max_allowed_size;
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]set edpi max cmd size:%d\n", id, max_allowed_size);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_EDPI_CMD_SIZE, max_allowed_size);
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
void mipi_dsi_host_config_lpcmd_trans(uint32_t id, void *regbase,
		struct mipi_dsi_host_lpcmd_trans_t *cfg)
{
	uint32_t invact_bits = 0, invact_lpcmd_time = 0;
	uint32_t outvact_bits = 0, outvact_lpcmd_time = 0;
	uint32_t esc_clk_division = 1;
	uint32_t hline = cfg->hline;
	uint32_t hsa = cfg->hsa;
	uint32_t hbp = cfg->hbp;
	uint32_t width = cfg->width;
	uint32_t hactive = cfg->width;
	uint32_t lanes = cfg->lanes;
	uint32_t bpp = cfg->bpp;
	struct mipi_tx_dphy_transitions_t times =
	{MAX_CLK_LP2HS_CYCLES, MAX_CLK_HS2LP_CYCLES, MAX_LP2HS_CYCLES, MAX_HS2LP_CYCLES};
	uint16_t phy_lp2hs_time = 0;
	uint16_t phy_hs2lp_time = 0;
	uint32_t vid_num_chunks = 0, vid_null_size = 0;
	uint32_t lane_rate = cfg->mipiclk / lanes;
	int32_t ret = 0;
	uint32_t val = 0;

	ret = mipi_tx_dphy_get_transition_times((uint8_t)id, regbase, lane_rate, &times);
	if (ret < 0) {
		MIPI_ERR("[P%d]get transition times failed, use default parameters!", id);
	}
	phy_lp2hs_time = (uint16_t)times.phy_lp2hs_time;
	phy_hs2lp_time = (uint16_t)times.phy_hs2lp_time;
	/* To Transmit Commands in Low-Power Mode in the VSA, VBP, and VFP Regions:
	 * outvact_lpcmd_time = (tL - (tH1 + tHS->LP + tLP->HS + tLPDT + 2tESCCLK))/(2 * 8 * tESCCLK)
	 * = (tL - tHSA - (tHS->LP + tLP->HS + 22tESCCLK + 2tESCCLK))/(2 * 8 * tESCCLK)
	 * = (tL - tHSA - (tHS->LP + tLP->HS + 24tESCCLK)) / (2 * 8 * tESCCLK)
	 * = ((hline - hsa) * Bytes_per_Pixel / Number_Lanes * tLane_byte_clk - \
	 * (phy_hs2lp_time * tLane_byte_clk + phy_lp2hs_time * tLane_byte_clk + \
	 * 24 * division * tLane_byte_clk)) / (2 * 8 * division * tLane_byte_clk)
	 * = ((hline - hsa) * bpp / 8 / Number_Lanes - \
	 * (phy_hs2lp_time + phy_lp2hs_time + 24 * division))/ (2 * 8 * division)
	 */
	/*lane_rate / BITS_PER_BYTE / esc_clk_division <= MAX_TX_ESC_CLOCK
	 * -> esc_clk_division >= lane_rate / BITS_PER_BYTE / MAX_TX_ESC_CLOCK*/
	esc_clk_division = (lane_rate / (uint32_t)BITS_PER_BYTE) / MAX_TX_ESC_CLOCK + 1U;
	outvact_bits = (hline - hsa) * bpp - \
				   (((uint32_t)phy_hs2lp_time + (uint32_t)phy_lp2hs_time) + (uint32_t)24U * esc_clk_division) * (uint32_t)BITS_PER_BYTE * lanes;
	outvact_lpcmd_time = outvact_bits / ((uint32_t)BITS_PER_BYTE * lanes * 2U * (uint32_t)BITS_PER_BYTE * esc_clk_division);

	/* invact_lpcmd_time = (tL - (tHSA + tHBP + tHACT+ tHS->LP + tLP->HS + tLPDT + 2tESCCLK))/(2 * 8 * tESCCLK)
	 * = ((hline - hsa - hbp - hactive) * bpp / 8 / Number_Lanes - phy_hs2lp_time - phy_lp2hs_time - 24 * division ) / \
	 * (2 * 8 * division)
	 * For burst mode, hactive = width
	 * For non-burst mode, hactive = width + \
	 * vid_num_chunks * (VIDEO_PACKET_OVERHEAD + vid_null_size + NULL_PACKET_OVERHEAD) * BITS_PER_BYTE / bpp
	 * */
	if (cfg->video_mode != MIPI_DSI_MODE_VIDEO_BURST_M) {
		vid_num_chunks = mipi_dsi_read_reg(id, regbase, MIPI_DSI_HOST_R_VID_NUM_CHUNKS_ACT);
		vid_null_size = mipi_dsi_read_reg(id, regbase, MIPI_DSI_HOST_R_VID_NULL_SIZE_ACT);
		hactive = width + vid_num_chunks * (VIDEO_PACKET_OVERHEAD + vid_null_size + NULL_PACKET_OVERHEAD)
			* (uint32_t)BITS_PER_BYTE / bpp;
	}
	invact_bits = (hline - hsa - hbp - hactive) * bpp - (((uint32_t)phy_hs2lp_time + (uint32_t)phy_lp2hs_time) + 24U * esc_clk_division)
		* (uint32_t)BITS_PER_BYTE * lanes;
	invact_lpcmd_time = invact_bits / ((uint32_t)BITS_PER_BYTE * lanes * 2U * (uint32_t)BITS_PER_BYTE * esc_clk_division);
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]outvact_lpcmd_time:%d, invact_lpcmd_time:%d\n", id, outvact_lpcmd_time, invact_lpcmd_time);

	val = mipi_dsi_read_reg(id, regbase, MIPI_DSI_HOST_R_DPI_LP_CMD_TIM);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_DPI_LP_CMD_TIM_F_OUTVACT_LPCMD_TIME, outvact_lpcmd_time);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_DPI_LP_CMD_TIM_F_INVACT_LPCMD_TIME, invact_lpcmd_time);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_DPI_LP_CMD_TIM, val);

	return;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
int32_t mipi_dsi_host_request_reg_change(uint32_t id, void *regbase)
{
	uint32_t val = 0;
	uint32_t wait_time = 0;

	mipi_dsi_host_activate_shadow_reg(id, regbase);
	val = mipi_dsi_read_field(id, regbase, MIPI_DSI_HOST_R_VID_SHADOW_CTRL_F_VID_SHADOW_REQ);
	while (val == ENABLE) {
		if (wait_time >= SHADOW_UPDATE_TIMEOUT_US) {
			MIPI_ERR("[P%d]wait shadow update timeout(%dus)!\n", id, SHADOW_UPDATE_TIMEOUT_US);
			return -EPERM;
		}
		val = mipi_dsi_read_field(id, regbase, MIPI_DSI_HOST_R_VID_SHADOW_CTRL_F_VID_SHADOW_REQ);
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		MIPI_DBG("[P%d]wait shadow req 1 -> 0\n", id);
		osal_usleep(DELAY_US);
		wait_time += DELAY_US;
	}

	return 0;
}
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
void mipi_dsi_host_activate_shadow_reg(uint32_t id, void *regbase)
{
	uint32_t val = 0;

	val = mipi_dsi_read_reg(id, regbase, MIPI_DSI_HOST_R_VID_SHADOW_CTRL);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_VID_SHADOW_CTRL_F_VID_SHADOW_REQ, ENABLE);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_VID_SHADOW_CTRL_F_VID_SHADOW_EN, ENABLE);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_VID_SHADOW_CTRL, val);
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
void mipi_dsi_host_set_dpi_pol(uint32_t id, void *regbase, uint32_t hsync_low, uint32_t vsync_low, uint32_t dataen_low)
{
	uint32_t val = 0;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]set dpi polarity, hsync_low:%d, vsync_low:%d, dataen_low:%d\n", id,
			hsync_low, vsync_low, dataen_low);
	val = mipi_dsi_read_reg(id, regbase, MIPI_DSI_HOST_R_DPI_CFG_POL);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_DPI_CFG_POL_F_HSYNC_ACTIVE_LOW, hsync_low);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_DPI_CFG_POL_F_VSYNC_ACTIVE_LOW, vsync_low);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_DPI_CFG_POL_F_DATAEN_ACTIVE_LOW, dataen_low);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_DPI_CFG_POL, val);
}

void mipi_dsi_host_pck_handler(uint32_t id, void *regbase, uint32_t eotp_rx_en, uint32_t eotp_tx_en)
{
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]set eotp_rx_en:%d, eotp_tx_en:%d\n", id, eotp_rx_en, eotp_tx_en);
	mipi_dsi_host_gen_rx_crc(id, regbase);
	mipi_dsi_host_gen_rx_ecc(id, regbase);
	mipi_dsi_host_gen_eotp_rx_en(id, regbase, (uint16_t)eotp_rx_en);
	mipi_dsi_host_gen_eotp_tx_en(id, regbase, (uint16_t)eotp_tx_en);
	mipi_dsi_host_en_bta(id, regbase);
}

void mipi_dsi_host_phy_enable(uint32_t id, void *regbase, uint32_t enable)
{
	mipi_dsi_write_field(id, regbase, MIPI_DSI_HOST_R_PHY_RSTZ_F_PHY_ENABLECLK, enable);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	osal_udelay(5u);
	mipi_dsi_write_field(id, regbase, MIPI_DSI_HOST_R_PHY_RSTZ_F_PHY_SHUTDOWNZ, enable);
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	osal_udelay(5u);
	mipi_dsi_write_field(id, regbase, MIPI_DSI_HOST_R_PHY_RSTZ_F_PHY_RSTZ, enable);
}

uint32_t mipi_dsi_host_get_phy_status(uint32_t id, void *regbase)
{
	return mipi_dsi_read_reg(id, regbase, MIPI_DSI_HOST_R_PHY_STATUS);
}
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_03
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS],  ## violation reason SYSSW_V_8.7_02
void mipi_dsi_host_lane_lphs_time(uint32_t id, void *regbase, uint32_t lane_rate)
{
	uint32_t val = 0;
	int32_t ret = 0;
	struct mipi_tx_dphy_transitions_t times =
	{MAX_CLK_LP2HS_CYCLES, MAX_CLK_HS2LP_CYCLES, MAX_LP2HS_CYCLES, MAX_HS2LP_CYCLES};

	ret = mipi_tx_dphy_get_transition_times((uint8_t)id, regbase, lane_rate, &times);
	if (ret < 0) {
		MIPI_ERR("[P%d]get transition times failed, use default parameters!\n", id);
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]set datalane lp2hs:%d, hs2lp:%d\n", id, times.phy_lp2hs_time, times.phy_hs2lp_time);
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]set clklane lp2hs:%d, hs2lp:%d\n", id, times.phy_clklp2hs_time, times.phy_clkhs2lp_time);
	/*datalane lphs time*/
	val = mipi_dsi_read_reg(id, regbase, MIPI_DSI_HOST_R_PHY_TMR_CFG);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_PHY_TMR_CFG_F_PHY_LP2HS_TIME, times.phy_lp2hs_time);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_PHY_TMR_CFG_F_PHY_HS2LP_TIME, times.phy_hs2lp_time);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_PHY_TMR_CFG, val);

	/*clklane lphs time*/
	val = mipi_dsi_read_reg(id, regbase, MIPI_DSI_HOST_R_PHY_TMR_LPCLK_CFG);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_PHY_TMR_LPCLK_CFG_F_PHY_CLKLP2HS_TIME, times.phy_clklp2hs_time);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_PHY_TMR_LPCLK_CFG_F_PHY_CLKHS2LP_TIME, times.phy_clkhs2lp_time);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_PHY_TMR_LPCLK_CFG, val);
}

void mipi_dsi_host_max_rd_time(uint32_t id, void *regbase, uint16_t max_rd_time)
{
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]set max_rd_time:%d\n", id, max_rd_time);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_PHY_TMR_RD_CFG, max_rd_time);
}
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t mipi_dsi_host_wait_phy_lock(uint32_t id, void *regbase,
		uint32_t cur_status, uint32_t delay_us, uint32_t timeout_us)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10_3_03
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	ret = mipi_read_poll_timeout(id, regbase, MIPI_DSI_HOST_R_PHY_STATUS,
			cur_status, 0U != mipi_dsi_get_field_val(cur_status, MIPI_DSI_HOST_R_PHY_STATUS_F_PHY_LOCK),
			delay_us, timeout_us);

	return ret;
}
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t mipi_dsi_host_wait_phy_stop_state(uint32_t id, void *regbase,
		uint32_t cur_status, uint32_t delay_us, uint32_t timeout_us)
{
	int32_t ret = 0;
	//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	ret = mipi_read_poll_timeout(id, regbase, MIPI_DSI_HOST_R_PHY_STATUS,
			cur_status, 0 != mipi_dsi_get_field_val(cur_status, MIPI_DSI_HOST_R_PHY_STATUS_F_PHY_STOPSTATECLKLANE),
			delay_us, timeout_us);

	return ret;
}
//coverity[HIS_LEVEL:SUPPRESS], ## violation reason SYSSW_V_LEVEL_01
void mipi_dsi_host_dphy_cal(uint32_t id, void *regbase, uint32_t lane_rate)
{
	if (lane_rate > PHY_CAL_THR) {
		//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
		//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
		MIPI_DBG("[P%d]lane_rate:%d > %d, enable skew calibration\n", id, lane_rate, PHY_CAL_THR);
		mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_PHY_CAL, ENABLE);
		//coverity[misra_c_2012_rule_10_1_violation:SUPPRESS], ## violation reason SYSSW_V_10.1_01
		//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
		osal_mdelay(1);
		mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_PHY_CAL, DISABLE);
	}
}

void mipi_dsi_host_power_ctrl(uint32_t id, void *regbase, uint32_t enable)
{
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]power ctrl:%d\n", id, enable);
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_PWR_UP, enable);
}

void mipi_dsi_host_set_lanes(uint32_t id, void *regbase, uint16_t lanes)
{
	uint32_t val = 0;
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]set lane num:%d\n", id, lanes);
	if (lanes == 0U) {
		MIPI_ERR("[P%d]lane num is zero!\n", id);
		return;
	}
	val = mipi_dsi_read_reg(id, regbase, MIPI_DSI_HOST_R_PHY_IF_CFG);
	//mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_PHY_IF_CFG_F_PHY_STOP_WAIT_TIME, STOP_WAIT_TIME);
	mipi_dsi_set_field_val(val, MIPI_DSI_HOST_R_PHY_IF_CFG_F_N_LANES, ((uint32_t)lanes - (uint32_t)1U));
	mipi_dsi_write_reg(id, regbase, MIPI_DSI_HOST_R_PHY_IF_CFG, val);
}

void mipi_dsi_host_hsclk_ctrl(uint32_t id, void *regbase, uint32_t enable)
{
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]hsclk ctrl:%d\n", id, enable);
	mipi_dsi_write_field(id, regbase, MIPI_DSI_HOST_R_LPCLK_CTRL_F_PHY_TXREQUESTCLKHS, enable);
}

void mipi_dsi_host_set_non_cnt_mode(uint32_t id, void *regbase)
{
	mipi_dsi_write_field(id, regbase, MIPI_DSI_HOST_R_LPCLK_CTRL_F_AUTO_CLKLANE_CTRL, ENABLE);
}

uint32_t mipi_dsi_host_get_irq(uint32_t id, void *regbase, enum mipi_dsi_host_int_name_e name)
{
	if (name >= INT_NAME_MAX) {
		MIPI_ERR("[P%d]Unsupported irq enum:%d\n", id, name);
		return 0;
	}
	//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
	//coverity[misra_c_2012_rule_8_5_violation:SUPPRESS], ## violation reason SYSSW_V_8.5_01
	MIPI_DBG("[P%d]get irq:%d", id, name);

	return mipi_dsi_read_reg(id, regbase, irq_reg[name]);
}
