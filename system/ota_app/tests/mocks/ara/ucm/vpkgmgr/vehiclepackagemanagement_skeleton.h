#pragma once
#ifndef VEHICLEPACKAGEMANAGEMENT_SKELETON_H
#define VEHICLEPACKAGEMANAGEMENT_SKELETON_H

#include <cstdint>
#include <memory>
#include <vector>
#include <array>
#include <string>

#include "vehiclepackagemanagement_common.h" // mock common types

namespace ara {
namespace core {
// Simple Future / Result stubs
template<typename T>
class Future {
public:
    Future() = default;
    T get() { return T{}; }
};
template<>
class Future<void> {
public:
    void get() {}
};
template<typename T>
struct Result {
    static Result<T> FromValue(const T&) { return {}; }
};
template<>
struct Result<void> {
    static Result<void> FromValue() { return {}; }
};
struct InstanceSpecifier { };
} // namespace core

namespace com {
struct InstanceIdentifier { };
struct InstanceIdentifierContainer : public std::vector<InstanceIdentifier> { };
enum class MethodCallProcessingMode : uint8_t { kEvent=0 };

template<typename Out, typename... In>
struct SkeletonMethod { };

template<typename T>
struct SkeletonField {
    using ValueType = T;
    T value{};
};
} // namespace com

namespace ucm {
namespace vpkgmgr {
namespace skeleton {

// Additional vector / enum stubs (not in mocked common header)
using SafetyStatesVectorType      = std::vector<uint8_t>;
using SafetyConditionsVectorType  = std::vector<uint8_t>;
using TransferStateType           = uint8_t; // simple state
using SwNameVersionVectorType     = ::ara::ucm::vpkgmgr::SwNameVersionVectorType;

// Methods namespace
namespace methods {
using ExecuterClassSwPackageInventory   = ara::com::SkeletonMethod<OutputSwPackageInventory, SwNameVersionVectorType>;
using ExecuterClassAllowCampaign        = ara::com::SkeletonMethod<OutputAllowCampaign>;
using ExecuterClassCancelCampaign       = ara::com::SkeletonMethod<OutputCancelCampaign, bool>;
using ExecuterClassGetSwClusterInfo     = ara::com::SkeletonMethod<OutputGetSwClusterInfo>;
using ExecuterClassGetSwPackages        = ara::com::SkeletonMethod<OutputGetSwPackages>;
using ExecuterClassTransferStart        = ara::com::SkeletonMethod<OutputTransferStart, SwNameType>;
using ExecuterClassTransferVehiclePackage= ara::com::SkeletonMethod<OutputTransferVehiclePackage, uint64_t>;
using ExecuterClassTransferData         = ara::com::SkeletonMethod<OutputTransferData, TransferIdType, ByteVectorType, uint64_t>;
using ExecuterClassTransferExit         = ara::com::SkeletonMethod<OutputTransferExit, TransferIdType>;
using ExecuterClassDeleteTransfer       = ara::com::SkeletonMethod<OutputDeleteTransfer, TransferIdType>;
using ExecuterClassCancel               = ara::com::SkeletonMethod<OutputCancel, TransferIdType>;
using ExecuterClassGetCampaignHistory   = ara::com::SkeletonMethod<OutputGetCampaignHistory, uint64_t, uint64_t>;
using ExecuterClassGetUpgradeResult     = ara::com::SkeletonMethod<OutputGetUpgradeResult>;
using ExecuterClassActivate             = ara::com::SkeletonMethod<OutputActivate>;
using ExecuterClassFinish               = ara::com::SkeletonMethod<OutputFinish>;
using ExecuterClassRevert               = ara::com::SkeletonMethod<OutputRevert>;
using ExecuterClassRollback             = ara::com::SkeletonMethod<OutputRollback>;
} // namespace methods

// Fields namespace
namespace fields {
using SafetyConditions = ara::com::SkeletonField<SafetyConditionsVectorType>;
using SafetyState      = ara::com::SkeletonField<SafetyStatesVectorType>;
using TransferState    = ara::com::SkeletonField<TransferStateType>;
using RequestedPackage = ara::com::SkeletonField<SwNameVersionType>;
} // namespace fields

// Mock skeleton
class VehiclePackageManagementSkeleton {
public:
    using SwPackageInventoryOutput    = OutputSwPackageInventory;
    using AllowCampaignOutput         = OutputAllowCampaign;
    using CancelCampaignOutput        = OutputCancelCampaign;
    using GetSwClusterInfoOutput      = OutputGetSwClusterInfo;
    using GetSwPackagesOutput         = OutputGetSwPackages;
    using TransferStartOutput         = OutputTransferStart;
    using TransferVehiclePackageOutput= OutputTransferVehiclePackage;
    using TransferDataOutput          = OutputTransferData;
    using TransferExitOutput          = OutputTransferExit;
    using DeleteTransferOutput        = OutputDeleteTransfer;
    using CancelOutput                = OutputCancel;
    using GetCampaignHistoryOutput    = OutputGetCampaignHistory;
    using GetUpgradeResultOutput      = OutputGetUpgradeResult;
    using ActivateOutput              = OutputActivate;
    using FinishOutput                = OutputFinish;
    using RevertOutput                = OutputRevert;
    using RollbackOutput              = OutputRollback;

    VehiclePackageManagementSkeleton(const ara::com::InstanceIdentifier&,
                                     ara::com::MethodCallProcessingMode = ara::com::MethodCallProcessingMode::kEvent) {}
    VehiclePackageManagementSkeleton(const ara::core::InstanceSpecifier&,
                                     ara::com::MethodCallProcessingMode = ara::com::MethodCallProcessingMode::kEvent) {}
    VehiclePackageManagementSkeleton(const ara::com::InstanceIdentifierContainer&,
                                     ara::com::MethodCallProcessingMode = ara::com::MethodCallProcessingMode::kEvent) {}
    virtual ~VehiclePackageManagementSkeleton() = default;

    ara::core::Result<void> OfferService() { return ara::core::Result<void>::FromValue(); }
    void StopOfferService() {}

    // Virtual methods (can be overridden in tests if needed)
    virtual ara::core::Future<OutputSwPackageInventory> SwPackageInventory(const SwNameVersionVectorType&) { return {}; }
    virtual ara::core::Future<OutputAllowCampaign>      AllowCampaign() { return {}; }
    virtual ara::core::Future<OutputCancelCampaign>     CancelCampaign(bool) { return {}; }
    virtual ara::core::Future<OutputGetSwClusterInfo>   GetSwClusterInfo() { return {}; }
    virtual ara::core::Future<OutputGetSwPackages>      GetSwPackages() { return {}; }
    virtual ara::core::Future<OutputTransferStart>      TransferStart(const SwNameType) { return {}; }
    virtual ara::core::Future<OutputTransferVehiclePackage> TransferVehiclePackage(uint64_t) { return {}; }
    virtual ara::core::Future<OutputTransferData>       TransferData(const TransferIdType, const ByteVectorType, uint64_t) { return {}; }
    virtual ara::core::Future<OutputTransferExit>       TransferExit(const TransferIdType) { return {}; }
    virtual ara::core::Future<OutputDeleteTransfer>     DeleteTransfer(const TransferIdType) { return {}; }
    virtual ara::core::Future<OutputCancel>             Cancel(const TransferIdType) { return {}; }
    virtual ara::core::Future<OutputGetCampaignHistory> GetCampaignHistory(uint64_t, uint64_t) { return {}; }
    virtual ara::core::Future<OutputGetUpgradeResult>   GetUpgradeResult() { return {}; }
    virtual ara::core::Future<OutputActivate>           Activate() { return {}; }
    virtual ara::core::Future<OutputFinish>             Finish() { return {}; }
    virtual ara::core::Future<OutputRevert>             Revert() { return {}; }
    virtual ara::core::Future<OutputRollback>           Rollback() { return {}; }

    // Field instances
    fields::SafetyConditions SafetyConditions{};
    fields::SafetyState      SafetyState{};
    fields::TransferState    TransferState{};
    fields::RequestedPackage RequestedPackage{};
};

} // namespace skeleton
} // namespace vpkgmgr
} // namespace ucm
} // namespace ara

#endif