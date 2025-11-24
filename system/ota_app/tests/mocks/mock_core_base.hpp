#pragma once
#include <cstdint>
#include <string>
#include <memory>
#include <sstream>
#include <array>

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
    kStmEnterUpdateMode = 500,
    kStmExitUpdateMode
};

struct MessageInfo {
    MsgType msgType;
    MsgId   msgId;
    MessageInfo(MsgType t, MsgId i) : msgType(t), msgId(i) {}
    MsgType getMsgType() const { return msgType; }
    MsgId   getMsgId()   const { return msgId; }
};

enum class ErrorCode : UInt16 { Ok=0, Fail=1, UpgradeTimeout=200 };

inline std::ostringstream& operator<<(std::ostringstream& out, ErrorCode ec) {
    switch(ec){
        case ErrorCode::Ok: out<<"Ok"; break;
        case ErrorCode::Fail: out<<"Fail"; break;
        case ErrorCode::UpgradeTimeout: out<<"UpgradeTimeout"; break;
        default: out<<"Unknown"; break;
    }
    return out;
}

enum class UpgradeResultType : UInt8 {
    kIdle=0,
    kInstalling=1,
    kInstallSucceed=2,
    kInstallFailed=3,
    kOtherFailures=4,
    kActivateSucceed=5
};

enum class EventId : UInt16 {
    EventFunctionManager = 1,
    EventUcmmProvider,
    EventUcmmRequester,
    EventStmRequester,
    EventVehicleDataRequester,
    EventDriveUpdaterProvider,
    EventUcmProvider,
    EventUcmRequesterMgr,
    EventDaProvider
};

// SeqId helper
constexpr UInt32 kNewSeqId = 1;

}}}} // namespaces