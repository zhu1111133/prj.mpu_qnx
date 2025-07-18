/**
 * @file ota_boot_control.c
 *
 * @NO{S21E03C04U}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <fcntl.h>
#include <string.h>
#include <stdbool.h>
#include <stddef.h>

#include "ota_utils.h"
#include "ota_log.h"
#include "ota_boot_control.h"
#include "ota_partition.h"

#ifndef htole32
#define htole32(x) (x)
#endif

#ifndef OTA_USE_IVF
/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Check whether the AB boot control information structure is valid
 *
 * @param[in] ctrl: AB boot control information structure pointer
 *
 * @retval <0: failed
 * @retval =0: invalid
 * @retval =1: valid
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
static int32_t is_bootctrl_valid(struct bootloader_control *ctrl)
{
	if (ctrl == NULL) {
		OTA_LOGERR("Invalid input parameter, null ptr\n");
		return -1;
	}
	if (ctrl->magic == BOOT_CTRL_MAGIC) {
		return 1;
	} else {
		return 0;
	}
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief AB slot comparison to determine which to boot from
 *
 * @param[in] a: A slot information
 * @param[in] b: B slot information
 *
 * @retval >=0: B slot boot
 * @retval <0: A slot boot
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_HIS_VOCF_01
static int32_t ab_compare_slots(const struct slot_metadata *a,
				const struct slot_metadata *b)
{
	/* Higher priority is better */
	if (a->priority != b->priority)
	//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		return (int32_t)(b->priority - a->priority);

	/* Higher successful_boot value is better, in case of same priority */
	if (a->successful_boot != b->successful_boot)
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		return (int32_t)(b->successful_boot - a->successful_boot);

	/* Higher tries_remaining is better to ensure round-robin */
	if (a->tries_remaining != b->tries_remaining)
		//coverity[misra_c_2012_rule_10_8_violation:SUPPRESS], ## violation reason SYSSW_V_10.8_01
		return (int32_t)(b->tries_remaining - a->tries_remaining);

	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get current slot from misc
 *
 * @param[in] boot_ctrl: AB boot control information structure pointer
 *
 * @retval =0: A slot
 * @retval =1: B slot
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
static int32_t
bootctrl_get_curslot_from_misc(struct bootloader_control *boot_ctrl)
{
	int32_t i, slot;

	if (is_bootctrl_valid(boot_ctrl) != 1) {
		OTA_LOGERR("Invalid boot ctrl info\n");
		return -1;
	}

	if (boot_ctrl->nb_slot > ARRAY_SIZE(boot_ctrl->slot_info)) {
		OTA_LOGERR("Invalid nb_slot %d, max %ld\n", boot_ctrl->nb_slot,
			   ARRAY_SIZE(boot_ctrl->slot_info));
		return -1;
	}

	slot = -1;
	for (i = 0; i < (int32_t)boot_ctrl->nb_slot; i++) {
		if ((uint8_t)0 != boot_ctrl->slot_info[i].verity_corrupted ||
		    (uint8_t)0 == boot_ctrl->slot_info[i].tries_remaining) {
			continue;
		}
		if (slot < 0 ||
		    ab_compare_slots(&boot_ctrl->slot_info[i],
				     &boot_ctrl->slot_info[slot]) < 0) {
			slot = i;
		}
	}
	OTA_LOGINFO("curslot read from misc is: %d\n", slot);
	return slot;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the number of slot
 *
 * @param[in] boot_ctrl: AB boot control information structure pointer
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
static int bootctrl_get_number_slots(struct bootloader_control *boot_ctrl)
{
	if (is_bootctrl_valid(boot_ctrl) != 1) {
		OTA_LOGERR("Invalid boot ctrl info\n");
		return -1;
	}
	return (int)boot_ctrl->nb_slot;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Save AB boot control information structure
 *
 * @param[in] ctrl: AB boot control information structure pointer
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
static int32_t bootctrl_update_and_save(struct bootloader_control *ctrl)
{
	int32_t ret;
	unsigned long offset;

	if (ctrl == NULL) {
		OTA_LOGERR("Invalid input parameter, null ptr");
		return -1;
	}

	ctrl->crc32_le =
		htole32(CRC32((const uint8_t *)ctrl,
			      offsetof(struct bootloader_control, crc32_le)));

	offset = offsetof(struct bootloader_message_ab, slot_suffix);
	if (offset % SECTOR_SIZE) {
		OTA_LOGERR("Boot control block not block aligned.\n");
		return -1;
	}

	ret = ota_write_flashcmd(MISC_WRITE_CMD, (char *)ctrl, (uint32_t)sizeof(struct bootloader_control), (uint32_t)offset);
	if (ret < 0 ) {
		OTA_LOGERR("misc write failed, ret %d\n", ret);
	}

	return ret;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Mark the current slot as a boot success
 *
 * @param[in] slot:  0-A; 1-B
 * @param[in] boot_ctrl: AB boot control information structure pointer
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
static int32_t
bootctrl_mark_boot_successful(int32_t			 slot,
			      struct bootloader_control *boot_ctrl)
{
	int32_t ret;

	if (is_bootctrl_valid(boot_ctrl) != 1) {
		OTA_LOGERR("Invalid boot ctrl info\n");
		return -1;
	}

	if (slot > (int32_t)boot_ctrl->nb_slot) {
		OTA_LOGERR("Invalid boot slot %d\n", slot);
		return -1;
	}

	if (boot_ctrl->slot_info[slot].successful_boot != (uint8_t)0 &&
	    boot_ctrl->slot_info[slot].tries_remaining > (uint8_t)0) {
		OTA_LOGINFO("This slot has been marked success before, no need to mark it repeatedly\n");
		return 0;
	}

	boot_ctrl->slot_info[slot].successful_boot = 1;
	boot_ctrl->slot_info[slot].tries_remaining = 1;

	if ((ret = bootctrl_update_and_save(boot_ctrl)) < 0) {
		OTA_LOGERR("Boot ctrl save failed\n");
		return -1;
	}

	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Set the slot to active state
 *
 * @param[in] slot: 0-A; 1-B
 * @param[in] boot_ctrl: AB boot control information structure pointer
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
static int32_t
bootctrl_set_active_boot_slot(int32_t			 slot,
			      struct bootloader_control *boot_ctrl)
{
	int32_t	       i;
	const uint32_t active_priority = 15;
	const uint32_t active_tries = 3;

	if (is_bootctrl_valid(boot_ctrl) != 1) {
		OTA_LOGERR("Invalid boot ctrl info\n");
		return -1;
	}

	if (slot > (int32_t)boot_ctrl->nb_slot) {
		OTA_LOGERR("Invalid boot slot %d\n", slot);
		return -1;
	}

	for (i = 0; i < (int32_t)boot_ctrl->nb_slot; i++) {
		if (i != slot) {
			if (boot_ctrl->slot_info[i].priority >= active_priority)
				boot_ctrl->slot_info[i].priority =
					active_priority - 1U;
		}
	}

	boot_ctrl->slot_info[slot].priority = (uint8_t)active_priority;
	boot_ctrl->slot_info[slot].tries_remaining = (uint8_t)active_tries;

	boot_ctrl->slot_info[slot].verity_corrupted = 0;

	if (bootctrl_update_and_save(boot_ctrl) < 0) {
		OTA_LOGERR("Boot ctrl save failed\n");
		return -1;
	}

	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Set the slot to unbootable
 *
 * @param[in] slot: 0-A; 1-B
 * @param[in] boot_ctrl: AB boot control information structure pointer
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
static int32_t
bootctrl_set_slot_as_unbootable(int32_t			   slot,
				struct bootloader_control *boot_ctrl)
{
	if (is_bootctrl_valid(boot_ctrl) != 1) {
		OTA_LOGERR("Invalid boot ctrl info\n");
		return -1;
	}

	if (slot > (int32_t)boot_ctrl->nb_slot) {
		OTA_LOGERR("Invalid boot slot %d\n", slot);
		return -1;
	}

	boot_ctrl->slot_info[slot].successful_boot = 0;
	boot_ctrl->slot_info[slot].tries_remaining = 0;

	if (bootctrl_update_and_save(boot_ctrl) < 0) {
		OTA_LOGERR("Boot ctrl save failed\n");
		return -1;
	}

	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Check whether the current slot can be boot
 *
 * @param[in] slot: 0-A; 1-B
 * @param[in] boot_ctrl: AB boot control information structure pointer
 *
 * @retval =0: unbootable
 * @retval >0: bootable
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
static int32_t bootctrl_is_slot_bootable(int32_t		    slot,
					 struct bootloader_control *boot_ctrl)
{
	if (is_bootctrl_valid(boot_ctrl) != 1) {
		OTA_LOGERR("Invalid boot ctrl info\n");
		return -1;
	}
	if (slot > (int32_t)boot_ctrl->nb_slot) {
		OTA_LOGERR("Invalid boot slot %d\n", slot);
		return -1;
	}
	return (int32_t)boot_ctrl->slot_info[slot].tries_remaining;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Check whether the slot is marked as boot successful
 *
 * @param[in] slot: 0-A; 1-B
 * @param[in] boot_ctrl: AB boot control information structure pointer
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
static int32_t
bootctrl_is_slot_marked_successful(int32_t		      slot,
				   struct bootloader_control *boot_ctrl)
{
	if (is_bootctrl_valid(boot_ctrl) != 1) {
		OTA_LOGERR("Invalid boot ctrl info\n");
		return -1;
	}
	if (slot > (int32_t)boot_ctrl->nb_slot) {
		OTA_LOGERR("Invalid boot slot %d\n", slot);
		return -1;
	}
	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
	return (int32_t)(
				(0U != boot_ctrl->slot_info[slot].successful_boot) &&
	       		(0U != boot_ctrl->slot_info[slot].tries_remaining)
			);
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Update AB boot control information structure as default status
 *
 * @param[in] abc: AB boot control information structure pointer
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
static int32_t ab_control_default(struct bootloader_control *abc)
{
	int32_t			   i;
	const struct slot_metadata metadata = { .priority = 15,
						.tries_remaining = 7,
						.successful_boot = 0,
						.verity_corrupted = 0,
						.reserved = 0 };

	if (NULL == abc)
		return -1;

	memcpy(abc->slot_suffix, "a\0\0\0", 4);
	abc->magic = BOOT_CTRL_MAGIC;
	abc->version = BOOT_CTRL_VERSION;
	abc->nb_slot = ARRAY_2;
	memset(abc->reserved0, 0, sizeof(abc->reserved0));
	for (i = 0; i < (int32_t)abc->nb_slot; ++i)
		abc->slot_info[i] = metadata;

	memset(abc->reserved1, 0, sizeof(abc->reserved1));

	return 0;
}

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
static int32_t bootctrl_set_default()
{
	struct bootloader_control bt = { 0 };

	if (ab_control_default(&bt)) {
		OTA_LOGERR("bootloader control set default failed\n");
		return -1;
	}
	if (bootctrl_update_and_save(&bt)) {
		OTA_LOGERR("bootctrl_write failed\n");
		return -1;
	}

	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get AB boot control information structure from misc
 *
 * @param[out] boot_ctrl: AB boot control information structure pointer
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
static int32_t bootctrl_get_info(struct bootloader_control *boot_ctrl)
{
	int32_t		ret;
	uint64_t offset;
	ota_file_info_t misc_info = { 0 };

	offset = offsetof(struct bootloader_message_ab, slot_suffix);
	if (offset % SECTOR_SIZE) {
		OTA_LOGERR("Boot control block not block aligned.\n");
		return -1;
	}
	snprintf(misc_info.path, ARRAY_128, "%s%s", BYNAME_PATH,
		MISC_PARTITION_NAME);

	misc_info.medium = OTA_NOR;
	misc_info.offset = offset;

	ret = ota_file_to_buf(&misc_info, (char *)boot_ctrl,
			      sizeof(struct bootloader_control));
	if (ret < 0) {
		OTA_LOGERR("misc data read failed, ret %d\n", ret);
		return ret;
	}

	if (is_bootctrl_valid(boot_ctrl) != 1) {
		OTA_LOGERR("check bootctrl valid failed! ret %d\n", ret);
		return -1;
	}

	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get the next boot slot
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
//coverity[misra_c_2012_rule_5_8_violation:SUPPRESS], ## violation reason SYSSW_V_5.8_02
int32_t ota_get_next_expected_slot()
{
	int32_t			  slot = 0;
	struct bootloader_control boot_ctrl = { 0 };

	if (bootctrl_get_info(&boot_ctrl)) {
		OTA_LOGERR("get boot ctrl info failed!\n");
		return -1;
	}
	slot = bootctrl_get_curslot_from_misc(&boot_ctrl);
	if (slot < 0) {
		OTA_LOGERR("get next expected slot error!\n");
		return -1;
	}
	OTA_LOGINFO("next expected slot is:%d\n", slot);
	;
	return slot;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Set the next boot slot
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
int32_t ota_set_next_expected_slot(int32_t slot)
{
	int32_t			  ret;
	struct bootloader_control boot_ctrl = { 0 };

	if (bootctrl_get_info(&boot_ctrl)) {
		OTA_LOGERR("get boot ctrl info failed!\n");
		return -1;
	}
	//coverity[misra_c_2012_directive_4_14_violation:SUPPRESS], ## violation reason SYSSW_V_4.14_01
	ret = bootctrl_set_active_boot_slot(slot, &boot_ctrl);
	if (ret < 0) {
		OTA_LOGERR("set active boot slot to %d error!\n", slot);
		return -1;
	}

	OTA_LOGINFO("set slot:%d to next expected success!\n", slot);
	return 0;
}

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
int32_t ota_set_slot_unbootable(int32_t slot)
{
	int32_t			  ret;
	struct bootloader_control boot_ctrl = { 0 };

	if (bootctrl_get_info(&boot_ctrl)) {
		OTA_LOGERR("get boot ctrl info failed!\n");
		return -1;
	}
	ret = bootctrl_set_slot_as_unbootable(slot, &boot_ctrl);
	if (ret < 0) {
		OTA_LOGERR("set slot:%d unbootable error!\n", slot);
		return -1;
	}
	OTA_LOGINFO("set slot:%d to unbootable success!\n", slot);
	return 0;
}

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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_get_slot_bootable_state(int32_t slot)
{
	int32_t			  state;
	struct bootloader_control boot_ctrl = { 0 };

	if (bootctrl_get_info(&boot_ctrl)) {
		OTA_LOGERR("get boot ctrl info failed!\n");
		return -1;
	}
	state = bootctrl_is_slot_bootable(slot, &boot_ctrl);
	if (state < 0) {
		OTA_LOGERR("set slot:%d unbootable error!\n", slot);
		return -1;
	}
	OTA_LOGINFO("get slot:%d bootable state is:%d\n", slot, state);
	return state;
}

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
int32_t ota_mark_slot_boot_successful(int32_t slot)
{
	int32_t ret;
	struct bootloader_control boot_ctrl = { 0 };

	if (bootctrl_get_info(&boot_ctrl)) {
		OTA_LOGERR("get boot ctrl info failed!\n");
		return -1;
	}
	ret = bootctrl_mark_boot_successful(slot, &boot_ctrl);
	if (ret < 0) {
		OTA_LOGERR("set slot:%d boot successful error!\n", slot);
		return -1;
	}
	OTA_LOGINFO("set slot:%d boot success\n", slot);
	return 0;
}

/**
 * @NO{S21E03C04U}
 * @ASIL{B}
 * @brief Get whether the slot is marked as boot successful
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
//coverity[HIS_VOCF:SUPPRESS], ## violation reason SYSSW_V_VOCF_01
int32_t ota_get_slot_boot_success_state(int32_t slot)
{
	int32_t			  state;
	struct bootloader_control boot_ctrl = { 0 };

	if (bootctrl_get_info(&boot_ctrl)) {
		OTA_LOGERR("get boot ctrl info failed!\n");
		return -1;
	}
	state = bootctrl_is_slot_marked_successful(slot, &boot_ctrl);
	if (state < 0) {
		OTA_LOGERR("get slot:%d boot success state error!\n", slot);
		return -1;
	}
	OTA_LOGINFO("get slot:%d boot success state is:%d\n", slot, state);
	return state;
}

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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_set_slotmeta_to_default()
{
	int32_t ret;

	ret = bootctrl_set_default();
	if (ret) {
		OTA_LOGERR("set default slot info failed, ret %d\n", ret);
		return -1;
	}
	return 0;
}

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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_get_slot_num()
{
	int32_t			  num;
	struct bootloader_control boot_ctrl = { 0 };

	if (bootctrl_get_info(&boot_ctrl)) {
		OTA_LOGERR("get boot ctrl info failed!\n");
		return -1;
	}
	num = bootctrl_get_number_slots(&boot_ctrl);
	if (num < 0) {
		OTA_LOGERR("get slot num error!\n");
	}
	OTA_LOGINFO("get slot num is:%d\n", num);
	return num;
}
#endif /* ! OTA_USE_IVF */


#ifdef OTA_USE_IVF
static int32_t ivf_read(ota_ivf *ivf) {
	FILE *file = fopen(IVF_PARTITION_PATH, "rb");

	if (file == NULL) {
		OTA_LOGERR("open ivf partition failed!\n");
		return -1;
	};
	size_t result = fread(ivf, sizeof(ota_ivf), 1, file);

	if (ivf->jump_flag != JUMP_SLOT_A_FLAG && ivf->jump_flag != JUMP_SLOT_B_FLAG) {
		OTA_LOGWARN("Invalid IVT jump flag: %x\n", ivf->jump_flag);
		OTA_LOGWARN("Begin to set slot meta to default\n")
		ota_set_slotmeta_to_default();
		OTA_LOGWARN("End settting slot meta to default\n")
	}

	OTA_LOGINFO("ivf.jump_flag 0x%x, ivf.slot_a_validity 0x%x, ivf.slot_b_validity 0x%x, ivf.slot_r_validity 0x%x, ivf.try_limit 0x%x\n",\
		ivf->jump_flag, ivf->slot_a_validity, ivf->slot_b_validity, ivf->slot_r_validity, ivf->try_limit);
	fclose(file);

	return (result == 1) ? 0 : -1;
}

// Helper function to write IVT to partition
static int32_t ivf_write(ota_ivf *ivf) {
	int ret = -1;

	ivf->ivf_flag = 0xD8U;
	ivf->crc32 = CRC32((uint8_t *)ivf, sizeof(ota_ivf) - sizeof(ivf->crc32) - sizeof(ivf->cmac));

	ret = ota_write_flashcmd(MISC_WRITE_CMD, (char *)ivf, sizeof(ota_ivf), (uint32_t)0U);
	if (ret < 0 ) {
		OTA_LOGERR("misc write failed, ret %d\n", ret);
	}
	return ret;
}

// static int32_t get_ivf_
int32_t ota_get_next_expected_slot(void) {
	ota_ivf ivf;
	if (ivf_read(&ivf) != 0) {
		OTA_LOGERR("IVT partition read error.\n");
		return -1; // Partition read error
	}

	if (ivf.jump_flag == JUMP_SLOT_A_FLAG) {
		return SLOT_A; // Slot A
	} else if (ivf.jump_flag == JUMP_SLOT_B_FLAG) {
		return SLOT_B; // Slot B
	} else {
		OTA_LOGERR("jump flag error.\n")
		return -1; // Corrupted flag
	}
}

int32_t ota_set_next_expected_slot(int32_t slot) {
	ota_ivf ivf;
	if (ivf_read(&ivf) != 0) {
		return -1; // Partition read error
	}

	if (slot == SLOT_A) {
		ivf.jump_flag = JUMP_SLOT_A_FLAG;
		ivf.slot_a_validity = SLOT_VALID_FLAG;
	} else if (slot == SLOT_B) {
		ivf.jump_flag = JUMP_SLOT_B_FLAG;
		ivf.slot_b_validity = SLOT_VALID_FLAG;
	} else {
		return -1; // Invalid slot parameter
	}

	return ivf_write(&ivf); // Return write result
}

int32_t ota_set_slot_unbootable(int32_t slot) {
	ota_ivf ivf;
	if (ivf_read(&ivf) != 0) {
		return -1; // Partition read error
	}

	if (slot == SLOT_A) {
		ivf.slot_a_validity = SLOT_INVALID_FLAG;
	} else if (slot == SLOT_B) {
		ivf.slot_b_validity = SLOT_INVALID_FLAG;
	} else {
		return -1; // Invalid slot parameter
	}

	return ivf_write(&ivf); // Return write result
}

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
int32_t ota_get_slot_bootable_state(int32_t slot) {
	ota_ivf ivf;
	uint32_t slot_validity = 0xFF;
	if (ivf_read(&ivf) != 0) {
		return -1; // Partition read error
	}
	switch (slot) {
	case SLOT_A:
		slot_validity = ivf.slot_a_validity;
		break;
	case SLOT_B:
		slot_validity = ivf.slot_b_validity;
		break;
	case SLOT_R:
		slot_validity = ivf.slot_r_validity;
		break;
	default:
		OTA_LOGERR("Invalid slot parameter %d\n", slot);
		return -1; // Invalid slot parameter
	}

	switch (slot_validity) {
	case SLOT_VALID_FLAG:
		return SLOT_BOOTABLE;
	case SLOT_INVALID_FLAG:
		return SLOT_UNBOOTABLE;
	default:
		OTA_LOGWARN("Corrupted slot validity 0x%x\n", slot_validity)
		return -1; // Invalid slot validity
	}
}

int32_t ota_mark_slot_boot_successful(int32_t slot) {
	ota_ivf ivf;
	if (ivf_read(&ivf) != 0) {
		return -1; // Partition read error
	}

	switch (slot) {
	case SLOT_A:
		ivf.slot_a_validity = SLOT_VALID_FLAG;
		break;
	case SLOT_B:
		ivf.slot_b_validity = SLOT_VALID_FLAG;
		break;
	case SLOT_R:
		ivf.slot_r_validity = SLOT_VALID_FLAG;
		break;
	default:
		OTA_LOGWARN("Invalid slot %d\n", slot)
		return -1;
	}

	return ivf_write(&ivf); // Return write result
}

int32_t ota_get_slot_boot_success_state(int32_t slot) {

	ota_slot_bootable bootable;

	bootable = ota_get_slot_bootable_state(slot);
	switch (bootable) {
	case SLOT_BOOTABLE:
		return 1;
	case SLOT_UNBOOTABLE:
		return 0;
	default:
		return -1;
	}
}

int32_t ota_set_slotmeta_to_default(void) {
	ota_ivf ivf;
	memset(&ivf, 0, sizeof(ivf));

	ivf.jump_flag = JUMP_SLOT_A_FLAG;
	ivf.slot_a_validity = SLOT_VALID_FLAG;
	ivf.slot_b_validity = SLOT_VALID_FLAG;
	ivf.slot_r_validity = SLOT_VALID_FLAG;
	ivf.try_limit = IVF_DEFAULT_TRY_LIMIT;

	return ivf_write(&ivf); // Write the initialized IVT
}

int32_t ota_get_slot_num(void) {
	return 2; // Fixed number of slots (A and B)
}
#endif
