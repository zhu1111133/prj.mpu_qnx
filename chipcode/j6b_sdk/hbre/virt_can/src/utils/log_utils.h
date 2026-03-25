//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/

#ifndef SRC_UTILS_LOG_UTILS_H_
#define SRC_UTILS_LOG_UTILS_H_
#include <chrono>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <sstream>
#include <cstring>
#include <string>
#include <type_traits>
#include "time_utils.h"
#ifdef SUPPORT_ALOG
#include <stdlib.h>
#define LOG_TAG "CANHAL"
#include "log.h"
#define ALOG_LOG_MAIN_BUFFER 0
#define ALOG_HLOG_LOG_LEVEL_DIFF 2
#endif

enum class CAN_LOG_LEVEL {
  log_trace = 0,
  log_debug,
  log_info,
  log_warn,
  log_err,
  log_critical,
  log_never
};

namespace hobot {
namespace canhal {

struct ProxyLogLevel {
 public:
  static ProxyLogLevel &ins() {
    //coverity[autosar_cpp14_a3_3_2_violation:SUPPRESS]
    static ProxyLogLevel proxy;
    return proxy;
  }

  int LOG_LEVEL() const { return CANHAL_LOG_LEVEL; }

 private:
  ProxyLogLevel() {
    const char *p = getenv("CAN_HAL_DEBUG_LEVEL");
    if (nullptr != p) {
      CANHAL_LOG_LEVEL = std::stoi(p, nullptr, 0);
    }
  }

 private:
  int CANHAL_LOG_LEVEL{static_cast<int>(CAN_LOG_LEVEL::log_info)};
};
}  // namespace canhal
}  // namespace hobot

inline const char *GET_FILE_NAME(const char *path) {
  const char *p = std::strrchr(path, '/');
  if (p) {
   //coverity[autosar_cpp14_m5_0_15_violation:SUPPRESS]
    return p + 1;
  }
  return path;
}

#ifdef SUPPORT_ALOG
#define CAN_LOG_T(CAN_LOG_FORMAT, ...)                                         \
  do {                                                                         \
    if (hobot::canhal::ProxyLogLevel::ins().LOG_LEVEL() <=                     \
        static_cast<int>(CAN_LOG_LEVEL::log_trace)) {                          \
      ALOGV("[%s:%d]:" CAN_LOG_FORMAT "\n", GET_FILE_NAME(__FILE__), __LINE__, \
            ##__VA_ARGS__);                                                    \
    }                                                                          \
  } while (0)

#define CAN_LOG_D(CAN_LOG_FORMAT, ...)                                         \
  do {                                                                         \
    if (hobot::canhal::ProxyLogLevel::ins().LOG_LEVEL() <=                     \
        static_cast<int>(CAN_LOG_LEVEL::log_debug)) {                          \
      ALOGD("[%s:%d]:" CAN_LOG_FORMAT "\n", GET_FILE_NAME(__FILE__), __LINE__, \
            ##__VA_ARGS__);                                                    \
    }                                                                          \
  } while (0)

#define CAN_LOG_I(CAN_LOG_FORMAT, ...)                                         \
  do {                                                                         \
    if (hobot::canhal::ProxyLogLevel::ins().LOG_LEVEL() <=                     \
        static_cast<int>(CAN_LOG_LEVEL::log_info)) {                           \
      ALOGI("[%s:%lu]:" CAN_LOG_FORMAT "\n", GET_FILE_NAME(__FILE__),(long unsigned int)__LINE__, \
            ##__VA_ARGS__);                                                    \
    }                                                                          \
  } while (0)

#define CAN_LOG_E(CAN_LOG_FORMAT, ...)                                         \
  do {                                                                         \
    if (hobot::canhal::ProxyLogLevel::ins().LOG_LEVEL() <=                     \
        static_cast<int>(CAN_LOG_LEVEL::log_err)) {                            \
      ALOGE("[%s:%d]:" CAN_LOG_FORMAT "\n", GET_FILE_NAME(__FILE__), __LINE__, \
            ##__VA_ARGS__);                                                    \
    }                                                                          \
  } while (0)

#define CAN_LOG_W(CAN_LOG_FORMAT, ...)                                         \
  do {                                                                         \
    if (hobot::canhal::ProxyLogLevel::ins().LOG_LEVEL() <=                     \
        static_cast<int>(CAN_LOG_LEVEL::log_warn)) {                           \
      ALOGW("[%s:%d]:" CAN_LOG_FORMAT "\n", GET_FILE_NAME(__FILE__), __LINE__, \
            ##__VA_ARGS__);                                                    \
    }                                                                          \
  } while (0)

#define CAN_LOG_C(CAN_LOG_FORMAT, ...)                                         \
  do {                                                                         \
    if (hobot::canhal::ProxyLogLevel::ins().LOG_LEVEL() <=                     \
        static_cast<int>(CAN_LOG_LEVEL::log_critical)) {                       \
      ALOGE("[%s:%d]:" CAN_LOG_FORMAT "\n", GET_FILE_NAME(__FILE__), __LINE__, \
            ##__VA_ARGS__);                                                    \
    }                                                                          \
  } while (0)

#else
#define CAN_LOG_D(CAN_LOG_FORMAT, ...)                                   \
  do {                                                                   \
    if (hobot::canhal::ProxyLogLevel::ins().LOG_LEVEL() <=               \
        static_cast<int>(CAN_LOG_LEVEL::log_debug)) {                    \
      fprintf(stdout, "[CANHAL][DEBUG][%s:%d][%s]:" CAN_LOG_FORMAT "\n", \
              GET_FILE_NAME(__FILE__), __LINE__,                         \
              TimeUtils::GetSystemTimeStr().c_str(), ##__VA_ARGS__);     \
    }                                                                    \
  } while (0)

#define CAN_LOG_T(CAN_LOG_FORMAT, ...)                                   \
  do {                                                                   \
    if (hobot::canhal::ProxyLogLevel::ins().LOG_LEVEL() <=               \
        static_cast<int>(CAN_LOG_LEVEL::log_trace)) {                    \
      fprintf(stdout, "[CANHAL][TRACE][%s:%d][%s]:" CAN_LOG_FORMAT "\n", \
              GET_FILE_NAME(__FILE__), __LINE__,                         \
              hobot::canhal::TimeUtils::GetSystemTimeStr().c_str(), ##__VA_ARGS__);     \
    }                                                                    \
  } while (0)

#define CAN_LOG_I(CAN_LOG_FORMAT, ...)                                  \
  do {                                                                  \
    if (hobot::canhal::ProxyLogLevel::ins().LOG_LEVEL() <=              \
        static_cast<int>(CAN_LOG_LEVEL::log_info)) {                    \
      fprintf(stdout, "[CANHAL][INFO][%s:%d][%s]:" CAN_LOG_FORMAT "\n", \
              GET_FILE_NAME(__FILE__), __LINE__,                        \
              hobot::canhal::TimeUtils::GetSystemTimeStr().c_str(), ##__VA_ARGS__);    \
    }                                                                   \
  } while (0)

#define CAN_LOG_E(CAN_LOG_FORMAT, ...)                                   \
  do {                                                                   \
    if (hobot::canhal::ProxyLogLevel::ins().LOG_LEVEL() <=               \
        static_cast<int>(CAN_LOG_LEVEL::log_err)) {                      \
      fprintf(stdout, "[CANHAL][ERROR][%s:%d][%s]:" CAN_LOG_FORMAT "\n", \
              GET_FILE_NAME(__FILE__), __LINE__,                         \
              hobot::canhal::TimeUtils::GetSystemTimeStr().c_str(), ##__VA_ARGS__);     \
    }                                                                    \
  } while (0)

#define CAN_LOG_W(CAN_LOG_FORMAT, ...)                                  \
  do {                                                                  \
    if (hobot::canhal::ProxyLogLevel::ins().LOG_LEVEL() <=              \
        static_cast<int>(CAN_LOG_LEVEL::log_warn)) {                    \
      fprintf(stdout, "[CANHAL][WARN][%s:%d][%s]:" CAN_LOG_FORMAT "\n", \
              GET_FILE_NAME(__FILE__), __LINE__,                        \
              hobot::canhal::TimeUtils::GetSystemTimeStr().c_str(), ##__VA_ARGS__);    \
    }                                                                   \
  } while (0)

#define CAN_LOG_C(CAN_LOG_FORMAT, ...)                                   \
  do {                                                                   \
    if (hobot::canhal::ProxyLogLevel::ins().LOG_LEVEL() <=               \
        static_cast<int>(CAN_LOG_LEVEL::log_critical)) {                 \
      fprintf(stdout, "[CANHAL][FATAL][%s:%d][%s]:" CAN_LOG_FORMAT "\n", \
              GET_FILE_NAME(__FILE__), __LINE__,                         \
              TimeUtils::GetSystemTimeStr().c_str(), ##__VA_ARGS__);     \
    }                                                                    \
  } while (0)

#endif

#endif  // SRC_UTILS_LOG_UTILS_H_
