/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2023 ARM or its affiliates
*
* This program is free software; you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation; version 2.
* This program is distributed in the hope that it will be useful, but
* WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
* or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License
* for more details.
* You should have received a copy of the GNU General Public License along
* with this program; if not, write to the Free Software Foundation, Inc.,
* 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
*
*/

#if !defined(__ACAMERA_FSMGR_H__)
#define __ACAMERA_FSMGR_H__

#include "system_types.h"
#include "acamera_configuration.h"
#include "acamera_interrupt_numbers.h"

#if !defined(__ACAMERA_ISP_CTX_H__)
#error "acamera_fsmgr.h file should not be included from source file, include acamera_isp_ctx.h instead"
#endif
/**
 * @NO{S08E02C01}
 * @enum _event_id_t
 * Describe fsm event id
 */
typedef enum _event_id_t {
	event_id_algo_ae_calculation_done, /**< ae calucaltion done fsm*/
	event_id_algo_ae_done, /**< ae parameter apply to sensor done fsm*/
	event_id_fsm_config, /**< config fsm */
	event_id_fsm_deinit, /**< deinit fsm */
	event_id_fsm_reload_calibration, /**< reload calibration fsm */
	event_id_fsm_start, /**< start fsm */
	event_id_fsm_stop, /**< stop fsm */
	event_id_fsm_update_hw, /**< update hardware fsm */
	event_id_gamma_output_ready, /**< gamma output fsm */
	event_id_isphw_frame_end, /**< be_end fsm */
	event_id_isphw_frame_end_fe, /**< raw_buffer_ready fsm */
	event_id_isphw_stats_ready_ae, /**< ae_staticis_ready fsm */
	event_id_isphw_stats_ready_af, /**< None */
	event_id_isphw_stats_ready_antifog,
	event_id_isphw_stats_ready_awb, /**< ae_staticis_ready fsm */
	event_id_metadata_prefetch, /**< None */
	event_id_metadata_ready, /**< None */
	event_id_metadata_update, /**< None */
	event_id_split_ae_data_ready, /**< 2a caculation done fsm */
	event_id_interlock_trigger, /**< manual trigger fsm */
	number_of_event_ids
} event_id_t;

struct _acamera_fsmgr_t;
typedef struct _acamera_fsmgr_t acamera_fsmgr_t;

#define ACAMERA_EVENT_QUEUE_SIZE 512

#include "ae_manual_fsm.h"
#include "awb_manual_fsm.h"
#include "cac_fsm.h"
#include "cmos_fsm.h"
#include "cnr_fsm.h"
#include "color_matrix_fsm.h"
#include "control_fsm.h"
#include "crop_fsm.h"
#include "decompander_fsm.h"
#include "defect_pixel_fsm.h"
#include "demosaic_fsm.h"
#include "frame_check_fsm.h"
#include "frame_stitch_fsm.h"
#include "gamma_manual_fsm.h"
#include "histogram_fsm.h"
#include "iridix8_manual_fsm.h"
#include "isp_wrapper_dummy_fsm.h"
#include "mcfe_fsm.h"
#include "mesh_shading_fsm.h"
#include "metadata_fsm.h"
#include "noise_profile_fsm.h"
#include "noise_reduction_fsm.h"
#include "output_formatter_fsm.h"
#include "purple_fringe_fsm.h"
#include "radial_shading_fsm.h"
#include "raw_fe_fsm.h"
#include "raw_scaler_fsm.h"
#include "rgb_scaler_fsm.h"
#include "sbuf_fsm.h"
#include "sensor_fsm.h"
#include "sharpening_fsm.h"

#include "acamera_fsmgr_event_queue.h"
/**
 * @NO{S08E02C01}
 * @struct _acamera_fsmgr_t
 * @brief Define the descriptor of fsm collection.
 */
struct _acamera_fsmgr_t {
	acamera_isp_ctx_ptr_t acamera_isp_ctx_ptr; /**< Struct acamera_isp_ctx_ptr_t. */
	sensor_fsm_t sensor_fsm; /**< Struct sensor_fsm_t. */
	control_fsm_t control_fsm; /**< Struct control_fsm_t. */
	decompander_fsm_t decompander_fsm; /**< Struct decompander_fsm_t. */
	frame_stitch_fsm_t frame_stitch_fsm; /**< Struct frame_stitch_fsm_t. */
	output_formatter_fsm_t output_formatter_fsm; /**< Struct output_formatter_fsm_t. */
	raw_scaler_fsm_t raw_scaler_fsm; /**< Struct raw_scaler_fsm_t. */
	rgb_scaler_fsm_t rgb_scaler_fsm; /**< Struct rgb_scaler_fsm_t. */
	crop_fsm_t crop_fsm; /**< Struct crop_fsm_t. */
	cmos_fsm_t cmos_fsm; /**< Struct cmos_fsm_t. */
	AE_fsm_t AE_fsm; /**< Struct AE_fsm_t. */
	histogram_fsm_t histogram_fsm; /**< Struct histogram_fsm_t. */
	AWB_fsm_t AWB_fsm; /**< Struct AWB_fsm_t. */
	gamma_manual_fsm_t gamma_manual_fsm; /**< Struct gamma_fsm_t. */
	color_matrix_fsm_t color_matrix_fsm; /**< Struct color_matrix_fsm_t. */
	mesh_shading_fsm_t mesh_shading_fsm; /**< Struct mesh_shading_fsm_t. */
	iridix_fsm_t iridix_fsm; /**< Struct iridix_fsm_t. */
	mcfe_fsm_t mcfe_fsm; /**< Struct mcfe_fsm_t. */
	frame_check_fsm_t frame_check_fsm; /**< Struct frame_check_fsm_t. */
	metadata_fsm_t metadata_fsm; /**< Struct metadata_fsm_t. */
	sharpening_fsm_t sharpening_fsm; /**< Struct sharpening_fsm_t. */
	noise_reduction_fsm_t noise_reduction_fsm; /**< Struct noise_reduction_fsm_t. */
	defect_pixel_fsm_t defect_pixel_fsm; /**< Struct defect_pixel_fsm_t. */
	sbuf_fsm_t sbuf_fsm; /**< Struct sbuf_fsm_t. */
	isp_wrapper_fsm_t isp_wrapper_fsm; /**< Struct isp_wrapper_fsm_t. */
	cac_fsm_t cac_fsm; /**< Struct cac_fsm_t. */
	radial_shading_fsm_t radial_shading_fsm; /**< Struct radial_shading_fsm_t. */
	noise_profile_fsm_t noise_profile_fsm; /**< Struct noise_profile_fsm_t. */
	demosaic_fsm_t demosaic_fsm; /**< Struct demosaic_fsm_t. */
	raw_fe_fsm_t raw_fe_fsm; /**< Struct raw_fe_fsm_t. */
	purple_fringe_fsm_t purple_fringe_fsm; /**< Struct purple_fringe_fsm_t. */
	cnr_fsm_t cnr_fsm; /**< Struct cnr_fsm_t. */
	acamera_event_queue_t event_queue; /**< Struct acamera_event_queue_t. */
	uint16_t event_queue_data[ACAMERA_EVENT_QUEUE_SIZE];
};
/** 
 * @NO{S08E02C01}
 * @ASIL{B}
 * @brief Add event to event queue
 *
 * @param[in] *p_fsmgr: pointer of acamera_fsmgr_t
 * @param[in] event_id: event id ,eg: event_id_fsm_start
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
void acamera_fsmgr_raise_event(acamera_fsmgr_t *p_fsmgr, event_id_t event_id);

#define fsm_raise_event(p_fsm, event_id) \
	acamera_fsmgr_raise_event((p_fsm)->p_fsmgr, event_id)

void acamera_fsmgr_init(acamera_fsmgr_t *p_fsmgr);
void acamera_fsmgr_process_interrupt(acamera_fsmgr_t *p_fsmgr, uint8_t event);

/** 
 * @NO{S08E02C01}
 * @ASIL{B}
 * @brief Pop event queue and process
 *
 * @param[in] *p_fsmgr: pointer of acamera_fsmgr_t
 * @data_read None
 * @data_updated None
 * @compatibility None
 * @callgraph
 * @callergraph
 * @design
 */
int acamera_fsmgr_process_event(acamera_fsmgr_t *p_fsmgr);

#endif
