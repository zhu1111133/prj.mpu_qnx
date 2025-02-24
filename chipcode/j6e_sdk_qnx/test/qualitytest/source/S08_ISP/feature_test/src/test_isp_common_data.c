#include <unistd.h>
#include <stdio.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <time.h>
#include <stdlib.h>
#include <string.h>

#include "test_isp_common_data.h"


tool_event_t *vpm_isp_event;


vio_test_common_context_t   g_vio_ctx = { 0 };
test_isp_tuning_t    g_tuning_ctx = { 0 };
calib_parameter_t    g_calib_parame = { 0 };
command_parameter_t  g_command_parame = { 0 };
hardware_parameter_t g_hardware_parame = { 0 };