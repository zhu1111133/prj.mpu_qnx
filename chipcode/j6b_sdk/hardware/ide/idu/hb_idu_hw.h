/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef HB_IDU_HW_H
#define HB_IDU_HW_H

#ifdef __linux__
#include <linux/version.h>
#include <linux/device.h>
#include <linux/types.h>
#include <linux/reset.h>
//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
#if LINUX_VERSION_CODE < KERNEL_VERSION(5, 5, 0)
#include <drm/drm.h>
#endif
#endif

#include <osal.h>
#include "hardware/hb_idu_common.h"

#ifdef CONFIG_DISP_SPARKLER_DEBUG
#define  SPARKLER_CLK	6250000
#endif
#if defined (CONFIG_ARCH_HOBOT_SOC_SIGIP)
#define  MAX_DPI_CLK	625000
#elif  defined (CONFIG_ARCH_HOBOT_SOC_SIGIE)
#define  MAX_DPI_CLK	600000
#else
#define  MAX_DPI_CLK	400000
#endif
// #define GAMMA_SIZE              256
// #define GAMMA_EX_SIZE 300
#define DEGAMMA_SIZE 260

#define RGB_TO_RGB_TABLE_SIZE 9
#define YUV_TO_RGB_TABLE_SIZE 16
#define RGB_TO_YUV_TABLE_SIZE 12


/**
 * @def DC_DISPLAY_NUM
 * Display Controller Number
 */
#define DC_DISPLAY_NUM 1
#define DC_LAYER_NUM_TOTAL (IDU_CHANNEL_NUM * DC_DISPLAY_NUM)

enum dc_chip_rev {
	DC_REV_0, /* For HW_REV_5720;
                  * HW_REV_5721_311 */
	DC_REV_1, /* For HW_REV_5721_30B */
	DC_REV_2, /* For HW_REV_5721_310 */
};

#ifdef CONFIG_DISP_SPARKLER_DEBUG
enum dc_hw_display_id { DISPLAY_0, DISPLAY_NUM };
#else
enum dc_hw_display_id { DISPLAY_0, DISPLAY_1, DISPLAY_NUM };
#endif

enum dc_hw_wb_id {
	WB_0,
	WB_1,
	WB_NUM,
};

typedef enum {
	IDU_ST_VSYNC = 0,
#ifdef CONFIG_HOBOT_CHIP_J5
	IDU_ST_RD1_FEND,
	IDU_ST_RD2_FEND,
	IDU_ST_RD3_FEND,
	IDU_ST_RD4_FEND,
	IDU_ST_RD1_THRESHOLD,
	IDU_ST_RD2_THRESHOLD,
	IDU_ST_RD3_THRESHOLD,
	IDU_ST_RD4_THRESHOLD,
	IDU_ST_RD1_EMPTY,
	IDU_ST_RD2_EMPTY,
	IDU_ST_RD3_EMPTY,
	IDU_ST_RD4_EMPTY,
#elif CONFIG_HOBOT_CHIP_J6X
	IDU_ST_RD1_FEND,
	IDU_ST_RD2_FEND,
	IDU_ST_RD3_FEND,
	IDU_ST_RD4_FEND,
	IDU_ST_RD5_FEND,
	IDU_ST_RD6_FEND,
	IDU_ST_RD1_THRESHOLD,
	IDU_ST_RD2_THRESHOLD,
	IDU_ST_RD3_THRESHOLD,
	IDU_ST_RD4_THRESHOLD,
	IDU_ST_RD5_THRESHOLD,
	IDU_ST_RD6_THRESHOLD,
	IDU_ST_RD1_EMPTY,
	IDU_ST_RD2_EMPTY,
	IDU_ST_RD3_EMPTY,
	IDU_ST_RD4_EMPTY,
	IDU_ST_RD5_EMPTY,
	IDU_ST_RD6_EMPTY,
#endif
	IDU_ST_FRAME_END = 22,
#ifdef CONFIG_HOBOT_CHIP_J6X
	IDU_ST_CBUF_FRAME_END = 23,
	IDU_ST_CBUF_FIFOFULL = 26,
#endif
} idu_interrupt_st;

#define IDU_VSYNC_MASK 		BIT(IDU_ST_VSYNC)
#define IDU_RD_INT_MASK 	BIT(IDU_ST_RD1_FEND) | BIT(IDU_ST_RD2_FEND) \
				| BIT(IDU_ST_RD3_FEND) | BIT(IDU_ST_RD4_FEND) \
				| BIT(IDU_ST_RD5_FEND) | BIT(IDU_ST_RD6_FEND) \
				| BIT(IDU_ST_RD1_THRESHOLD) | BIT(IDU_ST_RD2_THRESHOLD) \
				| BIT(IDU_ST_RD3_THRESHOLD) | BIT(IDU_ST_RD4_THRESHOLD) \
				| BIT(IDU_ST_RD5_THRESHOLD) | BIT(IDU_ST_RD6_THRESHOLD)

#define IDU_RD_EMPTY_MASK	BIT(IDU_ST_RD1_EMPTY) | BIT(IDU_ST_RD2_EMPTY) \
				| BIT(IDU_ST_RD3_EMPTY) | BIT(IDU_ST_RD4_EMPTY) \
				| BIT(IDU_ST_RD5_EMPTY) | BIT(IDU_ST_RD6_EMPTY)

#define IDU_FRAME_END_MASK	BIT(IDU_ST_FRAME_END)
#define IDU_CBUF_FE_MASK	BIT(IDU_ST_CBUF_FRAME_END)
#define IDU_CBUF_FIFOFULL_MASK	BIT(IDU_ST_CBUF_FIFOFULL)

enum dc_hw_out_format {
	OUT_RGB888,
	OUT_YUV422,
#ifdef CONFIG_HOBOT_CHIP_J5
	OUT_YUV444,
#elif CONFIG_HOBOT_CHIP_J6X
	OUT_RGB666_1,
	OUT_RGB666_2,
	OUT_RGB565_1,
	OUT_RGB565_2,
	OUT_RGB565_3,
#endif
};

enum dc_hw_rotation {
    FLIP_X = 1,
    FLIP_Y = 2,
    FLIP_XY = 3,
};


enum dc_hw_swizzle {
	SWIZZLE_ARGB = 0,
	SWIZZLE_RGBA,
	SWIZZLE_ABGR,
	SWIZZLE_BGRA,
};

struct dc_hw_display {
	uint32_t bus_format;
	uint16_t h_active;
	uint16_t h_total;
	uint16_t h_sync_start;
	uint16_t h_sync_end;
	uint16_t v_active;
	uint16_t v_total;
	uint16_t v_sync_start;
	uint16_t v_sync_end;
	int32_t mode_clock;
	uint32_t id;
	uint32_t oneshot_en;
	uint32_t bt601_709_sel;
	bool enable;
	// bool dither_enable;

	struct idu_bg_cfg bg;
	struct idu_bchs_cfg bchs;
	struct idu_gamma_cfg gamma;
	struct idu_dither_cfg dither;
};

struct idu_channel_address_cfg {
	uint32_t yuv_address[MAX_PLANAR];
	uint32_t display_id;
	bool dirty;
};

/**
 * @struct dc_hw_plane
 * @brief plane function structure
 * @NO{S12E01C02}
 */
struct dc_hw_plane {
	// struct dc_hw_fb fb;// need to be converted to hardware.c structure
	struct idu_channel_address_cfg chan_addr;

	struct idu_channel_base_cfg chan_base;

	/**
	* @var dc_hw_plane::roi
	* crop configuration
	*/
	struct idu_roi_cfg roi;

	/**
	* @var dc_hw_plane::pos
	* display postion
	*/
	struct idu_position_cfg pos;

	/**
	* @var dc_hw_plane::keycolor
	* keycolor in YUV format
	*/
	struct idu_keycolor_cfg keycolor;

	/**
	* @var dc_hw_plane::alpha_blending
	* alpha blending
	*/
	struct idu_alpha_blending_cfg alpha_blending;

	/**
	* @var dc_hw_plane::idu_scaling_ex_cfg
	* scale configuration
	*/
	struct idu_scaling_ex_cfg scale;
};

/**
 * @struct dc_hw_capture_cfg
 * @brief capture path configuration
 * @NO{S12E01C02}
 */
struct dc_hw_capture_cfg {
	/**
	 * @var idu_capture_cfg::base
	 * capture path base configuration
	 */
	struct idu_capture_base_cfg base;

	/**
	 * @var idu_capture_cfg::planar_num
	 * planar number
	 * range:[0, MAX_PLANAR]; default: 0.
	 */
	uint32_t	planar_num;

	uint32_t	paddr[MAX_PLANAR];
	/**
	 * @var idu_capture_cfg::planar_size
	 * size per plannar, just for YUV format
	 * range:(0, 0); default: 0.
	 */
	uint32_t	planar_size[MAX_PLANAR];

	/**
	 * @var idu_capture_cfg::total_size
	 * total size of capture framebuffer
	 * range:(0, ); default: 0.
	 */
	uint32_t	total_size;
};


struct dc_hw_read {
	uint32_t reg;
	uint32_t value;
};

struct dc_hw;
struct dc_hw_funcs {
	int32_t (*gamma)(struct dc_hw *hw);
	int32_t (*plane)(struct dc_hw *hw);
	int32_t (*display)(struct dc_hw *hw);
	int32_t (*enable)(struct dc_hw *hw);
};

struct hb_dc_debug_priv {
	uint32_t id;
	uint32_t trace_log;
	uint32_t user_palette;
};

struct dc_hw_fusa_ops {
	int32_t (*fusa_start)(int32_t id);
	int32_t (*fusa_stop)(int32_t id);
	int32_t (*fusa_clear)(int32_t id);
	int32_t (*monitor_start)(int32_t id, uint32_t enable, uint32_t timeout);
	int32_t (*monitor_stop)(int32_t id);
	int32_t (*input_status_report)(int32_t port, uint32_t plane_idx, uint64_t frame_state);
	int32_t (*output_status_report)(int32_t id);
};

/**
 * @struct dc_hw
 * @brief all crt abstract structures
 * @NO{S12E01C02}
 */
struct dc_hw {
	enum dc_chip_rev        rev;
	uint32_t port;
	void __iomem *reg_base;
#ifdef CONFIG_HOBOT_CHIP_J5
	struct clk *pix_clk;
	struct clk *ipi_clk;
#endif
#ifdef CONFIG_HOBOT_CHIP_J6X
	struct clk *apb_clk;
	struct clk *axi_clk;
	struct clk *dpi_clk;
#endif
	uint64_t pix_clk_rate; /* in Hz */
	uint64_t ipi_clk_rate; /* in KHz */
	struct reset_control *rst;

#define IDU_HW_IDLE	0U
#define IDU_HW_USED	1U
	uint32_t status;
	struct device *cur_dev;
	osal_spinlock_t hw_lock;

	/**
	* @var dc_hw::display
	* crtc display timing
	*/
	struct dc_hw_display display;

	/**
	* @var dc_hw::plane
	* plane function structure
	*/
	struct dc_hw_plane plane[IDU_CHANNEL_NUM];

	/**
	* @var dc_hw::gamma
	* gamma
	*/
	struct idu_gamma_cfg gamma;

	struct dc_hw_capture_cfg capture;
	/**
	* @var dc_hw::func
	* set function
	*/
	struct dc_hw_funcs *func;

	/**
	* @var dc_hw::info
	* display controller hardware infomation
	*/
	struct hb_dc_info *info;

	struct hb_dc_debug_priv debug;
	struct dentry		*debugfs;
	struct dc_hw_fusa_ops	fusa_ops;
};

struct dc_hw *dc_hw_get_hw_data(uint32_t id);
int32_t dc_hw_init(uint32_t id);
int32_t dc_hw_deinit(uint32_t id);
int32_t dc_hw_update_plane(struct dc_hw *hw, uint32_t plane_index, struct idu_channel_base_cfg *chan_base,
			struct idu_channel_address_cfg *chan_addr,
			struct idu_scaling_ex_cfg *scale,
			struct idu_position_cfg *pos);
// int32_t dc_hw_update_degamma(struct dc_hw *hw, uint32_t mode);
int32_t dc_hw_update_roi(struct dc_hw *hw, uint32_t plane_index, struct idu_roi_cfg *roi);
int32_t dc_hw_update_keycolor(struct dc_hw *hw, uint32_t plane_index,
			   struct idu_keycolor_cfg *keycolor);
int32_t dc_hw_update_plane_alpha_blending(struct dc_hw *hw, uint32_t plane_index,
                                 struct idu_alpha_blending_cfg *alpha_blending);
int32_t dc_hw_update_gamma(struct dc_hw *hw, uint16_t index, uint16_t r, uint16_t g,
			uint16_t b);
int32_t dc_hw_enable_gamma(struct dc_hw *hw, bool enable);
int32_t dc_hw_setup_display(struct dc_hw *hw, struct dc_hw_display *display);
int32_t dc_hw_enable_interrupt(uint32_t id, bool enable);
int32_t dc_hw_commit(struct dc_hw *hw);
int32_t dc_hw_update_display_background(struct dc_hw *hw, struct idu_bg_cfg *bgcolor);
int32_t dc_hw_update_display_dither(struct dc_hw *hw, struct idu_dither_cfg *dither);
int32_t dc_hw_update_display_bchs(struct dc_hw *hw, struct idu_bchs_cfg *bchs);
int32_t dc_hw_clear_interrupt(uint32_t id);
uint32_t dc_hw_get_irq_status(uint32_t id);
int32_t dc_hw_clear_irq_status(uint32_t id, uint32_t irq_status);
int32_t dc_hw_set_regbase(uint32_t id, void *base);
struct dc_hw* dc_hw_register(uint32_t id, struct device *dev);
int32_t dc_hw_unregister(struct dc_hw *hw);
int32_t dc_hw_plane_commit(struct dc_hw *hw, uint32_t layer);
int32_t hb_dc_hw_ctrl_display(struct dc_hw *hw);
int32_t hb_dc_hw_setup_display(struct dc_hw *hw);
int32_t dc_hw_plane_set_rd_channel(struct dc_hw *hw, int32_t layer);
int32_t dc_hw_soft_reset_rd(struct dc_hw *hw);
int32_t dc_hw_trigger_oneshot(struct dc_hw *hw);
int32_t dc_hw_ctrl_interrupt(uint32_t id, uint32_t mask, bool enable);
#ifdef CONFIG_HOBOT_DISPLAY_WRITEBACK
int32_t dc_hw_setup_capture(struct dc_hw *hw);
void dc_hw_disable_capture(struct dc_hw *hw);
int32_t dc_hw_get_capture_crc(struct dc_hw *hw , uint32_t *crc);
#endif
int32_t dc_hw_plane_enable(struct dc_hw *hw, uint32_t layer, uint32_t enable);
int32_t dc_hw_fusa_register(int32_t port, struct dc_hw_fusa_ops *ops);
int32_t dc_hw_fusa_unregister(int32_t port);
int32_t dc_hw_fusa_suspend(int32_t port);
int32_t dc_hw_fusa_resume(int32_t port);

#endif //HB_IDU_HW_H
