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

/** @file aid_mcc_queue.h
 * @addtogroup  mcc MCFE CRC Checker
 * @ingroup mechanism
 * @brief This contains the MCFE MCC queue functions.
 * @{
 */


#ifndef ARM_AID_MCC_QUEUE_H
#define ARM_AID_MCC_QUEUE_H

#include <arm/aid/types/aid_error.h>
#include <arm/aid/types/aid_types.h>

typedef struct {
    uint32_t CRC;
} mcc_queue_data_t;

typedef struct {
    uint32_t filled;            ///< Amount of in use elements inside of the queue
    uint32_t head;              ///< Id of the ring buffer head
    uint32_t tail;              ///< Id of the ring buffer tail
    uint32_t max_size;          ///< Max elements that could be handled by the queue
    mcc_queue_data_t *elements; ///< Array of static elements to be used for local queue storage
} mcc_queue_t;

/**
 * @brief   Initializes queue data structure
 *
 * @param   hndl handle to mcc_queue data structure
 * @param   elements ptr to array of elements
 * @param   max_size max amount of elements to handle
 *
 * @details This function should be called by the user to initialise the mcc queue
 *
 * @attention This function does not validate provided arguments for the sake of speed
 *            because it is meant to be used only by mcc and with statically allocated memory
 */
void mcc_queue_create( mcc_queue_t *hndl, mcc_queue_data_t *elements, uint32_t max_size );

/**
 * @brief   Deinitializes queue data structure
 *
 * @param   hndl handle to mcc_queue data structure
 *
 * @details This function should be called by the user to deinitialise the mcc queue
 *
 * @attention This function does not validate provided arguments for the sake of speed
 *            because it is meant to be used only by mcc and with statically allocated memory
 */
void mcc_queue_destroy( mcc_queue_t *hndl );

/**
 * @brief   Enqueue data in the queue
 *
 * @param   hndl handle to mcc_queue data structure
 * @param   element ptr to element that should be enqueued
 *
 * @return  AID_SUCCESS on success
 * @return  AID_ERR_OVERFLOW on queue overflow
 *
 * @details This function should be called by the user to enqueue an element to the mcc queue
 *
 * @attention This function does not validate provided arguments for the sake of speed
 *            because it is meant to be used only by mcc and with statically allocated memory
 */
aid_error_t mcc_queue_enqueue( mcc_queue_t *hndl, mcc_queue_data_t element );

/**
 * @brief   Dequeue data in the queue
 *
 * @param   hndl handle to mcc_queue data structure
 *
 * @return  Valid pointer on success
 * @return  NULL on fail
 *
 * @details This function should be called by the user to dequeue an element to the mcc queue
 *
 * @attention This function does not validate provided arguments for the sake of speed
 *            because it is meant to be used only by mcc and with statically allocated memory
 */
mcc_queue_data_t *mcc_queue_dequeue( mcc_queue_t *hndl );

#endif