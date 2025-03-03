/***
 *                     COPYRIGHT NOTICE
 *            Copyright (C) 2019 -2024, Horizon Robotics Co., Ltd.
 *                   All rights reserved.
 ***/

/**
 * @file ham_restart.h
 *
 * @NO{S17E09C01I}
 * @ASIL{B}
 */

#ifndef __HAM_RESTART_H
#define __HAM_RESTART_H
#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <ha/ham.h>

int ham_server_stop(void);
int ham_server_restart(char *process_name, char *script_name);

#endif /*__HAM_RESTART_H*/
