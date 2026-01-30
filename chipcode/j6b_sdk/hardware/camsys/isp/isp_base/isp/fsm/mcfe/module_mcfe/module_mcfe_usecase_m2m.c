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

/**************************************************
 * Headers
 **************************************************/
#include "acamera_configuration.h"
#include "acamera_isp_config.h"
#include "module_mcfe.h"
#include "module_mcfe_service.h" // Types
#include "module_mcfe_usecase.h" // module_mcfe_usecase_functbl_t
#include "interlock.h"
#include "isp.h"
#include "isp_buffer.h"
#include "isp_drv.h"
#include "acamera_out_format.h"

#define BUFSET_RAW_FRAME_COUNT (1u)
#define BUFSET_OUT_FRAME_COUNT (1u)
#define FRAME_STREAM_RAW_FRAME_COUNT (BUFSET_RAW_FRAME_COUNT + 3)

static int release_streams_frames_bufsets(module_mcfe_usecase_config_t *config, const int force)
{
	// Check configuration pointer
	if (!config) {
		LOG(LOG_ERR, "Failed to release streams, frames and buffer sets. Use-case configuration data pointer is NULL.");
		return MCFE_ERR_INV_PARM;
	}

	// Deallocating buffer sets and releasing frames
	if ((config->config_states.curr & MODULE_MCFE_USECASE_RAW_BUFSET_CONFIGURED) && config->bufset_raw) {
		module_mcfe_bufset_frames_t frames = { 0 };

		if (module_mcfe_bufset_get_frames(config->bufset_raw, &frames) != MCFE_ERR_NONE) {
			LOG(LOG_ERR, "[hw%d][slot%d]Failed to get frame description structure from raw buffer set.", config->hw_id, config->slot_id);
		} else {
			int i;
			for (i = 0; i < frames.num_frames; i++) {
				if (frames.frame[i]) {
					frames.frame[i]->state = AFRAME_STATE_EMPTY;
					frame_stream_put_frame(frames.frame[i]);
				}
			}
		}

		if (module_mcfe_bufset_destroy(config->hw_id, config->bufset_raw) != MCFE_ERR_NONE) {
			LOG(LOG_ERR, "[hw%d][slot%d]Failed to destroy raw buffer set.", config->hw_id, config->slot_id);
		}

		config->bufset_raw = NULL;
		config->config_states.curr &= (~MODULE_MCFE_USECASE_RAW_BUFSET_CONFIGURED);
	}

	if ((config->config_states.curr & MODULE_MCFE_USECASE_OUT_BUFSET_CONFIGURED) && config->bufset_out) {
		module_mcfe_bufset_frames_t frames = { 0 };

		if (module_mcfe_bufset_get_frames(config->bufset_out, &frames) != MCFE_ERR_NONE) {
			LOG(LOG_ERR, "[hw%d][slot%d]Failed to get frame description structure from out buffer set.", config->hw_id, config->slot_id);
		} else {
			int i;
			for (i = 0; i < frames.num_frames; i++) {
				if (frames.frame[i]) {
					frames.frame[i]->state = AFRAME_STATE_EMPTY;
					frame_stream_put_frame(frames.frame[i]);
				}
			}
		}

		if (module_mcfe_bufset_destroy(config->hw_id, config->bufset_out) != MCFE_ERR_NONE) {
			LOG(LOG_ERR, "[hw%d][slot%d]Failed to destroy out buffer set.", config->hw_id, config->slot_id);
		}

		config->bufset_out = NULL;
		config->config_states.curr &= (~MODULE_MCFE_USECASE_OUT_BUFSET_CONFIGURED);
	}

	if (!force) {
		if (frame_stream_destroy(config->hw_id, config->slot_id, AFRAME_TYPE_RAW, force)) {
			LOG(LOG_ERR, "[hw%d][slot%d]Failed to destroy raw frame stream.", config->hw_id, config->slot_id);
		}
	}

	// Destroy frame streams
	if (config->config_states.curr & MODULE_MCFE_USECASE_RAW_STREAM_CONFIGURED) {
		if (frame_stream_destroy(config->hw_id, config->slot_id, AFRAME_TYPE_RAW, force)) {
			LOG(LOG_ERR, "[hw%d][slot%d]Failed to destroy raw frame stream.", config->hw_id, config->slot_id);
		}

		config->config_states.curr &= (~MODULE_MCFE_USECASE_RAW_STREAM_CONFIGURED);
	}

	if (config->config_states.curr & MODULE_MCFE_USECASE_OUT_STREAM_CONFIGURED) {
		if (frame_stream_destroy(config->hw_id, config->slot_id, AFRAME_TYPE_OUT, force)) {
			LOG(LOG_ERR, "[hw%d][slot%d]Failed to destroy output frame stream.", config->hw_id, config->slot_id);
		}

		config->config_states.curr &= (~MODULE_MCFE_USECASE_OUT_STREAM_CONFIGURED);
	}

	return MCFE_ERR_NONE;
}

/**
 * @brief   Deallocates inputs and slot
 *
 * @param   config pointer to module_mcfe_usecase_config_t struct
 *
 * @return  MCFE_ERR_NONE if no error
 *
 * @detail  Checks use-case configuration bits and deallocates inputs and slot if they were configured.
 *          This function must be called before calling release_streams_frames_bufsets()
 */
static int release_inputs_slot(module_mcfe_usecase_config_t *config)
{
	int rc = MCFE_ERR_NONE;

	// Check configuration pointer
	if (!config) {
		LOG(LOG_ERR, "Failed to release inputs and slot. Use-case configuration data pointer is NULL.");
		return MCFE_ERR_INV_PARM;
	}

	// Stop and deallocate inputs
	if (config->config_states.curr & MODULE_MCFE_USECASE_INPUT_CONFIGURED) {
		// m2m mode doesn't require any special steps here, so just clearing the flag
		config->config_states.curr &= (~MODULE_MCFE_USECASE_INPUT_CONFIGURED);
	}

	// Destroy slot (internally stops the slot)
	if (config->config_states.curr & MODULE_MCFE_USECASE_SLOT_CONFIGURED) {
		rc = module_mcfe_slot_destroy(config->hw_id, config->slot_id);
		if (rc != MCFE_ERR_NONE) {
			LOG(LOG_ERR, "[hw%d][slot%d]Failed to destroy slot.", config->hw_id, config->slot_id);
			return rc;
		} else {
			config->config_states.curr &= (~MODULE_MCFE_USECASE_SLOT_CONFIGURED);
		}
	}

	return rc;
}

/**
 * @brief   Helper function to fill frame status in the information struct
 * 
 * @param   set_swap_status frame set/swap status to be set.
 *          If error status is passed function will only update status and ignore frame information update
 * 
 * @param   frame pointer to the frame to update frame status information struct with
 * 
 * @param   frame_status pointer to the frame status struct to be updated
 * 
 */
static void module_mcfe_usecase_update_frame_status_info(const module_mcfe_usecase_event_frame_swap_status_t set_swap_status, const aframe_t *frame, module_mcfe_usecase_frame_status_t *frame_status)
{
	if (frame_status == NULL) {
		return;
	}

	if (frame == NULL) {
		frame_status->set_swap_status = MODULE_MCFE_USECASE_FRAME_SET_SWAP_ERROR;
		return;
	}

	if (set_swap_status == MODULE_MCFE_USECASE_FRAME_SET_SWAP_SUCCESS) {
		// Update frame status header
		frame_status->type = frame->type;
		frame_status->memory = frame->memory;
		frame_status->num_planes = frame->num_planes;

		// Update plane physical addresses
		uint32_t plane;
		for (plane = 0; plane < frame_status->num_planes; plane++) {
			frame_status->plane_address[plane] = frame->planes[plane].address;
		}
	}

	// Update frame set/swap status
	frame_status->set_swap_status = set_swap_status;
}

/**************************************************
 * Control, config interface
 **************************************************/
static int module_mcfe_usecase_config_impl(module_mcfe_usecase_config_t *config, module_mcfe_sensor_cfg_t *sensor_config, module_mcfe_output_cfg_t *output_config, module_mcfe_usecase_status_info_t *status_info)
{
	frame_stream_cfg_t frame_stream_cfg = { 0 };
	module_mcfe_input_cfg_t input_cfg = { 0 };
	module_mcfe_slot_cfg_t slot_cfg = { 0 };
	aframe_t default_frame;
	aframe_t *raw_frames[BUFSET_RAW_FRAME_COUNT] = { NULL };
	aframe_t *out_frames[BUFSET_OUT_FRAME_COUNT] = { NULL };
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;
	int rc = MCFE_ERR_NONE;
	int i;

	// Check configuration pointers
	if (!config || !sensor_config || !output_config) {
		LOG(LOG_ERR, "Failed to configure m2m use-case. Input parameter pointer is NULL.");
		return MCFE_ERR_INV_PARM;
	}

	// Check if usecase configuration initialised
	if (!config->initialized) {
		LOG(LOG_ERR, "Failed to configure m2m use-case. Use-case configuration data is not initialised.");
		return MCFE_ERR_NOT_INIT;
	}

	p_hw_ctx = isp_drv_get_hw_ctx(config->hw_id);
	if (p_hw_ctx == HB_NULL) {
		LOG(LOG_ERR, "p_hw_ctx = %pK, is null!\n", p_hw_ctx);
		return HB_FAILURE;
	}

	LOG(LOG_INFO, "[hw%d][slot%d]Configuring m2m use-case (channels: %d )", config->hw_id, config->slot_id, sensor_config->num_channel);

	if (output_config->output_mode != OUT_FORMAT_AXI_OUTPUT_MODE_DISABLE) {
		// Output frame stream config header
		frame_stream_cfg.num_planes = output_config->num_planes;
		frame_stream_cfg.slot_id = config->slot_id;
		frame_stream_cfg.hw_id = config->hw_id;
		frame_stream_cfg.type = AFRAME_TYPE_OUT;
		frame_stream_cfg.num_frames = FRAME_STREAM_OUT_FRAME_COUNT;
		frame_stream_cfg.buf_nocached = output_config->out_buf_nocached;

		size_t plane;
		for (plane = 0; plane < output_config->num_planes; plane++) {
			frame_stream_plane_cfg_t *plane_cfg = &(frame_stream_cfg.planes[plane]);

			if (output_config->plane[plane].h_subsampling == 0) {
				output_config->plane[plane].h_subsampling = 1;
			}

			if (output_config->plane[plane].v_subsampling == 0) {
				output_config->plane[plane].v_subsampling = 1;
			}

			plane_cfg->hw_cfg.axi = output_config->plane[plane].axi;
			plane_cfg->hw_cfg.flags = (output_config->plane[plane].msb_align) ? (AFRAME_HW_FLAG_MSB_ALIGN) : 0;
			plane_cfg->data_width = output_config->plane[plane].data_width;

#ifdef ACAMERA_ISP_OUT_FORMAT_LPF_YUV_ENABLE_VERT_DOWNSAMPLE_DEFAULT
			if (output_config->crop.enabled) {
				plane_cfg->width = output_config->crop.width / output_config->plane[plane].h_subsampling;
				plane_cfg->height = output_config->crop.height / output_config->plane[plane].v_subsampling;
#if defined(ISP_HAS_RGB_SCALER_FSM)
			} else if (output_config->rgb_scaler.enabled) {
				plane_cfg->width = output_config->rgb_scaler.width / output_config->plane[plane].h_subsampling;
				plane_cfg->height = output_config->rgb_scaler.height / output_config->plane[plane].v_subsampling;
#endif
#if defined(ISP_HAS_RAW_SCALER_FSM)
			} else if (output_config->raw_scaler.enabled) {
				plane_cfg->width = output_config->raw_scaler.width / output_config->plane[plane].h_subsampling;
				plane_cfg->height = output_config->raw_scaler.height / output_config->plane[plane].v_subsampling;
#endif
			} else {
				plane_cfg->width = sensor_config->width / output_config->plane[plane].h_subsampling;
				plane_cfg->height = sensor_config->height / output_config->plane[plane].v_subsampling;
			}

			// We don't want to divide line width with subsampling factor because ISP R1 is adding 2 lines.
			plane_cfg->line_offset = AFRAME_ALIGN_PLANE(plane_cfg->width * plane_cfg->data_width / 8);
#else
			if (output_config->crop.enabled) {
				plane_cfg->width = output_config->crop.width;
				plane_cfg->height = output_config->crop.height / output_config->plane[plane].v_subsampling;
#if defined(ISP_HAS_RGB_SCALER_FSM)
			} else if (output_config->rgb_scaler.enabled) {
				plane_cfg->width = output_config->rgb_scaler.width / output_config->plane[plane].h_subsampling;
				plane_cfg->height = output_config->rgb_scaler.height / output_config->plane[plane].v_subsampling;
#endif
#if defined(ISP_HAS_RAW_SCALER_FSM)
			} else if (output_config->raw_scaler.enabled) {
				plane_cfg->width = output_config->raw_scaler.width / output_config->plane[plane].h_subsampling;
				plane_cfg->height = output_config->raw_scaler.height / output_config->plane[plane].v_subsampling;
#endif
			} else {
				plane_cfg->width = sensor_config->width;
				plane_cfg->height = sensor_config->height / output_config->plane[plane].v_subsampling;
			}
			plane_cfg->line_offset = AFRAME_ALIGN_PLANE(plane_cfg->width * plane_cfg->data_width / output_config->plane[plane].v_subsampling / 8);
#endif
		}

		if (frame_stream_create(&frame_stream_cfg) != 0) {
			LOG(LOG_ERR, "[hw%d][slot%d]Error, failed to create output frame stream.", config->hw_id, config->slot_id);
			return MCFE_ERR_GENERAL;
		} else {
			LOG(LOG_NOTICE, "[hw%d][slot%d][MANUAL]Success to create out frame steam, full count = %d, empty count = %d.", config->hw_id, config->slot_id,
			    default_streamer_get_count(config->hw_id, config->slot_id, AFRAME_TYPE_OUT, AFRAME_STATE_FULL),
			    default_streamer_get_count(config->hw_id, config->slot_id, AFRAME_TYPE_OUT, AFRAME_STATE_EMPTY));
			config->config_states.curr |= MODULE_MCFE_USECASE_OUT_STREAM_CONFIGURED;
		}

		if (isp_output_sync_vframe(config->hw_id, config->slot_id, BUFSET_OUT_FRAME_COUNT)) {
			LOG(LOG_ERR, "[hw%d][slot%d]Error, output get frame from vpf failed.", config->hw_id, config->slot_id);
			return MCFE_ERR_GENERAL;
		}

		for (i = 0; i < BUFSET_OUT_FRAME_COUNT; i++) {
			if (frame_stream_get_frame(config->hw_id, config->slot_id, AFRAME_TYPE_OUT, AFRAME_STATE_EMPTY, &out_frames[i])) {
				LOG(LOG_ERR, "[hw%d][slot%d]Error, failed to get frame %d from the out frame stream.", config->hw_id, config->slot_id, i);
				return MCFE_ERR_GENERAL;
			}
		}

		if (module_mcfe_bufset_create(config->hw_id, out_frames, &(config->bufset_out), BUFSET_OUT_FRAME_COUNT, 0)) {
			LOG(LOG_ERR, "[hw%d][slot%d]Error, failed to create out buffer set.", config->hw_id, config->slot_id);
			return MCFE_ERR_GENERAL;
		} else {
			config->config_states.curr |= MODULE_MCFE_USECASE_OUT_BUFSET_CONFIGURED;
		}
	} else {
		config->config_states.reqd &= (~MODULE_MCFE_USECASE_OUT_STREAM_CONFIGURED);
		config->config_states.reqd &= (~MODULE_MCFE_USECASE_OUT_BUFSET_CONFIGURED);
	}

	// Raw frame stream config header
	frame_stream_cfg.num_planes = sensor_config->num_channel;
	frame_stream_cfg.slot_id = config->slot_id;
	frame_stream_cfg.hw_id = config->hw_id;
	frame_stream_cfg.type = AFRAME_TYPE_RAW;
	frame_stream_cfg.buf_nocached = output_config->in_buf_nocached;
	frame_stream_cfg.num_frames = FRAME_STREAM_RAW_FRAME_COUNT_MANUAL;
	size_t plane;
	// Create raw frame stream plane configuration
	for (plane = 0; plane < frame_stream_cfg.num_planes; plane++) {
		frame_stream_plane_cfg_t *plane_cfg = &(frame_stream_cfg.planes[plane]);

		plane_cfg->hw_cfg.flags = AFRAME_HW_FLAG_MSB_ALIGN;
		plane_cfg->data_width = sensor_config->data_width;
		plane_cfg->width = sensor_config->width;
		plane_cfg->height = sensor_config->height;
		plane_cfg->line_offset = AFRAME_ALIGN_PLANE(plane_cfg->width * plane_cfg->data_width / 8);
	}

	if (frame_stream_create(&frame_stream_cfg) != 0) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, failed to create raw frame stream.", config->hw_id, config->slot_id);
		return MCFE_ERR_GENERAL;
	} else {
		LOG_PR_INFO("[hw%d][slot%d]Success to create raw frame steam, full count = %d, empty count = %d.", config->hw_id, config->slot_id,
		    default_streamer_get_count(config->hw_id, config->slot_id, AFRAME_TYPE_RAW, AFRAME_STATE_FULL),
		    default_streamer_get_count(config->hw_id, config->slot_id, AFRAME_TYPE_RAW, AFRAME_STATE_EMPTY));
		config->config_states.curr |= MODULE_MCFE_USECASE_RAW_STREAM_CONFIGURED;
	}

	// Prepare empty raw frame configuration based on raw frame stream configuration ( no actual memory buffers configured )
	for (i = 0; i < BUFSET_RAW_FRAME_COUNT; i++) {
		default_frame.num_planes = frame_stream_cfg.num_planes;
		default_frame.slot_id = frame_stream_cfg.slot_id;
		default_frame.type = AFRAME_TYPE_RAW;

		for (plane = 0; plane < frame_stream_cfg.num_planes; plane++) {
			aplane_t *plane_cfg = &(default_frame.planes[plane]);

			plane_cfg->address = 0;
			plane_cfg->width = frame_stream_cfg.planes[plane].width;
			plane_cfg->height = frame_stream_cfg.planes[plane].height;
			plane_cfg->line_offset = frame_stream_cfg.planes[plane].line_offset;
			plane_cfg->data_width = frame_stream_cfg.planes[plane].data_width;
			plane_cfg->hw_cfg = frame_stream_cfg.planes[plane].hw_cfg;
		}
		raw_frames[i] = &default_frame;
	}

	// Create raw buffer set
	if (module_mcfe_bufset_create(config->hw_id, raw_frames, &(config->bufset_raw), BUFSET_RAW_FRAME_COUNT, MCFE_BUFSET_FLAG_CREATE_EMPTY)) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, failed to create raw buffer set.", config->hw_id, config->slot_id);
		return MCFE_ERR_GENERAL;
	} else {
		config->config_states.curr |= MODULE_MCFE_USECASE_RAW_BUFSET_CONFIGURED;
	}

	// Configure inputs.
	config->video_input_idx = sensor_config->video_port_id;
	input_cfg.num_channel = sensor_config->num_channel;
	input_cfg.msb_align = MODULE_MCFE_MSB_ALIGN_INPUT;
	input_cfg.data_width = sensor_config->data_width;
	input_cfg.h_start = sensor_config->h_start;
	input_cfg.h_size = sensor_config->width;
	input_cfg.v_start = sensor_config->v_start;
	input_cfg.v_size = sensor_config->height;
	input_cfg.active_width = sensor_config->width + sensor_config->h_start;
	input_cfg.active_height = sensor_config->height + sensor_config->v_start;
	input_cfg.rggb_start = sensor_config->rggb_start;
	input_cfg.cfa_pattern = sensor_config->cfa_pattern;
	input_cfg.slot_mode = config->slot_mode;

	rc = module_mcfe_input_mode_manual(config->hw_id, &input_cfg);
	if (rc != MCFE_ERR_NONE) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, fail to configure MCFE input to manual.", config->hw_id, config->slot_id);
		return rc;
	} else {
		config->config_states.curr |= MODULE_MCFE_USECASE_INPUT_CONFIGURED;
	}

	if (output_config->output_mode != OUT_FORMAT_AXI_OUTPUT_MODE_DISABLE) {
		// Create slot.
		slot_cfg.hist_position_is_be = config->hist_position_is_be;
		slot_cfg.slot_mode = config->slot_mode;
		slot_cfg.is_remote = sensor_config->is_remote;
		slot_cfg.rggb_start = sensor_config->rggb_start;
		slot_cfg.cfa_pattern = sensor_config->cfa_pattern;
		slot_cfg.num_input = sensor_config->num_channel;
		slot_cfg.cdma_addr = sensor_config->cdma_addr;
		slot_cfg.num_output = output_config->num_planes;
		slot_cfg.slot_bufset_out = config->bufset_out;
		slot_cfg.slot_bufset_raw = config->bufset_raw;
		slot_cfg.hw_id = config->hw_id;

		rc = module_mcfe_slot_create(config->hw_id, config->slot_id, &slot_cfg);
	} else {
		// Create slot without output buffer
		slot_cfg.hist_position_is_be = config->hist_position_is_be;
		slot_cfg.slot_mode = config->slot_mode;
		slot_cfg.is_remote = sensor_config->is_remote;
		slot_cfg.rggb_start = sensor_config->rggb_start;
		slot_cfg.cfa_pattern = sensor_config->cfa_pattern;
		slot_cfg.num_input = sensor_config->num_channel;
		slot_cfg.cdma_addr = sensor_config->cdma_addr;
		slot_cfg.num_output = output_config->num_planes;
		//slot_cfg.slot_bufset_out = config->bufset_out;
		slot_cfg.slot_bufset_raw = config->bufset_raw;
		slot_cfg.hw_id = config->hw_id;
		rc = module_mcfe_slot_create_without_output(config->hw_id, config->slot_id, &slot_cfg);
	}
	if (rc != MCFE_ERR_NONE) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, failed to create slot.", config->hw_id, config->slot_id);
		return rc;
	} else {
		config->config_states.curr |= MODULE_MCFE_USECASE_SLOT_CONFIGURED;
	}

	config->input_config = input_cfg;
	config->sensor_config = *sensor_config;
	config->output_config = *output_config;

	config->config_states.last = config->config_states.curr;

	return rc;
}

static int module_mcfe_usecase_start_impl(module_mcfe_usecase_config_t *config)
{
	int rc = MCFE_ERR_NONE;

	// Check configuration pointer
	if (!config) {
		LOG(LOG_ERR, "Failed to start m2m use-case. Use-case configuration data pointer is NULL.");
		return MCFE_ERR_INV_PARM;
	}

	// Check if usecase already started
	if (config->started) {
		return rc;
	}

	// Check if usecase configured
	if (config->config_states.curr != config->config_states.reqd) {
		if (config->config_states.curr != config->config_states.last) {
			LOG(LOG_ERR, "[hw%d][slot%d]Failed to start m2m use-case (current config: %u, required config: %u). Use-case is not fully configured.",
			    config->hw_id, config->slot_id,
			    config->config_states.curr,
			    config->config_states.reqd);
			config->config_states.last = config->config_states.curr;
		}

		return MCFE_ERR_NOT_INIT;
	}

	// Start slot
	rc = module_mcfe_slot_start(config->hw_id, config->slot_id);
	if (rc != MCFE_ERR_NONE) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, failed to start slot.", config->hw_id, config->slot_id);
		return rc;
	}

	config->started = 1;

	return rc;
}

static int module_mcfe_usecase_stop_impl(module_mcfe_usecase_config_t *config)
{
	int rc = MCFE_ERR_NONE;

	// Check configuration pointer
	if (!config) {
		LOG(LOG_ERR, "Failed to stop m2m use-case. Use-case configuration data pointer is NULL.");
		return MCFE_ERR_INV_PARM;
	}

	// Check if usecase already stopped
	if (!config->started) {
		return rc;
	}

	/// Check if usecase configured
	if (config->config_states.curr != config->config_states.reqd) {
		if (config->config_states.curr != config->config_states.last) {
			LOG(LOG_WARNING, "[hw%d][slot%d]Stopping m2m use-case (current config: %u, required config: %u). Use-case is not fully configured.",
			    config->hw_id, config->slot_id,
			    config->config_states.curr,
			    config->config_states.reqd);
			config->config_states.last = config->config_states.curr;
		}
	}

	// Release inputs and slot
	if (release_inputs_slot(config) != MCFE_ERR_NONE) {
		LOG(LOG_ERR, "[hw%d][slot%d]Failed to inputs and slot of m2m use-case.", config->hw_id, config->slot_id);
	}

	// Release frames and buffer sets
	if (release_streams_frames_bufsets(config, 0) != MCFE_ERR_NONE) {
		LOG(LOG_ERR, "[hw%d][slot%d]Failed to release streams, frames and buffer sets of m2m use-case.", config->hw_id, config->slot_id);
	}

	if (config->config_states.curr) {
		LOG(LOG_WARNING, "[hw%d][slot%d]Stopping m2m use-case, Some components have not been stopped / deinitialised (current config: %u).",
		    config->hw_id, config->slot_id,
		    config->config_states.curr);
	}

	config->started = 0;

	return rc;
}

static int module_mcfe_usecase_release_resources_impl(module_mcfe_usecase_config_t *config)
{
	int rc = MCFE_ERR_NONE;

	// Check configuration pointer
	if (!config) {
		LOG(LOG_ERR, "Failed to release resources of m2m use-case. Use-case configuration data pointer is NULL.");
		return MCFE_ERR_INV_PARM;
	}

	if ((rc = release_inputs_slot(config)) != MCFE_ERR_NONE) {
		return rc;
	}

	if ((rc = release_streams_frames_bufsets(config, 0)) != MCFE_ERR_NONE) {
		return rc;
	}

	return rc;
}

/**************************************************
 * Event processor
 **************************************************/
static int module_mcfe_usecase_process_event(module_mcfe_usecase_config_t *config, module_mcfe_event_t event, module_mcfe_usecase_status_info_t *status_info)
{
	int rc = MCFE_ERR_NONE;
	isp_hw_ctx_t *p_hw_ctx = HB_NULL;

	// Check configuration pointer
	if (!config) {
		LOG(LOG_ERR, "Failed process event for m2m use-case. Use-case configuration data pointer is NULL.");
		return MCFE_ERR_INV_PARM;
	}

	// Check if usecase already started
	if (!config->started) {
		LOG(LOG_ERR, "[hw%d][slot%d]Failed to process m2m use-case event. Use-case is not started.",
		    config->hw_id, config->slot_id);
		return MCFE_ERR_NOT_RUN;
	}

	// Check if usecase configured
	if (config->config_states.curr != config->config_states.reqd) {
		LOG(LOG_ERR, "[hw%d][slot%d]Failed to process m2m use-case event ( current config: %u, required config: %u). Use-case is not fully configured.",
		    config->hw_id, config->slot_id,
		    config->config_states.curr,
		    config->config_states.reqd);
		return MCFE_ERR_NOT_INIT;
	}

	p_hw_ctx = isp_drv_get_hw_ctx(config->hw_id);
	if (p_hw_ctx == HB_NULL) {
		LOG(LOG_ERR, "p_hw_ctx = %pK, is null!\n", p_hw_ctx);
		return HB_FAILURE;
	}

	if (event == MODULE_MCFE_EVENT_RAW_BUFFER_READY) {
		aframe_t *raw_frame_in = NULL, *raw_frame_out = NULL;
		// Get raw frame to process
		if (frame_stream_get_frame(config->hw_id, config->slot_id, AFRAME_TYPE_RAW, AFRAME_STATE_EMPTY, &raw_frame_in)) {
			LOG(LOG_ERR, "[hw%d][slot%d]Failed to get source raw buffer from the frame streamer.", config->hw_id, config->slot_id);
			return MCFE_ERR_NO_RES;
		}

		// Update bufset with the new raw buffer
		if (module_mcfe_bufset_swap(config->hw_id, raw_frame_in, &raw_frame_out, config->bufset_raw, MCFE_BUFSET_SWAP_FILLED_IN_EMPTY_OUT) != MCFE_ERR_NONE) {
			LOG(LOG_ERR, "[hw%d][slot%d]Failed to swap in the raw buffer.", config->hw_id, config->slot_id);

			raw_frame_in->state = AFRAME_STATE_EMPTY;
			raw_frame_in->sequence = config->frame_sequence;

			// Update the status information struct
			module_mcfe_usecase_update_frame_status_info(MODULE_MCFE_USECASE_FRAME_SET_SWAP_ERROR, raw_frame_in, &(status_info->raw));

			frame_stream_put_frame(raw_frame_in);

			return MCFE_ERR_GENERAL;
		}

		// Update the status information struct
		module_mcfe_usecase_update_frame_status_info(MODULE_MCFE_USECASE_FRAME_SET_SWAP_SUCCESS, raw_frame_in, &(status_info->raw));

		// Check if swapped out raw frame is a valid frame pointer ( not likely, could happen if previous frame swap operation failed )
		if (raw_frame_out) {
			raw_frame_out->state = AFRAME_STATE_FULL;
			frame_stream_put_frame(raw_frame_out);
		}

		if (SCHED_MODE_MANUAL == p_hw_ctx->sched_mode) {
			interlock_manual_trigger(p_hw_ctx, config->slot_id);
		} else {
			rc = module_mcfe_slot_trigger_manual(config->hw_id, config->slot_id);
			if (rc != MCFE_ERR_NONE) {
				LOG(LOG_ERR, "[hw%d][slot%d]Error, failed to trigger manual slot.", config->hw_id,
				    config->slot_id);
			}
		}
	} else if (event == MODULE_MCFE_EVENT_OUT_BUFFER_READY) {
		if (config->output_config.output_mode != OUT_FORMAT_AXI_OUTPUT_MODE_DISABLE) {
			aframe_t *empty_frame = NULL, *filled_frame = NULL;
			if (frame_stream_get_frame(config->hw_id, config->slot_id, AFRAME_TYPE_OUT, AFRAME_STATE_EMPTY, &empty_frame)) {
				LOG(LOG_WARNING, "[hw%d][slot%d] Can't get empty output buffer from the frame streamer. Current buffers will be reused.",
				    config->hw_id, config->slot_id);

				if (module_mcfe_bufset_set_buf_status(config->hw_id, config->bufset_out, MCFE_BUFSET_STATUS_EMPTY) != MCFE_ERR_NONE) {
					LOG(LOG_ERR, "[hw%d][slot%d]Failed to set buffers of the buffer set to empty state.", config->hw_id, config->slot_id);
				}
			} else {
				config->frame_sequence = isp_hwif_get_frame_counter(config->hw_id);

				if (module_mcfe_bufset_swap(config->hw_id, empty_frame, &filled_frame, config->bufset_out, MCFE_BUFSET_SWAP_EMPTY_IN_FILLED_OUT) != MCFE_ERR_NONE) {
					LOG(LOG_WARNING, "[hw%d][slot%d]Failed to swap buffers.", config->hw_id, config->slot_id);

					empty_frame->state = AFRAME_STATE_EMPTY;
					empty_frame->sequence = config->frame_sequence;
					frame_stream_put_frame(empty_frame);

				} else {
					filled_frame->state = AFRAME_STATE_FULL;
					filled_frame->sequence = config->frame_sequence;
					frame_stream_put_frame(filled_frame);
				}
			}
		}

		LOG(LOG_NOTICE, "[hw%d][slot%d]remote outbuffer ready, sched_mode = %d", config->hw_id, config->slot_id, p_hw_ctx->sched_mode);
	}
	return rc;
}

/**************************************************
 * Init, deinit
 **************************************************/
int module_mcfe_usecase_init_m2m(uint32_t hw_id, module_mcfe_usecase_config_t *config, mcfe_slot_id_t slot_id, int hist_position_is_be)
{
	// Check configuration pointer
	if (!config) {
		LOG(LOG_ERR, "Failed to initialise m2m use-case. Use-case configuration data pointer is NULL.");
		return MCFE_ERR_INV_PARM;
	}

	// Initialize use-case instance
	system_memset(config, 0x0, sizeof(*config));

	// Initialize MCFE instance.
	config->functions.config = module_mcfe_usecase_config_impl;
	config->functions.start = module_mcfe_usecase_start_impl;
	config->functions.stop = module_mcfe_usecase_stop_impl;
	config->functions.process_event = module_mcfe_usecase_process_event;
	config->functions.release_resources = module_mcfe_usecase_release_resources_impl;

	config->type = MODULE_MCFE_USECASE_M2M;
	config->slot_mode = MODULE_MCFE_SLOT_MODE_MANUAL;
	config->hw_id = hw_id;
	config->slot_id = slot_id;
	config->hist_position_is_be = hist_position_is_be;
	config->frame_sequence = 0;

	config->config_states.reqd = (MODULE_MCFE_USECASE_RAW_STREAM_CONFIGURED |
				      MODULE_MCFE_USECASE_OUT_STREAM_CONFIGURED |
				      MODULE_MCFE_USECASE_RAW_BUFSET_CONFIGURED |
				      MODULE_MCFE_USECASE_OUT_BUFSET_CONFIGURED |
				      MODULE_MCFE_USECASE_SLOT_CONFIGURED |
				      MODULE_MCFE_USECASE_INPUT_CONFIGURED);

	config->initialized = 1;

	return MCFE_ERR_NONE;
}

int module_mcfe_usecase_deinit_m2m(module_mcfe_usecase_config_t *config)
{
	// Check configuration pointer
	if (!config) {
		LOG(LOG_ERR, "Failed to deinitialize m2m use-case. Use-case configuration data pointer is NULL.");
		return MCFE_ERR_INV_PARM;
	}

	// Release inputs and slot
	if (release_inputs_slot(config) != MCFE_ERR_NONE) {
		LOG(LOG_ERR, "[hw%d][slot%d]Failed to inputs and slot of m2m use-case.", config->hw_id, config->slot_id);
	}

	// Release frames and buffer sets
	if (release_streams_frames_bufsets(config, 1) != MCFE_ERR_NONE) {
		LOG(LOG_ERR, "[hw%d][slot%d]Failed to release streams, frames and buffer sets of m2m use-case .", config->hw_id, config->slot_id);
	}

	// Initialize use-case instance
	system_memset(config, 0x0, sizeof(*config));

	return MCFE_ERR_NONE;
}
