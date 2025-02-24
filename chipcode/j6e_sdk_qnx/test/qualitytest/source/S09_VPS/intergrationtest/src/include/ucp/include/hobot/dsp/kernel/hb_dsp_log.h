// Copyright (c) 2022 Horizon Robotics.All Rights Reserved.
//
// The material in this file is confidential and contains trade secrets
// of Horizon Robotics Inc. This is proprietary information owned by
// Horizon Robotics Inc. No part of this work may be disclosed,
// reproduced, copied, transmitted, or used in any way for any purpose,
// without the express written permission of Horizon Robotics Inc.

#ifndef _HB_DSP_LOG_H_
#define _HB_DSP_LOG_H_

#include <stdio.h>
#include <string.h>

#include <condition_variable>
#include <fstream>
#include <iostream>
#include <thread>

#include "hobot/hb_dsp_def.h"
#include "dsp_log.h"

enum DSPLogLevel {
  HB_DSP_LOG_NONE = 0,
  HB_DSP_LOG_DEBUG,
  HB_DSP_LOG_INFO,
  HB_DSP_LOG_WARNING,
  HB_DSP_LOG_ERROR,
  HB_DSP_LOG_ALWAYS
};

extern int8_t global_dnn_log_level;
#define hb_dsp_set_log_level(level) \
  { global_dnn_log_level = level; }

#define STRINGIZE_NO_EXPANSION(x) #x
#define STRINGIZE(x) STRINGIZE_NO_EXPANSION(x)
// __FILE__ is not directly used here, get basename from path
// involve function call
#define HERE "%s:" STRINGIZE(__LINE__)

#define RED_PRINT_START "\033[31m "
#define RED_PRINT_END " \033[0m\n"

// %lu is placeholder for timestamp
// S means start, E means end
#define L_DEBUG_S "[D][DSP][" HERE "](%u) "
#define L_INFO_S "[I][DSP][" HERE "](%u) "
#define L_WARNING_S "[W][DSP]" HERE "](%u) "
#define L_ERROR_S RED_PRINT_START "[E][DSP][" HERE "](%u) "
#define L_ALWAYS_S "[A][DSP]" HERE "](%u) "

#define L_DEFAULT_END "\n"
#define L_DEBUG_E L_DEFAULT_END
#define L_INFO_E L_DEFAULT_END
#define L_WARNING_E L_DEFAULT_END
#define L_ERROR_E RED_PRINT_END
#define L_ALWAYS_E L_DEFAULT_END

// get vdsp cycle and file basename involve function call
#define fprintf_internal(format, filename, ...)                \
  do {                                                         \
    uint32_t cur_cy;                                           \
    HB_DSP_TIME_STAMP(cur_cy);                                 \
    char const *const base_name{strrchr(filename, '/') + 1};   \
    DSP_INFO(format, base_name, cur_cy, ##__VA_ARGS__); \
  } while (0)

#define THREAD_SAFE_LOG(log_level, log_tag_s, log_tag_e, format, ...)          \
  do {                                                                         \
    if (log_level >= global_dnn_log_level || log_level == HB_DSP_LOG_ALWAYS) { \
      fprintf_internal(                                                        \
          log_tag_s "" format "" log_tag_e, "/" __FILE__, ##__VA_ARGS__);      \
    }                                                                          \
  } while (0)

#define DSP_LOG(log_level, log_tag_s, log_tag_e, ...) \
  THREAD_SAFE_LOG(log_level, log_tag_s, log_tag_e, ##__VA_ARGS__)

#define DSP_LOGD(...) \
  DSP_LOG(HB_DSP_LOG_DEBUG, L_DEBUG_S, L_DEBUG_E, ##__VA_ARGS__)

#define DSP_LOGI(...) \
  DSP_LOG(HB_DSP_LOG_INFO, L_INFO_S, L_INFO_E, ##__VA_ARGS__)

#define DSP_LOGW(...) \
  DSP_LOG(HB_DSP_LOG_WARNING, L_WARNING_S, L_WARNING_E, ##__VA_ARGS__)

#define DSP_LOGE(...) \
  DSP_LOG(HB_DSP_LOG_ERROR, L_ERROR_S, L_ERROR_E, ##__VA_ARGS__)

#define DSP_LOGA(...) \
  DSP_LOG(HB_DSP_LOG_ALWAYS, L_ALWAYS_S, L_ALWAYS_E, ##__VA_ARGS__)

#endif  // _HB_DSP_LOG_H_
