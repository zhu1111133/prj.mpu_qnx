/**
 * @file veeprom.h
 *
 * @NO{S21E03C04U}
 *
 * @ASIL{QM}
 *
 *    COPYRIGHT NOTICE
 *    Copyright 2023 Horizon Robotics, Inc.
 *    All rights reserved.
 */
#ifndef _VEEPROM_H_
#define _VEEPROM_H_

/* OTA related flag bytes is between 512-1024 offset */

#define VEEPROM_OTA_STAT_OFFSET \
	(1024) /**< offset 0f OTA status in the veeprom partition */
#define VEEPROM_OTA_STAT_SIZE \
	(2048) /**< size of OTA status in the veeprom partition */

#define VEEPROM_RECOVERY_STAT_OFFSET \
	(VEEPROM_OTA_STAT_OFFSET +   \
	 VEEPROM_OTA_STAT_SIZE) /**< offset 0f recovery information in the veeprom partition */
#define VEEPROM_RECOVERY_STAT_SIZE \
	(128) /**< size 0f recovery information in the veeprom partition */

#define VEEPROM_ANTI_VER_OFFSET         \
	(VEEPROM_RECOVERY_STAT_OFFSET + \
	 VEEPROM_RECOVERY_STAT_SIZE) /**< offset 0f antirollback information in the veeprom partition*/
#define VEEPROM_ANTI_VER_SIZE \
	16 /**< size 0f antirollback information in the veeprom partition*/

#define VEEPROM_MAX_SIZE 1024 /**< size 0f the veeprom partition*/

#endif // _VEEPROM_H_
