//coverity[misra_c_2012_directive_4_10_violation:SUPPRESS],  ## violation reason SYSSW_V_4.10_01
//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/************************************************************************
 *                     COPYRIGHT NOTICE
 *            Copyright 2023 Horizon Robotics, Inc.
 *                   All rights reserved.
 *************************************************************************/
#ifndef __MESSAGE_H__
#define __MESSAGE_H__
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

int32_t server_socket_init(void);
int32_t client_socket_init(void);
int32_t bridge_socket_init(void);
char *HB_POWMAN_SOCKET_PATH(void);

#endif
