//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/

#include "node.h"
#include "basic_comp/comps_mgr.h"
#include "const_def.h"
#include "utils/log_utils.h"
#if defined (__QNX__)
#include <sys/ioctl.h>
//#include <ptp/ptp_clock.h>
#define PTP_CLK_MAGIC '='
#define PTP_CLOCK_GETTIME _IOR(PTP_CLK_MAGIC, 19, struct timespec)
#endif
#include <unistd.h>

namespace hobot {
namespace canhal {

ErrorCode Node::Init(const nlohmann::json& node) {
  CAN_LOG_T("Enter Node::Init");
  LoadConfigProfile(node);
  CAN_LOG_I("channel id is %d", params_.channel_info.channel_id);
  channel_ = CompsMgr::Instance().ApplyChannel(params_.channel_info.dev_type,
                                            params_.channel_info.channel_id);
  if (nullptr == channel_) {
    return ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_INITED;
  }

  fd = open("/dev/ptp0", O_RDWR);
	if (fd < 0) {
		return ErrorCode::ERROR_CODE_UNKNOWN;
  }

  auto ret = channel_->InitChannel();
  if (ret != ErrorCode::ERROR_CODE_SUCCESS &&
      ret != ErrorCode::ERROR_CODE_DEV_INITED_ALREADY &&
      ret != ErrorCode::ERROR_CODE_IO_CHANNEL_INITED_ALREDY) {
    CAN_LOG_E("Init Channel Failed, ret = %d", static_cast<int>(ret));
    return ErrorCode::ERROR_CODE_IO_CHANNEL_INIT_FAILED;
  }

  CAN_LOG_I("io_channel init successful");
  if (params_.protocol == HOBOT_CAN_HAL_BYPASS_PROTOCOL) {
    CAN_LOG_I("bypass dont need extract");
    return ErrorCode::ERROR_CODE_SUCCESS;
  }
  CAN_LOG_I("protocol is %s", params_.protocol.c_str());
  proto_handler_ = CompsMgr::Instance().ApplyProtocol(params_.protocol);
  if (nullptr == proto_handler_) {
    CAN_LOG_E("applay protocol: %s failed.", params_.protocol.c_str());
    return ErrorCode::ERROR_CODE_PROTO_NOT_SUPPORT;
  }

  proto_handler_->SetInputChannel(channel_);
  proto_handler_->SetOutputChannel(channel_);
  return ErrorCode::ERROR_CODE_SUCCESS;
}

void Node::Deinit() {
  CAN_LOG_T("Enter Node::Deinit");
  close(fd);
  if (nullptr != channel_) {
    channel_->DeinitChannel();
  }
    
  CompsMgr::Instance().ReleaseChannel(params_.channel_info.dev_type,
                                        params_.channel_info.channel_id);
  CompsMgr::Instance().ReleaseProtocol(proto_handler_);
}

int32_t Node::SendMsg(RawPack& data) {
  CAN_LOG_T("Enter Node::SendMsg");
  if (nullptr != channel_) {
    return channel_->SendMsgData(data);
  }
  return static_cast<int32_t>(ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_INITED);
}

ErrorCode Node::RecvMsg(RawPack& data) {
  CAN_LOG_T("Enter Node::RecvMsg");
  if (nullptr != channel_) {
    return channel_->GetMsgData(data);
  }
  return ErrorCode::ERROR_CODE_SUCCESS;
}

int32_t Node::SendMsg(CanFramePack& data) {
  CAN_LOG_T("Enter Node::SendMsg");
  if (nullptr != proto_handler_) {
    return proto_handler_->SendCanFrames(data);
  }
  return  static_cast<std::int32_t>(ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_INITED);
}

ErrorCode Node::RecvMsg(CanFramePack& data) {
  CAN_LOG_T("Enter Node::RecvMsg");
  struct timespec phc_timestamp = {};
  uint64_t max_delay_ms = MAX_DELAY;
  uint64_t phc_time;
  if (nullptr != proto_handler_) {
    auto ret = proto_handler_->GetCanFrames(data);
    if ( static_cast<std::int32_t>(ret) < 0) {
      return ret;
    }

    if (params_.channel_info.max_delay) {
      max_delay_ms = static_cast<std::uint64_t>(params_.channel_info.max_delay);
    }
    //coverity[autosar_cpp14_a5_2_2_violation:SUPPRESS]
    //coverity[autosar_cpp14_m5_0_4_violation:SUPPRESS]
    //coverity[autosar_cpp14_m5_0_21_violation:SUPPRESS]
#if defined __QNX__
    if (ioctl(fd, PTP_CLOCK_GETTIME, &phc_timestamp) !=0) {
      CAN_LOG_E("ioctl PTP_CLOCK_GETTIME failed\n");
      return ErrorCode::ERROR_CODE_UNKNOWN;
    }
#else
    if (clock_gettime(FD_TO_CLOCKID(fd), &phc_timestamp) !=0 ) {
      CAN_LOG_E("clock_gettime failed\n");
      return ErrorCode::ERROR_CODE_UNKNOWN;
    }
#endif
    //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
    //coverity[autosar_cpp14_m5_0_3_violation:SUPPRESS]
    //coverity[autosar_cpp14_m5_0_4_violation:SUPPRESS]
    phc_time = phc_timestamp.tv_sec * 1000 + phc_timestamp.tv_nsec / 1000000;
    //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
    //coverity[autosar_cpp14_m5_0_4_violation:SUPPRESS]
    if (llabs(static_cast<std::int64_t>(phc_time) - static_cast<std::int64_t>(data.GetMcuTimestamp())) > static_cast<std::int64_t>(max_delay_ms))
    {
      err_cnt++;
      ret = ErrorCode::ERROR_CODE_LATENCY_TOO_LARGE;
      //exceed 1s,units is ms
      if (llabs(static_cast<std::int64_t>(phc_time) - timeline) > 1000)
      {
        //coverity[autosar_cpp14_m5_0_4_violation:SUPPRESS]
        timeline = phc_time;
        CAN_LOG_E("Exceed max delay!err_cnt: %d, phctime: %ld ms, can mintime: %ld ms, can delay: %ld ms, limit_ms: %ld ms", 
                                  err_cnt, phc_time, data.GetMcuTimestamp(), static_cast<std::int64_t>(phc_time) - static_cast<std::int64_t>(data.GetMcuTimestamp()), max_delay_ms);
      }
    }

    return ret;
  }
  return ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_INITED;
}

int32_t Node::SendMsg(CanConfigPack& data) {
  CAN_LOG_T("Enter Node::SendMsg");
  if (nullptr != proto_handler_) {
    return proto_handler_->SendCanConfigs(data);
  }
  return static_cast<int32_t>(ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_INITED);
}

bool Node::LoadConfigProfile(const nlohmann::json& node) {
  if (nullptr == node) {
    return false;
  }
  // load node id
  if (node.contains("id") && node["id"].is_number_integer()) {
    params_.id = node.at("id");
  } else {
    CAN_LOG_E("Invalid Node id");
    return false;
  }

  if (node.contains("mode") && node.at("mode").is_string()) {
    std::string mode = node.at("mode");
    if ("R" == mode || "r" == mode) {
      params_.mode = NodeMode::NODE_MODE_R;
    } else if ("RW" == mode || "rw" == mode) {
        params_.mode = NodeMode::NODE_MODE_RW;
    } else if ("W" == mode || "w" == mode) {
        params_.mode = NodeMode::NODE_MODE_W;
    } else {
      CAN_LOG_E("Invalid Node Mode");
      return false;
    }
  } else {
    CAN_LOG_E("Invalid Node Mode");
    return false;
  }

  if (node.contains("target") && node.at("target").is_string()) {
    params_.target_dev = node.at("target");
  } else {
    CAN_LOG_E("Invalid config of target");
    return false;
  }

  if (node.contains("io_channel") && node.at("io_channel").is_object()) {
    nlohmann::json channel_info = node.at("io_channel");
    if (channel_info.contains("device_type") && channel_info.at("device_type").is_string()) {
      std::string dev_type = channel_info.at("device_type");
      if ("eth" == dev_type) {
        params_.channel_info.dev_type = DevType::DEV_ETH;
      } else if ("spi" == dev_type) {
        params_.channel_info.dev_type = DevType::DEV_SPI;
      } else if ("ipcf" == dev_type) {
        params_.channel_info.dev_type = DevType::DEV_IPCF;
      } else if ("can" == dev_type) {
        params_.channel_info.dev_type = DevType::DEV_CAN;
      } else {
        CAN_LOG_E("Invalid channel dev type");
      }
    } else {
      CAN_LOG_E("Invalid channel dev type");
      return false;
    }

    if (channel_info.contains("channel_id") && channel_info.at("channel_id").is_number_integer()) {
      params_.channel_info.channel_id = channel_info.at("channel_id");
    } else {
      CAN_LOG_E("Invalid channel id");
      return false;
    }

    if (channel_info.contains("max_delay") && channel_info.at("max_delay").is_number_integer()) {
      params_.channel_info.max_delay = channel_info.at("max_delay");
      CAN_LOG_D("max_delay: %d", params_.channel_info.max_delay);
    } else {
      CAN_LOG_D("There is no max_delay");
    }

  } else {
    CAN_LOG_E("Invalid config of io_channel");
    return false;
  }
  if (params_.channel_info.dev_type != DevType::DEV_CAN) {
    if (node.contains("raw_protocol") && node.at("raw_protocol").is_string()) {
      params_.protocol = node.at("raw_protocol");
    } else {
      params_.protocol = (HOBOT_CAN_HAL_BYPASS_PROTOCOL);
    }
  } else {
    params_.protocol = "socketcan";
  }

  CAN_LOG_D(
      "node id: %d, node mode: %d, dev type: %s, channel id: %d, protocol: %s, "
      "target is %s",
      params_.id, static_cast<int>(params_.mode),
      DevTypeToString(params_.channel_info.dev_type),
      params_.channel_info.channel_id, params_.protocol.c_str(),
      params_.target_dev.c_str());
  return true;
}

const std::string &Node::GetTarget() const { return params_.target_dev; }

const NodeMode &Node::GetNodeMode() const { return params_.mode; }

}  // namespace canhal
}  // namespace hobot
