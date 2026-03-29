//SPDX-License-Identifier: LicenseRef-HorizonRoboticsProprietary
/*************************************************************************************
 *                                COPYRIGHT NOTICE
 *                 Copyright (C) 2022 -2024 Horizon Robotics, Inc.
 *                                All rights reserved.
 ************************************************************************************/


#ifndef SRC_BASIC_COMP_CHANNEL_SPI_DEV_H_
#define SRC_BASIC_COMP_CHANNEL_SPI_DEV_H_

#include <unordered_map>
#include "spihal/hb_spi_hal.h"
#include "device.h"

namespace hobot {
namespace canhal {

struct SpiChannelInfo {
  SPIHAL_Group group_info;
  int32_t recv_timeout {-1};
  std::atomic_bool inited {false};
};

struct SpiFunc {
  int (*HorizonHal_Group_Init)(SPIHAL_Group *group);
  int (*HorizonHal_Group_Config)(SPIHAL_Group *group);
  int (*HorizonHal_Group_Deinit)(SPIHAL_Group *group);
  int (*HorizonHal_Group_Recv)(uint8_t *data, int16_t length, int32_t timeout,
                               SPIHAL_Group *group, uint8_t en_parser);
  int (*HorizonHal_Group_Send)(const uint8_t *data, int16_t length,
                               SPIHAL_Group *group);
};

class SpiDev : public IODev{
  public:
   SpiDev() : IODev(DevType::DEV_SPI) {
    // do nothing.
   }
   ~SpiDev() = default;
  virtual ErrorCode Init(const nlohmann::json& config);
  virtual void Denit();
  virtual ErrorCode InitChannel(int32_t id);
  virtual void DeinitChannel(int32_t id);
  virtual ErrorCode GetMsgData(int32_t id, RawPack& buf);
  virtual int32_t SendMsgData(int32_t id, RawPack& buf);

 private:
  bool LoadSpiPlugin(std::string lib_path);
  ErrorCode LoadChannelsInfo(const nlohmann::json& channels_info);

 private:
  std::unordered_map<int32_t, SpiChannelInfo> channel_list_;  // <id, channel>
  SpiFunc spi_func_;
  void* handle_ {nullptr};
};

}  // namespace canhal
}  // namespace hobot

#endif  // SRC_BASIC_COMP_CHANNEL_SPI_DEV_H_