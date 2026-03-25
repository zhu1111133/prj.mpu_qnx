//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/

#include "comps_mgr.h"

#include "channel_impl/channel_ctor.h"
#include "protocol_impl/matrix_protocol.h"
#include "protocol_impl/matrix_tx_protocol.h"
#include "protocol_impl/matrix_can_config_protocol.h"
#include "protocol_impl/std_protocol.h"
#include "utils/file_utils.h"
#include "utils/json_util.h"
#include "utils/log_utils.h"

namespace hobot {
namespace canhal {

CompsMgr &CompsMgr::Instance() {
  //coverity[autosar_cpp14_a3_3_2_violation:SUPPRESS]
  static CompsMgr instance{};
  return instance;
}

ErrorCode CompsMgr::Init(const nlohmann::json &config) {
  if (config.empty()) {
    CAN_LOG_E("invalid config of channels.json");
    return ErrorCode::ERROR_CODE_CONFIG_FILE_INVALID;
  }
  if (nullptr == channel_constructor_) {
    //coverity[autosar_cpp14_a18_5_2_violation:SUPPRESS]
    channel_constructor_.reset(new ChannelConstructor());
  }
  if (config.contains("io_channels") && config["io_channels"].is_object()) {
    nlohmann::json channels = config["io_channels"];
#if defined(J3) || defined(J5)
    if (channels.contains("spi") && channels.at("spi").is_string()) {
      RegisterDevice(DevType::DEV_SPI, channels.at("spi"));
    }
#endif
#if defined(J6E) || defined(J6P)|| defined(S32G)
    if (channels.contains("ipcf") && channels.at("ipcf").is_string()) {
      RegisterDevice(DevType::DEV_IPCF, channels["ipcf"]);
    }
#endif
#if defined(J3) || defined(J5)
    if (channels.contains("eth") && channels.at("eth").is_string()) {
      RegisterDevice(DevType::DEV_ETH, channels.at("eth"));
    }
#endif
#if defined(J6P) ||  defined(J5)
    if (channels.contains("can") && channels.at("can").is_string()) {
      RegisterDevice(DevType::DEV_CAN, channels.at("can"));
    }
#endif
    return ErrorCode::ERROR_CODE_SUCCESS;
  }
  return ErrorCode::ERROR_CODE_IO_CHANNEL_CONFIG_INVALID;
}

ErrorCode CompsMgr::Deinit() {
  UnregisterDevices();
  if (nullptr != channel_constructor_) {
    channel_constructor_.reset();
  }
  return ErrorCode::ERROR_CODE_SUCCESS;
}

std::shared_ptr<IOChannel> CompsMgr::ApplyChannel(DevType type, int32_t id) {
  CAN_LOG_T("Enter CompsMgr::ApplyChannel(%d, %d)", static_cast<int>(type), id);
  bool is_need_create_channel = false;
  if (channels_.count(type)) {
    CAN_LOG_D("type: %d of channel is existed.", static_cast<int>(type));
    auto &sub_channels = channels_[type];
    if ((0u != sub_channels.count(id)) &&
        nullptr != sub_channels[id].channel_ptr &&
        0u == sub_channels[id].used_count) {
      CAN_LOG_D("id: %d of channel is existed.", id);
      sub_channels[id].used_count++;
      return sub_channels[id].channel_ptr;
    }

    if (!sub_channels.count(id)) {
      is_need_create_channel = true;
    }

    if ((0u != sub_channels.count(id)) &&
        nullptr != sub_channels[id].channel_ptr) {
      is_need_create_channel = true;
    }
  } else {
    is_need_create_channel = true;
  }

  CAN_LOG_D("is_need_create_channel is %d.", is_need_create_channel);
  if (true == is_need_create_channel && nullptr != channel_constructor_) {
    auto channel = channel_constructor_->CreateChannel(type, id);
    auto &sub_channels = channels_[type];
    sub_channels[id].channel_ptr = channel;
    //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
    sub_channels[id].used_count++;
    return sub_channels[id].channel_ptr;
  }
  return nullptr;
}

std::shared_ptr<Protocol> CompsMgr::ApplyProtocol(std::string name) {
  std::shared_ptr<Protocol> protocol{nullptr};
  if ("built_1.0" == name) {
    protocol = std::make_shared<StdProtocol>();
  } else if ("socketcan" == name) {
    protocol = std::make_shared<Protocol>(name);
  } else if ("built_0.1" == name) {
    protocol = std::make_shared<MatrixProtocol>();
  } else if ("built_0.2" == name) {
    protocol = std::make_shared<MatrixTxProtocol>();
  } else if ("built_0.3" == name) {
    protocol = std::make_shared<MatrixCanConfigProtocol>();
  } else {
    CAN_LOG_E("Unsupported protocol, name = [%s]", name.c_str());
  }
  return protocol;
}

void CompsMgr::ReleaseChannel(DevType type, int32_t id) {
  if (channels_.count(type)) {
    auto &sub_channels = channels_[type];
    if ((0u != sub_channels.count(id)) &&
        nullptr != sub_channels[id].channel_ptr &&
        0u != sub_channels[id].used_count) {
      sub_channels[id].used_count--;
    }
  }
}

void CompsMgr::ReleaseProtocol(std::shared_ptr<Protocol> &protocol) {
  if (protocol) {
    protocol.reset();
  }
#if 0
  if ((0u != proto_handlers_.count(name)) &&
      nullptr != proto_handlers_[name].protocol_ptr &&
      0u != proto_handlers_[name].used_count) {
    proto_handlers_[name].used_count--;
  }
#endif
}

ErrorCode CompsMgr::RegisterDevice(DevType dev_type, std::string profile) {
  CAN_LOG_D("Enter CompsMgr::RegisterDevice, profile is %s.", profile.c_str());
  if (!FileUtils::IsFileExist(profile)) {
    CAN_LOG_W("profile is not exist: %s.", profile.c_str());
    return ErrorCode::ERROR_CODE_CONFIG_FILE_NOT_EXIST;
  }
  auto profile_json = JSONUtil::ParseJson(profile);
  if (nullptr != channel_constructor_) {
    if (channel_constructor_->RegisterDevice(dev_type, profile_json)) {
      CAN_LOG_I("channel constructor Register dev: %s success.",
                DevTypeToString(dev_type));
      return ErrorCode::ERROR_CODE_SUCCESS;
    } else {
      CAN_LOG_W("channel constructor Register dev: %s failed.",
                DevTypeToString(dev_type));
    }
  }
  return ErrorCode::ERROR_CODE_BASIC_COM_LOAD_DEV_FAILED;
}

void CompsMgr::UnregisterDevices() {
  CAN_LOG_T("Enter CompsMgr::UnregisterDevice");
  if (nullptr != channel_constructor_) {
    channel_constructor_->UnregisterDevice();
  }
}

}  // namespace canhal
}  // namespace hobot
