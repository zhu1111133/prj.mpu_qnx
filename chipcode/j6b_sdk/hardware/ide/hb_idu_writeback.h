/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef HB_IDU_WRITEBACK_H
#define HB_IDU_WRITEBACK_H

#include <drm/drm_writeback.h>

#define MAX_WB_NUM_PLANES 3 /* colour format plane */

struct hb_writeback_connector;

struct hb_writeback_funcs {
	int32_t (*config)(struct hb_writeback_connector *wb_connector,
		       struct drm_framebuffer *fb);
	void (*disable)(struct hb_writeback_connector *wb_connector);
	int32_t (*check)(struct hb_writeback_connector *wb_connector,
		     struct drm_framebuffer *fb, struct drm_display_mode *mode);
};

/**
 * @struct hb_writeback_connector_state
 * @brief writeback state
 * @NO{S12E01C02}
 */
struct hb_writeback_connector_state {
	/**
	* @var hb_writeback_connector_state::base
	* drm connector state
	*/
	struct drm_connector_state base;

	/**
	* @var hb_writeback_connector_state::wb_point
	* drm connector state
	* range:[OVERLAY_OUTPUT, DE_OUTPUT]; default: TBD
	*/
	uint32_t wb_point;
};

/**
 * @struct hb_writeback_connector
 * @brief writeback state
 * @NO{S12E01C02}
 */
struct hb_writeback_connector {
	/**
     * @var hb_writeback_connector::base
     * drm writeback connector
     */
	struct drm_writeback_connector base;

	/**
     * @var hb_writeback_connector::id
     * wb id, 0 is idu0's wb, 1 is idu1's wb
     * range:[0, 1]
     */
	uint32_t id;

	/**
     * @var hb_writeback_connector::dev
     * basic de
     * range:[0, 1]
     */
	struct device *dev;
	dma_addr_t dma_addr[MAX_WB_NUM_PLANES];
	int32_t pitch[MAX_WB_NUM_PLANES];

	struct drm_property *point_prop;

	const struct hb_writeback_funcs *funcs;
	uint32_t armed;
};

struct hb_writeback_connector *hb_writeback_create(struct drm_device *drm_dev,
						   const struct hb_wb_info *info,
						   int32_t possible_crtcs);

void hb_writeback_handle_vblank(struct hb_writeback_connector *hb_wb_connector);

static inline struct hb_writeback_connector *
to_hb_writeback_connector(struct drm_writeback_connector *wb_connector)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return container_of(wb_connector, struct hb_writeback_connector, base);
}

static inline struct hb_writeback_connector_state *
to_hb_writeback_connector_state(struct drm_connector_state *state)
{
	//coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
	//coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
	//coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return container_of(state, struct hb_writeback_connector_state, base);
}

#endif
