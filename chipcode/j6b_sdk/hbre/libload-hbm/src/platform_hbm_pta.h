/**
 * @file platform_hbm_pta.h
 *
 * @NO{S06E03C07}
 *
 * @ASIL{B}
 *
 * COPYRIGHT NOTICE
 * Copyright 2023 Horizon Robotics, Inc.
 * All rights reserved.
 */
#ifndef HOBOT_LOAD_HBM_PTA_H
#define HOBOT_LOAD_HBM_PTA_H
/**
 * @def HB_LOAD_HBM_UUID
 * load_hbm pta uuid
 */
#define HB_LOAD_HBM_UUID                                               \
	{                                                              \
		0xebd5542f, 0x271d, 0x4b2e,                            \
		{                                                      \
			0x8e, 0x6b, 0x7c, 0xbc, 0x02, 0x80, 0xa1, 0x0b \
		}                                                      \
	}

/**
 * @def LOAD_HBM_PTA_NAME
 * load_hbm pta name
 */
#define LOAD_HBM_PTA_NAME "hb_load_hbm.pta"

/**
 * @def TA_LOAD_HBM_CMD_LAUNCH
 * read load_hbm cmd
 */
#define TA_LOAD_HBM_CMD_LAUNCH 0

#define TA_LOAD_HBM_CMD_TEST 2

#endif /*HOBOT_LOAD_HBM_PTA_H*/
