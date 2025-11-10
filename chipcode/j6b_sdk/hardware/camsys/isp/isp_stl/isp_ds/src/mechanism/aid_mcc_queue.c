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
 * MCC queue functions.
 * This contains the MCFE queue function definitions.
 */

#include <arm/aid/mechanism/aid_mcc_queue.h>
#include <arm/aid/types/aid_types.h>

static void mcc_reset_queue_data_type( mcc_queue_t *hndl )
{
    hndl->filled = 0;
    hndl->head = 0;
    hndl->tail = 0;
    hndl->max_size = 0;
    hndl->elements = NULL;
}

void mcc_queue_create( mcc_queue_t *hndl, mcc_queue_data_t *elements, uint32_t max_size )
{
    mcc_reset_queue_data_type( hndl );

    hndl->max_size = max_size;
    hndl->elements = elements;
}

void mcc_queue_destroy( mcc_queue_t *hndl )
{
    mcc_reset_queue_data_type( hndl );
}

aid_error_t mcc_queue_enqueue( mcc_queue_t *hndl, mcc_queue_data_t element )
{
    aid_error_t ret = AID_ERR_OVERFLOW;

    if ( hndl->filled < hndl->max_size ) {
        hndl->elements[hndl->head] = element;
        hndl->head = ( hndl->head + 1u ) % hndl->max_size;
        hndl->filled++;
        ret = AID_SUCCESS;
    }

    return ret;
}

mcc_queue_data_t *mcc_queue_dequeue( mcc_queue_t *hndl )
{
    mcc_queue_data_t *element = NULL;

    if ( hndl->filled > 0u ) {
        element = &hndl->elements[hndl->tail];
        hndl->tail = ( hndl->tail + 1u ) % hndl->max_size;
        hndl->filled--;
    }

    return element;
}
