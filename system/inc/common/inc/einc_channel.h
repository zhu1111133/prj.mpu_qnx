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
#ifndef EINC_CHANNEL_H_
#define EINC_CHANNEL_H_ /*PRQA S 5003 ++*/

#include <string>

namespace wave3 {
namespace einc {
// --- Do NOT modify !---
static const std::string CHAN_NAME_SYSTEM_STATE   = "SystemState"; 
static const std::string CHAN_NAME_VEHICLE_DATA   = "VehicleData";
static const std::string CHAN_NAME_VEHICLE_SET    = "VehicleSet";
static const std::string CHAN_NAME_MCU_LOG        = "MCULog";
static const std::string CHAN_NAME_DIAGNOSTIC     = "Diagnostic";
static const std::string CHAN_NAME_FM             = "FM";
static const std::string CHAN_NAME_SW_UPDATE      = "SWUpdate";
static const std::string CHAN_NAME_SAFETY         = "Safety";
static const std::string CHAN_NAME_LIFE_CYCLE     = "LifeCycle";
static const std::string CHAN_NAME_THERMAL        = "Thermal";
static const std::string CHAN_NAME_SYSTEM_INFO    = "SystemInfo";
static const std::string CHAN_NAME_CAMERA_CTRL    = "CameraControl";
static const std::string CHAN_NAME_TIMING_SYNC    = "TimingSync";
static const std::string CHAN_NAME_Doip_Route_Can = "Doip_Route_Can";
static const std::string CHAN_NAME_FCT            = "FCT";
static const std::string CHAN_NAME_MAP_LOC        = "MapLoc";
static const std::string CHAN_NAME_PARKING_SIT    = "ParkingSIT";
static const std::string CHAN_NAME_PLANNING       = "Planning";
static const std::string CHAN_NAME_SHADOW         = "Shadow";
static const std::string CHAN_NAME_LIPER          = "Liper";
static const std::string CHAN_NAME_RADAR          = "Radar";
static const std::string CHAN_NAME_LOOPBACK_TEST  = "LoopbackTest";
static const std::string CHAN_NAME_EINC_INTERNAL  = "EincInternal";

static const std::string INST_IDENTIFIER_SYSTEM_STATE   = "101";
static const std::string INST_IDENTIFIER_VEHICLE_DATA   = "102";
static const std::string INST_IDENTIFIER_VEHICLE_SET    = "103";
static const std::string INST_IDENTIFIER_MCU_LOG        = "104";
static const std::string INST_IDENTIFIER_DIAGNOSTIC     = "105";
static const std::string INST_IDENTIFIER_FM             = "106";
static const std::string INST_IDENTIFIER_SW_UPDATE      = "107";
static const std::string INST_IDENTIFIER_SAFETY         = "108";
static const std::string INST_IDENTIFIER_LIFE_CYCLE     = "109";
static const std::string INST_IDENTIFIER_THERMAL        = "110";
static const std::string INST_IDENTIFIER_SYSTEM_INFO    = "111";
static const std::string INST_IDENTIFIER_CAMERA_CTRL    = "112";
static const std::string INST_IDENTIFIER_TIMING_SYNC    = "113";
static const std::string INST_IDENTIFIER_Doip_Route_Can = "114";
static const std::string INST_IDENTIFIER_FCT            = "122";
static const std::string INST_IDENTIFIER_MAP_LOC        = "123";
static const std::string INST_IDENTIFIER_PARKING_SIT    = "124";
static const std::string INST_IDENTIFIER_PLANNING       = "125";
static const std::string INST_IDENTIFIER_SHADOW         = "126";
static const std::string INST_IDENTIFIER_LIPER          = "127";
static const std::string INST_IDENTIFIER_RADAR          = "128";
static const std::string INST_IDENTIFIER_LOOPBACK_TEST  = "181";
static const std::string INST_IDENTIFIER_EINC_INTERNAL  = "182";
}
}

#endif
