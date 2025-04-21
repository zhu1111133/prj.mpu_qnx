/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 */

#include "Dispatcher.h"
#include "DiagType.h"
#include "DiagSysInfoHandlers.h"
#include "DiagMcuHandlers.h"
#include "DiagEthernetHandlers.h"
#include "DiagLCMHandlers.h"
#include "DiagLogHandlers.h"
#include "DiagSecurityHandlers.h"
#include "DiagCameraHandlers.h"
#include "DiagThermalHandlers.h"
#include "DiagPDCameraHandlers.h"
#include "DiagDVHandlers.h"
#include "DiagBspHandlers.h"

namespace Diag
{
namespace MDiag
{

std::map<ServiceId, Dispatcher::DispatcherFactory *>
    T_factories = {

        //-----------------------------START MasterMcuHandler---------------------------------
        {std::make_tuple(0x14,SSID_UNUSED,DID_UNUSED),              &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x19,SSID_UNUSED,DID_UNUSED),              &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x27,SSID_SEC_SUB_SEED_L31,DID_UNUSED),    &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x27,SSID_SEC_SUB_KEY_L31,DID_UNUSED),     &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x28,SSID_UNUSED,DID_UNUSED),              &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x85,SSID_UNUSED,DID_UNUSED),              &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd01),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd08),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd05),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd10),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd13),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd20),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd88),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfde0),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x2E,SSID_UNUSED,0xfde0),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd0b),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x2E,SSID_UNUSED,0xfd0b),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd06),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x2E,SSID_UNUSED,0xfd06),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfdd9),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfdda),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x2E,SSID_UNUSED,0xfdda),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd0e),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x2E,SSID_UNUSED,0xfd0e),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd0f),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x2E,SSID_UNUSED,0xfd0f),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfddc),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x2E,SSID_UNUSED,0xfddc),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfddd),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x2E,SSID_UNUSED,0xfdde),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfddf),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x2E,SSID_UNUSED,0xfddf),                  &Mcu::DiagMasterMcuHandlers::myFactory}, 
        {std::make_tuple(0x22,SSID_UNUSED,0xfd1e),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x2E,SSID_UNUSED,0xfd1e),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd40),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfe02),                  &Mcu::DiagMasterMcuHandlers::myFactory}, 
        {std::make_tuple(0x22,SSID_UNUSED,0xfdea),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfdeb),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x2E,SSID_UNUSED,0xfdec),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x2E,SSID_UNUSED,0xfdf5),                  &Mcu::DiagMasterMcuHandlers::myFactory}, 
        {std::make_tuple(0x2E,SSID_UNUSED,0xfdfa),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfddb),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfea0),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd14),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x2e,SSID_UNUSED,0xfd14),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd68),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd16),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd17),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfdf4),                  &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe20),       &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_RESULT,0xfe20),      &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe21),       &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_RESULT,0xfe21),      &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe22),       &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe28),       &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_RESULT,0xfe28),      &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe29),       &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_RESULT,0xfe29),      &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfd0a),       &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_RESULT,0xfd0a),      &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfdd1),       &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfd0c),       &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfd0e),       &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe1e),       &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe40),       &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_RESULT,0xfe40),      &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe41),       &Mcu::DiagMasterMcuHandlers::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_RESULT,0xfe41),      &Mcu::DiagMasterMcuHandlers::myFactory},
        //-----------------------------END   MasterMcuHandler---------------------------------

        //-----------------------------START SysInfoHandler---------------------------------
        {std::make_tuple(0x22,SSID_UNUSED,0xf195), &SysInfo::ReadSwVersion::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xf193), &SysInfo::ReadHwVersion::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfdf6), &SysInfo::ReadProductPartNumber::myFactory},
        {std::make_tuple(0x2E,SSID_UNUSED,0xfdf6), &SysInfo::WriteProductPartNumber::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfdf7), &SysInfo::ReadProductSerialNumber::myFactory},
        {std::make_tuple(0x2E,SSID_UNUSED,0xfdf7), &SysInfo::WriteProductSerialNumber::myFactory},      
        {std::make_tuple(0x22,SSID_UNUSED,0xfea5), &SysInfo::ReadHDMapVersion::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfea6), &SysInfo::ReadBSWSwVersion::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfea3), &SysInfo::ReadSOCSwVersion::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfea2), &SysInfo::ReadChipIDAndUID::myFactory},
        //-----------------------------END   SysInfoHandler---------------------------------

        //-----------------------------START EthernetHandler---------------------------------
        {std::make_tuple(0x22,SSID_UNUSED,0xfd23), &Ethernet::ReadPHYStatus::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd24), &Ethernet::ReadSQIValues::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd25), &Ethernet::ReadPolarityDetectionStatus::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd27), &Ethernet::ReadPHYSpeedMode::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfde6), &Ethernet::ReadPingTestStatus::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfde7), &Ethernet::ReadSwitchSWVersion::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfde8), &Ethernet::ReadSwitchEFuseStatus::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfd00), &Ethernet::StartPHYTestMode::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_RESULT,0xfd00), &Ethernet::StartPHYTestMode::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfd01), &Ethernet::StartPHYSpeedAndMasterSlave::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_RESULT,0xfd01), &Ethernet::StartPHYSpeedAndMasterSlave::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfd02), &Ethernet::StartTCPDumpAction::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_STOP,0xfd02), &Ethernet::StopTCPDumpAction::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfd03), &Ethernet::StartPortMirror::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_STOP,0xfd03), &Ethernet::StopPortMirror::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfd04), &Ethernet::StartReadPHYMibStatistics::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_RESULT,0xfd04), &Ethernet::StartReadPHYMibStatistics::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfd06), &Ethernet::StartReadPHYLineStatus::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_RESULT,0xfd06), &Ethernet::StartReadPHYLineStatus::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfd0d), &Ethernet::StartEsmTest::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_RESULT,0xfd0d), &Ethernet::StartEsmTest::myFactory},        
        //-----------------------------END   EthernetHandler---------------------------------
        
        //-----------------------------START DiagLogHandler---------------------------------
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe33), &Log::StartClearLog::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_RESULT,0xfe33), &Log::RequestClearLogResult::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe35), &Log::StartGatherLog::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_RESULT,0xfe35), &Log::RequestGatherLogResult::myFactory},        
        //-----------------------------END   DiagLogHandler---------------------------------        

        //-----------------------------START LcmHandler---------------------------------
        {std::make_tuple(0x22,SSID_UNUSED,0xfd69),              &Lcm::ReadSystemMode::myFactory},
        {std::make_tuple(0x2E,SSID_UNUSED,0xfd69),              &Lcm::WriteSystemMode::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd44),              &Lcm::ReadDomainSystemMode::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe19),   &Lcm::SetToFastSleepMode::myFactory},
        //-----------------------------END   LcmHandler---------------------------------

        //-----------------------------START SercurityHandler---------------------------------
        {std::make_tuple(0x2e,SSID_UNUSED,0xfd42),              &Security::FirewallControl::myFactory},
        {std::make_tuple(0x2e,SSID_UNUSED,0xfd0a),              &Security::SetLifeCycle::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd0c),              &Security::GetLifeCycle::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfde2),              &Security::GetALLKeyInjectResult::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe23),   &Security::InjectKey::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_RESULT,0xfe23),  &Security::GetKeyInjectResult::myFactory},

        //-----------------------------END SercurityHandler---------------------------------

        //-----------------------------START CameraHandler---------------------------------
        {std::make_tuple(0x2e,SSID_UNUSED,0xfd45),              &Camera::WriteCameraRegisterValue::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe36),   &Camera::ReadCameraRegisterValue::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe37),   &Camera::ReadCameraFirewareVersion::myFactory},
        //-----------------------------END CameraHandler---------------------------------
        
        //-----------------------------START ThermalHandler---------------------------------
        {std::make_tuple(0x22,SSID_UNUSED,0xfd28),              &Thermal::ReadUSSHeathStatus::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd29),              &Thermal::ReadSocTemperature::myFactory},
        //-----------------------------END   ThermalHandler---------------------------------

        //-----------------------------START PDCameraHandler---------------------------------
        {std::make_tuple(0x22,SSID_UNUSED,0xfe01),              &PDCamera::ReadCameraGPIOStatus::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe05),   &PDCamera::StartRouteAllCameraToDisplay::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_STOP,0xfe05),    &PDCamera::StopRouteAllCameraToDisplay::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe16),   &PDCamera::StartDumpCamera::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_RESULT,0xfe16),  &PDCamera::RequestDumpCameraResult::myFactory},
        //-----------------------------END   PDCameraHandler---------------------------------
        
        //-----------------------------START DvHandler---------------------------------
        {std::make_tuple(0x2e,SSID_UNUSED,0xfd15),              &Dv::EnableCameraDmsLed::myFactory},
        {std::make_tuple(0x2e,SSID_UNUSED,0xfd66),              &Dv::SetDutIpAddress::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd80),              &Dv::ReadGPSInfo::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd81),              &Dv::ReadGPSLocalStatus::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd82),              &Dv::ReadGPSGyroStatus::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd87),              &Dv::ReadGNSSReceiverStatus::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd11),              &Dv::ReadSecurityChipStatus::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfd6a),              &Dv::ReadCameraFrameCheckResult::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe14),   &Dv::KillCameraUpperService::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe15),   &Dv::StartCameraTestPattern::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_STOP,0xfe15),    &Dv::StopCameraTestPattern::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe10),   &Dv::StartRouteCameraToDisplay::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_STOP,0xfe10),    &Dv::StopRouteCameraToDisplay::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe11),   &Dv::StartDisplayColorBar::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_STOP,0xfe11),    &Dv::StopDisplayColorBar::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe17),   &Dv::StartPullDumpCameraInputPattern::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe18),   &Dv::StartDelPullDumpCameraInputPattern::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe1a),   &Dv::StartGPUStressTest::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_STOP,0xfe1a),    &Dv::StopGPUStressTest::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe1b),   &Dv::StartCPUStressTest::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_STOP,0xfe1b),    &Dv::StopCPUStressTest::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_START,0xfe1f),   &Dv::StartBPUStressTest::myFactory},
        {std::make_tuple(0x31,SSID_ROUTINE_SUB_STOP,0xfe1f),    &Dv::StopBPUStressTest::myFactory},
        //-----------------------------END DvHandler---------------------------------

        //-----------------------------START BspHandler---------------------------------
        {std::make_tuple(0x22,SSID_UNUSED,0xfdf0),    &Bsp::ReadSOCPinStatus::myFactory},
        {std::make_tuple(0x22,SSID_UNUSED,0xfea1),    &Bsp::ReadUfsHealthData::myFactory},
        //-----------------------------END BspHandler---------------------------------
};

std::map<ServiceId, Dispatcher::DispatcherFactory *> conditionCheckFactories = {};

}   // end of namespace MDiag
}   // end of namespace Diag
