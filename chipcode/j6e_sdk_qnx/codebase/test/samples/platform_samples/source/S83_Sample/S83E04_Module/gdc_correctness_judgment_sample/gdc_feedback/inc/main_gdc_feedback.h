/***************************************************************************
* COPYRIGHT NOTICE
* Copyright 2024 Horizon Robotics, Inc.
* All rights reserved.
***************************************************************************/
#ifndef MAIN_GDC_FEEDBACK_H_
#define MAIN_GDC_FEEDBACK_H_

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <getopt.h>
#include <time.h>
#include <signal.h>
#include <pthread.h>
#include <dirent.h>
#include <math.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <arpa/inet.h>

#include "hb_vio_interface.h"
#include "./common_utils.h"
#include "hb_mem_mgr.h"

#define OK  (0)
#define ERR (-1)
#define gdc_print_err(format, ...) printf("[ERROR] gdc_feedback: "format"", ##__VA_ARGS__)
#define gdc_print_info(format, ...) printf("[INFO] gdc_feedback: "format"", ##__VA_ARGS__)

extern int end_flag;

extern char g_vpm_config[PATH_MAX];
extern char g_gdc_config[PATH_MAX];
extern char g_yuv_file[PATH_MAX];
extern int g_yuv_x_size;
extern int g_yuv_y_size;
extern int g_out_x_size;
extern int g_out_y_size;
extern int g_gdc_show;
extern int g_gdc_save;

extern int get_opts_for_gdc(int argc, char *argv[]);

#endif  // GDC_SAMPLE_INC_MAIN_GDC_H_
