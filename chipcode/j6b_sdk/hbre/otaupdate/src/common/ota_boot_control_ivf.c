#ifdef OTA_USE_IVF
/**
 * @file ota_boot_control_ivf.c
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

static int32_t ivf_read(ota_ivf *ivf) {
	//coverity[misra_c_2012_rule_5_7_violation:SUPPRESS], ## violation reason SYSSW_V_5.7_01
	FILE *file = fopen(IVF_PARTITION_PATH, "rb");

	if (file == NULL) {
		OTA_LOGERR("open ivf partition failed!\n");
		return -1;
	};
	// coverity[cert_env33_c_violation:SUPPRESS]
	// coverity[cert_err33_c_violation:SUPPRESS]
	size_t result = fread(ivf, sizeof(ota_ivf), 1, file);

	if (ivf->jump_flag != JUMP_SLOT_A_FLAG && ivf->jump_flag != JUMP_SLOT_B_FLAG) {
		OTA_LOGERR("Invalid IVF jump flag: %x\n", ivf->jump_flag);
		OTA_LOGERR("Please reset to reconstruct the IVF\n");
		(void)fclose(file);
		return -2;
	}

	OTA_LOGINFO("ivf.jump_flag 0x%x, ivf.slot_a_validity 0x%x, ivf.slot_b_validity 0x%x, ivf.slot_r_validity 0x%x, ivf.try_limit 0x%x\n",\
		ivf->jump_flag, ivf->slot_a_validity, ivf->slot_b_validity, ivf->slot_r_validity, ivf->try_limit);
	(void)fclose(file);

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	return (result == 1) ? 0 : -1;
}

// Helper function to write IVF to partition
static int32_t ivf_write(ota_ivf *ivf) {
	int ret = -1;

	ivf->ivf_flag = 0xD8U;
	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ivf->crc32 = CRC32((uint8_t *)ivf, sizeof(ota_ivf) - sizeof(ivf->crc32) - sizeof(ivf->cmac));

	//coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
	ret = ota_write_flashcmd(MISC_WRITE_CMD, (char *)ivf, sizeof(ota_ivf), (uint32_t)0U);
	if (ret < 0 ) {
		OTA_LOGERR("IVF write failed, ret %d\n", ret);
	}
	return ret;
}

int32_t ota_get_next_expected_slot(void) {
	ota_ivf ivf;
	if (ivf_read(&ivf) != 0) {
		OTA_LOGERR("IVF partition read error.\n");
		return -1; // Partition read error
	}

	if (ivf.jump_flag == JUMP_SLOT_A_FLAG) {
                //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		return SLOT_A; // Slot A
	} else if (ivf.jump_flag == JUMP_SLOT_B_FLAG) {
                //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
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

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (slot == SLOT_A) {
		ivf.jump_flag = JUMP_SLOT_A_FLAG;
		ivf.slot_a_validity = SLOT_VALID_FLAG;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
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

	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
	if (slot == SLOT_A) {
		ivf.slot_a_validity = SLOT_INVALID_FLAG;
	//coverity[misra_c_2012_rule_10_4_violation:SUPPRESS], ## violation reason SYSSW_V_10.4_01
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
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_get_slot_bootable_state(int32_t slot) {
	ota_ivf ivf;
	uint32_t slot_validity = 0xFFU;
	if (ivf_read(&ivf) != 0) {
		return -1; // Partition read error
	}
	switch (slot) {
	case (int32_t)SLOT_A:
		slot_validity = ivf.slot_a_validity;
		break;
	case (int32_t)SLOT_B:
		slot_validity = ivf.slot_b_validity;
		break;
	case (int32_t)SLOT_R:
		slot_validity = ivf.slot_r_validity;
		break;
	default:
		OTA_LOGERR("Invalid slot parameter %d\n", slot);
		return -1; // Invalid slot parameter
	}

	switch (slot_validity) {
	case SLOT_VALID_FLAG:
                //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
		return SLOT_BOOTABLE;
	case SLOT_INVALID_FLAG:
                //coverity[misra_c_2012_rule_10_3_violation:SUPPRESS], ## violation reason SYSSW_V_10.3_03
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
	case (int32_t)SLOT_A:
		if (SLOT_VALID_FLAG == ivf.slot_a_validity)
			return 0;
		ivf.slot_a_validity = SLOT_VALID_FLAG;
		break;
	case (int32_t)SLOT_B:
		if (SLOT_VALID_FLAG == ivf.slot_b_validity)
			return 0;
		ivf.slot_b_validity = SLOT_VALID_FLAG;
		break;
	case (int32_t)SLOT_R:
		if (SLOT_VALID_FLAG == ivf.slot_r_validity)
			return 0;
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

	//coverity[misra_c_2012_rule_10_5_violation:SUPPRESS], ## violation reason SYSSW_V_10.5.01
	bootable = (ota_slot_bootable)ota_get_slot_bootable_state(slot);
	switch (bootable) {
	case SLOT_BOOTABLE:
		return 1;
	case SLOT_UNBOOTABLE:
		return 0;
	default:
		return -1;
	}
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_set_slotmeta_to_default(void) {
	ota_ivf ivf;
	memset(&ivf, 0, sizeof(ivf));

	ivf.jump_flag = JUMP_SLOT_A_FLAG;
	ivf.slot_a_validity = SLOT_VALID_FLAG;
	ivf.slot_b_validity = SLOT_VALID_FLAG;
	ivf.slot_r_validity = SLOT_VALID_FLAG;
	ivf.try_limit = IVF_DEFAULT_TRY_LIMIT;

	return ivf_write(&ivf); // Write the initialized IVF
}

//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_03
int32_t ota_get_slot_num(void) {
	return 2; // Fixed number of slots (A and B)
}
#endif
