/*
 * Copyright (C) 2008 The Android Open Source Project
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

/* Horizon Robotics, Inc. modified it for ota_use. The apis has 
 * been adaped into ota_ started ones. 
 * original:  android_bootable_recovery/bootloader_message/
 * include/bootloader_message/bootloader_message.h
 */


/**
 * @file ota_boot_control.h
 *
 * @NO{S21E03C04U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#ifndef OTA_UPDATE_INC_OTA_BOOT_CONTROL_H_
#define OTA_UPDATE_INC_OTA_BOOT_CONTROL_H_

#include <stdint.h>
#include <assert.h>
#include <stddef.h>

#ifndef OTA_USE_IVF
#define BOOT_CTRL_VERSION \
	1 /**< the version of AB boot control information structure */
#define BOOT_CTRL_MAGIC \
	(0x42414342U) /**< the magic number of AB boot control information structure */

/* Bootloader Message (2-KiB)
 *
 * This structure describes the content of a block in flash
 * that is used for recovery and the bootloader to talk to
 * each other.
 *
 * The command field is updated by linux when it wants to
 * reboot into recovery or to update radio or bootloader firmware.
 * It is also updated by the bootloader when firmware update
 * is complete (to boot into recovery for any final cleanup)
 *
 * The status field was used by the bootloader after the completion
 * of an "update-radio" or "update-hboot" command, which has been
 * deprecated since Froyo.
 *
 * The recovery field is only written by linux and used
 * for the system to send a message to recovery or the
 * other way around.
 *
 * The stage field is written by packages which restart themselves
 * multiple times, so that the UI can reflect which invocation of the
 * package it is.  If the value is of the format "#/#" (eg, "1/3"),
 * the UI will add a simple indicator of that status.
 *
 * We used to have slot_suffix field for A/B boot control metadata in
 * this struct, which gets unintentionally cleared by recovery or
 * uncrypt. Move it into struct bootloader_message_ab to avoid the
 * issue.
 */
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct bootloader_message {
	char command[32];
	char status[32];
	char recovery[768];

	// The 'recovery' field used to be 1024 bytes.  It has only ever
	// been used to store the recovery command line, so 768 bytes
	// should be plenty.  We carve off the last 256 bytes to store the
	// stage string (for multistage packages) and possible future
	// expansion.
	char stage[32];

	// The 'reserved' field used to be 224 bytes when it was initially
	// carved off from the 1024-byte recovery field. Bump it up to
	// 1184-byte so that the entire bootloader_message struct rounds up
	// to 2048-byte.
	char reserved[1184];
};

/**
 * We must be cautious when changing the bootloader_message struct size,
 * because A/B-specific fields may end up with different offsets.
 */
#if (__STDC_VERSION__ >= 201112L) || defined(__cplusplus)
static_assert(
	sizeof(struct bootloader_message) == 2048,
	"struct bootloader_message size changes, which may break A/B devices");
#endif

/**
 * The A/B-specific bootloader message structure (4-KiB).
 *
 * We separate A/B boot control metadata from the regular bootloader
 * message struct and keep it here. Everything that's A/B-specific
 * stays after struct bootloader_message, which should be managed by
 * the A/B-bootloader or boot control HAL.
 *
 * The slot_suffix field is used for A/B implementations where the
 * bootloader does not set the androidboot.ro.boot.slot_suffix kernel
 * commandline parameter. This is used by fs_mgr to mount /system and
 * other partitions with the slotselect flag set in fstab. A/B
 * implementations are free to use all 32 bytes and may store private
 * data past the first NUL-byte in this field. It is encouraged, but
 * not mandatory, to use 'struct bootloader_control' described below.
 *
 * The update_channel field is used to store the Omaha update channel
 * if update_engine is compiled with Omaha support.
 */
//coverity[misra_c_2012_rule_5_6_violation:SUPPRESS], ## violation reason SYSSW_V_5.6_01
//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct bootloader_message_ab {
	struct bootloader_message message;
	char			  slot_suffix[32];
	char			  update_channel[128];

	// Round up the entire struct to 4096-byte.
	char reserved[1888];
};

/**
 * Be cautious about the struct size change, in case we put anything post
 * bootloader_message_ab struct (b/29159185).
 */
#if (__STDC_VERSION__ >= 201112L) || defined(__cplusplus)
static_assert(sizeof(struct bootloader_message_ab) == 4096,
	      "struct bootloader_message_ab size changes");
#endif

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct slot_metadata {
	// Slot priority with 15 meaning highest priority, 1 lowest
	// priority and 0 the slot is unbootable.
	uint8_t priority : 4;
	// Number of times left attempting to boot this slot.
	uint8_t tries_remaining : 3;
	// 1 if this slot has booted successfully, 0 otherwise.
	uint8_t successful_boot : 1;
	// 1 if this slot is corrupted from a dm-verity corruption, 0 otherwise.
	uint8_t verity_corrupted : 1;
	// Reserved for further use.
	uint8_t reserved : 7;
} __attribute__((packed));

//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
struct bootloader_control {
	// NUL terminated active slot suffix.
	char		     slot_suffix[4];
	// Bootloader Control AB magic number (see BOOT_CTRL_MAGIC).
	uint32_t	     magic;
	// Version of struct being used (see BOOT_CTRL_VERSION).
	uint8_t		     version;
	// Number of slots being managed.
	uint8_t		     nb_slot : 3;
	// Number of times left attempting to boot recovery.
	uint8_t		     recovery_tries_remaining : 3;
	// Ensure 4-bytes alignment for slot_info field.
	uint8_t		     reserved0[2];
	// Per-slot information.  Up to 4 slots.
	struct slot_metadata slot_info[4];
	// Reserved for further use.
	uint8_t		     reserved1[8];
	// CRC32 of all 28 bytes preceding this field (little endian
	// format).
	uint32_t	     crc32_le;
} __attribute__((packed));

#if (__STDC_VERSION__ >= 201112L) || defined(__cplusplus)
static_assert(sizeof(struct bootloader_control) ==
		      sizeof(((struct bootloader_message_ab *)0)->slot_suffix),
	      "struct bootloader_control has wrong size");
#endif

#endif /* !OTA_USE_IVF */


#ifdef OTA_USE_IVF
typedef struct ota_ivf{
	uint8_t		ivf_flag;
	uint8_t		rsvd;
	uint16_t	ivf_version;
	uint32_t	jump_flag; 	/* 0xCD319AA6: slot_a primary slot, 0x32CE6559:slot_a primary slot, others: corrupted */
	uint32_t	slot_a_validity; /* 0xCD319AA6: slot_a valid, 0x32CE6559:slot_a invalidt, others: corrupted */
	uint32_t	slot_b_validity; /* 0xCD319AA6: slot_b valid, 0x32CE6559:slot_b invalidt, others: corrupted */
	uint32_t	slot_r_validity; /* 0xCD319AA6: slot_r valid, 0x32CE6559:slot_r invalidt, others: corrupted */
	uint8_t		try_limit;	/* slot try max cnt from 0 to 6 */
	uint8_t		rsvd2[23];
	uint32_t	crc32;
	uint8_t		cmac[16];
}ota_ivf;

// Slot definitions
typedef enum {
	SLOT_A = 0,      // Primary slot A
	SLOT_B = 1,      // Backup slot B
	SLOT_R = 2,      // Recovery slot R
	SLOT_INVALID = -1
} ota_slot_t;

typedef enum {
	SLOT_BOOTABLE = 0,
	SLOT_UNBOOTABLE = 1
} ota_slot_bootable;
#define IVF_DEFAULT_TRY_LIMIT (0x3U)

// Flag definitions
#define JUMP_SLOT_A_FLAG  (0xCD319AA6U)  // Boot SLOT_A next
#define JUMP_SLOT_B_FLAG  (0x32CE6559U)  // Boot SLOT_B next
#define SLOT_VALID_FLAG   (0xCD319AA6U)  // Slot is valid/bootable
#define SLOT_INVALID_FLAG (0x32CE6559U)  // Slot is invalid/unbootable
#endif

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get next expected active slot
 *
 * @retval =0: A partition
 * @retval =1: B partition
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_6_violation:SUPPRESS], ## violation reason SYSSW_V_8.6_01
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int32_t ota_get_next_expected_slot();

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Set next expected active slot
 *
 * @param[in] slot: 0-A; 1-B
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int32_t ota_set_next_expected_slot(int32_t slot);

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Set the slot to unbootable
 *
 * @param[in] slot: 0-A; 1-B
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ota_set_slot_unbootable(int32_t slot);

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the current slot boot status
 *
 * @param[in] slot: 0-A; 1-B
 *
 * @retval =0: bootable
 * @retval >0: unbootable
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ota_get_slot_bootable_state(int32_t slot);

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Mark the current slot as a boot success
 *
 * @param[in] slot: 0-A; 1-B
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ota_mark_slot_boot_successful(int32_t slot);

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get whether the slot is marked as successfully boot
 *
 * @param[in] slot: 0-A; 1-B
 *
 * @retval =1: boot successful
 * @retval =0: boot unsuccessful
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ota_get_slot_boot_success_state(int32_t slot);

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Set AB boot control information structure as default status to misc
 *
 * @retval =0: success
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ota_set_slotmeta_to_default();

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the number of slot
 *
 * @retval other: slot number
 * @retval <0: failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
int32_t ota_get_slot_num();

#endif // OTA_UPDATE_INC_OTA_BOOT_CONTROL_H_
