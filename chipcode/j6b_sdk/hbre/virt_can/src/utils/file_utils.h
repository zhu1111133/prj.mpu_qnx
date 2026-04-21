//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/

#ifndef SRC_UTILS_FILEUTILS_H_
#define SRC_UTILS_FILEUTILS_H_
#include <fstream>
#include <string>

namespace hobot {
namespace canhal {

class FileUtils{
 public:
  static bool IsFileExist(const std::string& path) {
    std::ifstream file(path);
    return file.good();
  }
//coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
  static bool IsFileReadable(const std::string& path) {
    std::ifstream file(path, std::ios::in);
    return file.good();
  }
//coverity[autosar_cpp14_m0_1_10_violation:SUPPRESS]
  static bool IsFileWritable(const std::string& path) {
    std::ofstream file(path, std::ios::out);
    return file.good();
  }
};
}  // namespace CanHal
}  // namespace hobot

#endif  // SRC_UTILS_FILEUTILS_H_
