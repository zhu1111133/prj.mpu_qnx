/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================
#ifndef _EINC_CHANNEL_H_
#define _EINC_CHANNEL_H_ /*PRQA S 5003 ++*/

#include <string>

namespace wave3 {
namespace einc {
namespace{

// --- Do NOT modify !---
const std::string CHAN_NAME_SYSTEM_STATE   = "SystemState"; 
const std::string CHAN_NAME_VEHICLE_DATA   = "VehicleData";
const std::string CHAN_NAME_VEHICLE_SET    = "VehicleSet";
const std::string CHAN_NAME_MCU_LOG        = "MCULog";
const std::string CHAN_NAME_DIAGNOSTIC     = "Diagnostic";
const std::string CHAN_NAME_FM             = "FM";
const std::string CHAN_NAME_SW_UPDATE      = "SWUpdate";
const std::string CHAN_NAME_SAFETY         = "Safety";
const std::string CHAN_NAME_LIFE_CYCLE     = "LifeCycle";
const std::string CHAN_NAME_THERMAL        = "Thermal";
const std::string CHAN_NAME_SYSTEM_INFO    = "SystemInfo";
const std::string CHAN_NAME_CAMERA_CTRL    = "CameraControl";
const std::string CHAN_NAME_TIMING_SYNC    = "TimingSync";
const std::string CHAN_NAME_FCT            = "FCT";
const std::string CHAN_NAME_MAP_LOC        = "MapLoc";
const std::string CHAN_NAME_PARKING_SIT    = "ParkingSIT";
const std::string CHAN_NAME_PLANNING       = "Planning";
const std::string CHAN_NAME_SHADOW         = "Shadow";
const std::string CHAN_NAME_LIPER          = "Liper";
const std::string CHAN_NAME_RADAR          = "Radar";
const std::string CHAN_NAME_LOOPBACK_TEST  = "LoopbackTest";
const std::string CHAN_NAME_EINC_INTERNAL  = "EincInternal";

const std::string INST_IDENTIFIER_SYSTEM_STATE   = "101";
const std::string INST_IDENTIFIER_VEHICLE_DATA   = "102";
const std::string INST_IDENTIFIER_VEHICLE_SET    = "103";
const std::string INST_IDENTIFIER_MCU_LOG        = "104";
const std::string INST_IDENTIFIER_DIAGNOSTIC     = "105";
const std::string INST_IDENTIFIER_FM             = "106";
const std::string INST_IDENTIFIER_SW_UPDATE      = "107";
const std::string INST_IDENTIFIER_SAFETY         = "108";
const std::string INST_IDENTIFIER_LIFE_CYCLE     = "109";
const std::string INST_IDENTIFIER_THERMAL        = "110";
const std::string INST_IDENTIFIER_SYSTEM_INFO    = "111";
const std::string INST_IDENTIFIER_CAMERA_CTRL    = "112";
const std::string INST_IDENTIFIER_TIMING_SYNC    = "113";
const std::string INST_IDENTIFIER_FCT            = "122";
const std::string INST_IDENTIFIER_MAP_LOC        = "123";
const std::string INST_IDENTIFIER_PARKING_SIT    = "124";
const std::string INST_IDENTIFIER_PLANNING       = "125";
const std::string INST_IDENTIFIER_SHADOW         = "126";
const std::string INST_IDENTIFIER_LIPER          = "127";
const std::string INST_IDENTIFIER_RADAR          = "128";
const std::string INST_IDENTIFIER_LOOPBACK_TEST  = "181";
const std::string INST_IDENTIFIER_EINC_INTERNAL  = "182";
}
}
}

#endif
