/*
 *    COPYRIGHT NOTICE
 *   Copyright 2024 Horizon Robotics, Inc.
 *    All rights reserved.
 */
#ifndef HB_FDT_SETUP_H
#define HB_FDT_SETUP_H

int j6_setup_scmi_info(void *blob);
int j6_early_setup_scmi_info(void *blob);
int board_domu_fdt_setup(int domuid);

#endif
