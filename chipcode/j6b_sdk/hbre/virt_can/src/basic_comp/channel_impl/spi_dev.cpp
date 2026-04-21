//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/


#include <cstring>
#include <dlfcn.h>
#include "spi_dev.h"
#include "const_def.h"
#include "utils/file_utils.h"
#include "utils/time_utils.h"
#include "utils/log_utils.h"

#define CHECK_SPI_CHANNEL(id)                           \
  if (0u == channel_list_.count(id)) {                  \
    CAN_LOG_E("SPI id: %d is not support", id);         \
    return ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_EXIST;  \
  } else if (!channel_list_[id].inited.load()) {        \
    CAN_LOG_E("SPI id: %d is not inited", id);          \
    return ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_INITED; \
  }
namespace hobot {
namespace canhal {

ErrorCode SpiDev::Init(const nlohmann::json& config) {
  CAN_LOG_T("Enter SpiDev::Init");
  if (inited_.load()) {
    CAN_LOG_E("SPI Dev is inited already.");
    return ErrorCode::ERROR_CODE_DEV_INITED_ALREADY;
  }
  std::string plugin_path = config.value("libspi_path", "/lib/libhbspihal.so");
  CAN_LOG_I("the path of SPI plugin is %s.", plugin_path.c_str());
  if (!LoadSpiPlugin(plugin_path)) {
    CAN_LOG_E("LoadIpcfPlugin failed.");
    return ErrorCode::ERROR_CODE_BASIC_COM_LOAD_DEV_FAILED;
  }

  if (config.contains("channels") && config["channels"].is_array()) {
    auto channels_info = config["channels"];
    ErrorCode ret = LoadChannelsInfo(channels_info);
    if (ErrorCode::ERROR_CODE_SUCCESS == ret) {
      CAN_LOG_T("SpiDev::Init successflly.");
      inited_.store(true);
    }
    return ret;
  } else {
    return ErrorCode::ERROR_CODE_BASIC_COM_LOAD_DEV_FAILED;
  }
}

void SpiDev::Denit() {
  CAN_LOG_T("Enter SpiDev::Denit");
  if (!inited_.load()) {
    CAN_LOG_T("SPI dev is not inited");
    return;
  }
  if (nullptr != handle_) {
    dlclose(handle_);
    handle_ = nullptr;
  }
  CAN_LOG_T("SpiDev::Denit successflly.");
  return;
}

ErrorCode SpiDev::InitChannel(int32_t id) {
  CAN_LOG_T("Enter InitChannel %d", id);
  if (!inited_.load()) {
    CAN_LOG_E("SPI dev is not inited");
    return ErrorCode::ERROR_CODE_DEV_NOT_INITED;
  }
  if (0u == channel_list_.count(id)) {
    CAN_LOG_E("channel %d is not exist",  id);
    return ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_EXIST;
  }
  if (channel_list_[id].inited.load()) {
    CAN_LOG_W("channel %d is inited already",  id);
    return ErrorCode::ERROR_CODE_IO_CHANNEL_INITED_ALREDY;
  }

  CAN_LOG_T("channelID: %d: spi_dev %d, group_id %d, cache_size %d",
          id,
          channel_list_[id].group_info.spi_dev,
          channel_list_[id].group_info.id,
          channel_list_[id].group_info.cache_size);
  for (int i = 0; i < channel_list_[id].group_info.srv_num; i++) {
    CAN_LOG_T("serivice: %d:  type %x, sub %x",
              channel_list_[id].group_info.srv_num,
              channel_list_[id].group_info.srv_type[i].type,
              channel_list_[id].group_info.srv_type[i].sub);
  }

  int ret = spi_func_.HorizonHal_Group_Init(&(channel_list_[id].group_info));
  if (ret < 0) {
    CAN_LOG_W("HorizonHal_Group_Init failed, ret: %d, id: %d", ret, id);
    return ErrorCode::ERROR_CODE_INIT_HAL_GROUP_FAILED;
  }
  ret = spi_func_.HorizonHal_Group_Config(&(channel_list_[id].group_info));
  if (ret < 0) {
    CAN_LOG_W("HorizonHal_Group_Config failed, ret: %d, id: %d", ret, id);
    return ErrorCode::ERROR_CODE_CONFIG_HAL_GROUP_FAILED;
  }
  channel_list_[id].inited.store(true);
  CAN_LOG_T("InitChannel %d successfully", id);
  return ErrorCode::ERROR_CODE_SUCCESS;
}

void SpiDev::DeinitChannel(int32_t id) {
  CAN_LOG_T("Enter DeinitChannel %d", id);
  if (channel_list_[id].inited.load()) {
    spi_func_.HorizonHal_Group_Deinit(&channel_list_[id].group_info);
    channel_list_[id].inited.store(false);
  }
  CAN_LOG_T("DeinitChannel %d successfully", id);
}

ErrorCode SpiDev::GetMsgData(int32_t id, RawPack& buf) {
  CHECK_SPI_CHANNEL(id);
  if (nullptr == buf.GetUserBufPtr() || 0 == buf.GetUserBufSize() || INT16_MAX < buf.GetUserBufSize()) {
    CAN_LOG_E("user cache of id:%d is null or buf size exceed range", id);
    return ErrorCode::ERROR_CODE_CACHE_INVALID;
  }
  int32_t ret = spi_func_.HorizonHal_Group_Recv(
                              buf.GetUserBufPtr(),
                              static_cast<int16_t>(buf.GetUserBufSize()),
                              channel_list_[id].recv_timeout,
                              &(channel_list_[id].group_info),
                              0);
  if (0 < ret) {
    buf.SetDataLen(ret);
    buf.SetTimestamp(TimeUtils::GetMonotonicMS());
    return ErrorCode::ERROR_CODE_SUCCESS;
  }
  CAN_LOG_E("HorizonHal_Group_Recv of id:%d failed, ret is %d", id, ret);
  return ErrorCode::ERROR_CODE_DEV_BSP_API_FAILED;
}

int32_t SpiDev::SendMsgData(int32_t id, RawPack& buf) {
  // CHECK_SPI_CHANNEL(id);
  if (nullptr == buf.GetUserBufPtr() || 0 == buf.GetDataLen()) {
    CAN_LOG_E("user cache of id:%d is null", id);
    return static_cast<int32_t>(ErrorCode::ERROR_CODE_SEND_INVALID_PTR);
  }
  if (buf.GetDataLen() > HOBOT_CAN_HAL_SPI_SEND_MAX) {
    CAN_LOG_E("user cache of id: %d oversize, %d > %d", id, buf.GetDataLen(),
              HOBOT_CAN_HAL_SPI_SEND_MAX);
    return static_cast<int32_t>(ErrorCode::ERROR_CODE_SEND_BUFFER_OVERFLOW);
  }
  int32_t ret = spi_func_.HorizonHal_Group_Send(
                      static_cast<uint8_t*>(buf.GetUserBufPtr()),
                      static_cast<uint16_t>(buf.GetDataLen()),
                      (&channel_list_[id].group_info));

  if (0 >= ret) {
    CAN_LOG_E("HorizonHal_Group_Send of id:%d failed, ret is %d", id, ret);
  }
  return ret;
}

bool SpiDev::LoadSpiPlugin(std::string lib_path) {
  CAN_LOG_T("Enter LoadSpiPlugin %s", lib_path.c_str());
  if (!FileUtils::IsFileExist(lib_path)) {
    CAN_LOG_E("%s is not exist", lib_path.c_str());
    return false;
  }
  // load Dynamic library
  constexpr char const * kHorizonHal_Group_Init{"HorizonHal_Group_Init"};
  constexpr char const * kHorizonHal_Group_Config{"HorizonHal_Group_Config"};
  constexpr char const * kHorizonHal_Group_Deinit{"HorizonHal_Group_Deinit"};
  constexpr char const * kHorizonHal_Group_Recv{"HorizonHal_Group_Recv"};
  constexpr char const * kHorizonHal_Group_Send{"HorizonHal_Group_Send"};

  handle_ = dlopen(lib_path.c_str(), RTLD_LAZY);
  if (handle_ == nullptr) {
    std::string error = dlerror();
    CAN_LOG_E("dlopen error: %s", error.c_str());
    return false;
  }
  spi_func_.HorizonHal_Group_Init =
    (int (*)(SPIHAL_Group *))
    dlsym(handle_, kHorizonHal_Group_Init);
  spi_func_.HorizonHal_Group_Config =
    (int (*)(SPIHAL_Group *))
    dlsym(handle_, kHorizonHal_Group_Config);
  spi_func_.HorizonHal_Group_Deinit =
    (int (*)(SPIHAL_Group *))
    dlsym(handle_, kHorizonHal_Group_Deinit);
  spi_func_.HorizonHal_Group_Recv =
    (int (*)(uint8_t*, int16_t, int32_t, SPIHAL_Group*, uint8_t))
    dlsym(handle_, kHorizonHal_Group_Recv);
  spi_func_.HorizonHal_Group_Send =
    (int (*)(const uint8_t*, int16_t, SPIHAL_Group*))
    dlsym(handle_, kHorizonHal_Group_Send);
  CAN_LOG_T("LoadSpiPlugin %s successfully", lib_path.c_str());
  return true;
}

ErrorCode SpiDev::LoadChannelsInfo(const nlohmann::json& channels_info) {
  CAN_LOG_T("Enter LoadChannelsInfo");
  if (channels_info.empty()) {
    CAN_LOG_E("No Channels config info");
    return ErrorCode::ERROR_CODE_DEV_NO_CHANNEL_CONFIG;
  }
  for (auto& channel_info : channels_info) {
    if (!channel_info.contains("id") ||
        !channel_info.contains("channel")) {
      CAN_LOG_W("Miss mzandatory configuration \
            item(id,channel)in channel config info.");
      continue;
    }
    // load channel id
    int32_t id = channel_info.value("id", HOBOT_CAN_HAL_DEFAULT_VALUE_FOR_INT32);
    if (id < 0 || id > HOBOT_CAN_HAL_IO_CHANNEL_MAX_NUM) {
    CAN_LOG_E("id: %d is invalid.", id);
      return ErrorCode::ERROR_CODE_IO_CHANNEL_INVALID_ID;
    }

    if (channel_info.contains("channel") && channel_info["channel"].is_object()) {
      nlohmann::json channel = channel_info["channel"];
      // load channel info
      if (nullptr == channel) {
        CAN_LOG_E("Missing configuration item of %d.", id);
        return ErrorCode::ERROR_CODE_DEV_NO_CHANNEL_CONFIG;
      }
      std::string group_name =
          channel.value("name", std::string("canhal_") + std::to_string(id));
      memcpy(channel_list_[id].group_info.name, group_name.c_str(),
             group_name.size());
      channel_list_[id].group_info.spi_dev
            = channel.value("spi_dev", HOBOT_CAN_HAL_DEFAULT_VALUE_FOR_INT32);
      channel_list_[id].group_info.id
            = channel.value("group_id", HOBOT_CAN_HAL_DEFAULT_VALUE_FOR_INT32);
      channel_list_[id].group_info.cache_size
            = channel.value("cache_size", HOBOT_CAN_HAL_DEFAULT_VALUE_FOR_INT32);
      CAN_LOG_T("channelID: %d info: spi_dev %d, group_id %d, cache_size %d",
                id, channel_list_[id].group_info.spi_dev,
                channel_list_[id].group_info.id,
                channel_list_[id].group_info.cache_size);

      auto msgs_info  = channel["service"];
      if (nullptr == msgs_info) {
        return ErrorCode::ERROR_CODE_DEV_CONFIG_NO_MSGS;
      }

      uint32_t service_index {0U};
      for (auto& msg_info : msgs_info) {
        std::string msg_type = msg_info["type"];
        channel_list_[id].group_info.srv_type[service_index].type =
              static_cast<uint16_t>(std::stoul(msg_type, nullptr, HOBOT_CAN_HAL_HEXADECIMAL));
        std::string msg_sub = msg_info["sub"];
        channel_list_[id].group_info.srv_type[service_index].sub =
            static_cast<uint16_t>(std::stoul(msg_sub, nullptr, HOBOT_CAN_HAL_HEXADECIMAL));
        
        CAN_LOG_T("serivice: %d info: type %d, sub %d",
                          channel_list_[id].group_info.srv_num,
                          channel_list_[id].group_info.srv_type[service_index].type,
                          channel_list_[id].group_info.srv_type[service_index].sub);
        channel_list_[id].group_info.srv_num ++;
        if (SPIHAL_GROUP_SERVICE_MAX_NUM < (uint64_t)channel_list_[id].group_info.srv_num) {
          break;
        }
        service_index ++;
      }

      channel_list_[id].recv_timeout =
        channel.value("recv_timeout", HOBOT_CAN_HAL_DEFAULT_VALUE_FOR_INT32);
    }
  }
  return ErrorCode::ERROR_CODE_SUCCESS;
}

}  // namespace canhal
}  // namespace hobot
