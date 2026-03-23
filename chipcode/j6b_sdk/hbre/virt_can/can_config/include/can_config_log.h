//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/

/**
 * @file can_config.cpp
 * @author hongxiao.liang <hongxiao.liang@horizon.ai>
 * @brief can channel configuration send to mcu
 *
 * 
 * @version 1.0
 * @date 2023.09.08
 */
/******************************************************************************/
/*----------------------------------Includes----------------------------------*/
/******************************************************************************/
#ifndef CAN_HAL_LOG_H
#define CAN_HAL_LOG_H
#include <linux/types.h>
#include <log.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <libgen.h>
#include <pthread.h>

#ifdef LOG_TAG
#undef LOG_TAG
#define LOG_TAG "CAN_HAL"
#endif
#define LOGLEVEL_ENV "CAN_HAL_DEBUG_LEVEL"  ///< setup by json
#define STRINGIZE_NO_EXPANSION(x) #x
#define STRINGIZE(x) STRINGIZE_NO_EXPANSION(x)
#define FILENAME basename((char *)__FILE__)
#define HERE "%s" ":" STRINGIZE(__LINE__)
#define L_INFO "[INFO][" HERE "] "
#define L_WARNING "[WARNING][" HERE "] "
#define L_ERROR "[ERROR][" HERE "] "
#define L_DEBUG "[DEBUG][" HERE "] "
#define L_FILE "[FILE][" HERE "] "
#define FILE_NAME_HEAD "/userdata/hbcanhal.log"
enum {
  LOG_VERBOSE = 0,
  LOG_DEBUG,
  LOG_INFO,
  LOG_WARNING,
  LOG_ERROR,
  LOG_LEVEL_MAX
};
void CAN_HAL_PRINT(const char *fmt, ...);
void CAN_HAL_LOGERR(const char *fmt, ...);
void CAN_HAL_LOGWARN(const char *fmt, ...);
void CAN_HAL_LOGINFO(const char *fmt, ...);
void CAN_HAL_LOGFILE(const char *fmt, ...);
void CAN_HAL_LOGDEBUG(const char *fmt, ...);
void CAN_HAL_print(const char *buf, int len, const char *fmt, ...);
void CAN_HAL_LOGRatelimited(int level, const char *fmt, ...);
static inline int32_t get_log_level(void) {
  static int32_t debug_flag = -1;
  const char *dbg_env;
  int32_t ret;

  if (debug_flag >= 0) {
    return debug_flag;
  } else {
    dbg_env = getenv(LOGLEVEL_ENV);
    if (dbg_env != NULL) {
      ret = atoi(dbg_env);
      if (ret <= 0) {
        debug_flag = 0;
      } else {
        debug_flag = ret;
      }
    } else {
      debug_flag = 0;
    }
  }
  return debug_flag;
}

inline int64_t get_current_time_us(void) {
  int64_t usec = 0;
  struct timeval tv;
  if (0 == gettimeofday(&tv, NULL)) {
    usec = tv.tv_sec * 1000000 + tv.tv_usec;
  }
  return usec;
}

inline int64_t get_current_time_ms(void) {
  int64_t msec = 0;
  msec = get_current_time_us() / 1000;
  return msec;
}


#ifndef pr_fmt
#define pr_fmt(fmt) fmt
#endif

#define CAN_HAL_LOGERR(fmt, ...)                                        \
  do {                                                                  \
    fprintf(stderr, L_ERROR "" pr_fmt(fmt), FILENAME, ##__VA_ARGS__);   \
    ALOGE(L_ERROR "" fmt, FILENAME, ##__VA_ARGS__);                     \
  } while (0);
#define CAN_HAL_LOGWARN(fmt, ...)                                       \
  do {                                                                  \
    fprintf(stdout, L_WARNING "" pr_fmt(fmt), FILENAME, ##__VA_ARGS__); \
    ALOGW(L_WARNING "" fmt, FILENAME, ##__VA_ARGS__);                   \
  } while (0);
#define CAN_HAL_LOGINFO(fmt, ...)                                       \
  do {                                                                  \
    int loglevel = get_log_level();                                     \
    if (loglevel < LOG_INFO || loglevel == LOG_INFO) {                  \
      fprintf(stdout, L_INFO "" pr_fmt(fmt), FILENAME, ##__VA_ARGS__);  \
      ALOGD(L_INFO "" fmt, FILENAME, ##__VA_ARGS__);                    \
    }                                                                   \
  } while (0);
#define CAN_HAL_LOGDEBUG(fmt, ...)                                      \
  do {                                                                  \
    int loglevel = get_log_level();                                 \
    if (loglevel < LOG_DEBUG || loglevel == LOG_DEBUG) {                                                \
      fprintf(stdout, L_DEBUG "" pr_fmt(fmt), FILENAME, ##__VA_ARGS__); \
      ALOGD(L_DEBUG "" fmt, FILENAME, ##__VA_ARGS__);                   \
    }                                                                   \
  } while (0);
#define CAN_HAL_LOGFILE(fmt, ...)                                       \
  do {                                                                  \
    char timeBuf[32];                                                   \
    FILE *fp = fopen(FILE_NAME_HEAD, "a+");                             \
    if (fp == NULL) break;                                              \
    time_t when = time(NULL);                                           \
    struct tm* ptm = localtime(&when);                                  \
    strftime(timeBuf, sizeof(timeBuf), "%m-%d %H:%M:%S", ptm);          \
    fprintf(fp, "%s PID(%-5d) " L_FILE "" pr_fmt(fmt), timeBuf,         \
              getpid(), FILENAME, ##__VA_ARGS__);                       \
    fclose(fp);                                                         \
  } while (0);
#define CAN_HAL_print(buf, len, fmt, ...)                                     \
  do {                                                                        \
    if (1) {                                 \
      fprintf(stdout, L_DEBUG "" pr_fmt(fmt), FILENAME, ##__VA_ARGS__);        \
      ALOGD(L_DEBUG "" fmt, FILENAME, ##__VA_ARGS__);                          \
      if (1) {                                                    \
        int i = 0, j = 0;                                                     \
        int m = 16;                                                           \
        int mul = len / m;                                                    \
        int remain = len % m;                                                 \
        char tmp_buf[256];                                                    \
        int tmp_len = 0;                                                      \
        for (i = 0; i < mul; i++) {                                           \
          CAN_HAL_LOGDEBUG(                                                    \
              "0x%04x: %02X %02X %02X %02X %02X %02X %02X %02X "              \
              "%02X %02X %02X %02X %02X %02X %02X %02X\n", i * m,             \
              buf[i * m + 0], buf[i * m + 1], buf[i * m + 2],                 \
              buf[i * m + 3], buf[i * m + 4], buf[i * m + 5], buf[i * m + 6],  \
              buf[i * m + 7], buf[i * m + 8], buf[i * m + 9], buf[i * m + 10], \
              buf[i * m + 11], buf[i * m + 12], buf[i * m + 13],              \
              buf[i * m + 14], buf[i * m + 15]);                              \
        }                                                                     \
        if (remain > 0) {                                                     \
          for (j = 0; j < remain; j++) {                                      \
            tmp_len += snprintf(&tmp_buf[tmp_len], sizeof(tmp_buf) - tmp_len, \
            "%02X ", buf[mul * m + j]);                                       \
          }                                                                   \
          CAN_HAL_LOGDEBUG("0x%04x: %s\n", (mul * m), tmp_buf);                \
        }                                                                     \
      }                                                                       \
    }                                                                         \
  } while (0);
#define CAN_HAL_print_timestamp(fmt)                             \
  do {                                                           \
    int loglevel = check_debug_level();                          \
    int64_t timestamp = get_current_time_ms();                   \
    if (loglevel == 5) {                                         \
      CAN_HAL_LOGINFO(pr_fmt(fmt) "timestamp[%ld]\n", timestamp);\
    }                                                            \
  } while (0);

struct ratelimit_state_user {
  pthread_mutex_t lock; /* protect the state */
  int interval;
  int burst;
  int printed;
  int missed;
  int64_t begin;
};
inline int __ratelimit_user(struct ratelimit_state_user *rs, const char *file,
                            const char *func, const int line) {
  int ret = 0;
  if (!rs->interval || !file || !func)
    return 1;

  if (0 != pthread_mutex_trylock(&rs->lock))
    return 0;
  if (!rs->begin)
    rs->begin = get_current_time_ms();
  if ((rs->begin + rs->interval) < get_current_time_ms()) {
    if (rs->missed) {
      fprintf(stdout, "[WARNING]" "[%s:%d] %s %d callbacks suppressed.\n",
              file, line, func, rs->missed);
      ALOGW("[WARNING]" "[%s:%d] %s %d callbacks suppressed.\n",
            file, line, func, rs->missed);
      rs->missed = 0;
    }
    rs->begin   = get_current_time_ms();
    rs->printed = 0;
  }
  if (rs->burst && rs->burst > rs->printed) {
    rs->printed++;
    ret = 1;
  } else {
    rs->missed++;
    ret = 0;
  }
  pthread_mutex_unlock(&rs->lock);
  return ret;
}

#define RATELIMIT_INTERVAL_DEFAULT (60 * 1000)  // Interval Time (ms)
#define RATELIMIT_BURST_DEFAULT    5            // Limit Times 5times/60s
#define RATELIMIT_STATE_INIT_USER(name, interval_init, burst_init) {  \
    .lock     = PTHREAD_MUTEX_INITIALIZER,                            \
    .interval = interval_init,                                        \
    .burst    = burst_init,                                           \
  }
#define DEFINE_RATELIMIT_STATE_USER(name, interval_init, burst_init)  \
  struct ratelimit_state_user name =                                  \
    RATELIMIT_STATE_INIT_USER(name, interval_init, burst_init)        \

/* SPI log ratelimited print */
#define CAN_HAL_LOGRatelimited(level, fmt, ...) ({                  \
  static DEFINE_RATELIMIT_STATE_USER(_rs,                           \
              RATELIMIT_INTERVAL_DEFAULT,                           \
              RATELIMIT_BURST_DEFAULT);                             \
  if (__ratelimit_user(&_rs, FILENAME, __func__, __LINE__)) {       \
    switch (level) {                                                \
      case LOG_VERBOSE: CAN_HAL_LOGFILE(fmt, ##__VA_ARGS__); break; \
      case LOG_DEBUG:   CAN_HAL_LOGDEBUG(fmt, ##__VA_ARGS__); break;\
      case LOG_INFO:    CAN_HAL_LOGINFO(fmt, ##__VA_ARGS__); break; \
      case LOG_WARNING: CAN_HAL_LOGWARN(fmt, ##__VA_ARGS__); break; \
      case LOG_ERROR:   CAN_HAL_LOGERR(fmt, ##__VA_ARGS__); break;  \
      default: break;                                               \
    }                                                               \
  }                                                                 \
  })

#endif
