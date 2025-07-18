#ifndef TIMESYNC_SAMPLE_H
#define TIMESYNC_SAMPLE_H

#include <stdio.h>
#include <signal.h>
#include <stdlib.h>
#include <math.h>
#include <limits.h>
#include <string.h>
#include <logging.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <time.h>
#include <arpa/inet.h>
#include "gps_time.h"
#include "hb_ipcf_hal.h"
#include "ipcf_hal_errno.h"
#include "hobot_clock_hal.h"

//#define LOG_TAG "Timesync"

#define GET_UTC_DELAY_LIMIT 800000000
#define MS_PERSEC        1000

#define US_IN_SEC       1000000LL        /* microseconds in a second */
#define HWTS_KP_SCALE 0.7
#define HWTS_KI_SCALE 0.3
#define SWTS_KP_SCALE 0.1
#define SWTS_KI_SCALE 0.001
#define MAX_KP_NORM_MAX 1.0
#define MAX_KI_NORM_MAX 2.0
#define FREQ_EST_MARGIN 0.001
#define KP 0.7
#define KI 0.3
#define MAX_PPS_PATH 60
#define NS_PER_SEC 1000000000L

enum servo_state {
    SERVO_UNLOCKED,
    SERVO_JUMP,
    SERVO_LOCKED,
    SERVO_LOCKED_STABLE,
};

struct pi_servo {
    int64_t offset[2];
    uint64_t local[2];
    double drift;
    double kp;
    double ki;
    double last_freq;
    int count;
    /* configuration: */
    double configured_pi_kp;
    double configured_pi_ki;
    double configured_pi_kp_scale;
    double configured_pi_kp_exponent;
    double configured_pi_kp_norm_max;
    double configured_pi_ki_scale;
    double configured_pi_ki_exponent;
    double configured_pi_ki_norm_max;

    double max_frequency;
    double step_threshold;
    double first_step_threshold;
    int first_update;
    int64_t offset_threshold;
};

typedef struct tsync_pack{
    struct timespec rtc_ts;
    struct timespec phc_ts;
    uint32_t checksum;
}tp_type;
#endif /*TIMESYNC_SAMPLE_H*/
