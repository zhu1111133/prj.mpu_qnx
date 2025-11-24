#ifndef ARATYPES_HPP
#define ARATYPES_HPP

#include "mock_core_base.hpp"

namespace bosch {
namespace bsw {
namespace ucmm {

// Re‑use basic String/UInt types from mock_core_base
using UcmId                 = bosch::bsw::String;
using SwNameType            = bosch::bsw::String;
using UCMIdentifierType     = bosch::bsw::String;
using SafetyConditionType   = bosch::bsw::String;
using StrongRevisionLabelString = bosch::bsw::String;

// Simple container aliases
template<typename T, std::size_t N>
using Array = std::array<T, N>;
template<typename T>
using Vector = std::vector<T>;

// Namespace ARATypes (original groups many types)
namespace ARATypes {

// TransferIdType (original: Array<uint8_t,16>)
using TransferIdType = Array<uint8_t, 16>;
using SwInfoNameType = bosch::bsw::String;
using ByteVectorType = Vector<uint8_t>;

// Minimal enums used in UCM logic (extend if needed)
enum class TransferStartSuccessType : uint8_t { kSuccess=0x00, kInsufficientMemory=0x01 };
struct TransferStartReturnType { TransferIdType TransferId{}; TransferStartSuccessType TransferStartSuccess{}; };

enum class TransferDataReturnType : uint8_t {
    kSuccess=0x00, kIncorrectBlock=0x01, kIncorrectSize=0x02, kInsufficientMemory=0x03,
    kInvalidTransferId=0x04, kOperationNotPermitted=0x05
};

enum class TransferExitReturnType : uint8_t {
    kSuccess=0x00, kInsufficientData=0x01, kPackageInconsistent=0x02,
    kInvalidTransferId=0x03, kOperationNotPermitted=0x04
};

enum class TransferStateType : uint8_t {
    kIdle=0x00, kSyncing=0x01, kTransferring=0x02, kUpdating=0x03, kCancelling=0x04
};

enum class ProcessResultType : uint8_t {
    kSuccess=0x00, kReject=0x01, kInvalidManifest=0x02, kInsufficientMemory=0x03,
    kInvalidTransferId=0x04, kOperationNotPermitted=0x05, kErrorAuthenticationFailed=0x06
};

struct ProcessSwPackageReturnType {
    ProcessResultType result{};
    TransferIdType    transferId{};
};

enum class SwPackageStateType : uint8_t {
    kTransferring=0x00, kTransferred=0x01, kProcessing=0x02, kProcessed=0x03
};

struct SwPackageInfoType {
    SwInfoNameType Name{};
    StrongRevisionLabelString Version{};
    TransferIdType TransferID{};
    uint64_t ConsecutiveBytesReceived{};
    uint64_t ConsecutiveBlocksReceived{};
    SwPackageStateType State{};
};
using SwPackageInfoVectorType = Vector<SwPackageInfoType>;

enum class LogLevelType : uint8_t { kOff=0, kFatal=1, kError=2, kWarning=3, kInfo=4, kDebug=5, kVerbose=6 };
class LogEntryType { LogLevelType LogLevel{}; bosch::bsw::String Message{}; };
using LogType = Vector<LogEntryType>;

enum class CM_UpgradeResultType : uint8_t {
    kIdle=0x00, kTransferring=0x01, kTransferSucceed=0x02, kTransferFailed=0x03,
    kInstalling=0x07, kInstallSucceed=0x08, kInstallFailed=0x09,
    kActivating=0x0d, kActivateSucceed=0x0e, kActivateFailed=0x0f,
    kOtherFailures=0x19, kInvalid=0xFF
};
using UpgradeResultType = CM_UpgradeResultType;
using UpgradeResultVectorType = Vector<UpgradeResultType>;

struct SwNameVersionType { SwNameType Name{}; StrongRevisionLabelString Version{}; };
using SwNameVersionVectorType = Vector<SwNameVersionType>;

using SafetyConditionsVectorType = Vector<SafetyConditionType>;
using SafetyConditions = SafetyConditionsVectorType;

enum class CM_CampaignStateType : uint8_t {
    kIdle=0x00, kSyncing=0x01, kVehiclePackageTransferring=0x02, kTransferring=0x04,
    kProcessing=0x06, kActivating=0x08
};
using CampaignStateType = CM_CampaignStateType;

} // namespace ARATypes

} // namespace ucmm
} // namespace bsw
} // namespace bosch

#endif // ARATYPES_HPP