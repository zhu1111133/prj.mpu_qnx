//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/

#ifndef SRC_INTERNAL_UTILS_JSONUTIL_H_
#define SRC_INTERNAL_UTILS_JSONUTIL_H_

#include <iostream>
#include <fstream>
#include <string>
#include <sys/stat.h>
#include <nlohmann_json/json.hpp>

namespace hobot {
namespace canhal {

class JSONUtil {
 public:
  static nlohmann::json ParseJson(const std::string& config_file) {
    if (config_file.size() < 4u ||
        config_file.substr(config_file.size() - 4u, config_file.size()) !=
            "json") {
      std::cout << "" << config_file << " is not json" << std::endl;
      return nullptr;
    }
    std::ifstream cfg_file(config_file);
    if (!cfg_file.is_open()) {
      std::cout << "open cfg_file:" << config_file << " failed!" << std::endl;
      return nullptr;
    }
    nlohmann::json json_file = nlohmann::json::parse(cfg_file, nullptr, false);
    if (json_file == nullptr) {
      std::cout << "JSONUtil config file empty" << std::endl;
      return nullptr;
    }
    /* if the json has error */
    if (json_file.is_discarded()) {
      std::cout << "JSONUtil config file error: " << config_file << std::endl;
      return nullptr;
    }
    return json_file;
  }
};

}  // namespace CanHal
}  // namespace hobot

#endif  // SRC_INTERNAL_UTILS_JSONUTIL_H_
