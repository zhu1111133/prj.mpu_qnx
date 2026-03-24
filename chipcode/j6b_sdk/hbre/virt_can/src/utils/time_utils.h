//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/

#ifndef SRC_UTILS_TIMEUTILS_H_
#define SRC_UTILS_TIMEUTILS_H_

#include <chrono>
#include <string>
#include <ctime>

namespace hobot {
namespace canhal {

typedef int64_t TimeStamp;

class TimeUtils {
 public:
  static TimeStamp GetTimeStampMS() {
    auto time_now = std::chrono::system_clock::now();
    auto time_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
        time_now.time_since_epoch());
    return time_ms.count();
  }

  static std::string GetSystemTimeStr() {
    TimeStamp timestampMilliseconds = GetTimeStampMS();
    std::tm datetime = getDateTimeFromMilliseconds(timestampMilliseconds);

    //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
    std::string date_ = std::to_string(datetime.tm_year + 1900)
                          + "-"
     //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
                          + std::to_string(datetime.tm_mon + 1)
                          + "-"
                          + std::to_string(datetime.tm_mday)
                          + " "
                          + std::to_string(datetime.tm_hour)
                          + ":"
                          + std::to_string(datetime.tm_min)
                          + ":"
                          + std::to_string(datetime.tm_sec)
                          + "."
                          + std::to_string(timestampMilliseconds % 1000);
    return date_;  
  }
  //coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
  static TimeStamp GetMonotonicMS() {
    auto time_now = std::chrono::steady_clock::now();
    auto time_ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                                              time_now.time_since_epoch());
    return time_ms.count();
  }

 private :
  static std::tm getDateTimeFromMilliseconds(long long milliseconds) {
    std::time_t seconds = milliseconds / 1000;
    std::tm timeinfo = *std::localtime(&seconds);
    auto milliseconds_duration = std::chrono::milliseconds(milliseconds % 1000);
    std::chrono::time_point<std::chrono::system_clock, std::chrono::milliseconds>
            milliseconds_tp(std::chrono::duration_cast<std::chrono::milliseconds>(milliseconds_duration));

     //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
     //coverity[autosar_cpp14_m5_0_6_violation:SUPPRESS]
    timeinfo.tm_sec += std::chrono::duration_cast<std::chrono::seconds>(milliseconds_tp.time_since_epoch()).count();
    std::mktime(&timeinfo);
    return timeinfo;
  }
};

}  // namespace canhal
}  // namespace hobot

#endif  // SRC_UTILS_TIMEUTILS_H_
