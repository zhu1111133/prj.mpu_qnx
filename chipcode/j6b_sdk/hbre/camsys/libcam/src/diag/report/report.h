//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/***************************************************************************
 *                      COPYRIGHT NOTICE
 *             Copyright 2020 Horizon Robotics, Inc.
 *                     All rights reserved.
 ***************************************************************************/

/**
 * @file report.h
 *
 * @NO{S10E02C07}
 * @ASIL{B}
 */

#ifndef DIAG_REPORT_REPORT_H_
#define DIAG_REPORT_REPORT_H_

#include <pthread.h>
#include "cam_diag.h"

#ifdef __cplusplus
extern "C" {
#endif

#define CAM_DIAG_SERDES_BASE		0xC010u
#define CAM_DIAG_SENSOR_BASE		0xC000u
#define CAM_DIAG_POC_BASE		0xC020u
#define CAM_DIAG_SER_BASE		0xC030u
#define CAM_DIAG_TXS_BASE		0xC040u

#define CAM_DIAG_REPORT_TH	"cam_report"
typedef struct cam_diag_mapping_info {
	uint16_t module_id;
	uint16_t event_id;
} cam_diag_map_s;

void report_enqueue(struct cam_report *report, diag_node_info_t *node);
//diag_node_info_t *report_dequeue(struct cam_report *report);

int32_t cam_diag_mapping(uint32_t diag_id, cam_diag_map_s *map_info, void *spec_mapping);
void diag_report_create(cam_report_s *report);
int32_t diag_report_init(cam_report_s *report);
int32_t diag_report_deinit(cam_report_s *report);
int32_t diag_report_destroy(cam_report_s *report);

#ifdef __cplusplus
}
#endif
#endif  // DIAG_REPORT_REPORT_H_
