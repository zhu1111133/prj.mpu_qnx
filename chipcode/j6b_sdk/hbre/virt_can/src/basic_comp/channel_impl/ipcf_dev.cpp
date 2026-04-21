//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/


#include <dlfcn.h>
#include <cstring>
#include "ipcf_dev.h"
#include "const_def.h"
#include "utils/file_utils.h"
#include "utils/time_utils.h"
#include "utils/log_utils.h"

#define CHECK_IPCF_CHANNEL(id)                          \
  if (0u == channel_list_.count(id)) {                   \
    CAN_LOG_E("IPCF id: %d is not support", id);        \
    return ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_EXIST;  \
  } else if (!channel_list_[id].inited.load()) {        \
    CAN_LOG_E("IPCF id: %d is not inited", id);         \
    return ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_INITED; \
  }

namespace hobot {
namespace canhal {

ErrorCode IpcfDev::Init(const nlohmann::json& config) {
  CAN_LOG_T("Enter IpcfDev::Init");
  if (inited_.load()) {
    CAN_LOG_E("Ipcf Dev is inited already.");
    return ErrorCode::ERROR_CODE_DEV_INITED_ALREADY;
  }
  std::string plugin_path = config.value("libipcf_path", "/lib/libhbipcfhal.so");
  CAN_LOG_I("the path of ipcf plugin is %s.", plugin_path.c_str());
  if (!LoadIpcfPlugin(plugin_path)) {
    CAN_LOG_E("LoadIpcfPlugin failed.");
    return ErrorCode::ERROR_CODE_BASIC_COM_LOAD_DEV_FAILED;
  }

  if (config.contains("channels") && config["channels"].is_array()) {
    CAN_LOG_D("load channel info.");
    auto channels_info = config["channels"];
    //coverity[autosar_cpp14_a15_0_2_violation:SUPPRESS]
    ErrorCode ret = LoadChannelsInfo(channels_info);
    if (ErrorCode::ERROR_CODE_SUCCESS == ret) {
      CAN_LOG_T("IpcfDev::Init successflly.");
      inited_.store(true);
    }
    return ret;
  } else {
    CAN_LOG_E("load channel info failed.");
    return ErrorCode::ERROR_CODE_BASIC_COM_LOAD_DEV_FAILED;
  }
}

void IpcfDev::Denit() {
  CAN_LOG_T("Enter IpcfDev::Denit");
  if (!inited_.load()) {
    CAN_LOG_T("ipcf dev is not inited");
    return;
  }
  if (nullptr != handle_) {
    dlclose(handle_);
    handle_ = nullptr;
  }
  CAN_LOG_T("IpcfDev::Denit successflly.");
  return;
}

ErrorCode IpcfDev::InitChannel(int32_t id) {
  CAN_LOG_T("Enter InitChannel %d", id);
  if (!inited_.load()) {
    CAN_LOG_E("ipcf dev is not inited");
    return ErrorCode::ERROR_CODE_DEV_NOT_INITED;
  }
  if (0u == channel_list_.count(id)) {
    CAN_LOG_E("channel %d is not exist", id);
    return ErrorCode::ERROR_CODE_IO_CHANNEL_NOT_EXIST;
  }
  if (channel_list_[id].inited.load()) {
    CAN_LOG_W("channel %d is inited already", id);
    return ErrorCode::ERROR_CODE_IO_CHANNEL_INITED_ALREDY;
  }

  CAN_LOG_T(
      "channel %d info: name %s, channel %d, fifo_size %d, fifo_type %d,  "
      "dev_path %s, dev_name %s, pkg_size_max %d, recv_timeout %d.",
      id, channel_list_[id].group_info.name, channel_list_[id].group_info.id,
      channel_list_[id].group_info.fifo_size,
      channel_list_[id].group_info.fifo_type,
      channel_list_[id].group_info.ipcf_dev.dev_path,
      channel_list_[id].group_info.ipcf_dev.dev_name,
      channel_list_[id].group_info.ipcf_hal.pkg_size_max,
      channel_list_[id].recv_timeout);
  int ret = ipcf_func_.HorizonHal_IPCF_Init(&(channel_list_[id].group_info));
  if (ret < 0) {
    CAN_LOG_W("HorizonHal_IPCF_Init failed, ret: %d, id: %d", ret, id);
    ipcf_func_.HorizonHal_IPCF_Deinit(&(channel_list_[id].group_info));
    return ErrorCode::ERROR_CODE_INIT_HAL_GROUP_FAILED;
  }
  ret = ipcf_func_.HorizonHal_IPCF_Config(&(channel_list_[id].group_info));
  if (ret < 0) {
    CAN_LOG_W("HorizonHal_IPCF_Config failed, ret: %d, id: %d", ret, id);
    ipcf_func_.HorizonHal_IPCF_Deinit(&(channel_list_[id].group_info));
    return ErrorCode::ERROR_CODE_CONFIG_HAL_GROUP_FAILED;
  }
  channel_list_[id].inited.store(true);
  CAN_LOG_T("InitChannel %d successfully", id);
  return ErrorCode::ERROR_CODE_SUCCESS;
}

void IpcfDev::DeinitChannel(int32_t id) {
  CAN_LOG_T("Enter DeinitChannel %d", id);
  if (channel_list_[id].inited.load()) {
    ipcf_func_.HorizonHal_IPCF_Deinit(&(channel_list_[id].group_info));
    channel_list_[id].inited.store(false);
  }
  CAN_LOG_T("DeinitChannel %d successfully", id);
}

ErrorCode IpcfDev::GetMsgData(int32_t id, RawPack& buf) {
  CHECK_IPCF_CHANNEL(id);
  if (nullptr == buf.GetUserBufPtr() || 0 == buf.GetUserBufSize()) {
    CAN_LOG_E("user cache of id:%d is null", id);
    return ErrorCode::ERROR_CODE_CACHE_INVALID;
  }
  int32_t ret = ipcf_func_.HorizonHal_IPCF_Recv(
                              buf.GetUserBufPtr(),
                               //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
                              static_cast<int16_t>(buf.GetUserBufSize()),
                              channel_list_[id].recv_timeout,
                              &(channel_list_[id].group_info));
  if (0 < ret) {
    buf.SetDataLen(ret);
    buf.SetTimestamp(static_cast<uint64_t>(TimeUtils::GetMonotonicMS()));
    return ErrorCode::ERROR_CODE_SUCCESS;
  } else {
    CAN_LOG_E("HorizonHal_IPCF_Recv of id:%d failed, ret is %d", id, ret);
    return ErrorCode::ERROR_CODE_DEV_BSP_API_FAILED;
  }
}

int32_t IpcfDev::SendMsgData(int32_t id, RawPack& buf) {
  // CHECK_IPCF_CHANNEL(id);
  if (nullptr == buf.GetUserBufPtr() || 0 == buf.GetDataLen()) {
    CAN_LOG_E("user cache of id:%d is null", id);
    return static_cast<int32_t>(ErrorCode::ERROR_CODE_SEND_INVALID_PTR);
  }

  if (buf.GetDataLen() > static_cast<std::int32_t>(HOBOT_CAN_HAL_IPCF_SEND_MAX)) {
    CAN_LOG_E("user cache of id: %d oversize, %d > %d", id, buf.GetDataLen(),
              HOBOT_CAN_HAL_IPCF_SEND_MAX);
    return static_cast<int32_t>(ErrorCode::ERROR_CODE_SEND_BUFFER_OVERFLOW);
  }

  int32_t ret = ipcf_func_.HorizonHal_IPCF_Send(
      //coverity[autosar_cpp14_a4_7_1_violation:SUPPRESS]
      buf.GetUserBufPtr(), static_cast<int16_t>(buf.GetDataLen()),
      &(channel_list_[id].group_info));

  if (0 >= ret) {
    CAN_LOG_E("HorizonHal_IPCF_Send of id:%d failed, ret is %d", id, ret);
  }
  return ret;
}

bool IpcfDev::LoadIpcfPlugin(std::string lib_path) {
  CAN_LOG_T("Enter LoadIpcfPlugin %s", lib_path.c_str());
  if (!FileUtils::IsFileExist(lib_path)) {
    CAN_LOG_E("%s is not exist", lib_path.c_str());
    return false;
  }
  // load Dynamic library
  constexpr char const * kHI_init{"HorizonHal_IPCF_Init"};
  constexpr char const * kHI_GetChannel{"HorizonHal_IPCF_GetChannelbyJson"};
  constexpr char const * kHI_config{"HorizonHal_IPCF_Config"};
  constexpr char const * kHI_recv{"HorizonHal_IPCF_Recv"};
  constexpr char const * kHI_send{"HorizonHal_IPCF_Send"};
  constexpr char const * kHI_deinit{"HorizonHal_IPCF_Deinit"};

  handle_ = dlopen(lib_path.c_str(), RTLD_LAZY);
  if (handle_ == nullptr) {
    CAN_LOG_E("dlopen error: %s", dlerror());
    return false;
  }

  ipcf_func_.HorizonHal_IPCF_Init =
    //coverity[autosar_cpp14_a5_2_2_violation:SUPPRESS]
    (int (*)(IPCFHAL_Channel *))
    dlsym(handle_, kHI_init);
  ipcf_func_.HorizonHal_IPCF_GetChannelbyJson =
    //coverity[autosar_cpp14_a5_2_2_violation:SUPPRESS]
    (int (*)(const char *, IPCFHAL_Channel *, const char *))
    dlsym(handle_, kHI_GetChannel);
  ipcf_func_.HorizonHal_IPCF_Config =
    //coverity[autosar_cpp14_a5_2_2_violation:SUPPRESS]
    (int (*)(IPCFHAL_Channel *))
    dlsym(handle_, kHI_config);
  ipcf_func_.HorizonHal_IPCF_Recv =
    //coverity[autosar_cpp14_a5_2_2_violation:SUPPRESS]
    (int (*)(uint8_t *data, int16_t length,
      int32_t timeout, IPCFHAL_Channel *))
    dlsym(handle_, kHI_recv);
  ipcf_func_.HorizonHal_IPCF_Send =
    //coverity[autosar_cpp14_a5_2_2_violation:SUPPRESS]
    (int (*)(const uint8_t *, int16_t, IPCFHAL_Channel *))
    dlsym(handle_, kHI_send);
  ipcf_func_.HorizonHal_IPCF_Deinit =
    //coverity[autosar_cpp14_a5_2_2_violation:SUPPRESS]
    (int (*)(IPCFHAL_Channel *))
    dlsym(handle_, kHI_deinit);
  CAN_LOG_T("LoadIpcfPlugin %s successfully", lib_path.c_str());
  return true;
}

ErrorCode IpcfDev::LoadChannelsInfo(const nlohmann::json& channels_info) {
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
    if (id < 0 || id > static_cast<std::int32_t>(HOBOT_CAN_HAL_IO_CHANNEL_MAX_NUM)) {
      CAN_LOG_E("id: %d is invalid.", id);
      return ErrorCode::ERROR_CODE_IO_CHANNEL_INVALID_ID;
    }

    // load channel info
    auto channel = channel_info["channel"];
    if (nullptr == channel) {
      CAN_LOG_E("Missing configuration item of %d.", id);
      return ErrorCode::ERROR_CODE_DEV_NO_CHANNEL_CONFIG;
    }
    std::string group_name = channel.value("name", "chassis");
    // snprintf(channel_list_[id].group_info.name, group_name.size(), "%s",
    //         group_name.c_str());
    memcpy(channel_list_[id].group_info.name, group_name.c_str(), group_name.size());
    std::cout << "group name is " << channel_list_[id].group_info.name << std::endl;
    channel_list_[id].group_info.instance
    //coverity[autosar_cpp14_m5_0_4_violation:SUPPRESS]
          = channel.value("instance", HOBOT_CAN_HAL_DEFAULT_VALUE_FOR_INT32);
    channel_list_[id].group_info.id
    //coverity[autosar_cpp14_m5_0_4_violation:SUPPRESS]
          = channel.value("channel", HOBOT_CAN_HAL_DEFAULT_VALUE_FOR_INT32);
    channel_list_[id].group_info.fifo_size
      //coverity[autosar_cpp14_m5_0_4_violation:SUPPRESS]
          = channel.value("fifo_size", HOBOT_CAN_HAL_DEFAULT_VALUE_FOR_INT32);
    channel_list_[id].group_info.fifo_type
      //coverity[autosar_cpp14_m5_0_4_violation:SUPPRESS]
          = channel.value("fifo_type", HOBOT_CAN_HAL_DEFAULT_VALUE_FOR_INT32);
    
    std::string dev_path = channel.value("dev_path", "/dev/ipcdrv");
    memcpy(channel_list_[id].group_info.ipcf_dev.dev_path, dev_path.c_str(), dev_path.size());
    std::string dev_name = channel.value("dev_name", "ipcdrv");
    memcpy(channel_list_[id].group_info.ipcf_dev.dev_name, dev_name.c_str(), dev_name.size());
    channel_list_[id].group_info.ipcf_hal.pkg_size_max =
                    channel.value("pkg_size_max", HOBOT_CAN_HAL_IO_CHANNEL_MAX_NUM);

    channel_list_[id].recv_timeout =
      channel.value("recv_timeout", HOBOT_CAN_HAL_DEFAULT_VALUE_FOR_INT32);

    CAN_LOG_T(
        "instance %d canhal channel %d info: name %s, ipcf channel %d, fifo_size %d, fifo_type %d, "
        "dev_path %s, dev_name %s, pkg_size_max %d recv_timeout %d.", 
		channel_list_[id].group_info.instance, id, channel_list_[id].group_info.name, channel_list_[id].group_info.id,
        channel_list_[id].group_info.fifo_size,
        channel_list_[id].group_info.fifo_type,
        channel_list_[id].group_info.ipcf_dev.dev_path,
        channel_list_[id].group_info.ipcf_dev.dev_name,
        channel_list_[id].group_info.ipcf_hal.pkg_size_max,
        channel_list_[id].recv_timeout);
  }
  return ErrorCode::ERROR_CODE_SUCCESS;
}

}  // namespace canhal
}  // namespace hobot
