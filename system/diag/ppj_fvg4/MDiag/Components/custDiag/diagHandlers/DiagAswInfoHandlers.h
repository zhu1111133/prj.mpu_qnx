#ifndef DIAGASWINFOHANDLES_H_
#define DIAGASWINFOHANDLES_H_
#include "Dispatcher.h"

namespace Diag {
namespace MDiag {
namespace Asw {

constexpr size_t EDR_DATA_SIZE = 286U;
constexpr size_t EDR_DATA_COUNTER_SIZE = 7U;
constexpr uint16_t EDR_PRELIMWARN_STATR_BYTE = 0U;
constexpr uint16_t EDR_MAINWARN_STATR_BYTE = 286U;
constexpr uint16_t EDR_AUTOPARTBRAKE_STATR_BYTE = 572U;
constexpr uint16_t EDR_CITYANB_STATR_BYTE = 858U;
constexpr uint16_t EDR_TARGETBRAKE_STATR_BYTE = 1144U;
constexpr uint16_t EDR_ESS_STATR_BYTE = 1430U;
constexpr uint16_t EDR_AES_STATR_BYTE = 1716U;
constexpr uint16_t EDR_RCTA_STATR_BYTE = 2002U;
constexpr uint16_t EDR_RCTB_STATR_BYTE = 2288U;
const std::string edrdata = "edrData";
const std::string edrCounter = "edrCounter";

/**
* @brief The ReadCalibrationParameter class is used for Read Calibration Parameter
* DID: 4007
*/
DEF_DISPACTHER_HANDLER(ReadCalibrationParameter)

/**
* @brief The ReadImuCalibrationParameter class is used for Read Imu Calibration Parameter
* DID: 4007
*/
DEF_DISPACTHER_HANDLER(ReadImuCalibrationParameter)

/**
* @brief The ReadHdMapAccountError class is used for Read HdMap Account Error
* DID: 4016
*/
DEF_DISPACTHER_HANDLER(ReadHdMapAccountError)

/**
* @brief The StartEolAlignment class is used for Start Eol Alignment 
* RID: 4081
*/
DEF_DISPACTHER_HANDLER(StartEolAlignment)

/**
* @brief The RequuestEolAlignmentResult class is used for Request Eol Alignment Result
* RID: 4081
*/
DEF_DISPACTHER_HANDLER(RequestEolAlignmentResult)

/**
* @brief The StartAftersaleAlignment class is used for Start After sale Alignment
* RID: 4082
*/
DEF_DISPACTHER_HANDLER(StartAftersaleAlignment)

/**
* @brief The RequestAftersaleAlignmentResult class is used for Request After sale Alignment Result
* RID: 4082
*/
DEF_DISPACTHER_HANDLER(RequestAftersaleAlignmentResult)

/**
* @brief The StartTargetInquire class is used for Start Target Inquire
* RID: 4083
*/
DEF_DISPACTHER_HANDLER(StartTargetInquire)

/**
* @brief The StartDynamicAlignment class is used for Start Dynamic Alignment
* RID: 4084
*/
DEF_DISPACTHER_HANDLER(StartDynamicAlignment)

/**
* @brief The RequestDynamicAlignmentResult class is used for Request Dynamic Alignment Result
* RID: 4084
*/
DEF_DISPACTHER_HANDLER(RequestDynamicAlignmentResult)

/**
* @brief The StartTargetCollection class is used for Start Target Collection
* RID: 4088
*/
DEF_DISPACTHER_HANDLER(StartTargetCollection)

/**
* @brief The RequestTargetCollectionResult class is used for Request Target Collection Result
* RID: 4088
*/
DEF_DISPACTHER_HANDLER(RequestTargetCollectionResult)

/**
* @brief The ReadCameraLinkStatus class is used for Read Camera Link Status
* DID: 4019
*/
DEF_DISPACTHER_HANDLER(ReadCameraLinkStatus)

/**
* @brief The ReadEDRPrelimWarnInfo class is used for Read EDR PrelimWarn Info
* DID: 4020
*/
DEF_DISPACTHER_HANDLER(ReadEDRPrelimWarnInfo)

/**
* @brief The ReadEDRMainWarnInfo class is used for Read EDR Main Warn Info
* DID: 4021
*/
DEF_DISPACTHER_HANDLER(ReadEDRMainWarnInfo)

/**
* @brief The ReadEDRAutoPartBrakeInfo class is used for Read EDR Auto Part Brake Info
* DID: 4022
*/
DEF_DISPACTHER_HANDLER(ReadEDRAutoPartBrakeInfo)

/**
* @brief The ReadEDRCityANBInfo class is used for Read EDR City ANB Info
* DID: 4023
*/
DEF_DISPACTHER_HANDLER(ReadEDRCityANBInfo)

/**
* @brief The ReadEDRTargetBrakeInfo class is used for Read EDR Target Brake Info
* DID: 4024
*/
DEF_DISPACTHER_HANDLER(ReadEDRTargetBrakeInfo)

/**
* @brief The ReadEDREssInfo class is used for Read EDR Ess Info
* DID: 4025
*/
DEF_DISPACTHER_HANDLER(ReadEDREssInfo)

/**
* @brief The ReadEDRAESInfo class is used for Read EDR AES Info
* DID: 4026
*/
DEF_DISPACTHER_HANDLER(ReadEDRAESInfo)

/**
* @brief The ReadEDRRCTAInfo class is used for Read EDR RCTA Info
* DID: 4027
*/
DEF_DISPACTHER_HANDLER(ReadEDRRCTAInfo)

/**
* @brief The ReadEDRRCTBInfo class is used for Read EDR RCTB Info
* DID: 4028
*/
DEF_DISPACTHER_HANDLER(ReadEDRRCTBInfo)

/**
* @brief The ReadEDRFunctionCounterInfo class is used for Read EDR Function Counter Info
* DID: 4029
*/
DEF_DISPACTHER_HANDLER(ReadEDRFunctionCounterInfo)

} // namespace Asw
} // namespace MDiag
} // namespace Diag
#endif
