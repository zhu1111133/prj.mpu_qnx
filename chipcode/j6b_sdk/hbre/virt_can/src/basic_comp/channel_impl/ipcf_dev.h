//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/


#ifndef SRC_BASIC_COMP_CHANNEL_IPCF_DEV_H_
#define SRC_BASIC_COMP_CHANNEL_IPCF_DEV_H_

#include <unordered_map>
#include "hb_ipcf_hal.h"
#include "device.h"

namespace hobot {
namespace canhal {

struct SpiChannelInfo {
  IPCFHAL_Channel group_info;
  int32_t recv_timeout {-1};
  std::atomic_bool inited {false};
};

struct IpcfFunc {
  int (*HorizonHal_IPCF_Init)(IPCFHAL_Channel *channel);
  int (*HorizonHal_IPCF_GetChannelbyJson)(const char *name,
      IPCFHAL_Channel *channel, const char *json_file);
  int (*HorizonHal_IPCF_Config)(IPCFHAL_Channel *channel);
  int (*HorizonHal_IPCF_Recv)(uint8_t *data, int16_t length,
      int32_t timeout, IPCFHAL_Channel *channel);
  int (*HorizonHal_IPCF_Send)(const uint8_t *data, int16_t length,
      IPCFHAL_Channel *channel);
  int (*HorizonHal_IPCF_Deinit)(IPCFHAL_Channel *channel);
};

class IpcfDev : public IODev{
  public:
   //coverity[autosar_cpp14_a12_1_1_violation:SUPPRESS]
   IpcfDev() : IODev(DevType::DEV_SPI) {
    // do nothing.
   //coverity[uninit_member:SUPPRESS], ## violation reason uninit_member
   }
   ~IpcfDev() = default;
  virtual ErrorCode Init(const nlohmann::json& config);
  virtual void Denit();
  virtual ErrorCode InitChannel(int32_t id);
  virtual void DeinitChannel(int32_t id);
  virtual ErrorCode GetMsgData(int32_t id, RawPack& buf);
  virtual int32_t SendMsgData(int32_t id, RawPack& buf);

 private:
  bool LoadIpcfPlugin(std::string lib_path);
  ErrorCode LoadChannelsInfo(const nlohmann::json& channels_info);

 private:
  std::unordered_map<int32_t, SpiChannelInfo> channel_list_;  // <id, channel>
  //coverity[autosar_cpp14_a12_1_1_violation:SUPPRESS]
  IpcfFunc ipcf_func_;
  void* handle_ {nullptr};
};

}  // namespace canhal
}  // namespace hobot

#endif  // SRC_BASIC_COMP_CHANNEL_IPCF_DEV_H_
