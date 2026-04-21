//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/


#include "channel_ctor.h"

#include <memory>
#if defined(J3) || defined(J5)
#include "spi_dev.h"
#endif
#if defined(J5) || defined(J6P)
#include "can_dev.h"
#endif
#if defined(J3) || defined(J5)
#include "eth_dev.h"
#endif
#if defined(S32G) || defined(J6P) || defined(J6E)
#include "ipcf_dev.h"
#endif
#include "log_utils.h"

namespace hobot {
namespace canhal {

bool ChannelConstructor::RegisterDevice(DevType type,
                                        const nlohmann::json &config) {
  if (config.empty()) {
    return false;
  }
  bool enable = false;
  if (config.contains("enable") && config.at("enable").is_boolean()) {
    enable = config.value("enable", false);
  }
  if (!enable) {
    CAN_LOG_D("dev: %s is not enable", DevTypeToString(type));
    return false;
  }
  CAN_LOG_D("dev: %s is enable", DevTypeToString(type));
  if (0u == devs_.count(type) || nullptr == devs_[type]) {
    return CreateAndInitDevObj(type, config);
  }
  return false;
}

void ChannelConstructor::UnregisterDevice() {
  for (const auto &pair : devs_) {
    CAN_LOG_I("Deinit device: %s", DevTypeToString(pair.first));
    auto dev_ptr = pair.second;
    if (nullptr != pair.second) {
      dev_ptr->Denit();
      dev_ptr.reset();
    }
  }
}

std::shared_ptr<IOChannel> ChannelConstructor::CreateChannel(DevType type,
                                                             int32_t id) {
  CAN_LOG_T("ChannelConstructor::CreateChannel device type is %s, id is %d",
            DevTypeToString(type), id);
  if (0u != devs_.count(type) && nullptr != devs_[type]) {
    return std::make_shared<IOChannel>(devs_[type], id);
  } else {
    CAN_LOG_W("type: %s of device is not exist.", DevTypeToString(type));
    return nullptr;
  }
}

bool ChannelConstructor::CreateAndInitDevObj(DevType type,
                                             const nlohmann::json &config) {
  CAN_LOG_T("ChannelConstructor::CreateAndInitDevObj, dev type is %s",
            DevTypeToString(type));
  std::shared_ptr<IODev> device = nullptr;
  if (0u == devs_.count(type) || devs_[type] == nullptr) {
    switch (type) {
#if defined(J5) || defined(J6P)
      case DevType::DEV_CAN:
        device = std::make_shared<CanDev>();
        break;
#endif
#if defined(J3) || defined(J5)
      case DevType::DEV_SPI:
        device = std::make_shared<SpiDev>();
        break;
#endif
#if defined(S32G) || defined(J6E) || defined(J6P)
      case DevType::DEV_IPCF:
        device = std::make_shared<IpcfDev>();
        break;
#endif
#if defined(J3) || defined(J5)
      case DevType::DEV_ETH:
        device = std::make_shared<EthDev>();
        break;
#endif
      default:
        //
        break;
    }
  } else {
    return true;
  }
  if (nullptr != device) {
    if (ErrorCode::ERROR_CODE_SUCCESS == device->Init(config)) {
      devs_[type] = device;
      return true;
    }
  }
  return false;
}

}  // namespace canhal
}  // namespace hobot
