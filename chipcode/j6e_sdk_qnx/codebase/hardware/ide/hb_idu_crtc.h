/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2023, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

#ifndef HB_IDU_CRTC_H
#define HB_IDU_CRTC_H

#ifdef __linux__
#include <drm/drm_crtc.h>
#include <drm/drm_crtc_helper.h>
#endif

#include "hb_idu_type.h"

/**
 * @struct hb_crtc_funcs
 * @brief hobot crtc control functions
 * @NO{S12E01C02}
 */
struct hb_crtc_funcs {
	/**
     * @var hb_crtc_state::enable
     * enable panel output, called by .atomic_enable
     */
	int32_t (*enable)(struct device *dev, struct drm_crtc *crtc);

	/**
     * @var hb_crtc_state::disable
     * disable panel output, called by .atomic_disable
     */
	int32_t (*disable)(struct device *dev, struct drm_crtc *crtc);

	/**
     * @var hb_crtc_state::mode_fixup
     * fixup mode clock
     */
	bool (*mode_fixup)(struct device *dev,
			   const struct drm_display_mode *mode,
			   struct drm_display_mode *adjusted_mode);

	/**
     * @var hb_crtc_state::set_gamma
     * set gamma array
     */
	int32_t (*set_gamma)(struct device *dev, struct drm_crtc *crtc,
			  struct drm_color_lut *lut, uint32_t size);

	/**
     * @var hb_crtc_state::enable_gamma
     * indicates that gamma has changed
     */
	int32_t (*enable_gamma)(struct device *dev, struct drm_crtc *crtc,
			     bool enable);

	/**
     * @var hb_crtc_state::config
     * check and update all properties of crtc, except gamma
     */
	int32_t (*config)(struct device *dev, struct drm_crtc *crtc);

	/**
     * @var hb_crtc_state::enable_vblank
     * enable interrupt of crtc
     */
	int32_t (*enable_vblank)(struct device *dev, struct drm_crtc *crtc, bool enable);

	/**
     * @var hb_crtc_state::base
     * commit crtc configuration, this will write register
     */
	int32_t (*commit)(struct device *dev);
};

/**
 * @struct hb_crtc_state
 * @brief hobot crtc state structure
 * @NO{S12E01C02}
 */
struct hb_crtc_state {
	/**
     * @var hb_crtc_state::base
     * drm crtc state
     */
	struct drm_crtc_state base;

	/**
     * @var hb_crtc_state::output_fmt
     * drm crtc state
     * range:[0, ); default: TBD
     */
	uint32_t output_fmt;

	/**
	* @var hb_crtc_state::bus_fmt
	* drm crtc state
	* range:[0, ); default: TBD
	*/
	uint32_t bus_format;

	/**
     * @var hb_crtc_state::encoder_type
     * drm crtc state
     * range:[0, 2); default: MIPI DSI TX
     */
	uint32_t encoder_type;

	/**
     * @var hb_crtc_state::bpp
     * bit per pixel
     */
	uint32_t bpp;

	/**
     * @var hb_crtc_state::underflow
     * underflow flag
     */
	bool underflow;

	/**
     * @var hb_crtc_state::gamma_changed
     * indicates that gamma has changed
     */
	bool gamma_changed;
	bool bchs_changed;
	bool dither_changed;
	// bool dither_enable;

	struct drm_property_blob *bg_color;
	struct drm_property_blob *bchs;
	struct drm_property_blob *dither;
	struct drm_property_blob *gamma;
};

/**
 * @struct hb_crtc
 * @brief hobot crtc structure
 * @NO{S12E01C02}
 */
struct hb_crtc {
	/**
     * @var hb_crtc::base
     * drm crtc structure
     */
	struct drm_crtc base;

	/**
     * @var hb_crtc::id
     * crtc id, 0 is idu0, 1 is idu1
     * range:[0, 1]; default: N/A
     */
	uint32_t id;

	/**
     * @var hb_crtc::dev
     * basic device structure
     */
	struct device *dev;

	/**
     * @var hb_crtc::event
     * pending vblank event tracking
     */
	struct drm_pending_vblank_event *event;

	/**
     * @var hb_crtc::max_bpc
     * the maximum number of bits per component
     * range: N/A; default: TBD
     */
	uint32_t max_bpc;

	/**
     * @var hb_crtc::color_formats
     * supported color format
     * range: TBD; default: TBD
     */
	uint32_t color_formats; /*  */

	/**
     * @var hb_crtc::bg_color
     * background property
     */
	struct drm_property *bg_color;

	/**
     * @var hb_crtc::gamma_prop
     * gamma property
     */
	struct drm_property *gamma_prop;

	/**
     * @var hb_crtc::bchs_prop
     * brightness contrast hue saturation property
     */
	struct drm_property *bchs_prop;

	/**
     * @var hb_crtc::dither_prop
     * dither property
     */
	struct drm_property *dither_prop;

	/**
     * @var hb_crtc::funcs
     * crtc control functions
     */
	const struct hb_crtc_funcs *funcs;
};

void hb_crtc_destroy(struct drm_crtc *crtc);

struct hb_crtc *hb_crtc_create(struct drm_device *drm_dev,
			       struct hb_dc_info *info, uint32_t index);
void hb_crtc_handle_vblank(struct drm_crtc *crtc, bool underflow);

static inline struct hb_crtc *to_hb_crtc(struct drm_crtc *crtc)
{
     //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
     //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
     //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return container_of(crtc, struct hb_crtc, base);
}

static inline struct hb_crtc_state *
to_hb_crtc_state(struct drm_crtc_state *state)
{
     //coverity[misra_c_2012_rule_20_7_violation:SUPPRESS], ## violation reason SYSSW_V_20.7_01
     //coverity[misra_c_2012_rule_18_4_violation:SUPPRESS], ## violation reason SYSSW_V_18.4_03
     //coverity[misra_c_2012_rule_11_5_violation:SUPPRESS], ## violation reason SYSSW_V_11.5_02
	return container_of(state, struct hb_crtc_state, base);
}
#endif // HB_IDU_CRTC_H
