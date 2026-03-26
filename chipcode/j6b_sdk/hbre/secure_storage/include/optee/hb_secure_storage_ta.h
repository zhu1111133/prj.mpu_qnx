//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2023 -2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 ***/
/**
 * @file hb_secure_storage_ta.h
 *
 * @NO{S06E05C10}
 * @ASIL{B}
 */
/* UUID of the secure storage trusted application */
#ifndef HB_SECURE_STORAGE_TA_H
#define HB_SECURE_STORAGE_TA_H

#define TA_SECSTOR_UUID \
	{ 0x7e53c7a0, 0xd449, 0x423e, \
		{ 0x8d, 0xce, 0x7c, 0xb7, 0x94, 0x23, 0x6d, 0xdd } }

/**
 * @def TA_SECSTOR_CMD_CREATE
 * in	params[0].value a:storage_type, b:flag
 * in	params[1].memref filename
 * in	params[2].memref initial data
 * out	params[3] (value) a: object, b: unused
 */
#define TA_SECSTOR_CMD_CREATE		0x0

/**
 * @def TA_SECSTOR_CMD_OPEN
 * in	param[0].value a: storage_type, b: flag
 * in	param[1].memref filename
 * out	param[2].value a: object, b: unused
 */
#define TA_SECSTOR_CMD_OPEN		0x1

/**
 * @def TA_SECSTOR_CMD_CLOSE
 * in	param[0].value a: object, b: unused
 */
#define TA_SECSTOR_CMD_CLOSE		0x2

/**
 * @def TA_SECSTOR_CMD_READ
 * in	param[0].value a: object, b: read count
 * out	param[1].memref buffer
 */
#define TA_SECSTOR_CMD_READ		0x3

/**
 * @def TA_SECSTOR_CMD_WRITE
 * in	param[0].value a: object, b: unused
 * in	param[1].memref buffer
 */
#define TA_SECSTOR_CMD_WRITE		0x4

/**
 * @def TA_SECSTOR_CMD_SEEK
 * in	param[0].value a: object, b: offset
 * in	param[1].value a: whence, b: unused
 */
#define TA_SECSTOR_CMD_SEEK		0x5

/**
 * @def TA_SECSTOR_CMD_DELETE
 * param[0].value a: object, b: unused
 */
#define TA_SECSTOR_CMD_DELETE		0x6

/**
 * @def TA_SECSTOR_CMD_RENAME
 * param[0].value a: object, b: unused
 * param[1].memref new filename
 */
#define TA_SECSTOR_CMD_RENAME		0x7

/**
 * @def TA_SECSTOR_CMD_TRUNCATE
 * param[0].value a: object, b: len
 */
#define TA_SECSTOR_CMD_TRUNCATE		0x8
#endif //HB_SECURE_STORAGE_TA_H
