#ifndef DIAGDVHANDLERS_H_
#define DIAGDVHANDLERS_H_

#include "Dispatcher.h"

namespace Diag{
namespace MDiag{
namespace Dv{


/**
* @brief The EnableCameraDmsLed class is used for Enable Camera Dms Led
* DID: FD15
*/
DEF_DISPACTHER_HANDLER(EnableCameraDmsLed)

/**
* @brief The SetDutIpAddress class is used for Set Dut Ip Address
* DID: FD66
*/
DEF_DISPACTHER_HANDLER(SetDutIpAddress)

/**
* @brief The ReadGPSInfo class is used for Read GPS Info
* DID: FD80
*/
DEF_DISPACTHER_HANDLER(ReadGPSInfo)

/**
* @brief The ReadGPSLocalStatus class is used for Read GPS Local Status
* DID: FD81
*/
DEF_DISPACTHER_HANDLER(ReadGPSLocalStatus)

/**
* @brief The ReadGPSGyroStatus class is used for Read GPS Gyro Status
* DID: FD82
*/
DEF_DISPACTHER_HANDLER(ReadGPSGyroStatus)

/**
* @brief The ReadGNSSReceiverStatus class is used for Read GNSS Receiver Status
* DID: FD87
*/
DEF_DISPACTHER_HANDLER(ReadGNSSReceiverStatus)


/**
* @brief The ReadSecurityChipStatus class is used for Read Security Chip Status
* DID: FD11
*/
DEF_DISPACTHER_HANDLER(ReadSecurityChipStatus)

/**
* @brief The KillCameraUpperService class is used for Kill Camera Upper Service
* RID: FE14
*/
DEF_DISPACTHER_HANDLER(KillCameraUpperService)

/**
* @brief The StartCameraTestPattern class is used for Start Camera Test Pattern
* RID: FE15
*/
DEF_DISPACTHER_HANDLER(StartCameraTestPattern)

/**
* @brief The StopCameraTestPattern class is used for Stop Camera Test Pattern
* RID: FE15
*/
DEF_DISPACTHER_HANDLER(StopCameraTestPattern)

/**
* @brief The StartRouteCameraToDisplay class is used for Start Route Camera To Display
* RID: FE10
*/
DEF_DISPACTHER_HANDLER(StartRouteCameraToDisplay)

/**
* @brief The StopRouteCameraToDisplay class is used for Stop Route Camera To Display
* RID: FE10
*/
DEF_DISPACTHER_HANDLER(StopRouteCameraToDisplay)

/**
* @brief The StartRouteCameraGroupToDisplay class is used for Start Route Camera Group To Display
* RID: FE05
*/
DEF_DISPACTHER_HANDLER(StartRouteCameraGroupToDisplay)

/**
* @brief The StopRouteCameraGroupToDisplay class is used for Stop Route Camera Group To Display
* RID: FE05
*/
DEF_DISPACTHER_HANDLER(StopRouteCameraGroupToDisplay)

/**
* @brief The StartDisplayColorBar class is used for Start Start Display ColorBar
* RID: FE11
*/
DEF_DISPACTHER_HANDLER(StartDisplayColorBar)

/**
* @brief The StopDisplayColorBar class is used for Stop Display Color Bar
* RID: FE11
*/
DEF_DISPACTHER_HANDLER(StopDisplayColorBar)

/**
* @brief The StartDumpCameraInputPattern class is used for Start Dump Camera Input Pattern
* RID: FE16
*/
DEF_DISPACTHER_HANDLER(StartDumpCameraInputPattern)

/**
* @brief The RequestDumpCameraInputPatternResult class is used for Request Dump Camera Input Pattern Result
* RID: FE16
*/
DEF_DISPACTHER_HANDLER(RequestDumpCameraInputPatternResult)

/**
* @brief The StartPullDumpCameraInputPattern class is used for Start Pull Dump Camera Input Pattern
* RID: FE17
*/
DEF_DISPACTHER_HANDLER(StartPullDumpCameraInputPattern)

/**
* @brief The StartDelPullDumpCameraInputPattern class is used for Start Del Pull Dump Camera Input Pattern
* RID: FE18
*/
DEF_DISPACTHER_HANDLER(StartDelPullDumpCameraInputPattern)

/**
* @brief The ReadCameraFrameCheckResult class is used for read camera frame check result
* DID: 0xFD6A
*/
DEF_DISPACTHER_HANDLER(ReadCameraFrameCheckResult)

/**
* @brief The StartGPUStressTest class is used for Start GPU Stress Test
* RID: FE1A
*/
DEF_DISPACTHER_HANDLER(StartGPUStressTest)

/**
* @brief The StopGPUStressTest class is used for Stop GPU Stress Test
* RID: FE1A
*/
DEF_DISPACTHER_HANDLER(StopGPUStressTest)

/**
* @brief The StartCPUStressTest class is used for Start CPU Stress Test
* RID: FE1B
*/
DEF_DISPACTHER_HANDLER(StartCPUStressTest)

/**
* @brief The StopCPUStressTest class is used for Stop CPU Stress Test
* RID: FE1B
*/
DEF_DISPACTHER_HANDLER(StopCPUStressTest)

/**
* @brief The StartBPUStressTest class is used for Start BPU Stress Test
* RID: FE1F
*/
DEF_DISPACTHER_HANDLER(StartBPUStressTest)

/**
* @brief The StopBPUStressTest class is used for Stop BPU Stress Test
* RID: FE1F
*/
DEF_DISPACTHER_HANDLER(StopBPUStressTest)

} //namespace Dv
} //namespace MDiag
} //namespace Diag
#endif //DIAGDVHANDLERS_H_
