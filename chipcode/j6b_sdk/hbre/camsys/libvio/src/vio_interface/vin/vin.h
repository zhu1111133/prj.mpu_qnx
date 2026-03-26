//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2019 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef J6_VIN_H_
#define J6_VIN_H_

#include "hb_utils.h"
#include "hb_vpm_buffer_mgr.h"
#include "hb_mem_mgr.h"
#include "hbn_vin_cfg.h"

#define UV_PLANE_SHIFT 2u
#define UV_PLANE_CNT 2u
#define VIN_FORMAT_RAW 44u
#define VIN_FORMAT_YUV 30u
#if 0
typedef enum cim_format_type {
	CIM_FORMAT_RAW,
	CIM_FORMAT_YUV,
	CIM_FORMAT_YUV422,
} cim_format_type_e;

typedef struct cim_dma_data_desc {
	uint32_t    format;
	uint32_t    width;
	uint32_t    height;
	uint32_t    raw16_splict;
	uint32_t    dbg_clear;
	uint32_t    y_uv_swap;
} cim_dma_data_desc_t;

typedef struct cim_dma_func_desc {
	uint32_t    enable_dma;
	uint32_t    pack_mode;
	uint32_t    enable_id_decoder;
	uint32_t    enable_frame_id;
	uint32_t    enable_bypass;
	uint32_t    enable_pattern;
	uint32_t    hdr_mode;
	uint32_t    set_init_frame_id;
	uint32_t    set_bypass_channels;
	uint32_t	skip_frame;
	uint32_t	input_fps;
	uint32_t	output_fps;
} cim_dma_func_desc_t;

typedef struct cim_dma_input_mipi {
	cim_dma_data_desc_t   data;
	cim_dma_func_desc_t   func;
	uint32_t          enable;
	uint32_t          channels;
	uint32_t          rx_index;
	uint32_t          vc_index;
	uint32_t          tag_enable;
} cim_dma_input_mipi_t;

typedef struct cim_dma_input {
	cim_dma_input_mipi_t    mipi;
} cim_dma_input_t;

typedef struct cim_dma_output_ddr {
	uint32_t          enable;
	uint32_t          width;
	uint32_t          height;
	uint32_t          format;
	uint32_t          stride;
} cim_dma_output_ddr_t;

typedef struct cim_dma_output_mipi {
	uint32_t          enable;
	uint32_t          index;
} cim_dma_output_mipi_t;

typedef struct cim_dma_output {
	cim_dma_output_mipi_t    tx;
	cim_dma_output_ddr_t     ddr;
} cim_dma_output_t;

typedef struct cim_dma_cfg_s {
	cim_dma_input_t       input;
	cim_dma_output_t      output;
	uint32_t	buf_num;
	uint32_t	use_ispbuf;
	uint32_t    out_buf_noinvalid;
	uint32_t	out_buf_noncached;
	uint32_t	buf_consecutive;
	uint32_t	water_level_mark;
	uint32_t	embeded_data_en;
	uint32_t	embeded_dependence;
	uint32_t	embeded_width;
	uint32_t	embeded_height;
	uint32_t 	reserved[9];
	uint32_t 	magicNumber;
} cim_dma_cfg_t;
#endif

/**
 * @struct vin_entity_t
 * @brief Define the descriptor of vin entity
 * @NO{S09E06C01U}
 */
typedef struct vin_entity_s {
	uint32_t pipeline_id; /**< pipeline id */
	uint32_t vin_id; /**< vin hw id */
	uint8_t pipe_state; /**< pipe state */
	hbn_vnode_handle_t vin_vnode_fd; /**< vin vnode fd */
	vin_attr_t vin_cfg; /**< vin config struct */
	buffer_mgr_t *fb_src_mgr; /**< pym input buffer manager */
	pthread_mutex_t mutex; /**< vin entity mutex */
} vin_entity_t;

vin_entity_t *vin_entity_create(uint32_t pipeline_id);
void vin_entity_destroy(vin_entity_t *handle); //no need return value for check
int32_t vin_entity_parser_config(const cJSON *root, vin_attr_t *vin_cfg);
int32_t vin_entity_init(vin_entity_t *handle);
int32_t vin_entity_deinit(vin_entity_t *handle);
int32_t vin_entity_get_buf(const vin_entity_t *handle, VIO_DATA_TYPE_E data_type, void *data);
int32_t vin_entity_put_buf(const vin_entity_t *handle, VIO_DATA_TYPE_E data_type, const hb_vio_buffer_t *data);
int32_t vin_process_wrapper(const vin_entity_t *handle, const hb_vio_buffer_t *buf);

#endif //J6_VIN_H_