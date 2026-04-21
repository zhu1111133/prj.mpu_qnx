/*
*
* SPDX-License-Identifier: GPL-2.0
*
* Copyright (C) 2011-2022 ARM or its affiliates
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

/**
 *
 * Internal defines for register IO
 */

#ifndef AID_REG_IO_MAP_H
#define AID_REG_IO_MAP_H

/**
 * REG_ISP_FE_INTERRUPTS_STAT_VALID  ready status for module events
 */
#define REG_ISP_FE_INTERRUPTS_STAT_VALID_OFFSET ( 0x000acU )
#define REG_ISP_FE_INTERRUPTS_STAT_VALID_BIST_STATUS_START ( 9U )
#define REG_ISP_FE_INTERRUPTS_STAT_VALID_BIST_STATUS_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_STREAM_CROSSBAR_STREAM1_SELECT  select the mode for the mcfe input 1
 */
#define REG_ISP_FE_STREAM_CROSSBAR_STREAM1_SELECT_OFFSET ( 0x003e0U )
#define REG_ISP_FE_STREAM_CROSSBAR_STREAM1_SELECT_START ( 0U )
#define REG_ISP_FE_STREAM_CROSSBAR_STREAM1_SELECT_EXTRA_BITS ( 1U )
/* 0 : off */
/* 1 : select data from one input. */
/* 2 : select data from one input and filter by id. */


/**
 * REG_ISP_FE_STREAM_CROSSBAR_STREAM2_SELECT  select the mode for the mcfe input 2
 */
#define REG_ISP_FE_STREAM_CROSSBAR_STREAM2_SELECT_OFFSET ( 0x003e4U )
#define REG_ISP_FE_STREAM_CROSSBAR_STREAM2_SELECT_START ( 0U )
#define REG_ISP_FE_STREAM_CROSSBAR_STREAM2_SELECT_EXTRA_BITS ( 1U )
/* 0 : off */
/* 1 : select data from one input. */
/* 2 : select data from one input and filter by id. */


/**
 * REG_ISP_FE_STREAM_CROSSBAR_STREAM3_SELECT  select the mode for the mcfe input 3
 */
#define REG_ISP_FE_STREAM_CROSSBAR_STREAM3_SELECT_OFFSET ( 0x003e8U )
#define REG_ISP_FE_STREAM_CROSSBAR_STREAM3_SELECT_START ( 0U )
#define REG_ISP_FE_STREAM_CROSSBAR_STREAM3_SELECT_EXTRA_BITS ( 1U )
/* 0 : off */
/* 1 : select data from one input. */
/* 2 : select data from one input and filter by id. */


/**
 * REG_ISP_FE_STREAM_CROSSBAR_STREAM4_SELECT  select the mode for the mcfe input 4
 */
#define REG_ISP_FE_STREAM_CROSSBAR_STREAM4_SELECT_OFFSET ( 0x003ecU )
#define REG_ISP_FE_STREAM_CROSSBAR_STREAM4_SELECT_START ( 0U )
#define REG_ISP_FE_STREAM_CROSSBAR_STREAM4_SELECT_EXTRA_BITS ( 1U )
/* 0 : off */
/* 1 : select data from one input. */
/* 2 : select data from one input and filter by id. */


/**
 * REG_ISP_FE_MCFE_FIFO1_LOW_WATERMARK
 * 		  when several channels are aligned at the mcfe output the line starts when fifos are filled above low watermark on
 * all the synchronized channels.
 *
 */
#define REG_ISP_FE_MCFE_FIFO1_LOW_WATERMARK_OFFSET ( 0x00404U )
#define REG_ISP_FE_MCFE_FIFO1_LOW_WATERMARK_START ( 0U )
#define REG_ISP_FE_MCFE_FIFO1_LOW_WATERMARK_EXTRA_BITS ( 15U )

/**
 * REG_ISP_FE_MCFE_FIFO1_HIGH_WATERMARK
 * 		  when several channels are aligned at the mcfe output the line starts when any of the fifos are filled above high
 * watermark. this take piority over the low watermark check.
 *
 */
#define REG_ISP_FE_MCFE_FIFO1_HIGH_WATERMARK_OFFSET ( 0x00404U )
#define REG_ISP_FE_MCFE_FIFO1_HIGH_WATERMARK_START ( 16U )
#define REG_ISP_FE_MCFE_FIFO1_HIGH_WATERMARK_EXTRA_BITS ( 15U )

/**
 * REG_ISP_FE_MCFE_FIFO2_LOW_WATERMARK
 * 		  see description for fifo1 low watermark
 *
 */
#define REG_ISP_FE_MCFE_FIFO2_LOW_WATERMARK_OFFSET ( 0x00408U )
#define REG_ISP_FE_MCFE_FIFO2_LOW_WATERMARK_START ( 0U )
#define REG_ISP_FE_MCFE_FIFO2_LOW_WATERMARK_EXTRA_BITS ( 15U )

/**
 * REG_ISP_FE_MCFE_FIFO2_HIGH_WATERMARK
 * 		  see description for fifo1 high watermark
 *
 */
#define REG_ISP_FE_MCFE_FIFO2_HIGH_WATERMARK_OFFSET ( 0x00408U )
#define REG_ISP_FE_MCFE_FIFO2_HIGH_WATERMARK_START ( 16U )
#define REG_ISP_FE_MCFE_FIFO2_HIGH_WATERMARK_EXTRA_BITS ( 15U )

/**
 * REG_ISP_FE_MCFE_FIFO3_LOW_WATERMARK
 * 		  see description for fifo1 low watermark
 *
 */
#define REG_ISP_FE_MCFE_FIFO3_LOW_WATERMARK_OFFSET ( 0x0040cU )
#define REG_ISP_FE_MCFE_FIFO3_LOW_WATERMARK_START ( 0U )
#define REG_ISP_FE_MCFE_FIFO3_LOW_WATERMARK_EXTRA_BITS ( 15U )

/**
 * REG_ISP_FE_MCFE_FIFO3_HIGH_WATERMARK
 * 		  see description for fifo1 high watermark
 *
 */
#define REG_ISP_FE_MCFE_FIFO3_HIGH_WATERMARK_OFFSET ( 0x0040cU )
#define REG_ISP_FE_MCFE_FIFO3_HIGH_WATERMARK_START ( 16U )
#define REG_ISP_FE_MCFE_FIFO3_HIGH_WATERMARK_EXTRA_BITS ( 15U )

/**
 * REG_ISP_FE_MCFE_FIFO4_LOW_WATERMARK
 * 		  see description for fifo1 low watermark
 *
 */
#define REG_ISP_FE_MCFE_FIFO4_LOW_WATERMARK_OFFSET ( 0x00410U )
#define REG_ISP_FE_MCFE_FIFO4_LOW_WATERMARK_START ( 0U )
#define REG_ISP_FE_MCFE_FIFO4_LOW_WATERMARK_EXTRA_BITS ( 15U )

/**
 * REG_ISP_FE_MCFE_FIFO4_HIGH_WATERMARK
 * 		  see description for fifo1 high watermark
 *
 */
#define REG_ISP_FE_MCFE_FIFO4_HIGH_WATERMARK_OFFSET ( 0x00410U )
#define REG_ISP_FE_MCFE_FIFO4_HIGH_WATERMARK_START ( 16U )
#define REG_ISP_FE_MCFE_FIFO4_HIGH_WATERMARK_EXTRA_BITS ( 15U )

/**
 * REG_ISP_FE_MCFE_SCHEDULER_MODE
 *            predefined operation modes
 *
 */
#define REG_ISP_FE_MCFE_SCHEDULER_MODE_OFFSET ( 0x00414U )
#define REG_ISP_FE_MCFE_SCHEDULER_MODE_START ( 0U )
#define REG_ISP_FE_MCFE_SCHEDULER_MODE_EXTRA_BITS ( 3U )
/* 0 : stopped */
/* 1 : manual scheduling */
/* 2 : single stream on first input */
/* 3 : dual stream (fifo only) */
/* 4 : dual stream (frame buffer) */
/* 5 : triple stream (first through frame buffer, second through fifo, third direct) */
/* 6 : quad stream (first and second through frame buffer, third through fifo, fourth direct) */
/* 7 : single stream dol, configuraton is defined by input_mode (valid input_modes 0..2) */
/* 8 : two sensors tdmf flex schedule */
/* 9 : two 2x dol sensors tdmf flex schedule */
/* 10 : three sensors tdmf flex schedule */
/* 11 : four sensors tdmf flex schedule */
/* 12 : two sensors tdmf fix schedule */
/* 13 : two 2x dol sensors tdmf fix schedule */
/* 14 : three sensors tdmf fix schedule */
/* 15 : four sensors tdmf fix schedule */


/**
 * REG_ISP_FE_MCFE_START_SLOT
 *             0xff - idle (normal state)
 *             0..15 - slot to trigger in sram source mode. only transition from 0xff is counted as an event
 *
 */
#define REG_ISP_FE_MCFE_START_SLOT_OFFSET ( 0x00418U )
#define REG_ISP_FE_MCFE_START_SLOT_START ( 0U )
#define REG_ISP_FE_MCFE_START_SLOT_EXTRA_BITS ( 7U )

/**
 * REG_ISP_FE_MCFE_PQ_CLEAR
 *             reset the processing queue:
 *             set to 0 during normal mcfe operation
 *             set to 1 to purge all pending jobs in the processing queue (e.g. during error recovery)
 *
 */
#define REG_ISP_FE_MCFE_PQ_CLEAR_OFFSET ( 0x00418U )
#define REG_ISP_FE_MCFE_PQ_CLEAR_START ( 8U )
#define REG_ISP_FE_MCFE_PQ_CLEAR_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_MCFE_PQ_LEVEL number of entries currently in the processing queue
 */
#define REG_ISP_FE_MCFE_PQ_LEVEL_OFFSET ( 0x0041cU )
#define REG_ISP_FE_MCFE_PQ_LEVEL_START ( 16U )
#define REG_ISP_FE_MCFE_PQ_LEVEL_EXTRA_BITS ( 4U )

/**
 * REG_ISP_FE_MCFE_SLOT_MODE
 */
#define REG_ISP_FE_MCFE_SLOT_MODE_OFFSET ( 0x00430U )
#define REG_ISP_FE_MCFE_SLOT_MODE_STRIDE ( 1U )
#define REG_ISP_FE_MCFE_SLOT_MODE_SIZE_X ( 16U )
#define REG_ISP_FE_MCFE_SLOT_MODE_START ( 0U )
#define REG_ISP_FE_MCFE_SLOT_MODE_EXTRA_BITS ( 3U )
/* 0 : inactive */
/* 1 : pass through, including sub-frame delay through axi. slot_delay is added after frame finished before processing
 * the next frame */
/* 2 : tdmf fixed. slot_event is input to sync, processing will start after slot_delay) */
/* 3 : tdmf flex slot. also test context if no inputs are assigned. */
/* 4 : frame and/or config from ram source. trigger tpg if no inputs are assigned. effectively one-shot mode with any
 * combination of upload config, feed frame, download config. triggered by changing start_slot from -1 to slot number */
/* 5 : config transfer mode. effectively one-shot mode with any combination of upload config and download config. */
/* 6 : cancel and clear errors */


/**
 * REG_ISP_FE_MCFE_SLOT_DELAY
 *           for fixed tdmf operation: delay after the slot_event.
 *           for flexible tdmf and for streaming modes - delay after post-frame downloading of the config.
 *
 */
#define REG_ISP_FE_MCFE_SLOT_DELAY_OFFSET ( 0x00460U )
#define REG_ISP_FE_MCFE_SLOT_DELAY_STRIDE ( 4U )
#define REG_ISP_FE_MCFE_SLOT_DELAY_SIZE_X ( 16U )
#define REG_ISP_FE_MCFE_SLOT_DELAY_START ( 0U )
#define REG_ISP_FE_MCFE_SLOT_DELAY_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FE_MCFE_SLOT_CFG_VALID
 *            valid bit for config dma settings
 *
 */
#define REG_ISP_FE_MCFE_SLOT_CFG_VALID_OFFSET ( 0x004a0U )
#define REG_ISP_FE_MCFE_SLOT_CFG_VALID_STRIDE ( 1U )
#define REG_ISP_FE_MCFE_SLOT_CFG_VALID_SIZE_X ( 16U )
#define REG_ISP_FE_MCFE_SLOT_CFG_VALID_START ( 0U )
#define REG_ISP_FE_MCFE_SLOT_CFG_VALID_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_MCFE_SLOT_CFG_NO_ACK
 *            disable handshake for the slot configuration transfer
 *
 */
#define REG_ISP_FE_MCFE_SLOT_CFG_NO_ACK_OFFSET ( 0x004b0U )
#define REG_ISP_FE_MCFE_SLOT_CFG_NO_ACK_START ( 16U )
#define REG_ISP_FE_MCFE_SLOT_CFG_NO_ACK_EXTRA_BITS ( 15U )

/**
 * REG_ISP_FE_MCFE_SLOT_CFG_AVAILABLE_ACK
 *            acknowledge of available bit for config dma settings. the buffer is unavailable for isp when
 * slot_cfg_available = slot_cfg_available_ack
 *
 */
#define REG_ISP_FE_MCFE_SLOT_CFG_AVAILABLE_ACK_OFFSET ( 0x004b4U )
#define REG_ISP_FE_MCFE_SLOT_CFG_AVAILABLE_ACK_START ( 0U )
#define REG_ISP_FE_MCFE_SLOT_CFG_AVAILABLE_ACK_EXTRA_BITS ( 15U )

/**
 * REG_ISP_FE_MCFE_SLOT_CFG_BASE base address of the configuration bitmap for the slot
 */
#define REG_ISP_FE_MCFE_SLOT_CFG_BASE_OFFSET ( 0x004c0U )
#define REG_ISP_FE_MCFE_SLOT_CFG_BASE_STRIDE ( 4U )
#define REG_ISP_FE_MCFE_SLOT_CFG_BASE_SIZE_X ( 16U )
#define REG_ISP_FE_MCFE_SLOT_CFG_BASE_START ( 0U )
#define REG_ISP_FE_MCFE_SLOT_CFG_BASE_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FE_MCFE_SLOT_CFG_SIZE size of the configuration bitmap image in the ram
 */
#define REG_ISP_FE_MCFE_SLOT_CFG_SIZE_OFFSET ( 0x00500U )
#define REG_ISP_FE_MCFE_SLOT_CFG_SIZE_STRIDE ( 4U )
#define REG_ISP_FE_MCFE_SLOT_CFG_SIZE_SIZE_X ( 16U )
#define REG_ISP_FE_MCFE_SLOT_CFG_SIZE_START ( 0U )
#define REG_ISP_FE_MCFE_SLOT_CFG_SIZE_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FE_MCFE_SLOT_CFG_READ_UNITS bitmap of configuration chunks to be transferred to ram from isp after slot is
 * processed
 */
#define REG_ISP_FE_MCFE_SLOT_CFG_READ_UNITS_OFFSET ( 0x00540U )
#define REG_ISP_FE_MCFE_SLOT_CFG_READ_UNITS_STRIDE ( 4U )
#define REG_ISP_FE_MCFE_SLOT_CFG_READ_UNITS_SIZE_X ( 16U )
#define REG_ISP_FE_MCFE_SLOT_CFG_READ_UNITS_START ( 0U )
#define REG_ISP_FE_MCFE_SLOT_CFG_READ_UNITS_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FE_MCFE_SLOT_CFG_WRITE_UNITS bitmap of configuration chunks to be transferred from ram to isp before slot is
 * processed
 */
#define REG_ISP_FE_MCFE_SLOT_CFG_WRITE_UNITS_OFFSET ( 0x00580U )
#define REG_ISP_FE_MCFE_SLOT_CFG_WRITE_UNITS_STRIDE ( 4U )
#define REG_ISP_FE_MCFE_SLOT_CFG_WRITE_UNITS_SIZE_X ( 16U )
#define REG_ISP_FE_MCFE_SLOT_CFG_WRITE_UNITS_START ( 0U )
#define REG_ISP_FE_MCFE_SLOT_CFG_WRITE_UNITS_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FE_MCFE_SLOT_INPUTS
 *            input streams that will be processed by isp in this slot.
 *
 */
#define REG_ISP_FE_MCFE_SLOT_INPUTS_OFFSET ( 0x005c0U )
#define REG_ISP_FE_MCFE_SLOT_INPUTS_STRIDE ( 1U )
#define REG_ISP_FE_MCFE_SLOT_INPUTS_SIZE_X ( 16U )
#define REG_ISP_FE_MCFE_SLOT_INPUTS_SIZE_Y ( 4U )
#define REG_ISP_FE_MCFE_SLOT_INPUTS_START ( 0U )
#define REG_ISP_FE_MCFE_SLOT_INPUTS_EXTRA_BITS ( 7U )

/**
 * REG_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER1
 *            first output axi buffers for current slot.
 *
 */
#define REG_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER1_OFFSET ( 0x00600U )
#define REG_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER1_STRIDE ( 1U )
#define REG_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER1_SIZE_X ( 16U )
#define REG_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER1_SIZE_Y ( 4U )
#define REG_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER1_START ( 0U )
#define REG_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER1_EXTRA_BITS ( 7U )

/**
 * REG_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER2
 *            second output axi buffers for current slot.
 *
 */
#define REG_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER2_OFFSET ( 0x00640U )
#define REG_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER2_STRIDE ( 1U )
#define REG_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER2_SIZE_X ( 16U )
#define REG_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER2_SIZE_Y ( 4U )
#define REG_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER2_START ( 0U )
#define REG_ISP_FE_MCFE_SLOT_OUTPUTS_BUFFER2_EXTRA_BITS ( 7U )

/**
 * REG_ISP_FE_MCFE_INPUT_MODE
 */
#define REG_ISP_FE_MCFE_INPUT_MODE_OFFSET ( 0x00680U )
#define REG_ISP_FE_MCFE_INPUT_MODE_STRIDE ( 1U )
#define REG_ISP_FE_MCFE_INPUT_MODE_SIZE_X ( 4U )
#define REG_ISP_FE_MCFE_INPUT_MODE_START ( 0U )
#define REG_ISP_FE_MCFE_INPUT_MODE_EXTRA_BITS ( 1U )
/* 0 : off */
/* 1 : direct through fifo */
/* 2 : subframe delay through frame buffer */
/* 3 : frame write for tdmf */


/**
 * REG_ISP_FE_MCFE_INPUT_MSB_ALIGN
 *            alignment of input data
 *
 */
#define REG_ISP_FE_MCFE_INPUT_MSB_ALIGN_OFFSET ( 0x00684U )
#define REG_ISP_FE_MCFE_INPUT_MSB_ALIGN_STRIDE ( 1U )
#define REG_ISP_FE_MCFE_INPUT_MSB_ALIGN_SIZE_X ( 4U )
#define REG_ISP_FE_MCFE_INPUT_MSB_ALIGN_START ( 0U )
#define REG_ISP_FE_MCFE_INPUT_MSB_ALIGN_EXTRA_BITS ( 0U )
/* 0 : align to lsb */
/* 1 : align to msb */


/**
 * REG_ISP_FE_MCFE_INPUT_DATA_WIDTH
 *            pixel data width in bits. used by mcfe in place of mcfe input data width[7:0] in all input modes other
 * than direct through fifo
 *
 */
#define REG_ISP_FE_MCFE_INPUT_DATA_WIDTH_OFFSET ( 0x0068cU )
#define REG_ISP_FE_MCFE_INPUT_DATA_WIDTH_STRIDE ( 1U )
#define REG_ISP_FE_MCFE_INPUT_DATA_WIDTH_SIZE_X ( 4U )
#define REG_ISP_FE_MCFE_INPUT_DATA_WIDTH_START ( 0U )
#define REG_ISP_FE_MCFE_INPUT_DATA_WIDTH_EXTRA_BITS ( 7U )

/**
 * REG_ISP_FE_MCFE_INPUT_STAT_VALID
 *            valid bit for config dma settings
 *
 */
#define REG_ISP_FE_MCFE_INPUT_STAT_VALID_OFFSET ( 0x00690U )
#define REG_ISP_FE_MCFE_INPUT_STAT_VALID_STRIDE ( 1U )
#define REG_ISP_FE_MCFE_INPUT_STAT_VALID_SIZE_X ( 4U )
#define REG_ISP_FE_MCFE_INPUT_STAT_VALID_START ( 0U )
#define REG_ISP_FE_MCFE_INPUT_STAT_VALID_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_MCFE_INPUT_STAT_NO_ACK
 *            disable handshake for the dma settings
 *
 */
#define REG_ISP_FE_MCFE_INPUT_STAT_NO_ACK_OFFSET ( 0x00694U )
#define REG_ISP_FE_MCFE_INPUT_STAT_NO_ACK_START ( 16U )
#define REG_ISP_FE_MCFE_INPUT_STAT_NO_ACK_EXTRA_BITS ( 3U )

/**
 * REG_ISP_FE_MCFE_INPUT_STAT_BASE base address of the configuration bitmap for the input channel
 */
#define REG_ISP_FE_MCFE_INPUT_STAT_BASE_OFFSET ( 0x006a0U )
#define REG_ISP_FE_MCFE_INPUT_STAT_BASE_STRIDE ( 4U )
#define REG_ISP_FE_MCFE_INPUT_STAT_BASE_SIZE_X ( 4U )
#define REG_ISP_FE_MCFE_INPUT_STAT_BASE_START ( 0U )
#define REG_ISP_FE_MCFE_INPUT_STAT_BASE_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FE_MCFE_INPUT_STAT_SIZE size of the configuration bitmap image in the ram
 */
#define REG_ISP_FE_MCFE_INPUT_STAT_SIZE_OFFSET ( 0x006b0U )
#define REG_ISP_FE_MCFE_INPUT_STAT_SIZE_STRIDE ( 4U )
#define REG_ISP_FE_MCFE_INPUT_STAT_SIZE_SIZE_X ( 4U )
#define REG_ISP_FE_MCFE_INPUT_STAT_SIZE_START ( 0U )
#define REG_ISP_FE_MCFE_INPUT_STAT_SIZE_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS bitmap of configuration chunks to be transferred to ram from isp after input
 * frame is finished
 */
#define REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS_OFFSET ( 0x006c0U )
#define REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS_STRIDE ( 4U )
#define REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS_SIZE_X ( 4U )
#define REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS_START ( 0U )
#define REG_ISP_FE_MCFE_INPUT_STAT_READ_UNITS_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER1
 *            first ping-pong axi buffers for current raw input.
 *
 */
#define REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER1_OFFSET ( 0x006d0U )
#define REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER1_STRIDE ( 1U )
#define REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER1_SIZE_X ( 4U )
#define REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER1_START ( 0U )
#define REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER1_EXTRA_BITS ( 7U )

/**
 * REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER2
 *            second ping-pong axi buffer for current raw input.
 *
 */
#define REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER2_OFFSET ( 0x006d4U )
#define REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER2_STRIDE ( 1U )
#define REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER2_SIZE_X ( 4U )
#define REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER2_START ( 0U )
#define REG_ISP_FE_MCFE_INPUT_WRITE_BUFFER2_EXTRA_BITS ( 7U )

/**
 * REG_ISP_FE_MCFE_CDMA_RXNFR_OSTAND_LIMIT config dma: the number of outstanding read data transfers(responses..1 per
 * transfer) to raise axi_fail_rxnfr_ostand alarm
 */
#define REG_ISP_FE_MCFE_CDMA_RXNFR_OSTAND_LIMIT_OFFSET ( 0x00708U )
#define REG_ISP_FE_MCFE_CDMA_RXNFR_OSTAND_LIMIT_START ( 0U )
#define REG_ISP_FE_MCFE_CDMA_RXNFR_OSTAND_LIMIT_EXTRA_BITS ( 7U )

/**
 * REG_ISP_FE_MCFE_CDMA_WMAXWAIT_LIMIT config dma: wvalid maxwait limit(cycles) to raise axi_fail_wmaxwait alarm. zero
 * disables alarm raise
 */
#define REG_ISP_FE_MCFE_CDMA_WMAXWAIT_LIMIT_OFFSET ( 0x0070cU )
#define REG_ISP_FE_MCFE_CDMA_WMAXWAIT_LIMIT_START ( 16U )
#define REG_ISP_FE_MCFE_CDMA_WMAXWAIT_LIMIT_EXTRA_BITS ( 7U )

/**
 * REG_ISP_FE_MCFE_CDMA_WXACT_OSTAND_LIMIT config dma: number oustsanding write transactions(bursts)(responses..1 per
 * burst) limit to raise axi_fail_wxact_ostand. zero disables alarm raise
 */
#define REG_ISP_FE_MCFE_CDMA_WXACT_OSTAND_LIMIT_OFFSET ( 0x0070cU )
#define REG_ISP_FE_MCFE_CDMA_WXACT_OSTAND_LIMIT_START ( 24U )
#define REG_ISP_FE_MCFE_CDMA_WXACT_OSTAND_LIMIT_EXTRA_BITS ( 7U )

/**
 * REG_ISP_FE_MCFE_WDMA_FIFO_WATERMARK frame writer dma: number of words in fifo before axi write burst(s) start (legal
 * values = max_burst_length(max_awlen+1) to 2**fifo_aw, but workable value for your system are probably less!).
 * allowing n back to back bursts to generated if watermark is set to n*burst length. burst(s) continue while fifo has
 * enough for next burst
 */
#define REG_ISP_FE_MCFE_WDMA_FIFO_WATERMARK_OFFSET ( 0x00710U )
#define REG_ISP_FE_MCFE_WDMA_FIFO_WATERMARK_START ( 0U )
#define REG_ISP_FE_MCFE_WDMA_FIFO_WATERMARK_EXTRA_BITS ( 6U )

/**
 * REG_ISP_FE_MCFE_WDMA_MAX_AWLEN frame writer dma: max value to use for awlen (axi burst length). 0000= max 1
 * transfer/burst, upto 1111= max 16 transfers/burst.
 */
#define REG_ISP_FE_MCFE_WDMA_MAX_AWLEN_OFFSET ( 0x00710U )
#define REG_ISP_FE_MCFE_WDMA_MAX_AWLEN_START ( 16U )
#define REG_ISP_FE_MCFE_WDMA_MAX_AWLEN_EXTRA_BITS ( 3U )

/**
 * REG_ISP_FE_MCFE_WDMA_WMAXWAIT_LIMIT frame writer dma: wvalid maxwait limit(cycles) to raise axi_fail_wmaxwait alarm.
 * zero disables alarm raise
 */
#define REG_ISP_FE_MCFE_WDMA_WMAXWAIT_LIMIT_OFFSET ( 0x00714U )
#define REG_ISP_FE_MCFE_WDMA_WMAXWAIT_LIMIT_START ( 16U )
#define REG_ISP_FE_MCFE_WDMA_WMAXWAIT_LIMIT_EXTRA_BITS ( 7U )

/**
 * REG_ISP_FE_MCFE_WDMA_WXACT_OSTAND_LIMIT frame writer dma: number oustsanding write transactions(bursts)(responses..1
 * per burst) limit to raise axi_fail_wxact_ostand. zero disables alarm raise
 */
#define REG_ISP_FE_MCFE_WDMA_WXACT_OSTAND_LIMIT_OFFSET ( 0x00714U )
#define REG_ISP_FE_MCFE_WDMA_WXACT_OSTAND_LIMIT_START ( 24U )
#define REG_ISP_FE_MCFE_WDMA_WXACT_OSTAND_LIMIT_EXTRA_BITS ( 7U )

/**
 * REG_ISP_FE_MCFE_RDMA_FIFO_WATERMARK read dma: number of words space in fifo before axi read burst(s) start (legal
 * values = max_burst_length(max_arlen+1) to 2**fifo_aw, but the workable value for your system is probably less.)
 * allowing n back to back bursts to generated if watermark is set to n*burst length. burst(s) continue while fifo has
 * enough space for next burst.
 */
#define REG_ISP_FE_MCFE_RDMA_FIFO_WATERMARK_OFFSET ( 0x00718U )
#define REG_ISP_FE_MCFE_RDMA_FIFO_WATERMARK_START ( 0U )
#define REG_ISP_FE_MCFE_RDMA_FIFO_WATERMARK_EXTRA_BITS ( 6U )

/**
 * REG_ISP_FE_MCFE_RDMA_MAX_ARLEN read dma: max value to use for arlen (axi burst length). 0000= max 1 transfer/burst ,
 * upto 1111= max 16 transfers/burst
 */
#define REG_ISP_FE_MCFE_RDMA_MAX_ARLEN_OFFSET ( 0x0071cU )
#define REG_ISP_FE_MCFE_RDMA_MAX_ARLEN_START ( 0U )
#define REG_ISP_FE_MCFE_RDMA_MAX_ARLEN_EXTRA_BITS ( 3U )

/**
 * REG_ISP_FE_MCFE_RDMA_ARMAXWAIT_LIMIT read dma: arvalid maxwait limit(cycles) to raise axi_fail_armaxwait alarm. zero
 * disables alarm raise
 */
#define REG_ISP_FE_MCFE_RDMA_ARMAXWAIT_LIMIT_OFFSET ( 0x0071cU )
#define REG_ISP_FE_MCFE_RDMA_ARMAXWAIT_LIMIT_START ( 16U )
#define REG_ISP_FE_MCFE_RDMA_ARMAXWAIT_LIMIT_EXTRA_BITS ( 7U )

/**
 * REG_ISP_FE_MCFE_RDMA_RXNFR_OSTAND_LIMIT read dma: the number of outstanding read data transfers(responses..1 per
 * transfer) to raise axi_fail_rxnfr_ostand alarm
 */
#define REG_ISP_FE_MCFE_RDMA_RXNFR_OSTAND_LIMIT_OFFSET ( 0x0071cU )
#define REG_ISP_FE_MCFE_RDMA_RXNFR_OSTAND_LIMIT_START ( 24U )
#define REG_ISP_FE_MCFE_RDMA_RXNFR_OSTAND_LIMIT_EXTRA_BITS ( 7U )

/**
 * REG_ISP_FE_MCBE_WDMA_FIFO_WATERMARK output dma: number of words in fifo before axi write burst(s) start (legal values
 * = max_burst_length(max_awlen+1) to 2**fifo_aw, but workable value for your system is probably less.) allowing n back
 * to back bursts to be generated if watermark is set to n*burst length. burst(s) continue while fifo has enough for
 * next burst
 */
#define REG_ISP_FE_MCBE_WDMA_FIFO_WATERMARK_OFFSET ( 0x00720U )
#define REG_ISP_FE_MCBE_WDMA_FIFO_WATERMARK_START ( 0U )
#define REG_ISP_FE_MCBE_WDMA_FIFO_WATERMARK_EXTRA_BITS ( 6U )

/**
 * REG_ISP_FE_MCBE_WDMA_MAX_AWLEN output dma: max value to use for awlen (axi burst length). 0000= max 1 transfer/burst
 * , upto 1111= max 16 transfers/burst.
 */
#define REG_ISP_FE_MCBE_WDMA_MAX_AWLEN_OFFSET ( 0x00720U )
#define REG_ISP_FE_MCBE_WDMA_MAX_AWLEN_START ( 16U )
#define REG_ISP_FE_MCBE_WDMA_MAX_AWLEN_EXTRA_BITS ( 3U )

/**
 * REG_ISP_FE_MCBE_WDMA_WMAXWAIT_LIMIT output dma: wvalid maxwait limit(cycles) to raise axi_fail_wmaxwait alarm. zero
 * disables alarm raise
 */
#define REG_ISP_FE_MCBE_WDMA_WMAXWAIT_LIMIT_OFFSET ( 0x00724U )
#define REG_ISP_FE_MCBE_WDMA_WMAXWAIT_LIMIT_START ( 16U )
#define REG_ISP_FE_MCBE_WDMA_WMAXWAIT_LIMIT_EXTRA_BITS ( 7U )

/**
 * REG_ISP_FE_MCBE_WDMA_WXACT_OSTAND_LIMIT output dma: number oustsanding write transactions(bursts)(responses..1 per
 * burst) limit to raise axi_fail_wxact_ostand. zero disables alarm raise
 */
#define REG_ISP_FE_MCBE_WDMA_WXACT_OSTAND_LIMIT_OFFSET ( 0x00724U )
#define REG_ISP_FE_MCBE_WDMA_WXACT_OSTAND_LIMIT_START ( 24U )
#define REG_ISP_FE_MCBE_WDMA_WXACT_OSTAND_LIMIT_EXTRA_BITS ( 7U )

/**
 * REG_ISP_FE_PIPELINE_FRONTEND_POSITION_VIDEO_TEST_GEN enables you to select the video test generator position.
 */
#define REG_ISP_FE_PIPELINE_FRONTEND_POSITION_VIDEO_TEST_GEN_OFFSET ( 0x0000cU )
#define REG_ISP_FE_PIPELINE_FRONTEND_POSITION_VIDEO_TEST_GEN_START ( 3U )
#define REG_ISP_FE_PIPELINE_FRONTEND_POSITION_VIDEO_TEST_GEN_EXTRA_BITS ( 0U )
/* 0 : after mcfe */
/* 1 : after input ports */


/**
 * REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM1_SWITCH location of the channel 1 histogram
 */
#define REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM1_SWITCH_OFFSET ( 0x00010U )
#define REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM1_SWITCH_START ( 0U )
#define REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM1_SWITCH_EXTRA_BITS ( 1U )
/* 0 : sensor input 1 bits[19:0] contribute to histogram */
/* 1 : sensor input 1 bits[11:0] contribute to histogram */
/* 2 : isp pipeline tap 1 */
/* 3 : off */


/**
 * REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM2_SWITCH location of the channel 2 histogram
 */
#define REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM2_SWITCH_OFFSET ( 0x00014U )
#define REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM2_SWITCH_START ( 0U )
#define REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM2_SWITCH_EXTRA_BITS ( 1U )
/* 0 : sensor input 2 bits[19:0] contribute to histogram */
/* 1 : sensor input 2 bits[11:0] contribute to histogram */
/* 2 : isp pipeline tap 2 */
/* 3 : off */


/**
 * REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM3_SWITCH location of the channel 3 histogram
 */
#define REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM3_SWITCH_OFFSET ( 0x00018U )
#define REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM3_SWITCH_START ( 0U )
#define REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM3_SWITCH_EXTRA_BITS ( 1U )
/* 0 : sensor input 3 bits[19:0] contribute to histogram */
/* 1 : sensor input 3 bits[11:0] contribute to histogram */
/* 2 : isp pipeline tap 3 */
/* 3 : off */


/**
 * REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM4_SWITCH location of the channel 4 histogram
 */
#define REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM4_SWITCH_OFFSET ( 0x0001cU )
#define REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM4_SWITCH_START ( 0U )
#define REG_ISP_FE_PIPELINE_FRONTEND_HISTOGRAM4_SWITCH_EXTRA_BITS ( 1U )
/* 0 : sensor input 4 bits[19:0] contribute to histogram */
/* 1 : sensor input 4 bits[11:0] contribute to histogram */
/* 2 : isp pipeline tap  4 */
/* 3 : off */


/**
 * REG_ISP_FE_PIPELINE_FRONTEND_GLOBAL_FSM_RESET resets the state machines
 */
#define REG_ISP_FE_PIPELINE_FRONTEND_GLOBAL_FSM_RESET_OFFSET ( 0x00020U )
#define REG_ISP_FE_PIPELINE_FRONTEND_GLOBAL_FSM_RESET_START ( 0U )
#define REG_ISP_FE_PIPELINE_FRONTEND_GLOBAL_FSM_RESET_EXTRA_BITS ( 0U )
/* 0 : normal operation */
/* 1 : synchronous reset of the fsms in design (faster recovery after a broken frame) */


/**
 * REG_ISP_FE_RAW_BUFFERS_BUFFER_VALID buffer 0 configuration valid flag.
 */
#define REG_ISP_FE_RAW_BUFFERS_BUFFER_VALID_OFFSET ( 0x00800U )
#define REG_ISP_FE_RAW_BUFFERS_BUFFER_VALID_STRIDE ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_BUFFER_VALID_SIZE_X ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_BUFFER_VALID_START ( 0U )
#define REG_ISP_FE_RAW_BUFFERS_BUFFER_VALID_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_RAW_BUFFERS_DATA_WIDTH pixel data width in bits. used by mcfe in place of mcfe input data width[7:0] in
 * all input modes other than direct through fifo.
 */
#define REG_ISP_FE_RAW_BUFFERS_DATA_WIDTH_OFFSET ( 0x00800U )
#define REG_ISP_FE_RAW_BUFFERS_DATA_WIDTH_STRIDE ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_DATA_WIDTH_SIZE_X ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_DATA_WIDTH_START ( 8U )
#define REG_ISP_FE_RAW_BUFFERS_DATA_WIDTH_EXTRA_BITS ( 7U )

/**
 * REG_ISP_FE_RAW_BUFFERS_MSB_ALIGN msb or lsb alignment of the data.
 */
#define REG_ISP_FE_RAW_BUFFERS_MSB_ALIGN_OFFSET ( 0x00800U )
#define REG_ISP_FE_RAW_BUFFERS_MSB_ALIGN_STRIDE ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_MSB_ALIGN_SIZE_X ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_MSB_ALIGN_START ( 16U )
#define REG_ISP_FE_RAW_BUFFERS_MSB_ALIGN_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_RAW_BUFFERS_POOL_FLAG if set, the next buffer also belongs to the same pool.
 */
#define REG_ISP_FE_RAW_BUFFERS_POOL_FLAG_OFFSET ( 0x00800U )
#define REG_ISP_FE_RAW_BUFFERS_POOL_FLAG_STRIDE ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_POOL_FLAG_SIZE_X ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_POOL_FLAG_START ( 17U )
#define REG_ISP_FE_RAW_BUFFERS_POOL_FLAG_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_RAW_BUFFERS_CLONE_FLAG if set, the buffer is paired with the next descriptor
 */
#define REG_ISP_FE_RAW_BUFFERS_CLONE_FLAG_OFFSET ( 0x00800U )
#define REG_ISP_FE_RAW_BUFFERS_CLONE_FLAG_STRIDE ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_CLONE_FLAG_SIZE_X ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_CLONE_FLAG_START ( 18U )
#define REG_ISP_FE_RAW_BUFFERS_CLONE_FLAG_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_RAW_BUFFERS_INFINITE_FLAG if set, the buffer marked as empty after writing and full after reading.
 */
#define REG_ISP_FE_RAW_BUFFERS_INFINITE_FLAG_OFFSET ( 0x00800U )
#define REG_ISP_FE_RAW_BUFFERS_INFINITE_FLAG_STRIDE ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_INFINITE_FLAG_SIZE_X ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_INFINITE_FLAG_START ( 19U )
#define REG_ISP_FE_RAW_BUFFERS_INFINITE_FLAG_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_RAW_BUFFERS_DUAL_LINE_FLAG if set, the buffer is read in dual line mode - only odd or even lines for odd
 * or even buffers correspondingly.
 */
#define REG_ISP_FE_RAW_BUFFERS_DUAL_LINE_FLAG_OFFSET ( 0x00800U )
#define REG_ISP_FE_RAW_BUFFERS_DUAL_LINE_FLAG_STRIDE ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_DUAL_LINE_FLAG_SIZE_X ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_DUAL_LINE_FLAG_START ( 20U )
#define REG_ISP_FE_RAW_BUFFERS_DUAL_LINE_FLAG_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_RAW_BUFFERS_BASE_ADDRESS frame buffer base address.
 */
#define REG_ISP_FE_RAW_BUFFERS_BASE_ADDRESS_OFFSET ( 0x00804U )
#define REG_ISP_FE_RAW_BUFFERS_BASE_ADDRESS_STRIDE ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_BASE_ADDRESS_SIZE_X ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_BASE_ADDRESS_START ( 0U )
#define REG_ISP_FE_RAW_BUFFERS_BASE_ADDRESS_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FE_RAW_BUFFERS_LINE_OFFSET offset in bytes between lines.
 */
#define REG_ISP_FE_RAW_BUFFERS_LINE_OFFSET_OFFSET ( 0x00808U )
#define REG_ISP_FE_RAW_BUFFERS_LINE_OFFSET_STRIDE ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_LINE_OFFSET_SIZE_X ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_LINE_OFFSET_START ( 0U )
#define REG_ISP_FE_RAW_BUFFERS_LINE_OFFSET_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FE_RAW_BUFFERS_ACTIVE_WIDTH active width in pixels.
 */
#define REG_ISP_FE_RAW_BUFFERS_ACTIVE_WIDTH_OFFSET ( 0x0080cU )
#define REG_ISP_FE_RAW_BUFFERS_ACTIVE_WIDTH_STRIDE ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_ACTIVE_WIDTH_SIZE_X ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_ACTIVE_WIDTH_START ( 0U )
#define REG_ISP_FE_RAW_BUFFERS_ACTIVE_WIDTH_EXTRA_BITS ( 12U )

/**
 * REG_ISP_FE_RAW_BUFFERS_ACTIVE_HEIGHT active height in pixels.
 */
#define REG_ISP_FE_RAW_BUFFERS_ACTIVE_HEIGHT_OFFSET ( 0x00810U )
#define REG_ISP_FE_RAW_BUFFERS_ACTIVE_HEIGHT_STRIDE ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_ACTIVE_HEIGHT_SIZE_X ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_ACTIVE_HEIGHT_START ( 0U )
#define REG_ISP_FE_RAW_BUFFERS_ACTIVE_HEIGHT_EXTRA_BITS ( 12U )

/**
 * REG_ISP_FE_RAW_BUFFERS_HEIGHT_MODULO number of lines in circular buffer.
 */
#define REG_ISP_FE_RAW_BUFFERS_HEIGHT_MODULO_OFFSET ( 0x00814U )
#define REG_ISP_FE_RAW_BUFFERS_HEIGHT_MODULO_STRIDE ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_HEIGHT_MODULO_SIZE_X ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_HEIGHT_MODULO_START ( 0U )
#define REG_ISP_FE_RAW_BUFFERS_HEIGHT_MODULO_EXTRA_BITS ( 12U )

/**
 * REG_ISP_FE_RAW_BUFFERS_STATUS buffer status: 0 - empty; 1 - filled; 2 - writing; 3 - write canceling; 4 - reading; 5
 * - read canceling; 6 - reading+writing; 7 - cancelled
 */
#define REG_ISP_FE_RAW_BUFFERS_STATUS_OFFSET ( 0x00818U )
#define REG_ISP_FE_RAW_BUFFERS_STATUS_STRIDE ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_STATUS_SIZE_X ( 32U )
#define REG_ISP_FE_RAW_BUFFERS_STATUS_START ( 0U )
#define REG_ISP_FE_RAW_BUFFERS_STATUS_EXTRA_BITS ( 3U )

/**
 * REG_ISP_FE_OUT_BUFFERS_BUFFER_VALID buffer 0 configuration valid flag.
 */
#define REG_ISP_FE_OUT_BUFFERS_BUFFER_VALID_OFFSET ( 0x01000U )
#define REG_ISP_FE_OUT_BUFFERS_BUFFER_VALID_STRIDE ( 32U )
#define REG_ISP_FE_OUT_BUFFERS_BUFFER_VALID_SIZE_X ( 64U )
#define REG_ISP_FE_OUT_BUFFERS_BUFFER_VALID_START ( 0U )
#define REG_ISP_FE_OUT_BUFFERS_BUFFER_VALID_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_OUT_BUFFERS_DATA_WIDTH pixel data width in bits.
 */
#define REG_ISP_FE_OUT_BUFFERS_DATA_WIDTH_OFFSET ( 0x01000U )
#define REG_ISP_FE_OUT_BUFFERS_DATA_WIDTH_STRIDE ( 32U )
#define REG_ISP_FE_OUT_BUFFERS_DATA_WIDTH_SIZE_X ( 64U )
#define REG_ISP_FE_OUT_BUFFERS_DATA_WIDTH_START ( 8U )
#define REG_ISP_FE_OUT_BUFFERS_DATA_WIDTH_EXTRA_BITS ( 7U )

/**
 * REG_ISP_FE_OUT_BUFFERS_MSB_ALIGN msb or lsb alignment of the data.
 */
#define REG_ISP_FE_OUT_BUFFERS_MSB_ALIGN_OFFSET ( 0x01000U )
#define REG_ISP_FE_OUT_BUFFERS_MSB_ALIGN_STRIDE ( 32U )
#define REG_ISP_FE_OUT_BUFFERS_MSB_ALIGN_SIZE_X ( 64U )
#define REG_ISP_FE_OUT_BUFFERS_MSB_ALIGN_START ( 16U )
#define REG_ISP_FE_OUT_BUFFERS_MSB_ALIGN_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_OUT_BUFFERS_POOL_FLAG if set, the next buffer also belongs to the same pool.
 */
#define REG_ISP_FE_OUT_BUFFERS_POOL_FLAG_OFFSET ( 0x01000U )
#define REG_ISP_FE_OUT_BUFFERS_POOL_FLAG_STRIDE ( 32U )
#define REG_ISP_FE_OUT_BUFFERS_POOL_FLAG_SIZE_X ( 64U )
#define REG_ISP_FE_OUT_BUFFERS_POOL_FLAG_START ( 17U )
#define REG_ISP_FE_OUT_BUFFERS_POOL_FLAG_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_OUT_BUFFERS_CLONE_FLAG if set, the buffer is paired with the next descriptor
 */
#define REG_ISP_FE_OUT_BUFFERS_CLONE_FLAG_OFFSET ( 0x01000U )
#define REG_ISP_FE_OUT_BUFFERS_CLONE_FLAG_STRIDE ( 32U )
#define REG_ISP_FE_OUT_BUFFERS_CLONE_FLAG_SIZE_X ( 64U )
#define REG_ISP_FE_OUT_BUFFERS_CLONE_FLAG_START ( 18U )
#define REG_ISP_FE_OUT_BUFFERS_CLONE_FLAG_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_OUT_BUFFERS_INFINITE_FLAG if set, the buffer marked as empty after writing and full after reading.
 */
#define REG_ISP_FE_OUT_BUFFERS_INFINITE_FLAG_OFFSET ( 0x01000U )
#define REG_ISP_FE_OUT_BUFFERS_INFINITE_FLAG_STRIDE ( 32U )
#define REG_ISP_FE_OUT_BUFFERS_INFINITE_FLAG_SIZE_X ( 64U )
#define REG_ISP_FE_OUT_BUFFERS_INFINITE_FLAG_START ( 19U )
#define REG_ISP_FE_OUT_BUFFERS_INFINITE_FLAG_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_OUT_BUFFERS_DUAL_LINE_FLAG if set, the buffer is read in dual line mode - only odd or even lines for odd
 * or even buffers correspondingly.
 */
#define REG_ISP_FE_OUT_BUFFERS_DUAL_LINE_FLAG_OFFSET ( 0x01000U )
#define REG_ISP_FE_OUT_BUFFERS_DUAL_LINE_FLAG_STRIDE ( 32U )
#define REG_ISP_FE_OUT_BUFFERS_DUAL_LINE_FLAG_SIZE_X ( 64U )
#define REG_ISP_FE_OUT_BUFFERS_DUAL_LINE_FLAG_START ( 20U )
#define REG_ISP_FE_OUT_BUFFERS_DUAL_LINE_FLAG_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_OUT_BUFFERS_BASE_ADDRESS frame buffer base address.
 */
#define REG_ISP_FE_OUT_BUFFERS_BASE_ADDRESS_OFFSET ( 0x01004U )
#define REG_ISP_FE_OUT_BUFFERS_BASE_ADDRESS_STRIDE ( 32U )
#define REG_ISP_FE_OUT_BUFFERS_BASE_ADDRESS_SIZE_X ( 64U )
#define REG_ISP_FE_OUT_BUFFERS_BASE_ADDRESS_START ( 0U )
#define REG_ISP_FE_OUT_BUFFERS_BASE_ADDRESS_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FE_OUT_BUFFERS_LINE_OFFSET offset in bytes between lines.
 */
#define REG_ISP_FE_OUT_BUFFERS_LINE_OFFSET_OFFSET ( 0x01008U )
#define REG_ISP_FE_OUT_BUFFERS_LINE_OFFSET_STRIDE ( 32U )
#define REG_ISP_FE_OUT_BUFFERS_LINE_OFFSET_SIZE_X ( 64U )
#define REG_ISP_FE_OUT_BUFFERS_LINE_OFFSET_START ( 0U )
#define REG_ISP_FE_OUT_BUFFERS_LINE_OFFSET_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FE_OUT_BUFFERS_ACTIVE_WIDTH active width in pixels.
 */
#define REG_ISP_FE_OUT_BUFFERS_ACTIVE_WIDTH_OFFSET ( 0x0100cU )
#define REG_ISP_FE_OUT_BUFFERS_ACTIVE_WIDTH_STRIDE ( 32U )
#define REG_ISP_FE_OUT_BUFFERS_ACTIVE_WIDTH_SIZE_X ( 64U )
#define REG_ISP_FE_OUT_BUFFERS_ACTIVE_WIDTH_START ( 0U )
#define REG_ISP_FE_OUT_BUFFERS_ACTIVE_WIDTH_EXTRA_BITS ( 12U )

/**
 * REG_ISP_FE_OUT_BUFFERS_ACTIVE_HEIGHT active height in pixels.
 */
#define REG_ISP_FE_OUT_BUFFERS_ACTIVE_HEIGHT_OFFSET ( 0x01010U )
#define REG_ISP_FE_OUT_BUFFERS_ACTIVE_HEIGHT_STRIDE ( 32U )
#define REG_ISP_FE_OUT_BUFFERS_ACTIVE_HEIGHT_SIZE_X ( 64U )
#define REG_ISP_FE_OUT_BUFFERS_ACTIVE_HEIGHT_START ( 0U )
#define REG_ISP_FE_OUT_BUFFERS_ACTIVE_HEIGHT_EXTRA_BITS ( 12U )

/**
 * REG_ISP_FE_OUT_BUFFERS_HEIGHT_MODULO number of lines in circular buffer.
 */
#define REG_ISP_FE_OUT_BUFFERS_HEIGHT_MODULO_OFFSET ( 0x01014U )
#define REG_ISP_FE_OUT_BUFFERS_HEIGHT_MODULO_STRIDE ( 32U )
#define REG_ISP_FE_OUT_BUFFERS_HEIGHT_MODULO_SIZE_X ( 64U )
#define REG_ISP_FE_OUT_BUFFERS_HEIGHT_MODULO_START ( 0U )
#define REG_ISP_FE_OUT_BUFFERS_HEIGHT_MODULO_EXTRA_BITS ( 12U )

/**
 * REG_ISP_FE_OUT_BUFFERS_STATUS buffer status: 0 - empty; 1 - filled; 2 - writing; 3 - write canceling; 4 - reading; 5
 * - read canceling; 6 - reading+writing; 7 - cancelled
 */
#define REG_ISP_FE_OUT_BUFFERS_STATUS_OFFSET ( 0x01018U )
#define REG_ISP_FE_OUT_BUFFERS_STATUS_STRIDE ( 32U )
#define REG_ISP_FE_OUT_BUFFERS_STATUS_SIZE_X ( 64U )
#define REG_ISP_FE_OUT_BUFFERS_STATUS_START ( 0U )
#define REG_ISP_FE_OUT_BUFFERS_STATUS_EXTRA_BITS ( 3U )

/**
 * REG_ISP_FE_OUT_BUFFERS_BUFFER_CONFIGURATION_CRC buffer configuration crc.
 */
#define REG_ISP_FE_OUT_BUFFERS_BUFFER_CONFIGURATION_CRC_OFFSET ( 0x01800U )
#define REG_ISP_FE_OUT_BUFFERS_BUFFER_CONFIGURATION_CRC_START ( 0U )
#define REG_ISP_FE_OUT_BUFFERS_BUFFER_CONFIGURATION_CRC_EXTRA_BITS ( 30U )

/**
 * REG_ISP_FE_OUT_BUFFERS_BUFFER_CONFIGURATION_CRC_CALC_BUSY buffer configuration crc calculation logic busy.  1 (reset
 * value) implies reference crc calculation logic is busy, i.e. reference crc not valid, 0 implies reference crc
 * calculation logic is idle, i.e. reference crc valid.
 */
#define REG_ISP_FE_OUT_BUFFERS_BUFFER_CONFIGURATION_CRC_CALC_BUSY_OFFSET ( 0x01800U )
#define REG_ISP_FE_OUT_BUFFERS_BUFFER_CONFIGURATION_CRC_CALC_BUSY_START ( 31U )
#define REG_ISP_FE_OUT_BUFFERS_BUFFER_CONFIGURATION_CRC_CALC_BUSY_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER1_BAD_FORMAT mcfe: status of mcfe error serializer1 unsupported format.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER1_BAD_FORMAT_OFFSET ( 0x01c48U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER1_BAD_FORMAT_START ( 4U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER1_BAD_FORMAT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER1_OUTPUT_OVERFLOW mcfe: status of mcfe error serializer1 output overflow.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER1_OUTPUT_OVERFLOW_OFFSET ( 0x01c48U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER1_OUTPUT_OVERFLOW_START ( 5U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER1_OUTPUT_OVERFLOW_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER1_WMAXWAIT mcfe: status of mcfe error axi writer1 wmaxwait.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER1_WMAXWAIT_OFFSET ( 0x01c48U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER1_WMAXWAIT_START ( 10U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER1_WMAXWAIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER1_WXACT_OSTAND mcfe: status of mcfe error axi writer1 wxact ostand.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER1_WXACT_OSTAND_OFFSET ( 0x01c48U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER1_WXACT_OSTAND_START ( 11U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER1_WXACT_OSTAND_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER1_FRAME_DROPPED mcfe: status of mcfe error axi writer1 frame dropped.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER1_FRAME_DROPPED_OFFSET ( 0x01c48U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER1_FRAME_DROPPED_START ( 15U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER1_FRAME_DROPPED_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER1_POOL_OVERFLOW mcfe: status of mcfe error fb manager1 pool overflow.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER1_POOL_OVERFLOW_OFFSET ( 0x01c48U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER1_POOL_OVERFLOW_START ( 17U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER1_POOL_OVERFLOW_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER2_BAD_FORMAT mcfe: status of mcfe error serializer2 unsupported format.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER2_BAD_FORMAT_OFFSET ( 0x01c48U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER2_BAD_FORMAT_START ( 18U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER2_BAD_FORMAT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER2_OUTPUT_OVERFLOW mcfe: status of mcfe error serializer2 output overflow.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER2_OUTPUT_OVERFLOW_OFFSET ( 0x01c48U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER2_OUTPUT_OVERFLOW_START ( 19U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER2_OUTPUT_OVERFLOW_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER2_WMAXWAIT mcfe: status of mcfe error axi writer2 wmaxwait.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER2_WMAXWAIT_OFFSET ( 0x01c48U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER2_WMAXWAIT_START ( 24U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER2_WMAXWAIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER2_WXACT_OSTAND mcfe: status of mcfe error axi writer2 wxact ostand.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER2_WXACT_OSTAND_OFFSET ( 0x01c48U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER2_WXACT_OSTAND_START ( 25U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER2_WXACT_OSTAND_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER2_FRAME_DROPPED mcfe: status of mcfe error axi writer2 frame dropped.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER2_FRAME_DROPPED_OFFSET ( 0x01c48U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER2_FRAME_DROPPED_START ( 29U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER2_FRAME_DROPPED_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER2_POOL_OVERFLOW mcfe: status of mcfe error fb manager2 pool overflow.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER2_POOL_OVERFLOW_OFFSET ( 0x01c48U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER2_POOL_OVERFLOW_START ( 31U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER2_POOL_OVERFLOW_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER3_BAD_FORMAT mcfe: status of mcfe error serializer3 unsupported format.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER3_BAD_FORMAT_OFFSET ( 0x01c4cU )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER3_BAD_FORMAT_START ( 0U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER3_BAD_FORMAT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER3_OUTPUT_OVERFLOW mcfe: status of mcfe error serializer3 output overflow.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER3_OUTPUT_OVERFLOW_OFFSET ( 0x01c4cU )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER3_OUTPUT_OVERFLOW_START ( 1U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER3_OUTPUT_OVERFLOW_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER3_WMAXWAIT mcfe: status of mcfe error axi writer3 wmaxwait.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER3_WMAXWAIT_OFFSET ( 0x01c4cU )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER3_WMAXWAIT_START ( 6U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER3_WMAXWAIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER3_WXACT_OSTAND mcfe: status of mcfe error axi writer3 wxact ostand.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER3_WXACT_OSTAND_OFFSET ( 0x01c4cU )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER3_WXACT_OSTAND_START ( 7U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER3_WXACT_OSTAND_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER3_FRAME_DROPPED mcfe: status of mcfe error axi writer3 frame dropped.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER3_FRAME_DROPPED_OFFSET ( 0x01c4cU )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER3_FRAME_DROPPED_START ( 11U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER3_FRAME_DROPPED_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER3_POOL_OVERFLOW mcfe: status of mcfe error fb manager3 pool overflow.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER3_POOL_OVERFLOW_OFFSET ( 0x01c4cU )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER3_POOL_OVERFLOW_START ( 13U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER3_POOL_OVERFLOW_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER4_BAD_FORMAT mcfe: status of mcfe error serializer4 unsupported format.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER4_BAD_FORMAT_OFFSET ( 0x01c4cU )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER4_BAD_FORMAT_START ( 14U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER4_BAD_FORMAT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER4_OUTPUT_OVERFLOW mcfe: status of mcfe error serializer4 output overflow.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER4_OUTPUT_OVERFLOW_OFFSET ( 0x01c4cU )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER4_OUTPUT_OVERFLOW_START ( 15U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SERIALIZER4_OUTPUT_OVERFLOW_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER4_WMAXWAIT mcfe: status of mcfe error axi writer4 wmaxwait.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER4_WMAXWAIT_OFFSET ( 0x01c4cU )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER4_WMAXWAIT_START ( 20U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER4_WMAXWAIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER4_WXACT_OSTAND mcfe: status of mcfe error axi writer4 wxact ostand.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER4_WXACT_OSTAND_OFFSET ( 0x01c4cU )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER4_WXACT_OSTAND_START ( 21U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER4_WXACT_OSTAND_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER4_FRAME_DROPPED mcfe: status of mcfe error axi writer4 frame dropped.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER4_FRAME_DROPPED_OFFSET ( 0x01c4cU )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER4_FRAME_DROPPED_START ( 25U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_WRITER4_FRAME_DROPPED_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER4_POOL_OVERFLOW mcfe: status of mcfe error fb manager4 pool overflow.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER4_POOL_OVERFLOW_OFFSET ( 0x01c4cU )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER4_POOL_OVERFLOW_START ( 27U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_FB_MANAGER4_POOL_OVERFLOW_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER1_ARMAXWAIT mcfe: status of mcfe error axi reader1 armaxwait.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER1_ARMAXWAIT_OFFSET ( 0x01c4cU )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER1_ARMAXWAIT_START ( 28U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER1_ARMAXWAIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER1_RXNFR_OSTAND mcfe: status of mcfe error axi reader1 rxnfr ostand.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER1_RXNFR_OSTAND_OFFSET ( 0x01c4cU )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER1_RXNFR_OSTAND_START ( 30U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER1_RXNFR_OSTAND_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_DESERIALIZER1_BAD_FORMAT mcfe: status of mcfe error deserializer1 unsupported format.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_DESERIALIZER1_BAD_FORMAT_OFFSET ( 0x01c50U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_DESERIALIZER1_BAD_FORMAT_START ( 4U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_DESERIALIZER1_BAD_FORMAT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER2_ARMAXWAIT mcfe: status of mcfe error axi reader2 armaxwait.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER2_ARMAXWAIT_OFFSET ( 0x01c50U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER2_ARMAXWAIT_START ( 7U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER2_ARMAXWAIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER2_RXNFR_OSTAND mcfe: status of mcfe error axi reader2 rxnfr ostand.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER2_RXNFR_OSTAND_OFFSET ( 0x01c50U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER2_RXNFR_OSTAND_START ( 9U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER2_RXNFR_OSTAND_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_DESERIALIZER2_BAD_FORMAT mcfe: status of mcfe error deserializer2 unsupported format.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_DESERIALIZER2_BAD_FORMAT_OFFSET ( 0x01c50U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_DESERIALIZER2_BAD_FORMAT_START ( 15U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_DESERIALIZER2_BAD_FORMAT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER3_ARMAXWAIT mcfe: status of mcfe error axi reader3 armaxwait.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER3_ARMAXWAIT_OFFSET ( 0x01c50U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER3_ARMAXWAIT_START ( 18U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER3_ARMAXWAIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER3_RXNFR_OSTAND mcfe: status of mcfe error axi reader3 rxnfr ostand.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER3_RXNFR_OSTAND_OFFSET ( 0x01c50U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER3_RXNFR_OSTAND_START ( 20U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER3_RXNFR_OSTAND_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_DESERIALIZER3_BAD_FORMAT mcfe: status of mcfe error deserializer3 unsupported format.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_DESERIALIZER3_BAD_FORMAT_OFFSET ( 0x01c50U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_DESERIALIZER3_BAD_FORMAT_START ( 26U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_DESERIALIZER3_BAD_FORMAT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER4_ARMAXWAIT mcfe: status of mcfe error axi reader4 armaxwait.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER4_ARMAXWAIT_OFFSET ( 0x01c50U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER4_ARMAXWAIT_START ( 29U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER4_ARMAXWAIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER4_RXNFR_OSTAND mcfe: status of mcfe error axi reader4 rxnfr ostand.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER4_RXNFR_OSTAND_OFFSET ( 0x01c50U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER4_RXNFR_OSTAND_START ( 31U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_AXI_READER4_RXNFR_OSTAND_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_DESERIALIZER4_BAD_FORMAT mcfe: status of mcfe error deserializer4 unsupported format.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_DESERIALIZER4_BAD_FORMAT_OFFSET ( 0x01c54U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_DESERIALIZER4_BAD_FORMAT_START ( 5U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_DESERIALIZER4_BAD_FORMAT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_0 mcfe: status of mcfe error scheduler input statistics
 * overrun (bit 0).
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_0_OFFSET ( 0x01c54U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_0_START ( 9U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_0_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_1 mcfe: status of mcfe error scheduler input statistics
 * overrun (bit 1).
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_1_OFFSET ( 0x01c54U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_1_START ( 10U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_1_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_2 mcfe: status of mcfe error scheduler input statistics
 * overrun (bit 2).
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_2_OFFSET ( 0x01c54U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_2_START ( 11U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_2_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_3 mcfe: status of mcfe error scheduler input statistics
 * overrun (bit 3).
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_3_OFFSET ( 0x01c54U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_3_START ( 12U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_INPUT_STATS_OVERRUN_3_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_READ_GEOMETRY_MISMATCH mcfe: status of mcfe error scheduler read geometry
 * mismatch.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_READ_GEOMETRY_MISMATCH_OFFSET ( 0x01c54U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_READ_GEOMETRY_MISMATCH_START ( 15U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_READ_GEOMETRY_MISMATCH_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_PQ_INVALID_SLOT_MODE mcfe: status of mcfe error scheduler pq invalid slot mode.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_PQ_INVALID_SLOT_MODE_OFFSET ( 0x01c54U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_PQ_INVALID_SLOT_MODE_START ( 18U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_PQ_INVALID_SLOT_MODE_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_SLOT_ERROR mcfe: status of mcfe error scheduler slot error.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_SLOT_ERROR_OFFSET ( 0x01c54U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_SLOT_ERROR_START ( 19U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_SCHED_SLOT_ERROR_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCFE_BUFFER_CONFIG_BUFFER_ACCESS mcfe: status of mcfe error buffer config buffer access.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCFE_BUFFER_CONFIG_BUFFER_ACCESS_OFFSET ( 0x01c58U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_BUFFER_CONFIG_BUFFER_ACCESS_START ( 4U )
#define REG_ISP_FE_FAULTS_STATUS_MCFE_BUFFER_CONFIG_BUFFER_ACCESS_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_RXNFR_OSTAND mcfe: status of mcfe error config dma rxnfr ostand.
 */
#define REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_RXNFR_OSTAND_OFFSET ( 0x01c58U )
#define REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_RXNFR_OSTAND_START ( 9U )
#define REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_RXNFR_OSTAND_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_WMAXWAIT mcfe: status of mcfe error config dma wmaxwait.
 */
#define REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_WMAXWAIT_OFFSET ( 0x01c58U )
#define REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_WMAXWAIT_START ( 15U )
#define REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_WMAXWAIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_WXACT_OSTAND mcfe: status of mcfe error config dma wxact ostand.
 */
#define REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_WXACT_OSTAND_OFFSET ( 0x01c58U )
#define REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_WXACT_OSTAND_START ( 16U )
#define REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_WXACT_OSTAND_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_AXI_OVERREAD mcfe: status of mcfe error config dma axi overread.
 */
#define REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_AXI_OVERREAD_OFFSET ( 0x01c58U )
#define REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_AXI_OVERREAD_START ( 20U )
#define REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_AXI_OVERREAD_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_AXI_OVERWRITE mcfe: status of mcfe error config dma axi overwrite.
 */
#define REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_AXI_OVERWRITE_OFFSET ( 0x01c58U )
#define REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_AXI_OVERWRITE_START ( 21U )
#define REG_ISP_FE_FAULTS_STS_MCFE_CFG_DMA_AXI_OVERWRITE_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_SERIALIZER1_BAD_FORMAT mcbe: status of mcbe error serializer1 unsupported format.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_SERIALIZER1_BAD_FORMAT_OFFSET ( 0x01c58U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_SERIALIZER1_BAD_FORMAT_START ( 29U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_SERIALIZER1_BAD_FORMAT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER1_WMAXWAIT mcbe: status of mcbe error axi writer1 wmaxwait.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER1_WMAXWAIT_OFFSET ( 0x01c5cU )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER1_WMAXWAIT_START ( 3U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER1_WMAXWAIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER1_WXACT_OSTAND mcbe: status of mcbe error axi writer1 wxact ostand.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER1_WXACT_OSTAND_OFFSET ( 0x01c5cU )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER1_WXACT_OSTAND_START ( 4U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER1_WXACT_OSTAND_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER1_USER_INTFC mcbe: status of mcbe error axi writer1 user intfc.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER1_USER_INTFC_OFFSET ( 0x01c5cU )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER1_USER_INTFC_START ( 5U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER1_USER_INTFC_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER1_FRAME_DROPPED mcbe: status of mcbe error axi writer1 frame dropped.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER1_FRAME_DROPPED_OFFSET ( 0x01c5cU )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER1_FRAME_DROPPED_START ( 8U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER1_FRAME_DROPPED_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_SERIALIZER2_BAD_FORMAT mcbe: status of mcbe error serializer2 unsupported format.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_SERIALIZER2_BAD_FORMAT_OFFSET ( 0x01c5cU )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_SERIALIZER2_BAD_FORMAT_START ( 11U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_SERIALIZER2_BAD_FORMAT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER2_WMAXWAIT mcbe: status of mcbe error axi writer2 wmaxwait.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER2_WMAXWAIT_OFFSET ( 0x01c5cU )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER2_WMAXWAIT_START ( 17U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER2_WMAXWAIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER2_WXACT_OSTAND mcbe: status of mcbe error axi writer2 wxact ostand.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER2_WXACT_OSTAND_OFFSET ( 0x01c5cU )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER2_WXACT_OSTAND_START ( 18U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER2_WXACT_OSTAND_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER2_USER_INTFC mcbe: status of mcbe error axi writer2 user intfc.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER2_USER_INTFC_OFFSET ( 0x01c5cU )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER2_USER_INTFC_START ( 19U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER2_USER_INTFC_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER2_FRAME_DROPPED mcbe: status of mcbe error axi writer2 frame dropped.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER2_FRAME_DROPPED_OFFSET ( 0x01c5cU )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER2_FRAME_DROPPED_START ( 22U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER2_FRAME_DROPPED_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_SERIALIZER3_BAD_FORMAT mcbe: status of mcbe error serializer3 unsupported format.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_SERIALIZER3_BAD_FORMAT_OFFSET ( 0x01c5cU )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_SERIALIZER3_BAD_FORMAT_START ( 25U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_SERIALIZER3_BAD_FORMAT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER3_WMAXWAIT mcbe: status of mcbe error axi writer3 wmaxwait.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER3_WMAXWAIT_OFFSET ( 0x01c5cU )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER3_WMAXWAIT_START ( 31U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER3_WMAXWAIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER3_WXACT_OSTAND mcbe: status of mcbe error axi writer3 wxact ostand.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER3_WXACT_OSTAND_OFFSET ( 0x01c60U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER3_WXACT_OSTAND_START ( 0U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER3_WXACT_OSTAND_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER3_USER_INTFC mcbe: status of mcbe error axi writer3 user intfc.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER3_USER_INTFC_OFFSET ( 0x01c60U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER3_USER_INTFC_START ( 1U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER3_USER_INTFC_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER3_FRAME_DROPPED mcbe: status of mcbe error axi writer3 frame dropped.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER3_FRAME_DROPPED_OFFSET ( 0x01c60U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER3_FRAME_DROPPED_START ( 4U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER3_FRAME_DROPPED_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_SERIALIZER4_BAD_FORMAT mcbe: status of mcbe error serializer4 unsupported format.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_SERIALIZER4_BAD_FORMAT_OFFSET ( 0x01c60U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_SERIALIZER4_BAD_FORMAT_START ( 7U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_SERIALIZER4_BAD_FORMAT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER4_WMAXWAIT mcbe: status of mcbe error axi writer4 wmaxwait.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER4_WMAXWAIT_OFFSET ( 0x01c60U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER4_WMAXWAIT_START ( 13U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER4_WMAXWAIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER4_WXACT_OSTAND mcbe: status of mcbe error axi writer4 wxact ostand.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER4_WXACT_OSTAND_OFFSET ( 0x01c60U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER4_WXACT_OSTAND_START ( 14U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER4_WXACT_OSTAND_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER4_USER_INTFC mcbe: status of mcbe error axi writer4 user intfc.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER4_USER_INTFC_OFFSET ( 0x01c60U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER4_USER_INTFC_START ( 15U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER4_USER_INTFC_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER4_FRAME_DROPPED mcbe: status of mcbe error axi writer4 frame dropped.
 */
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER4_FRAME_DROPPED_OFFSET ( 0x01c60U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER4_FRAME_DROPPED_START ( 18U )
#define REG_ISP_FE_FAULTS_STATUS_MCBE_ERROR_AXI_WRITER4_FRAME_DROPPED_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_MCBE_ERR_BUF_CFG_BUFFER_ACCESS mcbe: status of mcbe error buffer config buffer access.
 */
#define REG_ISP_FE_FAULTS_STS_MCBE_ERR_BUF_CFG_BUFFER_ACCESS_OFFSET ( 0x01c64U )
#define REG_ISP_FE_FAULTS_STS_MCBE_ERR_BUF_CFG_BUFFER_ACCESS_START ( 5U )
#define REG_ISP_FE_FAULTS_STS_MCBE_ERR_BUF_CFG_BUFFER_ACCESS_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_STRM_CROSSBAR_ERR_INVALID_CONFIGURATION stream crossbar: status of stream crossbar error
 * invalid configuration.
 */
#define REG_ISP_FE_FAULTS_STS_STRM_CROSSBAR_ERR_INVALID_CONFIGURATION_OFFSET ( 0x01c64U )
#define REG_ISP_FE_FAULTS_STS_STRM_CROSSBAR_ERR_INVALID_CONFIGURATION_START ( 14U )
#define REG_ISP_FE_FAULTS_STS_STRM_CROSSBAR_ERR_INVALID_CONFIGURATION_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_VIDEO_TEST_GEN_CFG_CHK video test gen: status of video test gen config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_VIDEO_TEST_GEN_CFG_CHK_OFFSET ( 0x01c64U )
#define REG_ISP_FE_FAULTS_STS_VIDEO_TEST_GEN_CFG_CHK_START ( 15U )
#define REG_ISP_FE_FAULTS_STS_VIDEO_TEST_GEN_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_SCALER_RAW_BIST_CRC_MISMATCH scaler raw: status of scaler raw crc data bist o fault crc
 * mismatch.
 */
#define REG_ISP_FE_FAULTS_STS_SCALER_RAW_BIST_CRC_MISMATCH_OFFSET ( 0x01c64U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RAW_BIST_CRC_MISMATCH_START ( 16U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RAW_BIST_CRC_MISMATCH_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_SCALER_RAW_BIST_TIMEOUT scaler raw: status of scaler raw bist sequencer error test timeout.
 */
#define REG_ISP_FE_FAULTS_STS_SCALER_RAW_BIST_TIMEOUT_OFFSET ( 0x01c64U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RAW_BIST_TIMEOUT_START ( 17U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RAW_BIST_TIMEOUT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_SCALER_RAW_BIST_COLLISION scaler raw: status of scaler raw bist sequencer error test collision.
 */
#define REG_ISP_FE_FAULTS_STS_SCALER_RAW_BIST_COLLISION_OFFSET ( 0x01c64U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RAW_BIST_COLLISION_START ( 18U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RAW_BIST_COLLISION_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_SCALER_RAW_CFG_CHK scaler raw: status of scaler raw config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_SCALER_RAW_CFG_CHK_OFFSET ( 0x01c64U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RAW_CFG_CHK_START ( 19U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RAW_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_SCALER_RAW_LINE_REPEAT_DETECTOR_WARN scaler raw line repeat detector: status of scaler raw line
 * repeat detector repeating line warning.
 */
#define REG_ISP_FE_FAULTS_STS_SCALER_RAW_LINE_REPEAT_DETECTOR_WARN_OFFSET ( 0x01c64U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RAW_LINE_REPEAT_DETECTOR_WARN_START ( 21U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RAW_LINE_REPEAT_DETECTOR_WARN_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_SCALER_RAW_LINE_REPEAT_DETECTOR_ERROR scaler raw line repeat detector: status of scaler raw
 * line repeat detector repeating line error.
 */
#define REG_ISP_FE_FAULTS_STS_SCALER_RAW_LINE_REPEAT_DETECTOR_ERROR_OFFSET ( 0x01c64U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RAW_LINE_REPEAT_DETECTOR_ERROR_START ( 22U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RAW_LINE_REPEAT_DETECTOR_ERROR_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_SCALER_RGB_BIST_CRC_MISMATCH scaler rgb: status of scaler rgb crc data bist o fault crc
 * mismatch.
 */
#define REG_ISP_FE_FAULTS_STS_SCALER_RGB_BIST_CRC_MISMATCH_OFFSET ( 0x01c64U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RGB_BIST_CRC_MISMATCH_START ( 23U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RGB_BIST_CRC_MISMATCH_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_SCALER_RGB_BIST_TIMEOUT scaler rgb: status of scaler rgb bist sequencer error test timeout.
 */
#define REG_ISP_FE_FAULTS_STS_SCALER_RGB_BIST_TIMEOUT_OFFSET ( 0x01c64U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RGB_BIST_TIMEOUT_START ( 24U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RGB_BIST_TIMEOUT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_SCALER_RGB_BIST_COLLISION scaler rgb: status of scaler rgb bist sequencer error test collision.
 */
#define REG_ISP_FE_FAULTS_STS_SCALER_RGB_BIST_COLLISION_OFFSET ( 0x01c64U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RGB_BIST_COLLISION_START ( 25U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RGB_BIST_COLLISION_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_SCALER_RGB_CFG_CHK scaler rgb: status of scaler rgb config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_SCALER_RGB_CFG_CHK_OFFSET ( 0x01c64U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RGB_CFG_CHK_START ( 26U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RGB_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_SCALER_RGB_LINE_REPEAT_DETECTOR_WARN scaler rgb line repeat detector: status of scaler rgb line
 * repeat detector repeating line warning.
 */
#define REG_ISP_FE_FAULTS_STS_SCALER_RGB_LINE_REPEAT_DETECTOR_WARN_OFFSET ( 0x01c64U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RGB_LINE_REPEAT_DETECTOR_WARN_START ( 27U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RGB_LINE_REPEAT_DETECTOR_WARN_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_SCALER_RGB_LINE_REPEAT_DETECTOR_ERROR scaler rgb line repeat detector: status of scaler rgb
 * line repeat detector repeating line error.
 */
#define REG_ISP_FE_FAULTS_STS_SCALER_RGB_LINE_REPEAT_DETECTOR_ERROR_OFFSET ( 0x01c64U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RGB_LINE_REPEAT_DETECTOR_ERROR_START ( 28U )
#define REG_ISP_FE_FAULTS_STS_SCALER_RGB_LINE_REPEAT_DETECTOR_ERROR_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_METERING_HIST_1_CFG_CHK metering hist 1: status of metering hist 1 config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_METERING_HIST_1_CFG_CHK_OFFSET ( 0x01c68U )
#define REG_ISP_FE_FAULTS_STS_METERING_HIST_1_CFG_CHK_START ( 1U )
#define REG_ISP_FE_FAULTS_STS_METERING_HIST_1_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_METERING_HIST_2_CFG_CHK metering hist 2: status of metering hist 2 config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_METERING_HIST_2_CFG_CHK_OFFSET ( 0x01c68U )
#define REG_ISP_FE_FAULTS_STS_METERING_HIST_2_CFG_CHK_START ( 5U )
#define REG_ISP_FE_FAULTS_STS_METERING_HIST_2_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_METERING_HIST_3_CFG_CHK metering hist 3: status of metering hist 3 config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_METERING_HIST_3_CFG_CHK_OFFSET ( 0x01c68U )
#define REG_ISP_FE_FAULTS_STS_METERING_HIST_3_CFG_CHK_START ( 9U )
#define REG_ISP_FE_FAULTS_STS_METERING_HIST_3_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_METERING_HIST_4_CFG_CHK metering hist 4: status of metering hist 4 config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_METERING_HIST_4_CFG_CHK_OFFSET ( 0x01c68U )
#define REG_ISP_FE_FAULTS_STS_METERING_HIST_4_CFG_CHK_START ( 13U )
#define REG_ISP_FE_FAULTS_STS_METERING_HIST_4_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_FAULT_O frame check isp: status of frame check isp fault o.
 */
#define REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_FAULT_O_OFFSET ( 0x01c68U )
#define REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_FAULT_O_START ( 14U )
#define REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_FAULT_O_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_INPUT_FORMATTER_PARAMETER_ERROR input formatter: status of input formatter parameter error.
 */
#define REG_ISP_FE_FAULTS_STATUS_INPUT_FORMATTER_PARAMETER_ERROR_OFFSET ( 0x01c68U )
#define REG_ISP_FE_FAULTS_STATUS_INPUT_FORMATTER_PARAMETER_ERROR_START ( 15U )
#define REG_ISP_FE_FAULTS_STATUS_INPUT_FORMATTER_PARAMETER_ERROR_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_INPUT_FORMATTER_CFG_CHK input formatter: status of input formatter config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_INPUT_FORMATTER_CFG_CHK_OFFSET ( 0x01c68U )
#define REG_ISP_FE_FAULTS_STS_INPUT_FORMATTER_CFG_CHK_START ( 16U )
#define REG_ISP_FE_FAULTS_STS_INPUT_FORMATTER_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_STITCH_BIST_CRC_MISMATCH frame stitch: status of frame stitch crc data bist o fault crc
 * mismatch.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_STITCH_BIST_CRC_MISMATCH_OFFSET ( 0x01c68U )
#define REG_ISP_FE_FAULTS_STS_FRAME_STITCH_BIST_CRC_MISMATCH_START ( 17U )
#define REG_ISP_FE_FAULTS_STS_FRAME_STITCH_BIST_CRC_MISMATCH_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_STITCH_BIST_TIMEOUT frame stitch: status of frame stitch bist sequencer error test
 * timeout.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_STITCH_BIST_TIMEOUT_OFFSET ( 0x01c68U )
#define REG_ISP_FE_FAULTS_STS_FRAME_STITCH_BIST_TIMEOUT_START ( 18U )
#define REG_ISP_FE_FAULTS_STS_FRAME_STITCH_BIST_TIMEOUT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_STITCH_BIST_COLLISION frame stitch: status of frame stitch bist sequencer error test
 * collision.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_STITCH_BIST_COLLISION_OFFSET ( 0x01c68U )
#define REG_ISP_FE_FAULTS_STS_FRAME_STITCH_BIST_COLLISION_START ( 19U )
#define REG_ISP_FE_FAULTS_STS_FRAME_STITCH_BIST_COLLISION_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_STITCH_CFG_CHK frame stitch: status of frame stitch config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_STITCH_CFG_CHK_OFFSET ( 0x01c68U )
#define REG_ISP_FE_FAULTS_STS_FRAME_STITCH_CFG_CHK_START ( 20U )
#define REG_ISP_FE_FAULTS_STS_FRAME_STITCH_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FSTITCH1_LINE_REPEAT_DETECTOR_WARN fstitch1 line repeat detector: status of fstitch1 line
 * repeat detector repeating line warning.
 */
#define REG_ISP_FE_FAULTS_STS_FSTITCH1_LINE_REPEAT_DETECTOR_WARN_OFFSET ( 0x01c68U )
#define REG_ISP_FE_FAULTS_STS_FSTITCH1_LINE_REPEAT_DETECTOR_WARN_START ( 21U )
#define REG_ISP_FE_FAULTS_STS_FSTITCH1_LINE_REPEAT_DETECTOR_WARN_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FSTITCH1_LINE_REPEAT_DETECTOR_ERROR fstitch1 line repeat detector: status of fstitch1 line
 * repeat detector repeating line error.
 */
#define REG_ISP_FE_FAULTS_STS_FSTITCH1_LINE_REPEAT_DETECTOR_ERROR_OFFSET ( 0x01c68U )
#define REG_ISP_FE_FAULTS_STS_FSTITCH1_LINE_REPEAT_DETECTOR_ERROR_START ( 22U )
#define REG_ISP_FE_FAULTS_STS_FSTITCH1_LINE_REPEAT_DETECTOR_ERROR_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FSTITCH2_LINE_REPEAT_DETECTOR_WARN fstitch2 line repeat detector: status of fstitch2 line
 * repeat detector repeating line warning.
 */
#define REG_ISP_FE_FAULTS_STS_FSTITCH2_LINE_REPEAT_DETECTOR_WARN_OFFSET ( 0x01c68U )
#define REG_ISP_FE_FAULTS_STS_FSTITCH2_LINE_REPEAT_DETECTOR_WARN_START ( 24U )
#define REG_ISP_FE_FAULTS_STS_FSTITCH2_LINE_REPEAT_DETECTOR_WARN_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FSTITCH2_LINE_REPEAT_DETECTOR_ERROR fstitch2 line repeat detector: status of fstitch2 line
 * repeat detector repeating line error.
 */
#define REG_ISP_FE_FAULTS_STS_FSTITCH2_LINE_REPEAT_DETECTOR_ERROR_OFFSET ( 0x01c68U )
#define REG_ISP_FE_FAULTS_STS_FSTITCH2_LINE_REPEAT_DETECTOR_ERROR_START ( 25U )
#define REG_ISP_FE_FAULTS_STS_FSTITCH2_LINE_REPEAT_DETECTOR_ERROR_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FSTITCH3_LINE_REPEAT_DETECTOR_WARN fstitch3 line repeat detector: status of fstitch3 line
 * repeat detector repeating line warning.
 */
#define REG_ISP_FE_FAULTS_STS_FSTITCH3_LINE_REPEAT_DETECTOR_WARN_OFFSET ( 0x01c68U )
#define REG_ISP_FE_FAULTS_STS_FSTITCH3_LINE_REPEAT_DETECTOR_WARN_START ( 27U )
#define REG_ISP_FE_FAULTS_STS_FSTITCH3_LINE_REPEAT_DETECTOR_WARN_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FSTITCH3_LINE_REPEAT_DETECTOR_ERROR fstitch3 line repeat detector: status of fstitch3 line
 * repeat detector repeating line error.
 */
#define REG_ISP_FE_FAULTS_STS_FSTITCH3_LINE_REPEAT_DETECTOR_ERROR_OFFSET ( 0x01c68U )
#define REG_ISP_FE_FAULTS_STS_FSTITCH3_LINE_REPEAT_DETECTOR_ERROR_START ( 28U )
#define REG_ISP_FE_FAULTS_STS_FSTITCH3_LINE_REPEAT_DETECTOR_ERROR_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_ISP_REPEAT_WARN frame repeat isp: status of frame repeat isp repeating frame warning.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_ISP_REPEAT_WARN_OFFSET ( 0x01c68U )
#define REG_ISP_FE_FAULTS_STS_FRAME_ISP_REPEAT_WARN_START ( 30U )
#define REG_ISP_FE_FAULTS_STS_FRAME_ISP_REPEAT_WARN_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_ISP_REPEAT_ERROR frame repeat isp: status of frame repeat isp repeating frame error.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_ISP_REPEAT_ERROR_OFFSET ( 0x01c68U )
#define REG_ISP_FE_FAULTS_STS_FRAME_ISP_REPEAT_ERROR_START ( 31U )
#define REG_ISP_FE_FAULTS_STS_FRAME_ISP_REPEAT_ERROR_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_GAMMA_FE_CFG_CHK gamma fe: status of gamma fe config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_GAMMA_FE_CFG_CHK_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_GAMMA_FE_CFG_CHK_START ( 0U )
#define REG_ISP_FE_FAULTS_STS_GAMMA_FE_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_GAMMA_FESQ_CFG_CHK gamma fesq: status of gamma fesq config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_GAMMA_FESQ_CFG_CHK_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_GAMMA_FESQ_CFG_CHK_START ( 1U )
#define REG_ISP_FE_FAULTS_STS_GAMMA_FESQ_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_BIST_CRC_MISMATCH raw frontend: status of raw frontend crc data bist o fault crc
 * mismatch.
 */
#define REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_BIST_CRC_MISMATCH_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_BIST_CRC_MISMATCH_START ( 2U )
#define REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_BIST_CRC_MISMATCH_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_BIST_TIMEOUT raw frontend: status of raw frontend bist sequencer error test
 * timeout.
 */
#define REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_BIST_TIMEOUT_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_BIST_TIMEOUT_START ( 3U )
#define REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_BIST_TIMEOUT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_BIST_COLLISION raw frontend: status of raw frontend bist sequencer error test
 * collision.
 */
#define REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_BIST_COLLISION_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_BIST_COLLISION_START ( 4U )
#define REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_BIST_COLLISION_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_CFG_CHK raw frontend: status of raw frontend config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_CFG_CHK_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_CFG_CHK_START ( 5U )
#define REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_DEFECT_PIXEL_CFG_CHK defect pixel: status of defect pixel config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_DEFECT_PIXEL_CFG_CHK_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_DEFECT_PIXEL_CFG_CHK_START ( 12U )
#define REG_ISP_FE_FAULTS_STS_DEFECT_PIXEL_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_SINTER_BIST_CRC_MISMATCH sinter: status of sinter crc data bist o fault crc mismatch.
 */
#define REG_ISP_FE_FAULTS_STS_SINTER_BIST_CRC_MISMATCH_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_SINTER_BIST_CRC_MISMATCH_START ( 13U )
#define REG_ISP_FE_FAULTS_STS_SINTER_BIST_CRC_MISMATCH_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_SINTER_BIST_TIMEOUT sinter: status of sinter bist sequencer error test timeout.
 */
#define REG_ISP_FE_FAULTS_STS_SINTER_BIST_TIMEOUT_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_SINTER_BIST_TIMEOUT_START ( 14U )
#define REG_ISP_FE_FAULTS_STS_SINTER_BIST_TIMEOUT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_SINTER_BIST_COLLISION sinter: status of sinter bist sequencer error test collision.
 */
#define REG_ISP_FE_FAULTS_STS_SINTER_BIST_COLLISION_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_SINTER_BIST_COLLISION_START ( 15U )
#define REG_ISP_FE_FAULTS_STS_SINTER_BIST_COLLISION_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_SINTER_CFG_CHK sinter: status of sinter config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_SINTER_CFG_CHK_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_SINTER_CFG_CHK_START ( 16U )
#define REG_ISP_FE_FAULTS_STS_SINTER_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_CA_CORRECTION_ERROR_RANGE ca correction: status of ca correction error range.
 */
#define REG_ISP_FE_FAULTS_STS_CA_CORRECTION_ERROR_RANGE_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_CA_CORRECTION_ERROR_RANGE_START ( 18U )
#define REG_ISP_FE_FAULTS_STS_CA_CORRECTION_ERROR_RANGE_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_CA_CORRECTION_ERROR_ADDRESS ca correction: status of ca correction error address.
 */
#define REG_ISP_FE_FAULTS_STS_CA_CORRECTION_ERROR_ADDRESS_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_CA_CORRECTION_ERROR_ADDRESS_START ( 20U )
#define REG_ISP_FE_FAULTS_STS_CA_CORRECTION_ERROR_ADDRESS_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_CA_CORRECTION_CFG_CHK ca correction: status of ca correction config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_CA_CORRECTION_CFG_CHK_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_CA_CORRECTION_CFG_CHK_START ( 21U )
#define REG_ISP_FE_FAULTS_STS_CA_CORRECTION_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_GAMMA_BESQ_CFG_CHK gamma besq: status of gamma besq config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_GAMMA_BESQ_CFG_CHK_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_GAMMA_BESQ_CFG_CHK_START ( 22U )
#define REG_ISP_FE_FAULTS_STS_GAMMA_BESQ_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_GAMMA_BE_0_CFG_CHK gamma be0: status of gamma be0 config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_GAMMA_BE_0_CFG_CHK_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_GAMMA_BE_0_CFG_CHK_START ( 23U )
#define REG_ISP_FE_FAULTS_STS_GAMMA_BE_0_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_GAMMA_BE_1_CFG_CHK gamma be1: status of gamma be1 config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_GAMMA_BE_1_CFG_CHK_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_GAMMA_BE_1_CFG_CHK_START ( 24U )
#define REG_ISP_FE_FAULTS_STS_GAMMA_BE_1_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_WHITE_BALANCE_CFG_CHK white balance: status of white balance config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_WHITE_BALANCE_CFG_CHK_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_WHITE_BALANCE_CFG_CHK_START ( 25U )
#define REG_ISP_FE_FAULTS_STS_WHITE_BALANCE_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_RADIAL_SHADING_BIST_CRC_MISMATCH radial shading: status of radial shading crc data bist o fault
 * crc mismatch.
 */
#define REG_ISP_FE_FAULTS_STS_RADIAL_SHADING_BIST_CRC_MISMATCH_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_RADIAL_SHADING_BIST_CRC_MISMATCH_START ( 26U )
#define REG_ISP_FE_FAULTS_STS_RADIAL_SHADING_BIST_CRC_MISMATCH_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_RADIAL_SHADING_BIST_TIMEOUT radial shading: status of radial shading bist sequencer error test
 * timeout.
 */
#define REG_ISP_FE_FAULTS_STS_RADIAL_SHADING_BIST_TIMEOUT_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_RADIAL_SHADING_BIST_TIMEOUT_START ( 27U )
#define REG_ISP_FE_FAULTS_STS_RADIAL_SHADING_BIST_TIMEOUT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_RADIAL_SHADING_BIST_COLLISION radial shading: status of radial shading bist sequencer error
 * test collision.
 */
#define REG_ISP_FE_FAULTS_STS_RADIAL_SHADING_BIST_COLLISION_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_RADIAL_SHADING_BIST_COLLISION_START ( 28U )
#define REG_ISP_FE_FAULTS_STS_RADIAL_SHADING_BIST_COLLISION_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_RADIAL_SHADING_CFG_CHK radial shading: status of radial shading config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_RADIAL_SHADING_CFG_CHK_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_RADIAL_SHADING_CFG_CHK_START ( 29U )
#define REG_ISP_FE_FAULTS_STS_RADIAL_SHADING_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_MESH_SHADING_CFG_CHK mesh shading: status of mesh shading config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_MESH_SHADING_CFG_CHK_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_MESH_SHADING_CFG_CHK_START ( 30U )
#define REG_ISP_FE_FAULTS_STS_MESH_SHADING_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_IRIDIX_ERROR_PARAMETER iridix: status of iridix iridix error parameter.
 */
#define REG_ISP_FE_FAULTS_STS_IRIDIX_ERROR_PARAMETER_OFFSET ( 0x01c6cU )
#define REG_ISP_FE_FAULTS_STS_IRIDIX_ERROR_PARAMETER_START ( 31U )
#define REG_ISP_FE_FAULTS_STS_IRIDIX_ERROR_PARAMETER_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_IRIDIX_ERROR_INTERNAL iridix: status of iridix iridix error internal.
 */
#define REG_ISP_FE_FAULTS_STS_IRIDIX_ERROR_INTERNAL_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_IRIDIX_ERROR_INTERNAL_START ( 0U )
#define REG_ISP_FE_FAULTS_STS_IRIDIX_ERROR_INTERNAL_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_IRIDIX_BIST_CRC_MISMATCH iridix: status of iridix crc data bist o fault crc mismatch.
 */
#define REG_ISP_FE_FAULTS_STS_IRIDIX_BIST_CRC_MISMATCH_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_IRIDIX_BIST_CRC_MISMATCH_START ( 1U )
#define REG_ISP_FE_FAULTS_STS_IRIDIX_BIST_CRC_MISMATCH_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_IRIDIX_BIST_TIMEOUT iridix: status of iridix bist sequencer error test timeout.
 */
#define REG_ISP_FE_FAULTS_STS_IRIDIX_BIST_TIMEOUT_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_IRIDIX_BIST_TIMEOUT_START ( 2U )
#define REG_ISP_FE_FAULTS_STS_IRIDIX_BIST_TIMEOUT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_IRIDIX_BIST_COLLISION iridix: status of iridix bist sequencer error test collision.
 */
#define REG_ISP_FE_FAULTS_STS_IRIDIX_BIST_COLLISION_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_IRIDIX_BIST_COLLISION_START ( 3U )
#define REG_ISP_FE_FAULTS_STS_IRIDIX_BIST_COLLISION_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_IRIDIX_CFG_CHK iridix: status of iridix config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_IRIDIX_CFG_CHK_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_IRIDIX_CFG_CHK_START ( 4U )
#define REG_ISP_FE_FAULTS_STS_IRIDIX_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_ANTIFOG_HIST_CFG_CHK antifog hist: status of antifog hist config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_ANTIFOG_HIST_CFG_CHK_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_ANTIFOG_HIST_CFG_CHK_START ( 5U )
#define REG_ISP_FE_FAULTS_STS_ANTIFOG_HIST_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_DEMOSAIC_LINE_REPEAT_DETECTOR_WARN demosaic line repeat detector: status of demosaic line
 * repeat detector repeating line warning.
 */
#define REG_ISP_FE_FAULTS_STS_DEMOSAIC_LINE_REPEAT_DETECTOR_WARN_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_DEMOSAIC_LINE_REPEAT_DETECTOR_WARN_START ( 7U )
#define REG_ISP_FE_FAULTS_STS_DEMOSAIC_LINE_REPEAT_DETECTOR_WARN_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_DEMOSAIC_LINE_REPEAT_DETECTOR_ERROR demosaic line repeat detector: status of demosaic line
 * repeat detector repeating line error.
 */
#define REG_ISP_FE_FAULTS_STS_DEMOSAIC_LINE_REPEAT_DETECTOR_ERROR_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_DEMOSAIC_LINE_REPEAT_DETECTOR_ERROR_START ( 8U )
#define REG_ISP_FE_FAULTS_STS_DEMOSAIC_LINE_REPEAT_DETECTOR_ERROR_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_DEMOSAIC_BIST_CRC_MISMATCH demosaic: status of demosaic crc data bist o fault crc mismatch.
 */
#define REG_ISP_FE_FAULTS_STS_DEMOSAIC_BIST_CRC_MISMATCH_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_DEMOSAIC_BIST_CRC_MISMATCH_START ( 9U )
#define REG_ISP_FE_FAULTS_STS_DEMOSAIC_BIST_CRC_MISMATCH_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_DEMOSAIC_BIST_TIMEOUT demosaic: status of demosaic bist sequencer error test timeout.
 */
#define REG_ISP_FE_FAULTS_STS_DEMOSAIC_BIST_TIMEOUT_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_DEMOSAIC_BIST_TIMEOUT_START ( 10U )
#define REG_ISP_FE_FAULTS_STS_DEMOSAIC_BIST_TIMEOUT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_DEMOSAIC_BIST_COLLISION demosaic: status of demosaic bist sequencer error test collision.
 */
#define REG_ISP_FE_FAULTS_STS_DEMOSAIC_BIST_COLLISION_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_DEMOSAIC_BIST_COLLISION_START ( 11U )
#define REG_ISP_FE_FAULTS_STS_DEMOSAIC_BIST_COLLISION_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_DEMOSAIC_CFG_CHK demosaic: status of demosaic config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_DEMOSAIC_CFG_CHK_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_DEMOSAIC_CFG_CHK_START ( 12U )
#define REG_ISP_FE_FAULTS_STS_DEMOSAIC_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_PF_CORRECTION_CFG_CHK pf correction: status of pf correction config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_PF_CORRECTION_CFG_CHK_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_PF_CORRECTION_CFG_CHK_START ( 13U )
#define REG_ISP_FE_FAULTS_STS_PF_CORRECTION_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_COLOR_MATRIX_CFG_CHK color matrix: status of color matrix config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_COLOR_MATRIX_CFG_CHK_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_COLOR_MATRIX_CFG_CHK_START ( 14U )
#define REG_ISP_FE_FAULTS_STS_COLOR_MATRIX_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_CROP_CFG_CHK crop: status of crop config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_CROP_CFG_CHK_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_CROP_CFG_CHK_START ( 15U )
#define REG_ISP_FE_FAULTS_STS_CROP_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_CROP_FAULT_O frame check isp crop: status of frame check isp crop fault o.
 */
#define REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_CROP_FAULT_O_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_CROP_FAULT_O_START ( 16U )
#define REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_CROP_FAULT_O_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_CNR_BIST_CRC_MISMATCH cnr: status of cnr crc data bist o fault crc mismatch.
 */
#define REG_ISP_FE_FAULTS_STS_CNR_BIST_CRC_MISMATCH_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_CNR_BIST_CRC_MISMATCH_START ( 17U )
#define REG_ISP_FE_FAULTS_STS_CNR_BIST_CRC_MISMATCH_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_CNR_BIST_TIMEOUT cnr: status of cnr bist sequencer error test timeout.
 */
#define REG_ISP_FE_FAULTS_STS_CNR_BIST_TIMEOUT_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_CNR_BIST_TIMEOUT_START ( 20U )
#define REG_ISP_FE_FAULTS_STS_CNR_BIST_TIMEOUT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_CNR_BIST_COLLISION cnr: status of cnr bist sequencer error test collision.
 */
#define REG_ISP_FE_FAULTS_STS_CNR_BIST_COLLISION_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_CNR_BIST_COLLISION_START ( 21U )
#define REG_ISP_FE_FAULTS_STS_CNR_BIST_COLLISION_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_CNR_CFG_CHK cnr: status of cnr config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_CNR_CFG_CHK_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_CNR_CFG_CHK_START ( 22U )
#define REG_ISP_FE_FAULTS_STS_CNR_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_OUT_FORMAT_BIST_CRC_MISMATCH out format: status of out format crc data bist o fault crc
 * mismatch.
 */
#define REG_ISP_FE_FAULTS_STS_OUT_FORMAT_BIST_CRC_MISMATCH_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_OUT_FORMAT_BIST_CRC_MISMATCH_START ( 23U )
#define REG_ISP_FE_FAULTS_STS_OUT_FORMAT_BIST_CRC_MISMATCH_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_OUT_FORMAT_BIST_TIMEOUT out format: status of out format bist sequencer error test timeout.
 */
#define REG_ISP_FE_FAULTS_STS_OUT_FORMAT_BIST_TIMEOUT_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_OUT_FORMAT_BIST_TIMEOUT_START ( 24U )
#define REG_ISP_FE_FAULTS_STS_OUT_FORMAT_BIST_TIMEOUT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_OUT_FORMAT_BIST_COLLISION out format: status of out format bist sequencer error test collision.
 */
#define REG_ISP_FE_FAULTS_STS_OUT_FORMAT_BIST_COLLISION_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_OUT_FORMAT_BIST_COLLISION_START ( 25U )
#define REG_ISP_FE_FAULTS_STS_OUT_FORMAT_BIST_COLLISION_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_OUT_FORMAT_CFG_CHK out format: status of out format config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_OUT_FORMAT_CFG_CHK_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STS_OUT_FORMAT_CFG_CHK_START ( 26U )
#define REG_ISP_FE_FAULTS_STS_OUT_FORMAT_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_OUT_2_FAULT_O frame check isp out 2: status of frame check isp out 2 fault
 * o.
 */
#define REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_OUT_2_FAULT_O_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_OUT_2_FAULT_O_START ( 27U )
#define REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_OUT_2_FAULT_O_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_OUT_3_FAULT_O frame check isp out 3: status of frame check isp out 3 fault
 * o.
 */
#define REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_OUT_3_FAULT_O_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_OUT_3_FAULT_O_START ( 28U )
#define REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_OUT_3_FAULT_O_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_OUT_1_FAULT_O frame check isp out 1: status of frame check isp out 1 fault
 * o.
 */
#define REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_OUT_1_FAULT_O_OFFSET ( 0x01c70U )
#define REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_OUT_1_FAULT_O_START ( 29U )
#define REG_ISP_FE_FAULTS_STATUS_FRAME_CHECK_ISP_OUT_1_FAULT_O_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_CRC_CHECK_1_FAULT_CRC_MISMATCH crc check 1: status of crc check 1 fault crc mismatch.
 */
#define REG_ISP_FE_FAULTS_STS_CRC_CHECK_1_FAULT_CRC_MISMATCH_OFFSET ( 0x01c74U )
#define REG_ISP_FE_FAULTS_STS_CRC_CHECK_1_FAULT_CRC_MISMATCH_START ( 8U )
#define REG_ISP_FE_FAULTS_STS_CRC_CHECK_1_FAULT_CRC_MISMATCH_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_CRC_CHECK_2_FAULT_CRC_MISMATCH crc check 2: status of crc check 2 fault crc mismatch.
 */
#define REG_ISP_FE_FAULTS_STS_CRC_CHECK_2_FAULT_CRC_MISMATCH_OFFSET ( 0x01c74U )
#define REG_ISP_FE_FAULTS_STS_CRC_CHECK_2_FAULT_CRC_MISMATCH_START ( 9U )
#define REG_ISP_FE_FAULTS_STS_CRC_CHECK_2_FAULT_CRC_MISMATCH_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_CRC_CHECK_3_FAULT_CRC_MISMATCH crc check 3: status of crc check 3 fault crc mismatch.
 */
#define REG_ISP_FE_FAULTS_STS_CRC_CHECK_3_FAULT_CRC_MISMATCH_OFFSET ( 0x01c74U )
#define REG_ISP_FE_FAULTS_STS_CRC_CHECK_3_FAULT_CRC_MISMATCH_START ( 10U )
#define REG_ISP_FE_FAULTS_STS_CRC_CHECK_3_FAULT_CRC_MISMATCH_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_CRC_CHECK_A1_FAULT_CRC_MISMATCH crc check a1: status of crc check a1 fault crc mismatch.
 */
#define REG_ISP_FE_FAULTS_STS_CRC_CHECK_A1_FAULT_CRC_MISMATCH_OFFSET ( 0x01c74U )
#define REG_ISP_FE_FAULTS_STS_CRC_CHECK_A1_FAULT_CRC_MISMATCH_START ( 11U )
#define REG_ISP_FE_FAULTS_STS_CRC_CHECK_A1_FAULT_CRC_MISMATCH_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_CRC_CHECK_A2_FAULT_CRC_MISMATCH crc check a2: status of crc check a2 fault crc mismatch.
 */
#define REG_ISP_FE_FAULTS_STS_CRC_CHECK_A2_FAULT_CRC_MISMATCH_OFFSET ( 0x01c74U )
#define REG_ISP_FE_FAULTS_STS_CRC_CHECK_A2_FAULT_CRC_MISMATCH_START ( 12U )
#define REG_ISP_FE_FAULTS_STS_CRC_CHECK_A2_FAULT_CRC_MISMATCH_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_CRC_CHECK_A3_FAULT_CRC_MISMATCH crc check a3: status of crc check a3 fault crc mismatch.
 */
#define REG_ISP_FE_FAULTS_STS_CRC_CHECK_A3_FAULT_CRC_MISMATCH_OFFSET ( 0x01c74U )
#define REG_ISP_FE_FAULTS_STS_CRC_CHECK_A3_FAULT_CRC_MISMATCH_START ( 13U )
#define REG_ISP_FE_FAULTS_STS_CRC_CHECK_A3_FAULT_CRC_MISMATCH_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_CROP_RCCB_CFG_CHK crop rccb: status of crop rccb config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_CROP_RCCB_CFG_CHK_OFFSET ( 0x01c74U )
#define REG_ISP_FE_FAULTS_STS_CROP_RCCB_CFG_CHK_START ( 14U )
#define REG_ISP_FE_FAULTS_STS_CROP_RCCB_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_CROP_PC_FS_CFG_CHK crop pc fs: status of crop pc fs config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_CROP_PC_FS_CFG_CHK_OFFSET ( 0x01c74U )
#define REG_ISP_FE_FAULTS_STS_CROP_PC_FS_CFG_CHK_START ( 28U )
#define REG_ISP_FE_FAULTS_STS_CROP_PC_FS_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_CROP_PC_DP_CFG_CHK crop pc dp: status of crop pc dp config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_CROP_PC_DP_CFG_CHK_OFFSET ( 0x01c74U )
#define REG_ISP_FE_FAULTS_STS_CROP_PC_DP_CFG_CHK_START ( 29U )
#define REG_ISP_FE_FAULTS_STS_CROP_PC_DP_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_METERING_AEXP_CFG_CHK metering aexp: status of metering aexp config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_METERING_AEXP_CFG_CHK_OFFSET ( 0x01c74U )
#define REG_ISP_FE_FAULTS_STS_METERING_AEXP_CFG_CHK_START ( 30U )
#define REG_ISP_FE_FAULTS_STS_METERING_AEXP_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_METERING_AWB_CFG_CHK metering awb: status of metering awb config checker config error.
 */
#define REG_ISP_FE_FAULTS_STS_METERING_AWB_CFG_CHK_OFFSET ( 0x01c74U )
#define REG_ISP_FE_FAULTS_STS_METERING_AWB_CFG_CHK_START ( 31U )
#define REG_ISP_FE_FAULTS_STS_METERING_AWB_CFG_CHK_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_LINE_REPEAT_DETECTOR_WARN raw frontend line repeat detector: status of raw
 * frontend line repeat detector repeating line warning.
 */
#define REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_LINE_REPEAT_DETECTOR_WARN_OFFSET ( 0x01c78U )
#define REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_LINE_REPEAT_DETECTOR_WARN_START ( 0U )
#define REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_LINE_REPEAT_DETECTOR_WARN_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_LINE_REPEAT_DETECTOR_ERROR raw frontend line repeat detector: status of raw
 * frontend line repeat detector repeating line error.
 */
#define REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_LINE_REPEAT_DETECTOR_ERROR_OFFSET ( 0x01c78U )
#define REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_LINE_REPEAT_DETECTOR_ERROR_START ( 1U )
#define REG_ISP_FE_FAULTS_STS_RAW_FRONTEND_LINE_REPEAT_DETECTOR_ERROR_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_WIDTH_BELOW_LIMIT frame check isp: status of frame check isp error active width
 * below limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_WIDTH_BELOW_LIMIT_OFFSET ( 0x01c7cU )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_WIDTH_BELOW_LIMIT_START ( 25U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_WIDTH_BELOW_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_WIDTH_ABOVE_LIMIT frame check isp: status of frame check isp error active width
 * above limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_WIDTH_ABOVE_LIMIT_OFFSET ( 0x01c7cU )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_WIDTH_ABOVE_LIMIT_START ( 26U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_WIDTH_ABOVE_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_HEIGHT_BELOW_LIMIT frame check isp: status of frame check isp error active
 * height below limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_HEIGHT_BELOW_LIMIT_OFFSET ( 0x01c7cU )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_HEIGHT_BELOW_LIMIT_START ( 27U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_HEIGHT_BELOW_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_HEIGHT_ABOVE_LIMIT frame check isp: status of frame check isp error active
 * height above limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_HEIGHT_ABOVE_LIMIT_OFFSET ( 0x01c7cU )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_HEIGHT_ABOVE_LIMIT_START ( 28U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_HEIGHT_ABOVE_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_HBLANK_BELOW_LIMIT frame check isp: status of frame check isp error horizontal
 * blank below limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_HBLANK_BELOW_LIMIT_OFFSET ( 0x01c7cU )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_HBLANK_BELOW_LIMIT_START ( 29U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_HBLANK_BELOW_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_HBLANK_ABOVE_LIMIT frame check isp: status of frame check isp error horizontal
 * blank above limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_HBLANK_ABOVE_LIMIT_OFFSET ( 0x01c7cU )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_HBLANK_ABOVE_LIMIT_START ( 30U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_HBLANK_ABOVE_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_VBLANK_BELOW_LIMIT frame check isp: status of frame check isp error vertical
 * blank below limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_VBLANK_BELOW_LIMIT_OFFSET ( 0x01c7cU )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_VBLANK_BELOW_LIMIT_START ( 31U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_VBLANK_BELOW_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_VBLANK_ABOVE_LIMIT frame check isp: status of frame check isp error vertical
 * blank above limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_VBLANK_ABOVE_LIMIT_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_VBLANK_ABOVE_LIMIT_START ( 0U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_VBLANK_ABOVE_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_MANUAL_TRIGGER frame check isp: status of frame check isp error manual trigger.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_MANUAL_TRIGGER_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_MANUAL_TRIGGER_START ( 3U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_MANUAL_TRIGGER_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_WIDTH_BELOW_LIMIT frame check isp crop: status of frame check isp crop
 * error active width below limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_WIDTH_BELOW_LIMIT_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_WIDTH_BELOW_LIMIT_START ( 5U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_WIDTH_BELOW_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_WIDTH_ABOVE_LIMIT frame check isp crop: status of frame check isp crop
 * error active width above limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_WIDTH_ABOVE_LIMIT_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_WIDTH_ABOVE_LIMIT_START ( 6U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_WIDTH_ABOVE_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_HEIGHT_BELOW_LIMIT frame check isp crop: status of frame check isp crop
 * error active height below limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_HEIGHT_BELOW_LIMIT_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_HEIGHT_BELOW_LIMIT_START ( 7U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_HEIGHT_BELOW_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_HEIGHT_ABOVE_LIMIT frame check isp crop: status of frame check isp crop
 * error active height above limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_HEIGHT_ABOVE_LIMIT_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_HEIGHT_ABOVE_LIMIT_START ( 8U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_HEIGHT_ABOVE_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_HBLANK_BELOW_LIMIT frame check isp crop: status of frame check isp crop
 * error horizontal blank below limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_HBLANK_BELOW_LIMIT_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_HBLANK_BELOW_LIMIT_START ( 9U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_HBLANK_BELOW_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_HBLANK_ABOVE_LIMIT frame check isp crop: status of frame check isp crop
 * error horizontal blank above limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_HBLANK_ABOVE_LIMIT_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_HBLANK_ABOVE_LIMIT_START ( 10U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_HBLANK_ABOVE_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_VBLANK_BELOW_LIMIT frame check isp crop: status of frame check isp crop
 * error vertical blank below limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_VBLANK_BELOW_LIMIT_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_VBLANK_BELOW_LIMIT_START ( 11U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_VBLANK_BELOW_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_VBLANK_ABOVE_LIMIT frame check isp crop: status of frame check isp crop
 * error vertical blank above limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_VBLANK_ABOVE_LIMIT_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_VBLANK_ABOVE_LIMIT_START ( 12U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_VBLANK_ABOVE_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_MANUAL_TRIGGER frame check isp crop: status of frame check isp crop error
 * manual trigger.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_MANUAL_TRIGGER_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_MANUAL_TRIGGER_START ( 15U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_CROP_MANUAL_TRIGGER_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_WIDTH_BELOW_LIMIT frame check isp out 2: status of frame check isp out 2
 * error active width below limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_WIDTH_BELOW_LIMIT_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_WIDTH_BELOW_LIMIT_START ( 17U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_WIDTH_BELOW_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_WIDTH_ABOVE_LIMIT frame check isp out 2: status of frame check isp out 2
 * error active width above limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_WIDTH_ABOVE_LIMIT_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_WIDTH_ABOVE_LIMIT_START ( 18U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_WIDTH_ABOVE_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_HEIGHT_BELOW_LIMIT frame check isp out 2: status of frame check isp out 2
 * error active height below limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_HEIGHT_BELOW_LIMIT_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_HEIGHT_BELOW_LIMIT_START ( 19U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_HEIGHT_BELOW_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_HEIGHT_ABOVE_LIMIT frame check isp out 2: status of frame check isp out 2
 * error active height above limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_HEIGHT_ABOVE_LIMIT_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_HEIGHT_ABOVE_LIMIT_START ( 20U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_HEIGHT_ABOVE_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_HBLANK_BELOW_LIMIT frame check isp out 2: status of frame check isp out 2
 * error horizontal blank below limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_HBLANK_BELOW_LIMIT_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_HBLANK_BELOW_LIMIT_START ( 21U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_HBLANK_BELOW_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_HBLANK_ABOVE_LIMIT frame check isp out 2: status of frame check isp out 2
 * error horizontal blank above limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_HBLANK_ABOVE_LIMIT_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_HBLANK_ABOVE_LIMIT_START ( 22U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_HBLANK_ABOVE_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_VBLANK_BELOW_LIMIT frame check isp out 2: status of frame check isp out 2
 * error vertical blank below limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_VBLANK_BELOW_LIMIT_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_VBLANK_BELOW_LIMIT_START ( 23U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_VBLANK_BELOW_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_VBLANK_ABOVE_LIMIT frame check isp out 2: status of frame check isp out 2
 * error vertical blank above limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_VBLANK_ABOVE_LIMIT_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_VBLANK_ABOVE_LIMIT_START ( 24U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_VBLANK_ABOVE_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_MANUAL_TRIGGER frame check isp out 2: status of frame check isp out 2
 * error manual trigger.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_MANUAL_TRIGGER_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_MANUAL_TRIGGER_START ( 27U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT2_MANUAL_TRIGGER_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_WIDTH_BELOW_LIMIT frame check isp out 3: status of frame check isp out 3
 * error active width below limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_WIDTH_BELOW_LIMIT_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_WIDTH_BELOW_LIMIT_START ( 29U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_WIDTH_BELOW_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_WIDTH_ABOVE_LIMIT frame check isp out 3: status of frame check isp out 3
 * error active width above limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_WIDTH_ABOVE_LIMIT_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_WIDTH_ABOVE_LIMIT_START ( 30U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_WIDTH_ABOVE_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_HEIGHT_BELOW_LIMIT frame check isp out 3: status of frame check isp out 3
 * error active height below limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_HEIGHT_BELOW_LIMIT_OFFSET ( 0x01c80U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_HEIGHT_BELOW_LIMIT_START ( 31U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_HEIGHT_BELOW_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_HEIGHT_ABOVE_LIMIT frame check isp out 3: status of frame check isp out 3
 * error active height above limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_HEIGHT_ABOVE_LIMIT_OFFSET ( 0x01c84U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_HEIGHT_ABOVE_LIMIT_START ( 0U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_HEIGHT_ABOVE_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_HBLANK_BELOW_LIMIT frame check isp out 3: status of frame check isp out 3
 * error horizontal blank below limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_HBLANK_BELOW_LIMIT_OFFSET ( 0x01c84U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_HBLANK_BELOW_LIMIT_START ( 1U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_HBLANK_BELOW_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_HBLANK_ABOVE_LIMIT frame check isp out 3: status of frame check isp out 3
 * error horizontal blank above limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_HBLANK_ABOVE_LIMIT_OFFSET ( 0x01c84U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_HBLANK_ABOVE_LIMIT_START ( 2U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_HBLANK_ABOVE_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_VBLANK_BELOW_LIMIT frame check isp out 3: status of frame check isp out 3
 * error vertical blank below limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_VBLANK_BELOW_LIMIT_OFFSET ( 0x01c84U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_VBLANK_BELOW_LIMIT_START ( 3U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_VBLANK_BELOW_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_VBLANK_ABOVE_LIMIT frame check isp out 3: status of frame check isp out 3
 * error vertical blank above limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_VBLANK_ABOVE_LIMIT_OFFSET ( 0x01c84U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_VBLANK_ABOVE_LIMIT_START ( 4U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_VBLANK_ABOVE_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_MANUAL_TRIGGER frame check isp out 3: status of frame check isp out 3
 * error manual trigger.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_MANUAL_TRIGGER_OFFSET ( 0x01c84U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_MANUAL_TRIGGER_START ( 7U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT3_MANUAL_TRIGGER_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_WIDTH_BELOW_LIMIT frame check isp out 1: status of frame check isp out 1
 * error active width below limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_WIDTH_BELOW_LIMIT_OFFSET ( 0x01c84U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_WIDTH_BELOW_LIMIT_START ( 9U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_WIDTH_BELOW_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_WIDTH_ABOVE_LIMIT frame check isp out 1: status of frame check isp out 1
 * error active width above limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_WIDTH_ABOVE_LIMIT_OFFSET ( 0x01c84U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_WIDTH_ABOVE_LIMIT_START ( 10U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_WIDTH_ABOVE_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_HEIGHT_BELOW_LIMIT frame check isp out 1: status of frame check isp out 1
 * error active height below limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_HEIGHT_BELOW_LIMIT_OFFSET ( 0x01c84U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_HEIGHT_BELOW_LIMIT_START ( 11U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_HEIGHT_BELOW_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_HEIGHT_ABOVE_LIMIT frame check isp out 1: status of frame check isp out 1
 * error active height above limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_HEIGHT_ABOVE_LIMIT_OFFSET ( 0x01c84U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_HEIGHT_ABOVE_LIMIT_START ( 12U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_HEIGHT_ABOVE_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_HBLANK_BELOW_LIMIT frame check isp out 1: status of frame check isp out 1
 * error horizontal blank below limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_HBLANK_BELOW_LIMIT_OFFSET ( 0x01c84U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_HBLANK_BELOW_LIMIT_START ( 13U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_HBLANK_BELOW_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_HBLANK_ABOVE_LIMIT frame check isp out 1: status of frame check isp out 1
 * error horizontal blank above limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_HBLANK_ABOVE_LIMIT_OFFSET ( 0x01c84U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_HBLANK_ABOVE_LIMIT_START ( 14U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_HBLANK_ABOVE_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_VBLANK_BELOW_LIMIT frame check isp out 1: status of frame check isp out 1
 * error vertical blank below limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_VBLANK_BELOW_LIMIT_OFFSET ( 0x01c84U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_VBLANK_BELOW_LIMIT_START ( 15U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_VBLANK_BELOW_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_VBLANK_ABOVE_LIMIT frame check isp out 1: status of frame check isp out 1
 * error vertical blank above limit.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_VBLANK_ABOVE_LIMIT_OFFSET ( 0x01c84U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_VBLANK_ABOVE_LIMIT_START ( 16U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_VBLANK_ABOVE_LIMIT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_MANUAL_TRIGGER frame check isp out 1: status of frame check isp out 1
 * error manual trigger.
 */
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_MANUAL_TRIGGER_OFFSET ( 0x01c84U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_MANUAL_TRIGGER_START ( 19U )
#define REG_ISP_FE_FAULTS_STS_FRAME_CHECK_ISP_OUT1_MANUAL_TRIGGER_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_IC_PCLK_TOP_CDMA_FAULT_S_ADDRESS_RANGE ic: status of ic sconfig pclk top cdma fault s address
 * range.
 */
#define REG_ISP_FE_FAULTS_STS_IC_PCLK_TOP_CDMA_FAULT_S_ADDRESS_RANGE_OFFSET ( 0x01c84U )
#define REG_ISP_FE_FAULTS_STS_IC_PCLK_TOP_CDMA_FAULT_S_ADDRESS_RANGE_START ( 21U )
#define REG_ISP_FE_FAULTS_STS_IC_PCLK_TOP_CDMA_FAULT_S_ADDRESS_RANGE_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_IC_VCLK2_TOP_FAULT_S_ADDRESS_RANGE ic: status of ic sconfig vclk2 top fault s address range.
 */
#define REG_ISP_FE_FAULTS_STS_IC_VCLK2_TOP_FAULT_S_ADDRESS_RANGE_OFFSET ( 0x01c84U )
#define REG_ISP_FE_FAULTS_STS_IC_VCLK2_TOP_FAULT_S_ADDRESS_RANGE_START ( 23U )
#define REG_ISP_FE_FAULTS_STS_IC_VCLK2_TOP_FAULT_S_ADDRESS_RANGE_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_IC_VCLK_TOP_FAULT_S_ADDRESS_RANGE ic: status of ic sconfig vclk top fault s address range.
 */
#define REG_ISP_FE_FAULTS_STS_IC_VCLK_TOP_FAULT_S_ADDRESS_RANGE_OFFSET ( 0x01c84U )
#define REG_ISP_FE_FAULTS_STS_IC_VCLK_TOP_FAULT_S_ADDRESS_RANGE_START ( 25U )
#define REG_ISP_FE_FAULTS_STS_IC_VCLK_TOP_FAULT_S_ADDRESS_RANGE_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_IC_METERING_ARB_ACCESS_OUT_OF_RANGE_0 ic: status of ic serror metering arb access out of range
 * (bit 0).
 */
#define REG_ISP_FE_FAULTS_STS_IC_METERING_ARB_ACCESS_OUT_OF_RANGE_0_OFFSET ( 0x01c84U )
#define REG_ISP_FE_FAULTS_STS_IC_METERING_ARB_ACCESS_OUT_OF_RANGE_0_START ( 31U )
#define REG_ISP_FE_FAULTS_STS_IC_METERING_ARB_ACCESS_OUT_OF_RANGE_0_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_IC_METERING_ARB_ACCESS_OUT_OF_RANGE_1 ic: status of ic serror metering arb access out of range
 * (bit 1).
 */
#define REG_ISP_FE_FAULTS_STS_IC_METERING_ARB_ACCESS_OUT_OF_RANGE_1_OFFSET ( 0x01c88U )
#define REG_ISP_FE_FAULTS_STS_IC_METERING_ARB_ACCESS_OUT_OF_RANGE_1_START ( 0U )
#define REG_ISP_FE_FAULTS_STS_IC_METERING_ARB_ACCESS_OUT_OF_RANGE_1_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_PF_CORRECTION_BIST_CRC_MISMATCH pf correction: status of pf correction crc data bist o fault
 * crc mismatch.
 */
#define REG_ISP_FE_FAULTS_STS_PF_CORRECTION_BIST_CRC_MISMATCH_OFFSET ( 0x01c88U )
#define REG_ISP_FE_FAULTS_STS_PF_CORRECTION_BIST_CRC_MISMATCH_START ( 7U )
#define REG_ISP_FE_FAULTS_STS_PF_CORRECTION_BIST_CRC_MISMATCH_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_PF_CORRECTION_BIST_TIMEOUT pf correction: status of pf correction bist sequencer error test
 * timeout.
 */
#define REG_ISP_FE_FAULTS_STS_PF_CORRECTION_BIST_TIMEOUT_OFFSET ( 0x01c88U )
#define REG_ISP_FE_FAULTS_STS_PF_CORRECTION_BIST_TIMEOUT_START ( 8U )
#define REG_ISP_FE_FAULTS_STS_PF_CORRECTION_BIST_TIMEOUT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FE_FAULTS_STS_PF_CORRECTION_BIST_COLLISION pf correction: status of pf correction bist sequencer error test
 * collision.
 */
#define REG_ISP_FE_FAULTS_STS_PF_CORRECTION_BIST_COLLISION_OFFSET ( 0x01c88U )
#define REG_ISP_FE_FAULTS_STS_PF_CORRECTION_BIST_COLLISION_START ( 9U )
#define REG_ISP_FE_FAULTS_STS_PF_CORRECTION_BIST_COLLISION_EXTRA_BITS ( 0U )

/**
 * REG_ISP_TOP_ACTIVE_WIDTH active video width in pixels
 */
#define REG_ISP_TOP_ACTIVE_WIDTH_OFFSET ( 0x0e010U )
#define REG_ISP_TOP_ACTIVE_WIDTH_START ( 0U )
#define REG_ISP_TOP_ACTIVE_WIDTH_EXTRA_BITS ( 15U )

/**
 * REG_ISP_TOP_ACTIVE_HEIGHT active video height in lines
 */
#define REG_ISP_TOP_ACTIVE_HEIGHT_OFFSET ( 0x0e014U )
#define REG_ISP_TOP_ACTIVE_HEIGHT_START ( 0U )
#define REG_ISP_TOP_ACTIVE_HEIGHT_EXTRA_BITS ( 15U )

/**
 * REG_ISP_PIPELINE_CHANNEL1_SELECT enables you to select the source for channel 1 through vtpg and raw fe.
 */
#define REG_ISP_PIPELINE_CHANNEL1_SELECT_OFFSET ( 0x0e020U )
#define REG_ISP_PIPELINE_CHANNEL1_SELECT_START ( 0U )
#define REG_ISP_PIPELINE_CHANNEL1_SELECT_EXTRA_BITS ( 1U )
/* 0 : input channel 1 */
/* 1 : input channel 2 */
/* 2 : input channel 3 */
/* 3 : input channel 4 */


/**
 * REG_ISP_PIPELINE_CHANNEL2_SELECT enables you to select the source for channel 2 through vtpg and raw fe.
 */
#define REG_ISP_PIPELINE_CHANNEL2_SELECT_OFFSET ( 0x0e020U )
#define REG_ISP_PIPELINE_CHANNEL2_SELECT_START ( 2U )
#define REG_ISP_PIPELINE_CHANNEL2_SELECT_EXTRA_BITS ( 1U )
/* 0 : input channel 1 */
/* 1 : input channel 2 */
/* 2 : input channel 3 */
/* 3 : input channel 4 */


/**
 * REG_ISP_PIPELINE_CHANNEL3_SELECT enables you to select the source for channel 3 through vtpg and raw fe.
 */
#define REG_ISP_PIPELINE_CHANNEL3_SELECT_OFFSET ( 0x0e020U )
#define REG_ISP_PIPELINE_CHANNEL3_SELECT_START ( 4U )
#define REG_ISP_PIPELINE_CHANNEL3_SELECT_EXTRA_BITS ( 1U )
/* 0 : input channel 1 */
/* 1 : input channel 2 */
/* 2 : input channel 3 */
/* 3 : input channel 4 */


/**
 * REG_ISP_PIPELINE_CHANNEL4_SELECT enables you to select the source for channel 4 through vtpg and raw fe.
 */
#define REG_ISP_PIPELINE_CHANNEL4_SELECT_OFFSET ( 0x0e020U )
#define REG_ISP_PIPELINE_CHANNEL4_SELECT_START ( 6U )
#define REG_ISP_PIPELINE_CHANNEL4_SELECT_EXTRA_BITS ( 1U )
/* 0 : input channel 1 */
/* 1 : input channel 2 */
/* 2 : input channel 3 */
/* 3 : input channel 4 */


/**
 * REG_ISP_PIPELINE_CONFIG_BUFFER_MODE enables you to select the isp configuration double-buffering mode
 */
#define REG_ISP_PIPELINE_CONFIG_BUFFER_MODE_OFFSET ( 0x0e030U )
#define REG_ISP_PIPELINE_CONFIG_BUFFER_MODE_START ( 0U )
#define REG_ISP_PIPELINE_CONFIG_BUFFER_MODE_EXTRA_BITS ( 1U )
/* 0 : disabled (config updates immediately) */
/* 1 : blocked (config never updates) */
/* 2 : local (module config updates during local vertical blanking) */
/* 3 : global (all module config updated during isp vertical blanking) */


/**
 * REG_ISP_PIPELINE_BYPASS_INPUT_FORMATTER bypass the input formatter module.
 */
#define REG_ISP_PIPELINE_BYPASS_INPUT_FORMATTER_OFFSET ( 0x0e040U )
#define REG_ISP_PIPELINE_BYPASS_INPUT_FORMATTER_START ( 2U )
#define REG_ISP_PIPELINE_BYPASS_INPUT_FORMATTER_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_CHANNEL_SWITCH bypass the channel switch module
 */
#define REG_ISP_PIPELINE_BYPASS_CHANNEL_SWITCH_OFFSET ( 0x0e040U )
#define REG_ISP_PIPELINE_BYPASS_CHANNEL_SWITCH_START ( 3U )
#define REG_ISP_PIPELINE_BYPASS_CHANNEL_SWITCH_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_VIDEO_TEST_GEN bypass the video test generator
 */
#define REG_ISP_PIPELINE_BYPASS_VIDEO_TEST_GEN_OFFSET ( 0x0e040U )
#define REG_ISP_PIPELINE_BYPASS_VIDEO_TEST_GEN_START ( 4U )
#define REG_ISP_PIPELINE_BYPASS_VIDEO_TEST_GEN_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_SCALER_RAW bypass the raw scaler
 */
#define REG_ISP_PIPELINE_BYPASS_SCALER_RAW_OFFSET ( 0x0e040U )
#define REG_ISP_PIPELINE_BYPASS_SCALER_RAW_START ( 23U )
#define REG_ISP_PIPELINE_BYPASS_SCALER_RAW_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_RAW_FRONTEND bypass the raw frontend (green equalization and dynamic defect pixel)
 */
#define REG_ISP_PIPELINE_BYPASS_RAW_FRONTEND_OFFSET ( 0x0e040U )
#define REG_ISP_PIPELINE_BYPASS_RAW_FRONTEND_START ( 5U )
#define REG_ISP_PIPELINE_BYPASS_RAW_FRONTEND_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_DEFECT_PIXEL bypass the static defect pixel
 */
#define REG_ISP_PIPELINE_BYPASS_DEFECT_PIXEL_OFFSET ( 0x0e040U )
#define REG_ISP_PIPELINE_BYPASS_DEFECT_PIXEL_START ( 6U )
#define REG_ISP_PIPELINE_BYPASS_DEFECT_PIXEL_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_FRAME_STITCH bypass the frame stitching logic
 */
#define REG_ISP_PIPELINE_BYPASS_FRAME_STITCH_OFFSET ( 0x0e040U )
#define REG_ISP_PIPELINE_BYPASS_FRAME_STITCH_START ( 7U )
#define REG_ISP_PIPELINE_BYPASS_FRAME_STITCH_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_GAMMA_FE bypass the front end gamma luts
 */
#define REG_ISP_PIPELINE_BYPASS_GAMMA_FE_OFFSET ( 0x0e040U )
#define REG_ISP_PIPELINE_BYPASS_GAMMA_FE_START ( 8U )
#define REG_ISP_PIPELINE_BYPASS_GAMMA_FE_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_GAMMA_FE_SQ bypass the front end gamma block
 */
#define REG_ISP_PIPELINE_BYPASS_GAMMA_FE_SQ_OFFSET ( 0x0e040U )
#define REG_ISP_PIPELINE_BYPASS_GAMMA_FE_SQ_START ( 9U )
#define REG_ISP_PIPELINE_BYPASS_GAMMA_FE_SQ_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_SINTER bypass the sinter module
 */
#define REG_ISP_PIPELINE_BYPASS_SINTER_OFFSET ( 0x0e040U )
#define REG_ISP_PIPELINE_BYPASS_SINTER_START ( 12U )
#define REG_ISP_PIPELINE_BYPASS_SINTER_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_GAMMA_BE bypass the back end end gamma luts
 */
#define REG_ISP_PIPELINE_BYPASS_GAMMA_BE_OFFSET ( 0x0e040U )
#define REG_ISP_PIPELINE_BYPASS_GAMMA_BE_START ( 13U )
#define REG_ISP_PIPELINE_BYPASS_GAMMA_BE_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_GAMMA_BE_SQ bypass the back end gamma block
 */
#define REG_ISP_PIPELINE_BYPASS_GAMMA_BE_SQ_OFFSET ( 0x0e040U )
#define REG_ISP_PIPELINE_BYPASS_GAMMA_BE_SQ_START ( 14U )
#define REG_ISP_PIPELINE_BYPASS_GAMMA_BE_SQ_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_WHITE_BALANCE bypass the static white balance
 */
#define REG_ISP_PIPELINE_BYPASS_WHITE_BALANCE_OFFSET ( 0x0e040U )
#define REG_ISP_PIPELINE_BYPASS_WHITE_BALANCE_START ( 15U )
#define REG_ISP_PIPELINE_BYPASS_WHITE_BALANCE_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_RADIAL_SHADING bypass the radial shading
 */
#define REG_ISP_PIPELINE_BYPASS_RADIAL_SHADING_OFFSET ( 0x0e040U )
#define REG_ISP_PIPELINE_BYPASS_RADIAL_SHADING_START ( 16U )
#define REG_ISP_PIPELINE_BYPASS_RADIAL_SHADING_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_MESH_SHADING bypass the mesh shading
 */
#define REG_ISP_PIPELINE_BYPASS_MESH_SHADING_OFFSET ( 0x0e040U )
#define REG_ISP_PIPELINE_BYPASS_MESH_SHADING_START ( 17U )
#define REG_ISP_PIPELINE_BYPASS_MESH_SHADING_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_IRIDIX bypass the iridix module
 */
#define REG_ISP_PIPELINE_BYPASS_IRIDIX_OFFSET ( 0x0e040U )
#define REG_ISP_PIPELINE_BYPASS_IRIDIX_START ( 18U )
#define REG_ISP_PIPELINE_BYPASS_IRIDIX_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_DEMOSAIC bypass the demosaic module (output raw data)
 */
#define REG_ISP_PIPELINE_BYPASS_DEMOSAIC_OFFSET ( 0x0e040U )
#define REG_ISP_PIPELINE_BYPASS_DEMOSAIC_START ( 19U )
#define REG_ISP_PIPELINE_BYPASS_DEMOSAIC_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_PF_CORRECTION bypass the pf correction module
 */
#define REG_ISP_PIPELINE_BYPASS_PF_CORRECTION_OFFSET ( 0x0e044U )
#define REG_ISP_PIPELINE_BYPASS_PF_CORRECTION_START ( 0U )
#define REG_ISP_PIPELINE_BYPASS_PF_CORRECTION_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_SCALER_RGB bypass the rgb scaler
 */
#define REG_ISP_PIPELINE_BYPASS_SCALER_RGB_OFFSET ( 0x0e040U )
#define REG_ISP_PIPELINE_BYPASS_SCALER_RGB_START ( 25U )
#define REG_ISP_PIPELINE_BYPASS_SCALER_RGB_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_COLOR_MATRIX bypass the color matrix
 */
#define REG_ISP_PIPELINE_BYPASS_COLOR_MATRIX_OFFSET ( 0x0e044U )
#define REG_ISP_PIPELINE_BYPASS_COLOR_MATRIX_START ( 1U )
#define REG_ISP_PIPELINE_BYPASS_COLOR_MATRIX_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_CNR bypass the cnr
 */
#define REG_ISP_PIPELINE_BYPASS_CNR_OFFSET ( 0x0e040U )
#define REG_ISP_PIPELINE_BYPASS_CNR_START ( 26U )
#define REG_ISP_PIPELINE_BYPASS_CNR_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_OUT_FORMAT bypass the out format
 */
#define REG_ISP_PIPELINE_BYPASS_OUT_FORMAT_OFFSET ( 0x0e040U )
#define REG_ISP_PIPELINE_BYPASS_OUT_FORMAT_START ( 20U )
#define REG_ISP_PIPELINE_BYPASS_OUT_FORMAT_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_CROP bypass the cropping block
 */
#define REG_ISP_PIPELINE_BYPASS_CROP_OFFSET ( 0x0e040U )
#define REG_ISP_PIPELINE_BYPASS_CROP_START ( 24U )
#define REG_ISP_PIPELINE_BYPASS_CROP_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_CA_CORRECTION bypass the ca correction
 */
#define REG_ISP_PIPELINE_BYPASS_CA_CORRECTION_OFFSET ( 0x0e040U )
#define REG_ISP_PIPELINE_BYPASS_CA_CORRECTION_START ( 29U )
#define REG_ISP_PIPELINE_BYPASS_CA_CORRECTION_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_CROP_RCCB bypass the cropping block on raw data path
 */
#define REG_ISP_PIPELINE_BYPASS_CROP_RCCB_OFFSET ( 0x0e044U )
#define REG_ISP_PIPELINE_BYPASS_CROP_RCCB_START ( 4U )
#define REG_ISP_PIPELINE_BYPASS_CROP_RCCB_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_BYPASS_CROP_PC bypass the cropping block on pixel consistency data path
 */
#define REG_ISP_PIPELINE_BYPASS_CROP_PC_OFFSET ( 0x0e044U )
#define REG_ISP_PIPELINE_BYPASS_CROP_PC_START ( 5U )
#define REG_ISP_PIPELINE_BYPASS_CROP_PC_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PIPELINE_HISTOGRAM1_ISP_SWITCH allows you to select the location of the channel 1 histogram tap in isp
 */
#define REG_ISP_PIPELINE_HISTOGRAM1_ISP_SWITCH_OFFSET ( 0x0e050U )
#define REG_ISP_PIPELINE_HISTOGRAM1_ISP_SWITCH_START ( 0U )
#define REG_ISP_PIPELINE_HISTOGRAM1_ISP_SWITCH_EXTRA_BITS ( 1U )
/* 0 : after wdr gain, channel 1 */
/* 1 : linear combined data after frame stitch */
/* 2 : companded data after gamma_sqrt */
/* 3 : after mesh shading */


/**
 * REG_ISP_PIPELINE_HISTOGRAM2_ISP_SWITCH allows you to select the location of the channel 2 histogram tap in isp
 */
#define REG_ISP_PIPELINE_HISTOGRAM2_ISP_SWITCH_OFFSET ( 0x0e050U )
#define REG_ISP_PIPELINE_HISTOGRAM2_ISP_SWITCH_START ( 8U )
#define REG_ISP_PIPELINE_HISTOGRAM2_ISP_SWITCH_EXTRA_BITS ( 1U )
/* 0 : after wdr gain, channel 2 */
/* 1 : linear combined data after frame stitch */
/* 2 : companded data after gamma_sqrt */
/* 3 : after mesh shading */


/**
 * REG_ISP_PIPELINE_HISTOGRAM3_ISP_SWITCH allows you to select the location of the channel 3 histogram tap in isp
 */
#define REG_ISP_PIPELINE_HISTOGRAM3_ISP_SWITCH_OFFSET ( 0x0e050U )
#define REG_ISP_PIPELINE_HISTOGRAM3_ISP_SWITCH_START ( 16U )
#define REG_ISP_PIPELINE_HISTOGRAM3_ISP_SWITCH_EXTRA_BITS ( 1U )
/* 0 : after wdr gain, channel 3 */
/* 1 : linear combined data after frame stitch */
/* 2 : companded data after gamma_sqrt */
/* 3 : after mesh shading */


/**
 * REG_ISP_PIPELINE_HISTOGRAM4_ISP_SWITCH allows you to select the location of the channel 4 histogram tap in isp
 */
#define REG_ISP_PIPELINE_HISTOGRAM4_ISP_SWITCH_OFFSET ( 0x0e050U )
#define REG_ISP_PIPELINE_HISTOGRAM4_ISP_SWITCH_START ( 24U )
#define REG_ISP_PIPELINE_HISTOGRAM4_ISP_SWITCH_EXTRA_BITS ( 1U )
/* 0 : after wdr gain, channel 4 */
/* 1 : linear combined data after frame stitch */
/* 2 : companded data after gamma_sqrt */
/* 3 : after mesh shading */


/**
 * REG_ISP_PIPELINE_CONTEXT_NO context id of the frame.
 */
#define REG_ISP_PIPELINE_CONTEXT_NO_OFFSET ( 0x0e064U )
#define REG_ISP_PIPELINE_CONTEXT_NO_START ( 0U )
#define REG_ISP_PIPELINE_CONTEXT_NO_EXTRA_BITS ( 3U )

/**
 * REG_ISP_TEST_MODE_RAW_FRONTEND test mode selector for raw frontend
 */
#define REG_ISP_TEST_MODE_RAW_FRONTEND_OFFSET ( 0x0e070U )
#define REG_ISP_TEST_MODE_RAW_FRONTEND_START ( 0U )
#define REG_ISP_TEST_MODE_RAW_FRONTEND_EXTRA_BITS ( 7U )

/**
 * REG_ISP_TEST_MODE_FRAME_STITCH test mode selector for frame stitch
 */
#define REG_ISP_TEST_MODE_FRAME_STITCH_OFFSET ( 0x0e070U )
#define REG_ISP_TEST_MODE_FRAME_STITCH_START ( 8U )
#define REG_ISP_TEST_MODE_FRAME_STITCH_EXTRA_BITS ( 8U )

/**
 * REG_ISP_TEST_MODE_SINTER test mode selector for sinter
 */
#define REG_ISP_TEST_MODE_SINTER_OFFSET ( 0x0e070U )
#define REG_ISP_TEST_MODE_SINTER_START ( 24U )
#define REG_ISP_TEST_MODE_SINTER_EXTRA_BITS ( 7U )

/**
 * REG_ISP_TEST_MODE_SCALER_RAW test mode selector for raw scaler
 */
#define REG_ISP_TEST_MODE_SCALER_RAW_OFFSET ( 0x0e074U )
#define REG_ISP_TEST_MODE_SCALER_RAW_START ( 0U )
#define REG_ISP_TEST_MODE_SCALER_RAW_EXTRA_BITS ( 7U )

/**
 * REG_ISP_TEST_MODE_RADIAL_SHADING test mode selector for radial shading
 */
#define REG_ISP_TEST_MODE_RADIAL_SHADING_OFFSET ( 0x0e074U )
#define REG_ISP_TEST_MODE_RADIAL_SHADING_START ( 16U )
#define REG_ISP_TEST_MODE_RADIAL_SHADING_EXTRA_BITS ( 7U )

/**
 * REG_ISP_TEST_MODE_IRIDIX test mode selector for iridix
 */
#define REG_ISP_TEST_MODE_IRIDIX_OFFSET ( 0x0e074U )
#define REG_ISP_TEST_MODE_IRIDIX_START ( 24U )
#define REG_ISP_TEST_MODE_IRIDIX_EXTRA_BITS ( 7U )

/**
 * REG_ISP_TEST_MODE_DEMOSAIC test mode selector for demosaic
 */
#define REG_ISP_TEST_MODE_DEMOSAIC_OFFSET ( 0x0e078U )
#define REG_ISP_TEST_MODE_DEMOSAIC_START ( 0U )
#define REG_ISP_TEST_MODE_DEMOSAIC_EXTRA_BITS ( 7U )

/**
 * REG_ISP_TEST_MODE_OUT_FORMAT test mode selector for out formatter
 */
#define REG_ISP_TEST_MODE_OUT_FORMAT_OFFSET ( 0x0e078U )
#define REG_ISP_TEST_MODE_OUT_FORMAT_START ( 24U )
#define REG_ISP_TEST_MODE_OUT_FORMAT_EXTRA_BITS ( 7U )

/**
 * REG_ISP_TEST_MODE_SCALER_RGB test mode selector for rgb scaler
 */
#define REG_ISP_TEST_MODE_SCALER_RGB_OFFSET ( 0x0e07cU )
#define REG_ISP_TEST_MODE_SCALER_RGB_START ( 0U )
#define REG_ISP_TEST_MODE_SCALER_RGB_EXTRA_BITS ( 7U )

/**
 * REG_ISP_TEST_MODE_CNR test mode selector for cnr
 */
#define REG_ISP_TEST_MODE_CNR_OFFSET ( 0x0e07cU )
#define REG_ISP_TEST_MODE_CNR_START ( 8U )
#define REG_ISP_TEST_MODE_CNR_EXTRA_BITS ( 7U )

/**
 * REG_ISP_TEST_MODE_PF_CORRECTION test mode selector for purple fringe
 */
#define REG_ISP_TEST_MODE_PF_CORRECTION_OFFSET ( 0x0e07cU )
#define REG_ISP_TEST_MODE_PF_CORRECTION_START ( 16U )
#define REG_ISP_TEST_MODE_PF_CORRECTION_EXTRA_BITS ( 7U )

/**
 * REG_ISP_TEST_MODE_TEST_TRIGGER allows you to manually trigger the test mode patterns.
 */
#define REG_ISP_TEST_MODE_TEST_TRIGGER_OFFSET ( 0x0e07cU )
#define REG_ISP_TEST_MODE_TEST_TRIGGER_START ( 24U )
#define REG_ISP_TEST_MODE_TEST_TRIGGER_EXTRA_BITS ( 0U )

/**
 * REG_ISP_TEST_MODE_ISP_OUTPUT_CRC_ENABLE
 */
#define REG_ISP_TEST_MODE_ISP_OUTPUT_CRC_ENABLE_OFFSET ( 0x0e07cU )
#define REG_ISP_TEST_MODE_ISP_OUTPUT_CRC_ENABLE_START ( 28U )
#define REG_ISP_TEST_MODE_ISP_OUTPUT_CRC_ENABLE_EXTRA_BITS ( 0U )

/**
 * REG_ISP_PC_FIFO_ENABLE_DYNAMIC_DEFECTS  allows you to enable the dynamic defect flag bit plane.
 */
#define REG_ISP_PC_FIFO_ENABLE_DYNAMIC_DEFECTS_OFFSET ( 0x0e080U )
#define REG_ISP_PC_FIFO_ENABLE_DYNAMIC_DEFECTS_START ( 0U )
#define REG_ISP_PC_FIFO_ENABLE_DYNAMIC_DEFECTS_EXTRA_BITS ( 0U )

/**
 * REG_ISP_INPUT_FORMATTER_MODE_IN  input mode
 */
#define REG_ISP_INPUT_FORMATTER_MODE_IN_OFFSET ( 0x0e140U )
#define REG_ISP_INPUT_FORMATTER_MODE_IN_START ( 0U )
#define REG_ISP_INPUT_FORMATTER_MODE_IN_EXTRA_BITS ( 2U )
/* 0 : linear data across 2 inputs */
/* 1 : 2:3 multiple exposure multiplexing */
/* 2 : logarithmic encoding */
/* 3 : companding curve with knee points */


/**
 * REG_ISP_INPUT_FORMATTER_KNEE_POINT0  piecewise linear decompanding first knee point
 */
#define REG_ISP_INPUT_FORMATTER_KNEE_POINT0_OFFSET ( 0x0e150U )
#define REG_ISP_INPUT_FORMATTER_KNEE_POINT0_START ( 0U )
#define REG_ISP_INPUT_FORMATTER_KNEE_POINT0_EXTRA_BITS ( 15U )

/**
 * REG_ISP_INPUT_FORMATTER_KNEE_POINT1  piecewise linear decompanding second knee point
 */
#define REG_ISP_INPUT_FORMATTER_KNEE_POINT1_OFFSET ( 0x0e150U )
#define REG_ISP_INPUT_FORMATTER_KNEE_POINT1_START ( 16U )
#define REG_ISP_INPUT_FORMATTER_KNEE_POINT1_EXTRA_BITS ( 15U )

/**
 * REG_ISP_INPUT_FORMATTER_KNEE_POINT2  piecewise linear decompanding third knee point
 */
#define REG_ISP_INPUT_FORMATTER_KNEE_POINT2_OFFSET ( 0x0e154U )
#define REG_ISP_INPUT_FORMATTER_KNEE_POINT2_START ( 0U )
#define REG_ISP_INPUT_FORMATTER_KNEE_POINT2_EXTRA_BITS ( 15U )

/**
 * REG_ISP_VIDEO_TEST_GEN_TEST_PATTERN_OFF_ON test pattern off-on: 0=off, 1=on
 */
#define REG_ISP_VIDEO_TEST_GEN_TEST_PATTERN_OFF_ON_OFFSET ( 0x0e160U )
#define REG_ISP_VIDEO_TEST_GEN_TEST_PATTERN_OFF_ON_START ( 0U )
#define REG_ISP_VIDEO_TEST_GEN_TEST_PATTERN_OFF_ON_EXTRA_BITS ( 0U )

/**
 * REG_ISP_VIDEO_TEST_GEN_PATTERN_TYPE pattern type select: 0=flat field,1=horizontal gradient,2=vertical
 * gradient,3=vertical bars,4=rectangle,5-random,6-255=default white frame on black
 */
#define REG_ISP_VIDEO_TEST_GEN_PATTERN_TYPE_OFFSET ( 0x0e160U )
#define REG_ISP_VIDEO_TEST_GEN_PATTERN_TYPE_START ( 8U )
#define REG_ISP_VIDEO_TEST_GEN_PATTERN_TYPE_EXTRA_BITS ( 7U )

/**
 * REG_ISP_VIDEO_TEST_GEN_PRBS_RST_ON_FRAME prbs lfsr reg control
 */
#define REG_ISP_VIDEO_TEST_GEN_PRBS_RST_ON_FRAME_OFFSET ( 0x0e160U )
#define REG_ISP_VIDEO_TEST_GEN_PRBS_RST_ON_FRAME_START ( 3U )
#define REG_ISP_VIDEO_TEST_GEN_PRBS_RST_ON_FRAME_EXTRA_BITS ( 0U )
/* 0 : free run without loading seed */
/* 1 : reset the prbs lfsr (load seed) at each frame boundary */


/**
 * REG_ISP_VIDEO_TEST_GEN_GENERATE_MODE
 *           test pattern generate mode
 *             0 = one shot, on request, generation. a single test frame is injected
 *             1 = free run, continuous, generation of test frames
 *           note: for normal top level bist usage, this register is expected to be set to value 0
 *
 */
#define REG_ISP_VIDEO_TEST_GEN_GENERATE_MODE_OFFSET ( 0x0e160U )
#define REG_ISP_VIDEO_TEST_GEN_GENERATE_MODE_START ( 4U )
#define REG_ISP_VIDEO_TEST_GEN_GENERATE_MODE_EXTRA_BITS ( 0U )

/**
 * REG_ISP_VIDEO_TEST_GEN_VIDEO_SOURCE video timing signals (acl, field, data_valid) source
 */
#define REG_ISP_VIDEO_TEST_GEN_VIDEO_SOURCE_OFFSET ( 0x0e160U )
#define REG_ISP_VIDEO_TEST_GEN_VIDEO_SOURCE_START ( 5U )
#define REG_ISP_VIDEO_TEST_GEN_VIDEO_SOURCE_EXTRA_BITS ( 0U )
/* 0 : video timing from input interface */
/* 1 : video timing generated internally as per frame dimensions set by config registers top: active width and top:
 * active height */


/**
 * REG_ISP_VIDEO_TEST_GEN_FRAME_REQUEST manually trigger test frame generation.
 *                      note: details of usage can be found in the trm
 */
#define REG_ISP_VIDEO_TEST_GEN_FRAME_REQUEST_OFFSET ( 0x0e164U )
#define REG_ISP_VIDEO_TEST_GEN_FRAME_REQUEST_START ( 0U )
#define REG_ISP_VIDEO_TEST_GEN_FRAME_REQUEST_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FRONTEND_LUT_ENABLE allows you to enable the frontend lookup table: 0=off 1=on
 */
#define REG_ISP_FRONTEND_LUT_ENABLE_OFFSET ( 0x0e330U )
#define REG_ISP_FRONTEND_LUT_ENABLE_START ( 0U )
#define REG_ISP_FRONTEND_LUT_ENABLE_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FRONTEND_LUT_BLACK_LEVEL_OUT_SQ frontend sq table output black level
 */
#define REG_ISP_FRONTEND_LUT_BLACK_LEVEL_OUT_SQ_OFFSET ( 0x0e340U )
#define REG_ISP_FRONTEND_LUT_BLACK_LEVEL_OUT_SQ_START ( 0U )
#define REG_ISP_FRONTEND_LUT_BLACK_LEVEL_OUT_SQ_EXTRA_BITS ( 15U )

/**
 * REG_ISP_CA_CORRECTION_ENABLE allows you to enable ca correction: 0=off, 1=on
 */
#define REG_ISP_CA_CORRECTION_ENABLE_OFFSET ( 0x0e3e0U )
#define REG_ISP_CA_CORRECTION_ENABLE_START ( 0U )
#define REG_ISP_CA_CORRECTION_ENABLE_EXTRA_BITS ( 0U )

/**
 * REG_ISP_CA_CORRECTION_LINE_OFFSET offset to next line of mesh data.
 */
#define REG_ISP_CA_CORRECTION_LINE_OFFSET_OFFSET ( 0x0e3e4U )
#define REG_ISP_CA_CORRECTION_LINE_OFFSET_START ( 0U )
#define REG_ISP_CA_CORRECTION_LINE_OFFSET_EXTRA_BITS ( 12U )

/**
 * REG_ISP_CROP_ENABLE_CROP allows you to enable crop: 0=off 1=on
 */
#define REG_ISP_CROP_ENABLE_CROP_OFFSET ( 0x0e700U )
#define REG_ISP_CROP_ENABLE_CROP_START ( 0U )
#define REG_ISP_CROP_ENABLE_CROP_EXTRA_BITS ( 0U )

/**
 * REG_ISP_OUT_FORMAT_MUX_FOR_OUTPUT_1_MODE_SELECT allows you to select the output colourspace.
 *                       in the following list, x denotes the component width configured by mode width[3:0].
 *                       specific number like 8,10,12,etc. indicates unconfigurable component width.
 */
#define REG_ISP_OUT_FORMAT_MUX_FOR_OUTPUT_1_MODE_SELECT_OFFSET ( 0x0e738U )
#define REG_ISP_OUT_FORMAT_MUX_FOR_OUTPUT_1_MODE_SELECT_START ( 0U )
#define REG_ISP_OUT_FORMAT_MUX_FOR_OUTPUT_1_MODE_SELECT_EXTRA_BITS ( 5U )
/* 0 : no output */
/* 1 : rgb.r/x */
/* 2 : rgb.g/x */
/* 3 : rgb.b/x */
/* 4 : yuv.y/x */
/* 5 : yuv.u/x */
/* 6 : yuv.v/x */
/* 7 : yuv.uv/88 */
/* 8 : yuv.vu/88 */
/* 9 : s/8 */
/* 10 : hs/88 */
/* 11 : luv.l/x */
/* 12 : luv.uv/88 */
/* 13 : subsampled plane mode 1 / x (like ir/x, see sel_ir and ss_ir in output formatter module) */
/* 14 : subsampled plane mode 2 / x (like rccb/x, see sel_ir and ss_ir in output formatter module) */
/* 15 : if the msb align register is set to 0, this value outputs rgb.rgba. if the msb align register is set to 1, this
 * value outputs rgb.argb */
/* 16 : luv.u/x */
/* 17 : luv.v/x */
/* 18 : s/x */
/* 19 : hs.h/x */
/* 20 : hs.s/x */
/* 21 : sh/88 */
/* 22 : luv.vu/88 */
/* 23 : if the msb align register is set to 0, this value outputs rgb.bgra. if the msb align register is set to 1, this
 * value outputs  rgb.abgr */
/* 24 : raw/8 */
/* 25 : raw/10 */
/* 26 : raw/12 */
/* 27 : raw/16 (data width[7:0]=16) */
/* 30 : raw/16 (data width[7:0]=24) */
/* 32 : top 16 bits of rgb10 data */
/* 33 : top 16 bits of bgr10 data */
/* 34 : yuv.v/x (same as mode 6) */
/* 35 : yuv.u/x (same as mode 5) */
/* 36 : luv.v/x (same as mode 17) */
/* 37 : luv.u/x (same as mode 16) */
/* 38 : yuyv/8 */
/* 39 : yvyu/8 */
/* 40 : uv/x (interleaved) */
/* 41 : vu/x (interleaved) */


/**
 * REG_ISP_OUT_FORMAT_MUX_FOR_OUTPUT_2_MODE_SELECT allows you to select the output colourspace.
 *                       in the following list, x denotes the component width configured by mode width[3:0].
 *                       specific number like 8,10,12,etc. indicates unconfigurable component width.
 */
#define REG_ISP_OUT_FORMAT_MUX_FOR_OUTPUT_2_MODE_SELECT_OFFSET ( 0x0e740U )
#define REG_ISP_OUT_FORMAT_MUX_FOR_OUTPUT_2_MODE_SELECT_START ( 0U )
#define REG_ISP_OUT_FORMAT_MUX_FOR_OUTPUT_2_MODE_SELECT_EXTRA_BITS ( 5U )
/* 0 : no output */
/* 1 : rgb.r/x */
/* 2 : rgb.g/x */
/* 3 : rgb.b/x */
/* 4 : yuv.y/x */
/* 5 : yuv.u/x */
/* 6 : yuv.v/x */
/* 7 : yuv.uv/88 */
/* 8 : yuv.vu/88 */
/* 9 : s/8 */
/* 10 : hs/88 */
/* 11 : luv.l/x */
/* 12 : luv.uv/88 */
/* 13 : subsampled plane mode 1 / x (like ir/x, see sel_ir and ss_ir in output formatter module) */
/* 14 : subsampled plane mode 2 / x (like rccb/x, see sel_ir and ss_ir in output formatter module) */
/* 15 : if the msb align register is set to 0, this value outputs rgb.rgba. if the msb align register is set to 1, this
 * value outputs rgb.argb */
/* 16 : luv.u/x */
/* 17 : luv.v/x */
/* 18 : s/x */
/* 19 : hs.h/x */
/* 20 : hs.s/x */
/* 21 : sh/88 */
/* 22 : luv.vu/88 */
/* 23 : if the msb align register is set to 0, this value outputs rgb.bgra. if the msb align register is set to 1, this
 * value outputs  rgb.abgr */
/* 24 : raw/8 */
/* 25 : raw/10 */
/* 26 : raw/12 */
/* 27 : raw/16 (data width[7:0]=16) */
/* 30 : raw/16 (data width[7:0]=24) */
/* 32 : top 16 bits of rgb10 data */
/* 33 : top 16 bits of bgr10 data */
/* 34 : yuv.v/x (same as mode 6) */
/* 35 : yuv.u/x (same as mode 5) */
/* 36 : luv.v/x (same as mode 17) */
/* 37 : luv.u/x (same as mode 16) */
/* 38 : yuyv/8 */
/* 39 : yvyu/8 */
/* 40 : uv/x (interleaved) */
/* 41 : vu/x (interleaved) */


/**
 * REG_ISP_OUT_FORMAT_MUX_FOR_OUTPUT_3_MODE_SELECT allows you to select the output colourspace.
 *                       in the following list, x denotes the component width configured by mode width[3:0].
 *                       specific number like 8,10,12,etc. indicates unconfigurable component width.
 */
#define REG_ISP_OUT_FORMAT_MUX_FOR_OUTPUT_3_MODE_SELECT_OFFSET ( 0x0e748U )
#define REG_ISP_OUT_FORMAT_MUX_FOR_OUTPUT_3_MODE_SELECT_START ( 0U )
#define REG_ISP_OUT_FORMAT_MUX_FOR_OUTPUT_3_MODE_SELECT_EXTRA_BITS ( 5U )
/* 0 : no output */
/* 1 : rgb.r/x */
/* 2 : rgb.g/x */
/* 3 : rgb.b/x */
/* 4 : yuv.y/x */
/* 5 : yuv.u/x */
/* 6 : yuv.v/x */
/* 7 : yuv.uv/88 */
/* 8 : yuv.vu/88 */
/* 9 : s/8 */
/* 10 : hs/88 */
/* 11 : luv.l/x */
/* 12 : luv.uv/88 */
/* 13 : subsampled plane mode 1 / x (like ir/x, see sel_ir and ss_ir in output formatter module) */
/* 14 : subsampled plane mode 2 / x (like rccb/x, see sel_ir and ss_ir in output formatter module) */
/* 15 : if the msb align register is set to 0, this value outputs rgb.rgba. if the msb align register is set to 1, this
 * value outputs rgb.argb */
/* 16 : luv.u/x */
/* 17 : luv.v/x */
/* 18 : s/x */
/* 19 : hs.h/x */
/* 20 : hs.s/x */
/* 21 : sh/88 */
/* 22 : luv.vu/88 */
/* 23 : if the msb align register is set to 0, this value outputs rgb.bgra. if the msb align register is set to 1, this
 * value outputs  rgb.abgr */
/* 24 : raw/8 */
/* 25 : raw/10 */
/* 26 : raw/12 */
/* 27 : raw/16 (data width[7:0]=16) */
/* 30 : raw/16 (data width[7:0]=24) */
/* 32 : top 16 bits of rgb10 data */
/* 33 : top 16 bits of bgr10 data */
/* 34 : yuv.v/x (same as mode 6) */
/* 35 : yuv.u/x (same as mode 5) */
/* 36 : luv.v/x (same as mode 17) */
/* 37 : luv.u/x (same as mode 16) */
/* 38 : yuyv/8 */
/* 39 : yvyu/8 */
/* 40 : uv/x (interleaved) */
/* 41 : vu/x (interleaved) */


/**
 * REG_ISP_FRAME_CHECK_ISP_MANUAL_TRIGGER manual triggering of the fault
 */
#define REG_ISP_FRAME_CHECK_ISP_MANUAL_TRIGGER_OFFSET ( 0x0eb00U )
#define REG_ISP_FRAME_CHECK_ISP_MANUAL_TRIGGER_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_MANUAL_TRIGGER_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FRAME_CHECK_ISP_ACTIVE_WIDTH expected active width
 */
#define REG_ISP_FRAME_CHECK_ISP_ACTIVE_WIDTH_OFFSET ( 0x0eb04U )
#define REG_ISP_FRAME_CHECK_ISP_ACTIVE_WIDTH_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_ACTIVE_WIDTH_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_ACTIVE_HEIGHT expected active height
 */
#define REG_ISP_FRAME_CHECK_ISP_ACTIVE_HEIGHT_OFFSET ( 0x0eb08U )
#define REG_ISP_FRAME_CHECK_ISP_ACTIVE_HEIGHT_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_ACTIVE_HEIGHT_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_HBLANK_MIN expected minimal horizontal blank
 */
#define REG_ISP_FRAME_CHECK_ISP_HBLANK_MIN_OFFSET ( 0x0eb0cU )
#define REG_ISP_FRAME_CHECK_ISP_HBLANK_MIN_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_HBLANK_MIN_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_HBLANK_MAX expected maximal horizontal blank
 */
#define REG_ISP_FRAME_CHECK_ISP_HBLANK_MAX_OFFSET ( 0x0eb10U )
#define REG_ISP_FRAME_CHECK_ISP_HBLANK_MAX_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_HBLANK_MAX_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_VBLANK_MIN expected minimal vertical blank
 */
#define REG_ISP_FRAME_CHECK_ISP_VBLANK_MIN_OFFSET ( 0x0eb14U )
#define REG_ISP_FRAME_CHECK_ISP_VBLANK_MIN_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_VBLANK_MIN_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_VBLANK_MAX expected maximal vertical blank
 */
#define REG_ISP_FRAME_CHECK_ISP_VBLANK_MAX_OFFSET ( 0x0eb18U )
#define REG_ISP_FRAME_CHECK_ISP_VBLANK_MAX_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_VBLANK_MAX_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_CROP_MANUAL_TRIGGER manual triggering of the fault
 */
#define REG_ISP_FRAME_CHECK_ISP_CROP_MANUAL_TRIGGER_OFFSET ( 0x0eb20U )
#define REG_ISP_FRAME_CHECK_ISP_CROP_MANUAL_TRIGGER_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_CROP_MANUAL_TRIGGER_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FRAME_CHECK_ISP_CROP_ACTIVE_WIDTH expected active width
 */
#define REG_ISP_FRAME_CHECK_ISP_CROP_ACTIVE_WIDTH_OFFSET ( 0x0eb24U )
#define REG_ISP_FRAME_CHECK_ISP_CROP_ACTIVE_WIDTH_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_CROP_ACTIVE_WIDTH_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_CROP_ACTIVE_HEIGHT expected active height
 */
#define REG_ISP_FRAME_CHECK_ISP_CROP_ACTIVE_HEIGHT_OFFSET ( 0x0eb28U )
#define REG_ISP_FRAME_CHECK_ISP_CROP_ACTIVE_HEIGHT_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_CROP_ACTIVE_HEIGHT_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_CROP_HBLANK_MIN expected minimal horizontal blank
 */
#define REG_ISP_FRAME_CHECK_ISP_CROP_HBLANK_MIN_OFFSET ( 0x0eb2cU )
#define REG_ISP_FRAME_CHECK_ISP_CROP_HBLANK_MIN_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_CROP_HBLANK_MIN_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_CROP_HBLANK_MAX expected maximal horizontal blank
 */
#define REG_ISP_FRAME_CHECK_ISP_CROP_HBLANK_MAX_OFFSET ( 0x0eb30U )
#define REG_ISP_FRAME_CHECK_ISP_CROP_HBLANK_MAX_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_CROP_HBLANK_MAX_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_CROP_VBLANK_MIN expected minimal vertical blank
 */
#define REG_ISP_FRAME_CHECK_ISP_CROP_VBLANK_MIN_OFFSET ( 0x0eb34U )
#define REG_ISP_FRAME_CHECK_ISP_CROP_VBLANK_MIN_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_CROP_VBLANK_MIN_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_CROP_VBLANK_MAX expected maximal vertical blank
 */
#define REG_ISP_FRAME_CHECK_ISP_CROP_VBLANK_MAX_OFFSET ( 0x0eb38U )
#define REG_ISP_FRAME_CHECK_ISP_CROP_VBLANK_MAX_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_CROP_VBLANK_MAX_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_OUT_1_MANUAL_TRIGGER manual triggering of the fault
 */
#define REG_ISP_FRAME_CHECK_ISP_OUT_1_MANUAL_TRIGGER_OFFSET ( 0x0eb40U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_1_MANUAL_TRIGGER_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_1_MANUAL_TRIGGER_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FRAME_CHECK_ISP_OUT_1_ACTIVE_WIDTH expected active width
 */
#define REG_ISP_FRAME_CHECK_ISP_OUT_1_ACTIVE_WIDTH_OFFSET ( 0x0eb44U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_1_ACTIVE_WIDTH_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_1_ACTIVE_WIDTH_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_OUT_1_ACTIVE_HEIGHT expected active height
 */
#define REG_ISP_FRAME_CHECK_ISP_OUT_1_ACTIVE_HEIGHT_OFFSET ( 0x0eb48U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_1_ACTIVE_HEIGHT_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_1_ACTIVE_HEIGHT_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_OUT_1_HBLANK_MIN expected minimal horizontal blank
 */
#define REG_ISP_FRAME_CHECK_ISP_OUT_1_HBLANK_MIN_OFFSET ( 0x0eb4cU )
#define REG_ISP_FRAME_CHECK_ISP_OUT_1_HBLANK_MIN_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_1_HBLANK_MIN_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_OUT_1_HBLANK_MAX expected maximal horizontal blank
 */
#define REG_ISP_FRAME_CHECK_ISP_OUT_1_HBLANK_MAX_OFFSET ( 0x0eb50U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_1_HBLANK_MAX_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_1_HBLANK_MAX_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_OUT_1_VBLANK_MIN expected minimal vertical blank
 */
#define REG_ISP_FRAME_CHECK_ISP_OUT_1_VBLANK_MIN_OFFSET ( 0x0eb54U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_1_VBLANK_MIN_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_1_VBLANK_MIN_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_OUT_1_VBLANK_MAX expected maximal vertical blank
 */
#define REG_ISP_FRAME_CHECK_ISP_OUT_1_VBLANK_MAX_OFFSET ( 0x0eb58U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_1_VBLANK_MAX_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_1_VBLANK_MAX_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_OUT_2_MANUAL_TRIGGER manual triggering of the fault
 */
#define REG_ISP_FRAME_CHECK_ISP_OUT_2_MANUAL_TRIGGER_OFFSET ( 0x0eb60U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_2_MANUAL_TRIGGER_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_2_MANUAL_TRIGGER_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FRAME_CHECK_ISP_OUT_2_ACTIVE_WIDTH expected active width
 */
#define REG_ISP_FRAME_CHECK_ISP_OUT_2_ACTIVE_WIDTH_OFFSET ( 0x0eb64U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_2_ACTIVE_WIDTH_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_2_ACTIVE_WIDTH_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_OUT_2_ACTIVE_HEIGHT expected active height
 */
#define REG_ISP_FRAME_CHECK_ISP_OUT_2_ACTIVE_HEIGHT_OFFSET ( 0x0eb68U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_2_ACTIVE_HEIGHT_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_2_ACTIVE_HEIGHT_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_OUT_2_HBLANK_MIN expected minimal horizontal blank
 */
#define REG_ISP_FRAME_CHECK_ISP_OUT_2_HBLANK_MIN_OFFSET ( 0x0eb6cU )
#define REG_ISP_FRAME_CHECK_ISP_OUT_2_HBLANK_MIN_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_2_HBLANK_MIN_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_OUT_2_HBLANK_MAX expected maximal horizontal blank
 */
#define REG_ISP_FRAME_CHECK_ISP_OUT_2_HBLANK_MAX_OFFSET ( 0x0eb70U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_2_HBLANK_MAX_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_2_HBLANK_MAX_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_OUT_2_VBLANK_MIN expected minimal vertical blank
 */
#define REG_ISP_FRAME_CHECK_ISP_OUT_2_VBLANK_MIN_OFFSET ( 0x0eb74U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_2_VBLANK_MIN_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_2_VBLANK_MIN_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_OUT_2_VBLANK_MAX expected maximal vertical blank
 */
#define REG_ISP_FRAME_CHECK_ISP_OUT_2_VBLANK_MAX_OFFSET ( 0x0eb78U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_2_VBLANK_MAX_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_2_VBLANK_MAX_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_OUT_3_MANUAL_TRIGGER manual triggering of the fault
 */
#define REG_ISP_FRAME_CHECK_ISP_OUT_3_MANUAL_TRIGGER_OFFSET ( 0x0eb80U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_3_MANUAL_TRIGGER_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_3_MANUAL_TRIGGER_EXTRA_BITS ( 0U )

/**
 * REG_ISP_FRAME_CHECK_ISP_OUT_3_ACTIVE_WIDTH expected active width
 */
#define REG_ISP_FRAME_CHECK_ISP_OUT_3_ACTIVE_WIDTH_OFFSET ( 0x0eb84U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_3_ACTIVE_WIDTH_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_3_ACTIVE_WIDTH_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_OUT_3_ACTIVE_HEIGHT expected active height
 */
#define REG_ISP_FRAME_CHECK_ISP_OUT_3_ACTIVE_HEIGHT_OFFSET ( 0x0eb88U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_3_ACTIVE_HEIGHT_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_3_ACTIVE_HEIGHT_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_OUT_3_HBLANK_MIN expected minimal horizontal blank
 */
#define REG_ISP_FRAME_CHECK_ISP_OUT_3_HBLANK_MIN_OFFSET ( 0x0eb8cU )
#define REG_ISP_FRAME_CHECK_ISP_OUT_3_HBLANK_MIN_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_3_HBLANK_MIN_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_OUT_3_HBLANK_MAX expected maximal horizontal blank
 */
#define REG_ISP_FRAME_CHECK_ISP_OUT_3_HBLANK_MAX_OFFSET ( 0x0eb90U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_3_HBLANK_MAX_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_3_HBLANK_MAX_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_OUT_3_VBLANK_MIN expected minimal vertical blank
 */
#define REG_ISP_FRAME_CHECK_ISP_OUT_3_VBLANK_MIN_OFFSET ( 0x0eb94U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_3_VBLANK_MIN_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_3_VBLANK_MIN_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_CHECK_ISP_OUT_3_VBLANK_MAX expected maximal vertical blank
 */
#define REG_ISP_FRAME_CHECK_ISP_OUT_3_VBLANK_MAX_OFFSET ( 0x0eb98U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_3_VBLANK_MAX_START ( 0U )
#define REG_ISP_FRAME_CHECK_ISP_OUT_3_VBLANK_MAX_EXTRA_BITS ( 31U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_RAW_FRONTEND crc of the configuration applied to the raw frontend module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_RAW_FRONTEND_OFFSET ( 0x0eba0U )
#define REG_ISP_MODULE_CONFIG_CRC_RAW_FRONTEND_START ( 0U )
#define REG_ISP_MODULE_CONFIG_CRC_RAW_FRONTEND_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_DEFECT_PIXEL crc of the configuration applied to the defect pixel module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_DEFECT_PIXEL_OFFSET ( 0x0eba0U )
#define REG_ISP_MODULE_CONFIG_CRC_DEFECT_PIXEL_START ( 16U )
#define REG_ISP_MODULE_CONFIG_CRC_DEFECT_PIXEL_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_FRAME_STITCH crc of the configuration applied to the frame stitch module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_FRAME_STITCH_OFFSET ( 0x0eba4U )
#define REG_ISP_MODULE_CONFIG_CRC_FRAME_STITCH_START ( 0U )
#define REG_ISP_MODULE_CONFIG_CRC_FRAME_STITCH_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_SINTER crc of the configuration applied to the sinter module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_SINTER_OFFSET ( 0x0eba4U )
#define REG_ISP_MODULE_CONFIG_CRC_SINTER_START ( 16U )
#define REG_ISP_MODULE_CONFIG_CRC_SINTER_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_CA_CORRECTION crc of the configuration applied to the chromatic aberration correction
 * module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_CA_CORRECTION_OFFSET ( 0x0eba8U )
#define REG_ISP_MODULE_CONFIG_CRC_CA_CORRECTION_START ( 0U )
#define REG_ISP_MODULE_CONFIG_CRC_CA_CORRECTION_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_GAMMA_FESQ crc of the configuration applied to the frontend gamma module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_GAMMA_FESQ_OFFSET ( 0x0eba8U )
#define REG_ISP_MODULE_CONFIG_CRC_GAMMA_FESQ_START ( 16U )
#define REG_ISP_MODULE_CONFIG_CRC_GAMMA_FESQ_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_GAMMA_BESQ crc of the configuration applied to the backend gamma module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_GAMMA_BESQ_OFFSET ( 0x0ebacU )
#define REG_ISP_MODULE_CONFIG_CRC_GAMMA_BESQ_START ( 0U )
#define REG_ISP_MODULE_CONFIG_CRC_GAMMA_BESQ_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_RADIAL_SHADING crc of the configuration applied to the radial shading module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_RADIAL_SHADING_OFFSET ( 0x0ebacU )
#define REG_ISP_MODULE_CONFIG_CRC_RADIAL_SHADING_START ( 16U )
#define REG_ISP_MODULE_CONFIG_CRC_RADIAL_SHADING_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_MESH_SHADING crc of the configuration applied to the mesh shading module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_MESH_SHADING_OFFSET ( 0x0ebb0U )
#define REG_ISP_MODULE_CONFIG_CRC_MESH_SHADING_START ( 0U )
#define REG_ISP_MODULE_CONFIG_CRC_MESH_SHADING_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_IRIDIX crc of the configuration applied to the iridix module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_IRIDIX_OFFSET ( 0x0ebb0U )
#define REG_ISP_MODULE_CONFIG_CRC_IRIDIX_START ( 16U )
#define REG_ISP_MODULE_CONFIG_CRC_IRIDIX_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_DEMOSAIC crc of the configuration applied to the rgb demosaic module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_DEMOSAIC_OFFSET ( 0x0ebb4U )
#define REG_ISP_MODULE_CONFIG_CRC_DEMOSAIC_START ( 0U )
#define REG_ISP_MODULE_CONFIG_CRC_DEMOSAIC_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_OUT_FORMAT crc of the configuration applied to the output formatter module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_OUT_FORMAT_OFFSET ( 0x0ebb8U )
#define REG_ISP_MODULE_CONFIG_CRC_OUT_FORMAT_START ( 16U )
#define REG_ISP_MODULE_CONFIG_CRC_OUT_FORMAT_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_METERING_AWB crc of the configuration applied to the auto white balance metering module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_METERING_AWB_OFFSET ( 0x0ebbcU )
#define REG_ISP_MODULE_CONFIG_CRC_METERING_AWB_START ( 16U )
#define REG_ISP_MODULE_CONFIG_CRC_METERING_AWB_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_METERING_HIST_1 crc of the configuration applied to the global histogram module for input
 * channel n.
 */
#define REG_ISP_MODULE_CONFIG_CRC_METERING_HIST_1_OFFSET ( 0x0ebc0U )
#define REG_ISP_MODULE_CONFIG_CRC_METERING_HIST_1_START ( 0U )
#define REG_ISP_MODULE_CONFIG_CRC_METERING_HIST_1_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_METERING_HIST_2 crc of the configuration applied to the global histogram module for input
 * channel n.
 */
#define REG_ISP_MODULE_CONFIG_CRC_METERING_HIST_2_OFFSET ( 0x0ebc0U )
#define REG_ISP_MODULE_CONFIG_CRC_METERING_HIST_2_START ( 16U )
#define REG_ISP_MODULE_CONFIG_CRC_METERING_HIST_2_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_METERING_HIST_3 crc of the configuration applied to the global histogram module for input
 * channel n.
 */
#define REG_ISP_MODULE_CONFIG_CRC_METERING_HIST_3_OFFSET ( 0x0ebc4U )
#define REG_ISP_MODULE_CONFIG_CRC_METERING_HIST_3_START ( 0U )
#define REG_ISP_MODULE_CONFIG_CRC_METERING_HIST_3_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_METERING_HIST_4 crc of the configuration applied to the global histogram module for input
 * channel n.
 */
#define REG_ISP_MODULE_CONFIG_CRC_METERING_HIST_4_OFFSET ( 0x0ebc4U )
#define REG_ISP_MODULE_CONFIG_CRC_METERING_HIST_4_START ( 16U )
#define REG_ISP_MODULE_CONFIG_CRC_METERING_HIST_4_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_SCALER_RAW crc of the configuration applied to the raw scaler module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_SCALER_RAW_OFFSET ( 0x0ebc8U )
#define REG_ISP_MODULE_CONFIG_CRC_SCALER_RAW_START ( 16U )
#define REG_ISP_MODULE_CONFIG_CRC_SCALER_RAW_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_SCALER_RGB crc of the configuration applied to the rgb scaler module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_SCALER_RGB_OFFSET ( 0x0ebccU )
#define REG_ISP_MODULE_CONFIG_CRC_SCALER_RGB_START ( 0U )
#define REG_ISP_MODULE_CONFIG_CRC_SCALER_RGB_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_VIDEO_TEST_GEN crc of the configuration applied to the test pattern generator module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_VIDEO_TEST_GEN_OFFSET ( 0x0ebccU )
#define REG_ISP_MODULE_CONFIG_CRC_VIDEO_TEST_GEN_START ( 16U )
#define REG_ISP_MODULE_CONFIG_CRC_VIDEO_TEST_GEN_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_CNR crc of the configuration applied to the cnr module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_CNR_OFFSET ( 0x0ebd0U )
#define REG_ISP_MODULE_CONFIG_CRC_CNR_START ( 0U )
#define REG_ISP_MODULE_CONFIG_CRC_CNR_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_COLOR_MATRIX crc of the configuration applied to the color matrix module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_COLOR_MATRIX_OFFSET ( 0x0ebd0U )
#define REG_ISP_MODULE_CONFIG_CRC_COLOR_MATRIX_START ( 16U )
#define REG_ISP_MODULE_CONFIG_CRC_COLOR_MATRIX_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_PF_CORRECTION crc of the configuration applied to the pf correction module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_PF_CORRECTION_OFFSET ( 0x0ebd4U )
#define REG_ISP_MODULE_CONFIG_CRC_PF_CORRECTION_START ( 0U )
#define REG_ISP_MODULE_CONFIG_CRC_PF_CORRECTION_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_INPUT_FORMATTER crc of the configuration applied to the input formatter module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_INPUT_FORMATTER_OFFSET ( 0x0ebd4U )
#define REG_ISP_MODULE_CONFIG_CRC_INPUT_FORMATTER_START ( 16U )
#define REG_ISP_MODULE_CONFIG_CRC_INPUT_FORMATTER_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_GAMMA_FE crc of the configuration applied to the gamma fe module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_GAMMA_FE_OFFSET ( 0x0ebd8U )
#define REG_ISP_MODULE_CONFIG_CRC_GAMMA_FE_START ( 0U )
#define REG_ISP_MODULE_CONFIG_CRC_GAMMA_FE_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_GAMMA_BE_0 crc of the configuration applied to the gamma be0 module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_GAMMA_BE_0_OFFSET ( 0x0ebd8U )
#define REG_ISP_MODULE_CONFIG_CRC_GAMMA_BE_0_START ( 16U )
#define REG_ISP_MODULE_CONFIG_CRC_GAMMA_BE_0_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_GAMMA_BE_1 crc of the configuration applied to the gamma be1 module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_GAMMA_BE_1_OFFSET ( 0x0ebdcU )
#define REG_ISP_MODULE_CONFIG_CRC_GAMMA_BE_1_START ( 0U )
#define REG_ISP_MODULE_CONFIG_CRC_GAMMA_BE_1_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_WHITE_BALANCE crc of the configuration applied to the white balance module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_WHITE_BALANCE_OFFSET ( 0x0ebdcU )
#define REG_ISP_MODULE_CONFIG_CRC_WHITE_BALANCE_START ( 16U )
#define REG_ISP_MODULE_CONFIG_CRC_WHITE_BALANCE_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_CROP crc of the configuration applied to the crop module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_CROP_OFFSET ( 0x0ebe0U )
#define REG_ISP_MODULE_CONFIG_CRC_CROP_START ( 0U )
#define REG_ISP_MODULE_CONFIG_CRC_CROP_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_CROP_RCCB crc of the configuration applied to the crop rccb module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_CROP_RCCB_OFFSET ( 0x0ebe0U )
#define REG_ISP_MODULE_CONFIG_CRC_CROP_RCCB_START ( 16U )
#define REG_ISP_MODULE_CONFIG_CRC_CROP_RCCB_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_CROP_PC_FS crc of the configuration applied to the crop pc fs module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_CROP_PC_FS_OFFSET ( 0x0ebe4U )
#define REG_ISP_MODULE_CONFIG_CRC_CROP_PC_FS_START ( 0U )
#define REG_ISP_MODULE_CONFIG_CRC_CROP_PC_FS_EXTRA_BITS ( 15U )

/**
 * REG_ISP_MODULE_CONFIG_CRC_CROP_PC_DP crc of the configuration applied to the crop pc dp module.
 */
#define REG_ISP_MODULE_CONFIG_CRC_CROP_PC_DP_OFFSET ( 0x0ebe4U )
#define REG_ISP_MODULE_CONFIG_CRC_CROP_PC_DP_START ( 16U )
#define REG_ISP_MODULE_CONFIG_CRC_CROP_PC_DP_EXTRA_BITS ( 15U )

/**
 * REG_ISP_FRAME_REPEAT_CRC_RESULT_SENSOR_1 crc of the last frame at input 1 of mcfe
 */
#define REG_ISP_FRAME_REPEAT_CRC_RESULT_SENSOR_1_OFFSET ( 0x0ec00U )
#define REG_ISP_FRAME_REPEAT_CRC_RESULT_SENSOR_1_START ( 0U )
#define REG_ISP_FRAME_REPEAT_CRC_RESULT_SENSOR_1_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_REPEAT_CRC_RESULT_SENSOR_2 crc of the last frame at input 2 of mcfe
 */
#define REG_ISP_FRAME_REPEAT_CRC_RESULT_SENSOR_2_OFFSET ( 0x0ec04U )
#define REG_ISP_FRAME_REPEAT_CRC_RESULT_SENSOR_2_START ( 0U )
#define REG_ISP_FRAME_REPEAT_CRC_RESULT_SENSOR_2_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_REPEAT_CRC_RESULT_SENSOR_3 crc of the last frame at input 3 of mcfe
 */
#define REG_ISP_FRAME_REPEAT_CRC_RESULT_SENSOR_3_OFFSET ( 0x0ec08U )
#define REG_ISP_FRAME_REPEAT_CRC_RESULT_SENSOR_3_START ( 0U )
#define REG_ISP_FRAME_REPEAT_CRC_RESULT_SENSOR_3_EXTRA_BITS ( 31U )

/**
 * REG_ISP_FRAME_REPEAT_CRC_RESULT_SENSOR_4 crc of the last frame at input 4 of mcfe
 */
#define REG_ISP_FRAME_REPEAT_CRC_RESULT_SENSOR_4_OFFSET ( 0x0ec0cU )
#define REG_ISP_FRAME_REPEAT_CRC_RESULT_SENSOR_4_START ( 0U )
#define REG_ISP_FRAME_REPEAT_CRC_RESULT_SENSOR_4_EXTRA_BITS ( 31U )

/**
 * REG_ISP_BIST_CRC_CHECK_CHECKSUM_1 expected crc of the data at streaming output 1
 */
#define REG_ISP_BIST_CRC_CHECK_CHECKSUM_1_OFFSET ( 0x0ec2cU )
#define REG_ISP_BIST_CRC_CHECK_CHECKSUM_1_START ( 0U )
#define REG_ISP_BIST_CRC_CHECK_CHECKSUM_1_EXTRA_BITS ( 15U )

/**
 * REG_ISP_BIST_CRC_CHECK_CHECKSUM_2 expected crc of the data at streaming output 2
 */
#define REG_ISP_BIST_CRC_CHECK_CHECKSUM_2_OFFSET ( 0x0ec2cU )
#define REG_ISP_BIST_CRC_CHECK_CHECKSUM_2_START ( 16U )
#define REG_ISP_BIST_CRC_CHECK_CHECKSUM_2_EXTRA_BITS ( 15U )

/**
 * REG_ISP_BIST_CRC_CHECK_CHECKSUM_3 expected crc of the data at streaming output 3
 */
#define REG_ISP_BIST_CRC_CHECK_CHECKSUM_3_OFFSET ( 0x0ec30U )
#define REG_ISP_BIST_CRC_CHECK_CHECKSUM_3_START ( 0U )
#define REG_ISP_BIST_CRC_CHECK_CHECKSUM_3_EXTRA_BITS ( 15U )

/**
 * REG_ISP_BIST_CRC_CHECK_CHECKSUM_A1 expected crc of the data at input 1 of mcbe
 */
#define REG_ISP_BIST_CRC_CHECK_CHECKSUM_A1_OFFSET ( 0x0ec30U )
#define REG_ISP_BIST_CRC_CHECK_CHECKSUM_A1_START ( 16U )
#define REG_ISP_BIST_CRC_CHECK_CHECKSUM_A1_EXTRA_BITS ( 15U )

/**
 * REG_ISP_BIST_CRC_CHECK_CHECKSUM_A2 expected crc of the data at input 2 of mcbe
 */
#define REG_ISP_BIST_CRC_CHECK_CHECKSUM_A2_OFFSET ( 0x0ec34U )
#define REG_ISP_BIST_CRC_CHECK_CHECKSUM_A2_START ( 0U )
#define REG_ISP_BIST_CRC_CHECK_CHECKSUM_A2_EXTRA_BITS ( 15U )

/**
 * REG_ISP_BIST_CRC_CHECK_CHECKSUM_A3 expected crc of the data at input 3 of mcbe
 */
#define REG_ISP_BIST_CRC_CHECK_CHECKSUM_A3_OFFSET ( 0x0ec34U )
#define REG_ISP_BIST_CRC_CHECK_CHECKSUM_A3_START ( 16U )
#define REG_ISP_BIST_CRC_CHECK_CHECKSUM_A3_EXTRA_BITS ( 15U )

/**
 * REG_ISP_PIPELINE_CRC_CHECK_CHANNEL_SWITCH_CRC_OUT_1 crc of the data at output 1 of channel switch
 */
#define REG_ISP_PIPELINE_CRC_CHECK_CHANNEL_SWITCH_CRC_OUT_1_OFFSET ( 0x0ec60U )
#define REG_ISP_PIPELINE_CRC_CHECK_CHANNEL_SWITCH_CRC_OUT_1_START ( 0U )
#define REG_ISP_PIPELINE_CRC_CHECK_CHANNEL_SWITCH_CRC_OUT_1_EXTRA_BITS ( 31U )

/**
 * REG_ISP_PIPELINE_CRC_CHECK_CHANNEL_SWITCH_CRC_OUT_2 crc of the data at output 2 of channel switch
 */
#define REG_ISP_PIPELINE_CRC_CHECK_CHANNEL_SWITCH_CRC_OUT_2_OFFSET ( 0x0ec64U )
#define REG_ISP_PIPELINE_CRC_CHECK_CHANNEL_SWITCH_CRC_OUT_2_START ( 0U )
#define REG_ISP_PIPELINE_CRC_CHECK_CHANNEL_SWITCH_CRC_OUT_2_EXTRA_BITS ( 31U )

/**
 * REG_ISP_PIPELINE_CRC_CHECK_CHANNEL_SWITCH_CRC_OUT_3 crc of the data at output 3 of channel switch
 */
#define REG_ISP_PIPELINE_CRC_CHECK_CHANNEL_SWITCH_CRC_OUT_3_OFFSET ( 0x0ec68U )
#define REG_ISP_PIPELINE_CRC_CHECK_CHANNEL_SWITCH_CRC_OUT_3_START ( 0U )
#define REG_ISP_PIPELINE_CRC_CHECK_CHANNEL_SWITCH_CRC_OUT_3_EXTRA_BITS ( 31U )

/**
 * REG_ISP_PIPELINE_CRC_CHECK_CHANNEL_SWITCH_CRC_OUT_4 crc of the data at output 4 of channel switch
 */
#define REG_ISP_PIPELINE_CRC_CHECK_CHANNEL_SWITCH_CRC_OUT_4_OFFSET ( 0x0ec6cU )
#define REG_ISP_PIPELINE_CRC_CHECK_CHANNEL_SWITCH_CRC_OUT_4_START ( 0U )
#define REG_ISP_PIPELINE_CRC_CHECK_CHANNEL_SWITCH_CRC_OUT_4_EXTRA_BITS ( 31U )

/**
 * REG_ISP_PIPELINE_CRC_CHECK_FRAME_SWITCH_CRC_OUT_1 crc of the data at output 1 of frame switch
 */
#define REG_ISP_PIPELINE_CRC_CHECK_FRAME_SWITCH_CRC_OUT_1_OFFSET ( 0x0ec70U )
#define REG_ISP_PIPELINE_CRC_CHECK_FRAME_SWITCH_CRC_OUT_1_START ( 0U )
#define REG_ISP_PIPELINE_CRC_CHECK_FRAME_SWITCH_CRC_OUT_1_EXTRA_BITS ( 15U )

/**
 * REG_ISP_PIPELINE_CRC_CHECK_FRAME_SWITCH_CRC_OUT_2 crc of the data at output 2 of frame switch
 */
#define REG_ISP_PIPELINE_CRC_CHECK_FRAME_SWITCH_CRC_OUT_2_OFFSET ( 0x0ec70U )
#define REG_ISP_PIPELINE_CRC_CHECK_FRAME_SWITCH_CRC_OUT_2_START ( 16U )
#define REG_ISP_PIPELINE_CRC_CHECK_FRAME_SWITCH_CRC_OUT_2_EXTRA_BITS ( 15U )

/**
 * REG_ISP_PIPELINE_CRC_CHECK_FRAME_SWITCH_CRC_OUT_3 crc of the data at output 3 of frame switch
 */
#define REG_ISP_PIPELINE_CRC_CHECK_FRAME_SWITCH_CRC_OUT_3_OFFSET ( 0x0ec74U )
#define REG_ISP_PIPELINE_CRC_CHECK_FRAME_SWITCH_CRC_OUT_3_START ( 0U )
#define REG_ISP_PIPELINE_CRC_CHECK_FRAME_SWITCH_CRC_OUT_3_EXTRA_BITS ( 15U )

/**
 * REG_ISP_PIPELINE_CRC_CHECK_FRAME_SWITCH_CRC_OUT_4 crc of the data at output 4 of frame switch
 */
#define REG_ISP_PIPELINE_CRC_CHECK_FRAME_SWITCH_CRC_OUT_4_OFFSET ( 0x0ec74U )
#define REG_ISP_PIPELINE_CRC_CHECK_FRAME_SWITCH_CRC_OUT_4_START ( 16U )
#define REG_ISP_PIPELINE_CRC_CHECK_FRAME_SWITCH_CRC_OUT_4_EXTRA_BITS ( 15U )

/**
 * REG_ISP_PIPELINE_CRC_CHECK_DEFECT_PIXEL_CRC_OUT_1 crc of the data at data 1 output of static defect pixel
 */
#define REG_ISP_PIPELINE_CRC_CHECK_DEFECT_PIXEL_CRC_OUT_1_OFFSET ( 0x0ec78U )
#define REG_ISP_PIPELINE_CRC_CHECK_DEFECT_PIXEL_CRC_OUT_1_START ( 0U )
#define REG_ISP_PIPELINE_CRC_CHECK_DEFECT_PIXEL_CRC_OUT_1_EXTRA_BITS ( 15U )

/**
 * REG_ISP_PIPELINE_CRC_CHECK_DEFECT_PIXEL_CRC_OUT_2 crc of the data at data 2 output of static defect pixel
 */
#define REG_ISP_PIPELINE_CRC_CHECK_DEFECT_PIXEL_CRC_OUT_2_OFFSET ( 0x0ec78U )
#define REG_ISP_PIPELINE_CRC_CHECK_DEFECT_PIXEL_CRC_OUT_2_START ( 16U )
#define REG_ISP_PIPELINE_CRC_CHECK_DEFECT_PIXEL_CRC_OUT_2_EXTRA_BITS ( 15U )

/**
 * REG_ISP_PIPELINE_CRC_CHECK_SHADING_CRC_OUT crc of the data at output of mesh shading
 */
#define REG_ISP_PIPELINE_CRC_CHECK_SHADING_CRC_OUT_OFFSET ( 0x0ec7cU )
#define REG_ISP_PIPELINE_CRC_CHECK_SHADING_CRC_OUT_START ( 0U )
#define REG_ISP_PIPELINE_CRC_CHECK_SHADING_CRC_OUT_EXTRA_BITS ( 15U )

/**
 * REG_ISP_STATISTICS_AEXP_NODES_USED_HORIZ number of active zones horizontally for ae stats collection
 */
#define REG_ISP_STATISTICS_AEXP_NODES_USED_HORIZ_OFFSET ( 0x0ec90U )
#define REG_ISP_STATISTICS_AEXP_NODES_USED_HORIZ_START ( 0U )
#define REG_ISP_STATISTICS_AEXP_NODES_USED_HORIZ_EXTRA_BITS ( 7U )

/**
 * REG_ISP_STATISTICS_AEXP_NODES_USED_VERT number of active zones vertically for ae stats collection
 */
#define REG_ISP_STATISTICS_AEXP_NODES_USED_VERT_OFFSET ( 0x0ec90U )
#define REG_ISP_STATISTICS_AEXP_NODES_USED_VERT_START ( 8U )
#define REG_ISP_STATISTICS_AEXP_NODES_USED_VERT_EXTRA_BITS ( 7U )

/**
 * REG_ISP_STATISTICS_AWB_NODES_USED_HORIZ number of active zones horizontally for awb stats
 */
#define REG_ISP_STATISTICS_AWB_NODES_USED_HORIZ_OFFSET ( 0x0ecc0U )
#define REG_ISP_STATISTICS_AWB_NODES_USED_HORIZ_START ( 0U )
#define REG_ISP_STATISTICS_AWB_NODES_USED_HORIZ_EXTRA_BITS ( 7U )

/**
 * REG_ISP_STATISTICS_AWB_NODES_USED_VERT number of active zones vertically for awb stats
 */
#define REG_ISP_STATISTICS_AWB_NODES_USED_VERT_OFFSET ( 0x0ecc0U )
#define REG_ISP_STATISTICS_AWB_NODES_USED_VERT_START ( 8U )
#define REG_ISP_STATISTICS_AWB_NODES_USED_VERT_EXTRA_BITS ( 7U )

/**
 * REG_ISP_IRIDIX_LUT_GLOBALTM_X_LUT lookup table for x(input) values for gloabl tone mapping function.
 */
#define REG_ISP_IRIDIX_LUT_GLOBALTM_X_LUT_OFFSET ( 0x0e780U )
#define REG_ISP_IRIDIX_LUT_GLOBALTM_X_LUT_STRIDE ( 4U )
#define REG_ISP_IRIDIX_LUT_GLOBALTM_X_LUT_SIZE_X ( 33U )
#define REG_ISP_IRIDIX_LUT_GLOBALTM_X_LUT_START ( 0U )
#define REG_ISP_IRIDIX_LUT_GLOBALTM_X_LUT_EXTRA_BITS ( 23U )

/**
 * REG_CA_CORRECTION_MEM_LUT
 *        the following register diagrams show the chromatic aberration correction coordinate lookup table. this is an
 * array of 8192 entries for tile displacement of 16 bits each. each entry is 16 bits, 8 lsbs is x displacement of the
 * tile and 8 msbs is y displacement. the coordinates are coded as two's complement, 3.5 fixed point format.
 *
 */
#define REG_CA_CORRECTION_MEM_LUT_OFFSET ( 0x18000U )
#define REG_CA_CORRECTION_MEM_LUT_STRIDE ( 4U )
#define REG_CA_CORRECTION_MEM_LUT_SIZE_X ( 4096U )
#define REG_CA_CORRECTION_MEM_LUT_START ( 0U )
#define REG_CA_CORRECTION_MEM_LUT_EXTRA_BITS ( 31U )

#endif
