//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file camera_sys.c
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */


#define pr_mod	"camera_sys"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#include "hb_camera_error.h"

#include "camera_log.h"
#include "camera_sys.h"


/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get board_d for system
 *
 * @return 0:Success-board id read return, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
 //coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_sys_get_board_id(void)
{
	int32_t ret;
#ifdef CAM_CONFIG_BOARD_ID_PATH
	int32_t board_id_fd;
	char board_id[32];

	board_id_fd = open(CAM_CONFIG_BOARD_ID_PATH, O_RDONLY);
	if (board_id_fd < 0) {
		cam_err("open %s failed %d\n", CAM_CONFIG_BOARD_ID_PATH, board_id_fd);
		return -HBN_STATUS_CAM_NOT_PERM;
	}
	ret = (int32_t)read(board_id_fd, board_id, sizeof(board_id));
	if (ret < 0) {
		cam_err("read %d error %d\n", board_id_fd, ret);
		close(board_id_fd);
		return -HBN_STATUS_CAM_NOT_PERM;
	}
	//coverity[misra_c_2012_rule_21_7_violation:SUPPRESS], ## violation reason SYSSW_V_21.7_01
	ret = atoi(board_id);
	close(board_id_fd);
#else
	cam_err("board_id get failed: not support\n");
	return -HBN_STATUS_CAM_NOT_SUPPORT;
#endif
	return ret;
}

/**
 * @NO{S10E02C07}
 * @ASIL{B}
 * @brief get system real time as timespec
 *
 * @param[out] ts: struct timespec to store
 *
 * @return 0:Success, <0:Failure
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
//coverity[misra_c_2012_rule_8_7_violation:SUPPRESS], ## violation reason SYSSW_V_8.7_01
int32_t camera_sys_gettime_ts(struct timespec *ts)
{
	if (ts == NULL)
		return -HBN_STATUS_CAM_INVALID_NULL_PTR;
	return clock_gettime(CLOCK_REALTIME, ts);
}

/**
 * @NO{S10E01C02}
 * @ASIL{B}
 * @brief get system monotonic time as us
 *
 * @return system startup time unit us
 *
 * @data_read None
 * @data_updated None
 * @compatibility None
 *
 * @callgraph
 * @callergraph
 * @design
 */
uint64_t camera_sys_gettime_us(void)
{
	struct timespec tp;
	uint64_t timeTmp;

	(void)clock_gettime(CLOCK_MONOTONIC_RAW, &tp);
	timeTmp = (((uint64_t)tp.tv_sec * CAMERA_TIME_CAL_UNIT_S2US)
		+ ((uint64_t)tp.tv_nsec / (CAMERA_TIME_CAL_UNIT_S2NS / CAMERA_TIME_CAL_UNIT_S2US)));

	return timeTmp;
}
