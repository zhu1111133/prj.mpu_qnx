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
#include "module_mcfe_common.h"
#include "module_mcfe_hwif.h"
#include "module_mcfe_service.h"

#if defined(CUR_MOD_NAME)
#undef CUR_MOD_NAME
#define CUR_MOD_NAME LOG_MODULE_MCFE
#else
#define CUR_MOD_NAME LOG_MODULE_MCFE
#endif

/**************************************************
 * Static types and globals
 **************************************************/
typedef struct _module_mcfe_slot_t {
	unsigned char occupied;
	module_mcfe_slot_cfg_t slot_cfg;
} module_mcfe_slot_t;

static module_mcfe_slot_t mcfe_slots[ISP_IP_MAX][MODULE_MCFE_SLOT_ARRAY_SIZE];

/**************************************************
 * Slot control interface
 **************************************************/
int module_mcfe_slot_init(uint32_t hw_id)
{
	int i;

	mcfe_hwif_slot_all_init(hw_id);
	for (i = 0; i < ISP_MCFE_MAX_SLOT; i++) {
		mcfe_slots[hw_id][i].occupied = 0;
	}

	return MCFE_ERR_NONE;
}

int module_mcfe_slot_create(uint32_t hw_id, mcfe_slot_id_t slot_id, module_mcfe_slot_cfg_t *slot_cfg)
{
	int rc = MCFE_ERR_NO_RES;
#if 0 // DYNAMIC_SLOT_ALLOCATION
    int i;

    *slot_id = -1;

    // Find empty slot and return id.
    for( i = 0; i < ISP_MCFE_MAX_SLOT; i++ ) {
        if( mcfe_slots[i].occupied == 0 ) {
            mcfe_slots[i].occupied = 1;
            rc = module_mcfe_slot_set_config(hw_id, i, slot_cfg );
            if( rc != MCFE_ERR_NONE ) {
                LOG( LOG_ERR, "Error, failed to configure slot %d", i );
                mcfe_slots[i].occupied = 0;

                return rc;
            }
            *slot_id = i;

            return MCFE_ERR_NONE;
        }
    }

    LOG( LOG_ERR, "Error, could not find empty slot to create." );
#else
	if (mcfe_slots[hw_id][slot_id].occupied == 0) {
		mcfe_slots[hw_id][slot_id].occupied = 1;
		rc = module_mcfe_slot_set_config(hw_id, slot_id, slot_cfg);
		if (rc != MCFE_ERR_NONE) {
			LOG(LOG_ERR, "[hw%d][slot%d]Error, failed to configure slot ", hw_id, slot_id);
			mcfe_slots[hw_id][slot_id].occupied = 0;

			return rc;
		}
	} else {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, slot is already created.", hw_id, slot_id);
		return MCFE_ERR_INV_PARM;
	}
#endif

	return rc;
}

int module_mcfe_slot_create_without_output(uint32_t hw_id, mcfe_slot_id_t slot_id, module_mcfe_slot_cfg_t *slot_cfg)
{
	int rc = MCFE_ERR_NO_RES;
#if 0 // DYNAMIC_SLOT_ALLOCATION
    int i;

    *slot_id = -1;

    // Find empty slot and return id.
    for( i = 0; i < ISP_MCFE_MAX_SLOT; i++ ) {
        if( mcfe_slots[i].occupied == 0 ) {
            mcfe_slots[i].occupied = 1;
            rc = module_mcfe_slot_set_config(hw_id, i, slot_cfg );
            if( rc != MCFE_ERR_NONE ) {
                LOG( LOG_ERR, "Error, failed to configure slot %d", i );
                mcfe_slots[i].occupied = 0;

                return rc;
            }
            *slot_id = i;

            return MCFE_ERR_NONE;
        }
    }

    LOG( LOG_ERR, "Error, could not find empty slot to create." );
#else
	if (mcfe_slots[hw_id][slot_id].occupied == 0) {
		mcfe_slots[hw_id][slot_id].occupied = 1;
		rc = module_mcfe_slot_set_config_without_output(hw_id, slot_id, slot_cfg);
		if (rc != MCFE_ERR_NONE) {
			LOG(LOG_ERR, "[hw%d][slot%d]Error, failed to configure slot", hw_id, slot_id);
			mcfe_slots[hw_id][slot_id].occupied = 0;

			return rc;
		}
	} else {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, slot is already created.", hw_id, slot_id);
		return MCFE_ERR_INV_PARM;
	}
#endif

	return rc;
}

int module_mcfe_slot_set_config_without_output(uint32_t hw_id, mcfe_slot_id_t slot_id, module_mcfe_slot_cfg_t *slot_cfg)
{
	uint8_t buf_id_raw[MODULE_MCFE_INPUT_PORT_MAX];
	int rc = MCFE_ERR_NONE;
	int i;

	// Error handler
	if (slot_id >= ISP_MCFE_MAX_SLOT) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, slot id is too big.", hw_id, slot_id);
		return MCFE_ERR_INV_PARM;
	} else if (mcfe_slots[hw_id][slot_id].occupied != 1) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, slot is not yet occupied.", hw_id, slot_id);
		return MCFE_ERR_INV_PARM;
	} else if (slot_cfg->slot_mode >= MODULE_MCFE_SLOT_MODE_MAX) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, invalid slot mode. (mode = %d)", hw_id, slot_id, slot_cfg->slot_mode);
		return MCFE_ERR_INV_PARM;
	} else if (slot_cfg->slot_bufset_raw == NULL) {
		if (slot_cfg->slot_mode != MODULE_MCFE_SLOT_MODE_PASS_THRU) {
			LOG(LOG_ERR, "[hw%d][slot%d]Error, slot raw buffer set pointer is NULL", hw_id, slot_id);
			return MCFE_ERR_INV_PARM;
		}
	} else if (slot_cfg->num_input != slot_cfg->slot_bufset_raw->buffs.num_planes) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, slot number of inputs (%d) and buffer set number of planes (%d) don't match.", hw_id, slot_id,
		    slot_cfg->num_input, slot_cfg->slot_bufset_raw->buffs.num_planes);
		return MCFE_ERR_INV_PARM;
	} else {
		for (i = 0; i < MODULE_MCFE_BUFSET_MAX_FRAMES; i++) {
			if ((slot_cfg->slot_bufset_raw->frames.frame[i] == NULL) && (i < slot_cfg->slot_bufset_raw->frames.num_frames) && ((slot_cfg->slot_bufset_raw->flags & MCFE_BUFSET_FLAG_CREATE_EMPTY) == 0)) {
				LOG(LOG_ERR, "[hw%d][slot%d]Error, raw buffer set associated frame %d pointer is NULL.", hw_id, slot_id, i);
				return MCFE_ERR_INV_PARM;
			}
		}
	}

	// Prepare buffer ids and flag slt.
	if (slot_cfg->slot_mode == MODULE_MCFE_SLOT_MODE_MANUAL) {
		if (slot_cfg->num_input > MODULE_MCFE_INPUT_PORT_MAX) {
			LOG(LOG_ERR, "[hw%d][slot%d]Number of slot inputs (%d) exceeds maximum value (%d).", hw_id, slot_id, slot_cfg->num_input, MODULE_MCFE_INPUT_PORT_MAX);
			return MCFE_ERR_INV_PARM;
		}

		// Check if all configured buffer queues have buffers and get their ids
		for (i = 0; i < slot_cfg->num_input; i++) {
			// Handle sensor channel ordering

			if (module_mcfe_bufset_get_buf_id(hw_id, slot_cfg->slot_bufset_raw, -1, i, MCFE_BUFSET_STATUS_EMPTY, &buf_id_raw[i]) != MCFE_ERR_NONE) {
				LOG(LOG_ERR, "[hw%d][slot%d]Slot failed to get empty buffer index from buffer set (type = %d, index = %d, plane = %d)",
				    hw_id, slot_id, slot_cfg->slot_bufset_raw->type, slot_cfg->slot_bufset_raw->index, i);
				return MCFE_ERR_NO_RES;
			}

			LOG(LOG_DEBUG, "[hw%d][slot%d]plane = %d raw buffer index = %d", hw_id, slot_id, i, buf_id_raw[i]);
		}
	} else {
		for (i = 0; i < slot_cfg->num_input; i++) {
			if (slot_cfg->slot_input_port_id[i] >= MODULE_MCFE_INPUT_PORT_MAX) {
				LOG(LOG_ERR, "[hw%d][slot%d]Error, invalid input port id (port id = %d), channel %d.", hw_id, slot_id, slot_cfg->slot_input_port_id[i], i);
				return MCFE_ERR_INV_PARM;
			}
		}
	}

	mcfe_hwif_slot_out_buf_cfg_t hwif_out_buf_cfg = { 0 };
	hwif_out_buf_cfg.slot_output_num = slot_cfg->num_output;

	// mcfe_hwif_slot_output_config( slot_id, &hwif_out_buf_cfg );

	// Update variable.
	mcfe_slots[hw_id][slot_id].slot_cfg = *slot_cfg;

	// Check slot mode and configure buffers/inputs
	if (slot_cfg->slot_mode == MODULE_MCFE_SLOT_MODE_MANUAL) {
		mcfe_hwif_slot_inputs_config(hw_id, slot_id, slot_cfg->num_input, buf_id_raw);
	} else {
		mcfe_hwif_slot_inputs_config(hw_id, slot_id, slot_cfg->num_input, slot_cfg->slot_input_port_id);
	}

	mcfe_hwif_disable_hist_on_slot_and_input(hw_id, slot_id, slot_cfg->slot_input_port_id[0]);
	mcfe_hwif_slot_cfg_CDMA_config(hw_id, slot_id, slot_cfg->cdma_addr, slot_cfg->hist_position_is_be);

	if (slot_cfg->is_remote == 0) {
		mcfe_hwif_slot_stat_CDMA_config(hw_id, slot_cfg->slot_input_port_id[0], slot_cfg->cdma_addr, slot_cfg->hist_position_is_be);
	}

	// Update hardware registers for [Top].
	int width, height;
	if (slot_cfg->slot_mode == MODULE_MCFE_SLOT_MODE_MANUAL) {
		width = slot_cfg->slot_bufset_raw->frames.cached_planes[0].width;
		height = slot_cfg->slot_bufset_raw->frames.cached_planes[0].height;
	} else {
		module_mcfe_input_cfg_t input_cfg;
		rc = module_mcfe_input_get_input_cfg(hw_id, slot_cfg->slot_input_port_id[0], &input_cfg);
		if (rc != MCFE_ERR_NONE) {
			LOG(LOG_ERR, "[hw%d][slot%d]Error, failed to find out buffer from bufq (bufq_id = 0x%04x).", hw_id, slot_id, slot_cfg->slot_input_port_id[0]);
			return rc;
		}

		width = input_cfg.h_size;
		height = input_cfg.v_size;
	}

	int rggb_start = slot_cfg->rggb_start;
	int cfa_pattern = slot_cfg->cfa_pattern;
	LOG(LOG_DEBUG, "[hw%d][slot%d]Top configuration [width = %d, height = %d, rggb_start = %d, cfa_pattern = %d].", hw_id, slot_id, width, height, rggb_start, cfa_pattern);
	isp_hwif_top_config(slot_cfg->cdma_addr, width, height, rggb_start, cfa_pattern);

	return rc;
}

int module_mcfe_slot_set_config(uint32_t hw_id, mcfe_slot_id_t slot_id, module_mcfe_slot_cfg_t *slot_cfg)
{
	uint8_t buf_id_raw[MODULE_MCFE_INPUT_PORT_MAX];
	int rc = MCFE_ERR_NONE;
	int i;

	// Error handler
	if (slot_id >= ISP_MCFE_MAX_SLOT) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, slot id is too big.", hw_id, slot_id);
		return MCFE_ERR_INV_PARM;
	} else if (mcfe_slots[hw_id][slot_id].occupied != 1) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, slot is not yet occupied.", hw_id, slot_id);
		return MCFE_ERR_INV_PARM;
	} else if (slot_cfg->slot_mode >= MODULE_MCFE_SLOT_MODE_MAX) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, invalid slot mode. (mode = %d)", hw_id, slot_id, slot_cfg->slot_mode);
		return MCFE_ERR_INV_PARM;
	} else if ((slot_cfg->num_output > 0) && (slot_cfg->slot_bufset_out == NULL)) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, slot output buffer set pointer is NULL", hw_id, slot_id);
		return MCFE_ERR_INV_PARM;
	} else if (slot_cfg->slot_bufset_raw == NULL) {
		if (slot_cfg->slot_mode != MODULE_MCFE_SLOT_MODE_PASS_THRU) {
			LOG(LOG_ERR, "[hw%d][slot%d]Error, slot raw buffer set pointer is NULL", hw_id, slot_id);
			return MCFE_ERR_INV_PARM;
		}
	} else if ((slot_cfg->num_output > 0) && (slot_cfg->num_output != slot_cfg->slot_bufset_out->buffs.num_planes)) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, slot number of outputs (%d) and buffer set number of planes (%d) don't match.", hw_id, slot_id,
		    slot_cfg->num_output, slot_cfg->slot_bufset_out->buffs.num_planes);
		return MCFE_ERR_INV_PARM;
	} else if (slot_cfg->num_input != slot_cfg->slot_bufset_raw->buffs.num_planes) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, slot number of inputs (%d) and buffer set number of planes (%d) don't match.", hw_id, slot_id,
		    slot_cfg->num_input, slot_cfg->slot_bufset_raw->buffs.num_planes);
		return MCFE_ERR_INV_PARM;
	} else if ((slot_cfg->num_output > 0) && (slot_cfg->slot_bufset_out->frames.num_frames > 2)) {
		LOG(LOG_ERR, "[hw%d][slot%d]Output buffer count of %d is not supported.", hw_id, slot_id, slot_cfg->slot_bufset_out->frames.num_frames);
		return MCFE_ERR_INV_PARM;
	} else {
		for (i = 0; i < MODULE_MCFE_BUFSET_MAX_FRAMES; i++) {
			if ((slot_cfg->slot_bufset_raw->frames.frame[i] == NULL) &&
			    (i < slot_cfg->slot_bufset_raw->frames.num_frames) &&
			    ((slot_cfg->slot_bufset_raw->flags & MCFE_BUFSET_FLAG_CREATE_EMPTY) == 0)) {
				LOG(LOG_ERR, "[hw%d][slot%d]Error, raw buffer set associated frame %d pointer is NULL.", hw_id, slot_id, i);
				return MCFE_ERR_INV_PARM;
			}

			if ((slot_cfg->num_output > 0) && (slot_cfg->slot_bufset_out->frames.frame[i] == NULL) &&
			    (i < slot_cfg->slot_bufset_out->frames.num_frames) &&
			    ((slot_cfg->slot_bufset_out->flags & MCFE_BUFSET_FLAG_CREATE_EMPTY) == 0)) {
				LOG(LOG_ERR, "[hw%d][slot%d]Error, out buffer set associated frame %d pointer is NULL.", hw_id, slot_id, i);
				return MCFE_ERR_INV_PARM;
			}
		}
	}

	// Prepare buffer ids and flag slt.
	if (slot_cfg->slot_mode == MODULE_MCFE_SLOT_MODE_MANUAL) {
		if (slot_cfg->num_input > MODULE_MCFE_INPUT_PORT_MAX) {
			LOG(LOG_ERR, "[hw%d][slot%d]Number of slot inputs (%d) exceeds maximum value (%d).", hw_id, slot_id, slot_cfg->num_input, MODULE_MCFE_INPUT_PORT_MAX);
			return MCFE_ERR_INV_PARM;
		}

		// Check if all configured buffer queues have buffers and get their ids
		for (i = 0; i < slot_cfg->num_input; i++) {
			// Handle sensor channel ordering

			if (module_mcfe_bufset_get_buf_id(hw_id, slot_cfg->slot_bufset_raw, -1, i, MCFE_BUFSET_STATUS_EMPTY, &buf_id_raw[i]) != MCFE_ERR_NONE) {
				LOG(LOG_ERR, "[hw%d][slot%d]failed to get empty buffer index from buffer set (type = %d, index = %d, plane = %d)",
				    hw_id, slot_id, slot_cfg->slot_bufset_raw->type, slot_cfg->slot_bufset_raw->index, i);
				return MCFE_ERR_NO_RES;
			}

			LOG(LOG_DEBUG, "[hw%d][slot%d]plane = %d raw buffer index = %d", hw_id, slot_id, i, buf_id_raw[i]);
		}
	} else {
		for (i = 0; i < slot_cfg->num_input; i++) {
			if (slot_cfg->slot_input_port_id[i] >= MODULE_MCFE_INPUT_PORT_MAX) {
				LOG(LOG_ERR, "[hw%d][slot%d]Error, invalid input port id (port id = %d), channel %d.", hw_id, slot_id, slot_cfg->slot_input_port_id[i], i);
				return MCFE_ERR_INV_PARM;
			}
		}
	}

	mcfe_hwif_slot_out_buf_cfg_t hwif_out_buf_cfg = { 0 };
	hwif_out_buf_cfg.slot_output_num = slot_cfg->num_output;

	for (i = 0; i < slot_cfg->num_output; i++) {
		hwif_out_buf_cfg.slot_output_buffers[i] = slot_cfg->slot_bufset_out->frames.cached_planes[i].hw_cfg.axi;

		if (module_mcfe_bufset_get_buf_id(hw_id, slot_cfg->slot_bufset_out, 0, i, MCFE_BUFSET_STATUS_EMPTY, &hwif_out_buf_cfg.first[i]) != MCFE_ERR_NONE) {
			if (slot_cfg->slot_mode != MODULE_MCFE_SLOT_MODE_PASS_THRU) {
				LOG(LOG_ERR, "[hw%d][slot%d]Slot failed to get empty buffer index from buffer set (type = %d, index = %d, plane = %d)",
				    hw_id, slot_id, slot_cfg->slot_bufset_raw->type, slot_cfg->slot_bufset_raw->index, i);
			}
			return MCFE_ERR_NO_RES;
		}

		if (slot_cfg->slot_bufset_out->frames.num_frames == 2) {
			if (module_mcfe_bufset_get_buf_id(hw_id, slot_cfg->slot_bufset_out, 1, i, MCFE_BUFSET_STATUS_EMPTY, &hwif_out_buf_cfg.second[i]) != MCFE_ERR_NONE) {
				if (slot_cfg->slot_mode != MODULE_MCFE_SLOT_MODE_PASS_THRU) {
					LOG(LOG_ERR, "[hw%d][slot%d]Slot failed to get empty buffer index from buffer set (type = %d, index = %d, plane = %d)", hw_id,
					    slot_id, slot_cfg->slot_bufset_raw->type, slot_cfg->slot_bufset_raw->index, i);
				}
				return MCFE_ERR_NO_RES;
			}
		} else {
			hwif_out_buf_cfg.second[i] = 0xFF;
		}
	}

	mcfe_hwif_slot_output_config(slot_cfg->hw_id, slot_id, &hwif_out_buf_cfg);

	// Update variable.
	mcfe_slots[hw_id][slot_id].slot_cfg = *slot_cfg;

	// Check slot mode and configure buffers/inputs
	if (slot_cfg->slot_mode == MODULE_MCFE_SLOT_MODE_MANUAL) {
		mcfe_hwif_slot_inputs_config(slot_cfg->hw_id, slot_id, slot_cfg->num_input, buf_id_raw);
	} else {
		mcfe_hwif_slot_inputs_config(slot_cfg->hw_id, slot_id, slot_cfg->num_input, slot_cfg->slot_input_port_id);
	}

	mcfe_hwif_disable_hist_on_slot_and_input(slot_cfg->hw_id, slot_id, slot_cfg->slot_input_port_id[0]);
	mcfe_hwif_slot_cfg_CDMA_config(slot_cfg->hw_id, slot_id, slot_cfg->cdma_addr, slot_cfg->hist_position_is_be);

	if (slot_cfg->is_remote == 0) {
		mcfe_hwif_slot_stat_CDMA_config(slot_cfg->hw_id, slot_cfg->slot_input_port_id[0], slot_cfg->cdma_addr, slot_cfg->hist_position_is_be);
	}

	// Update hardware registers for [Top].
	int width, height;
	if (slot_cfg->slot_mode == MODULE_MCFE_SLOT_MODE_MANUAL) {
		width = slot_cfg->slot_bufset_raw->frames.cached_planes[0].width;
		height = slot_cfg->slot_bufset_raw->frames.cached_planes[0].height;
	} else {
		module_mcfe_input_cfg_t input_cfg;
		rc = module_mcfe_input_get_input_cfg(hw_id, slot_cfg->slot_input_port_id[0], &input_cfg);
		if (rc != MCFE_ERR_NONE) {
			LOG(LOG_ERR, "[hw%d][slot%d]Error, failed to find out buffer from bufq (bufq_id = 0x%04x).", hw_id, slot_id, slot_cfg->slot_input_port_id[0]);
			return rc;
		}

		width = input_cfg.h_size;
		height = input_cfg.v_size;
	}

	int rggb_start = slot_cfg->rggb_start;
	int cfa_pattern = slot_cfg->cfa_pattern;
	LOG(LOG_DEBUG, "[hw%d][slot%d]Top configuration [width = %d, height = %d, rggb_start = %d, cfa_pattern = %d].", hw_id, slot_id, width, height, rggb_start, cfa_pattern);
	isp_hwif_top_config(slot_cfg->cdma_addr, width, height, rggb_start, cfa_pattern);

	return rc;
}

int module_mcfe_slot_get_config(uint32_t hw_id, mcfe_slot_id_t slot_id, module_mcfe_slot_cfg_t *slot_cfg)
{
	int rc = MCFE_ERR_NONE;

	// Error handler
	if (slot_id >= ISP_MCFE_MAX_SLOT) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, slot id is too big.", hw_id, slot_id);
		return MCFE_ERR_INV_PARM;
	} else if (slot_cfg == NULL) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, NULL param passed.", hw_id, slot_id);
		return MCFE_ERR_INV_PARM;
	} else if (mcfe_slots[hw_id][slot_id].occupied != 1) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, slot is not yet occupied.", hw_id, slot_id);
		return MCFE_ERR_INV_PARM;
	}

	// Get config.
	*slot_cfg = mcfe_slots[hw_id][slot_id].slot_cfg;

	return rc;
}

int module_mcfe_slot_get_slot_id_with_input_id(uint32_t hw_id, mcfe_slot_id_t *slot_id, unsigned char input_id)
{
	int i, j, rc = MCFE_ERR_NO_RES;

	// Error handler
	if (input_id >= MODULE_MCFE_INPUT_PORT_MAX) {
		LOG(LOG_ERR, "[hw%d]Error, invalid input id (%d).", hw_id, input_id);
		return MCFE_ERR_INV_PARM;
	}

	// Search the slot that possesses this input port.
	*slot_id = MODULE_MCFE_SLOT_ARRAY_SIZE;
	for (i = 0; i < MODULE_MCFE_SLOT_ARRAY_SIZE; i++) {
		module_mcfe_slot_t *pslot = &mcfe_slots[hw_id][i];

		if ((pslot->occupied != 0) && (pslot->slot_cfg.slot_mode != MODULE_MCFE_SLOT_MODE_MANUAL)) {
			for (j = 0; j < pslot->slot_cfg.num_input; j++) {
				if (input_id == pslot->slot_cfg.slot_input_port_id[j]) {
					if (*slot_id == MODULE_MCFE_SLOT_ARRAY_SIZE) {
						LOG(LOG_DEBUG, "[hw%d][slot%d]Found input %d  (oc=%d, md=%d, id=%d, nm=%d).",
						    hw_id,
						    i,
						    input_id,
						    pslot->occupied,
						    pslot->slot_cfg.slot_mode,
						    pslot->slot_cfg.slot_input_port_id[j],
						    pslot->slot_cfg.num_input);
						*slot_id = i;
						rc = MCFE_ERR_NONE;
					} else {
						LOG(LOG_ERR, "[hw%d][slot%d]Error, duplicated input %d and %d.", hw_id, *slot_id, input_id, i);
						return MCFE_ERR_GENERAL;
					}
				}
			}
		}
	}

	return rc;
}

int module_mcfe_slot_start(uint32_t hw_id, mcfe_slot_id_t slot_id)
{
	int rc = MCFE_ERR_NONE;

	// Error handler
	if (slot_id >= ISP_MCFE_MAX_SLOT ||
	    mcfe_slots[hw_id][slot_id].occupied == 0) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, invalid slot id.", hw_id, slot_id);
		return MCFE_ERR_INV_PARM;
	}

	// Update hardware register.
	mcfe_hwif_set_slot_mode(hw_id, slot_id, mcfe_slots[hw_id][slot_id].slot_cfg.slot_mode);

	return rc;
}

int module_mcfe_slot_trigger_manual(uint32_t hw_id, mcfe_slot_id_t slot_id)
{
	unsigned int i;
	uint8_t buffer_ids[ISP_MCFE_MAX_INPUT];
	module_mcfe_slot_cfg_t *slot_cfg;

	// Error handlers
	if (slot_id >= ISP_MCFE_MAX_SLOT || mcfe_slots[hw_id][slot_id].occupied == 0) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, invalid slot id.", hw_id, slot_id);
		return MCFE_ERR_INV_PARM;
	}

	slot_cfg = &(mcfe_slots[hw_id][slot_id].slot_cfg);

	if (slot_cfg->slot_bufset_raw->buffs.num_planes > ISP_MCFE_MAX_INPUT) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, number of buffers (%d) exceeds maximum allowed number (%d).", hw_id, slot_id,
		    slot_cfg->slot_bufset_raw->buffs.num_planes, ISP_MCFE_MAX_INPUT);
		return MCFE_ERR_INV_PARM;
	}

	for (i = 0; i < slot_cfg->slot_bufset_raw->buffs.num_planes; i++) {
		// Handling reverse order of sensor channels

		if (module_mcfe_bufset_get_buf_id(hw_id, slot_cfg->slot_bufset_raw, -1, i, MCFE_BUFSET_STATUS_FILLED, &buffer_ids[i]) != MCFE_ERR_NONE) {
			LOG(LOG_ERR, "[hw%d][slot%d]Slot failed to get filled buffer index from buffer set (type = %d, index = %d, plane = %d)", hw_id,
			    slot_id, slot_cfg->slot_bufset_raw->type, slot_cfg->slot_bufset_raw->index, i);
			return MCFE_ERR_NO_RES;
		}
	}

	// Configure slot input buffers
	mcfe_hwif_slot_input_config(hw_id, slot_id, buffer_ids, slot_cfg->slot_bufset_raw->buffs.num_planes);

	// Update hardware register.
	mcfe_hwif_slot_trigger(hw_id, slot_id, 1);

	return MCFE_ERR_NONE;
}

int module_mcfe_slot_cdma_address_update(uint32_t hw_id, unsigned short slot_id, unsigned int addr_cfg_cdma, unsigned int addr_stats_cdma)
{
	int rc = MCFE_ERR_NONE;

	// Error handler
	if (slot_id >= ISP_MCFE_MAX_SLOT ||
	    mcfe_slots[hw_id][slot_id].occupied == 0) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, invalid slot id.", hw_id, slot_id);
		return MCFE_ERR_INV_PARM;
	}

	// Update hardware register.
	mcfe_hwif_slot_cfg_CDMA_config(hw_id, slot_id, addr_cfg_cdma, mcfe_slots[hw_id][slot_id].slot_cfg.hist_position_is_be); // Slot
	if (mcfe_slots[hw_id][slot_id].slot_cfg.is_remote == 0)
		mcfe_hwif_slot_stat_CDMA_config(hw_id, slot_id, addr_stats_cdma, mcfe_slots[hw_id][slot_id].slot_cfg.hist_position_is_be); // Input

	return rc;
}

int module_mcfe_slot_stop(uint32_t hw_id, mcfe_slot_id_t slot_id)
{
	int rc = MCFE_ERR_NONE;

	// Error handler
	if (slot_id >= ISP_MCFE_MAX_SLOT ||
	    mcfe_slots[hw_id][slot_id].occupied == 0) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, invalid slot id.", hw_id, slot_id);
		return MCFE_ERR_INV_PARM;
	}

	// Update hardware register.
	mcfe_hwif_set_slot_mode(hw_id, slot_id, 0);

	return rc;
}

int module_mcfe_slot_destroy(uint32_t hw_id, mcfe_slot_id_t slot_id)
{
	int rc = MCFE_ERR_NONE;

	// Error handler
	if (slot_id >= ISP_MCFE_MAX_SLOT) {
		LOG(LOG_ERR, "[hw%d][slot%d]Error, invalid slot id.", hw_id, slot_id);
		return MCFE_ERR_INV_PARM;
	}

	// Stop and destroy slot.
	module_mcfe_slot_stop(hw_id, slot_id);
	mcfe_slots[hw_id][slot_id].occupied = 0;

	return rc;
}

int module_mcfe_slot_get_free_inputs(uint32_t hw_id, mcfe_slot_id_t slot_id)
{
	mcfe_slot_id_t input_slot_id;
	int i, retval = 0;

	// Look for slots on all inputs.
	for (i = 0; i < MODULE_MCFE_INPUT_PORT_MAX; i++) {
		int rc = module_mcfe_slot_get_slot_id_with_input_id(hw_id, &input_slot_id, i);
		if (rc == MCFE_ERR_NO_RES) {
			retval++;
			continue;
		} else if (rc != MCFE_ERR_NONE) {
			LOG(LOG_ERR, "[hw%d][slot%d]Error, failed to get slot id for input %d (rc = %d)\n", hw_id, slot_id, i, rc);
			return 0;
		} else if (input_slot_id == slot_id) {
			retval++;
		}
	}

	return retval;
}
