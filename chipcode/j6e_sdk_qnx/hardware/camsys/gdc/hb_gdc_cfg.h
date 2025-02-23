/**
 * @file: hb_gdc_cfg.h
 * @
 * @NO{S090E03C02}
 * @ASIL{B}
 * @Copyright (c) 2023 by horizon, All Rights Reserved.
 */
#ifndef __HB_GDC_CFG_H__
#define __HB_GDC_CFG_H__

#include "osal.h"

#define GDC_MAX_INPUT_PLANE (3u)

/**
 * @struct gdc_config_s
 * @brief gdc config parameters.
 * @NO{S09E06C01U}
 */
typedef struct gdc_config_s {
	/**
	 * @var gdc_config::config_addr
	 * gdc config address parameters.
	 * range:N/A; default: N/A
	 */
	uint64_t config_addr;

	/**
	 * @var gdc_config::config_size
	 * gdc config size in 32bit parameters.
	 * range:N/A; default: N/A
	 */
	uint32_t config_size;
	/**
	 * @var gdc_config::input_width
	 * gdc input width resolution parameters.
	 * range:N/A; default: N/A
	 */
	uint32_t input_width;
	/**
	 * @var gdc_config::input_height
	 * gdc input height resolution parameters.
	 * range:N/A; default: N/A
	 */
	uint32_t input_height;
	/**
	 * @var gdc_config::input_stride
	 * gdc input stride (pixel) parameters.
	 * range:N/A; default: N/A
	 */
	uint32_t input_stride;
	/**
	 * @var gdc_config::output_width
	 * gdc output width resolution parameters.
	 * range:N/A; default: N/A
	 */
	uint32_t output_width;
	/**
	 * @var gdc_config::output_height
	 * gdc output height resolution parameters.
	 * range:N/A; default: N/A
	 */
	uint32_t output_height;
	/**
	 * @var gdc_config::output_stride
	 * gdc output stride (pixel) parameters.
	 * range:N/A; default: N/A
	 */
	uint32_t output_stride;
	/**
	 * @var gdc_config::div_width
	 * use in dividing UV dimensions parameters.
	 * range:N/A; default: N/A
	 */
	uint8_t div_width;
	/**
	 * @var gdc_config::div_height
	 * use in dividing UV dimensions parameters.
	 * range:N/A; default: N/A
	 */
	uint8_t div_height;
	/**
	 * @var gdc_config::total_planes
	 * total planes parameters.
	 * range:N/A; default: N/A
	 */
	uint32_t total_planes;
	/**
	 * @var gdc_config::sequential_mode
	 * sequential processing parameters.
	 * range:N/A; default: N/A
	 */
	uint8_t sequential_mode;
} gdc_config_t;

/**
 * @struct gdc_settings
 * @brief Define the descriptor of gdc total setting.
 * @NO{S09E06C01U}
 */
typedef struct gdc_settings {
	/**
	 * @var gdc_settings::gdc_config
	 * gdc config parameters.
	 * range:N/A; default: N/A
	 */
	gdc_config_t gdc_config;
	/**
	 * @var gdc_settings::gdc_config
	 * share id for config binary physical address.
	 * range:N/A; default: N/A
	 */
	int32_t binary_ion_id;
	/**
	 * @var gdc_settings::gdc_config
	 * config binary physical addr offset.
	 * range:N/A; default: N/A
	 */
	uint64_t binary_offset;
	/**
	 * @var gdc_settings::gdc_config
	 * reserved use.
	 * range:N/A; default: N/A
	 */
	uint32_t reserved[8];
	/**
	 * @var gdc_settings::gdc_config
	 * magic number.
	 * range:N/A; default: N/A
	 */
	uint32_t magicNumber;
} gdc_settings_t;

#endif
