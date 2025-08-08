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

#ifndef AID_TLB_SLOT_CONFIG_H
#define AID_TLB_SLOT_CONFIG_H

#include <aid_tlb_slot_config/bist/aid_tlb_bist_slot_0_config.h>
#include <aid_tlb_slot_config/bist/aid_tlb_bist_slot_1_config.h>
#include <aid_tlb_slot_config/bist/aid_tlb_bist_slot_2_config.h>
#include <aid_tlb_slot_config/bist/aid_tlb_bist_slot_3_config.h>
#include <aid_tlb_slot_config/frame_gen/aid_tlb_frame_gen_slot_0_config.h>

#define AID_TLB_BIST_NUM_SLOTS ( 4U )
#define AID_TLB_FRAME_GEN_NUM_SLOTS ( 1U )
#define AID_TLB_SLOT_CDMA_IMAGE_SIZE ( 131072U )

#endif /*AID_TLB_SLOT_CONFIG_H*/
