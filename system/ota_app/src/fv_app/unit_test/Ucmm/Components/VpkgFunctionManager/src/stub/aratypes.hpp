#ifndef UCMM_VPKGFUNCTIONMANAGER_ARATYPES_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_ARATYPES_STUB_HPP

#include <array>
#include "typesdefine.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

using UCMIdentifierType = String;
using UcmId = String;
using SwNameType = String;
using SoftwarePackageName = String;

namespace ARATypes
{
using TransferIdType = std::array<UInt8, 16>;

struct SwNameVersionType
{
    String Name{};
    String Version{};
};

struct SwPackageInfoType
{
};
struct SwDescType
{
};

using SwPackageInfoVectorType = Vector<SwPackageInfoType>;
using SwDescVectorType = Vector<SwDescType>;
using UpgradeResultsType = Vector<UInt8>;
using CampaignHistoryType = Vector<UInt64>;

using SafetyConditions = Vector<String>;
using SafetyConditionsVectorType = SafetyConditions;

enum class SafetyStatesType : UInt8
{
    Safe = 0U,
    NotSafe,
    NotSupported,
};
using SafetyStatesVectorType = Vector<SafetyStatesType>;

enum class CampaignStateType : UInt8
{
    kIdle = 0U,
    kActivating,
    kActivateApproving,
    kVehicleChecking,
    kRollingBack,
    kTransferring,
    kTransferApproving,
    kProcessing,
    kProcessApproving,
    kVehiclePackageTransferring,
};

enum class TransferStateType : UInt8
{
    kIdle = 0U,
    kTransferring,
    kUpdating,
};

enum class PackageManagerStatusType : UInt8
{
    kIdle = 0U,
    kBusy,
    kReady,
    kActivated,
};

}  // namespace ARATypes

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch

#endif
