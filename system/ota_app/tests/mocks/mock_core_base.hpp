#pragma once
#include <cstdint>
#include <string>
#include <memory>
#include <vector>
#include <utility>
#include <sstream>

namespace bosch { namespace bsw {
using String = std::string;
using Bool   = bool;
using UInt8  = std::uint8_t;
using UInt16 = std::uint16_t;
using UInt32 = std::uint32_t;
using UInt64 = std::uint64_t;
}}

namespace bosch { namespace bsw { namespace swupdate { namespace com {

// Percent
using Percent = UInt8;

// MsgType / MsgId
enum class MsgType : UInt16 { kPrcReq=1, kPrcRes, kEvtReq, kEvtInd };

enum class MsgId : UInt16 {
    kDaGetReady = 10,
    kDaGetResult,
    kDaGetResultInd,
    kDaGetProgress,
    kDaGetInfo,
    kDaUpgradeStart,
    kDaNotifyFininsh,
    kDaNotifyResult,
    kDaGetActiveBootChain,
    kDaChangeBootChain,
    kDaFinishAndReboot,
    kFuncCheckMode = 200,
    kFuncChangeSystemMode,
    kFuncSystemReboot,
    kFuncGetVehicleStatus,
    kFuncTransferVehiclePackage,
    kFuncTransferVehiclePackageData,
    kFuncTransferSoftwarePackageData,
    kFuncStartActivating,
    kVpmTransferVehiclePackage
};

struct MessageInfo {
    MsgType msgType;
    MsgId   msgId;
    MessageInfo(MsgType t, MsgId i) : msgType(t), msgId(i) {}
    MsgType getMsgType() const { return msgType; }
    MsgId   getMsgId()   const { return msgId; }
};

// ErrorCode
enum class ErrorCode : UInt16 { Ok=0, Fail=1, UpgradeTimeout=200 };
inline std::ostringstream& operator<<(std::ostringstream& o, ErrorCode e){
    switch(e){case ErrorCode::Ok:o<<"Ok";break;case ErrorCode::Fail:o<<"Fail";break;case ErrorCode::UpgradeTimeout:o<<"UpgradeTimeout";break;default:o<<"Unknown";}
    return o;
}

// UpgradeResult
enum class UpgradeResultType : UInt8 {
    kIdle=0, kInstalling=1, kInstallSucceed=2, kInstallFailed=3, kOtherFailures=4, kActivateSucceed=5
};
using UpgradeResultVectorType = std::vector<UpgradeResultType>;

enum class  EventId : UInt16 {
    EventFunctionManager = 1,
    EventFunctionManager_UCMM,
    EventFunctionManager_UCM,
    EventUcmmProvider,
    EventUcmmRequester,
    EventStmRequester,
    EventVehicleDataRequester,
    EventDriveUpdaterProvider,
    EventUcmProvider,
    EventUcmRequesterMgr,
    EventDaProvider
};

constexpr UInt32 kNewSeqId = 1;

}}}} // namespaces

// Helper data types used in UT
namespace bosch { namespace bsw { namespace otaclient {
using VectorVehicleData = std::vector<std::pair<bosch::bsw::String, bosch::bsw::String>>;
}}}