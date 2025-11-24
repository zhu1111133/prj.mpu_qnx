#pragma once
#ifndef ARA_UCM_PKGMGR_VDI_VEHICLEDRIVERAPPLICATION_SKELETON_H_INCLUDED
#define ARA_UCM_PKGMGR_VDI_VEHICLEDRIVERAPPLICATION_SKELETON_H_INCLUDED

#include <cstdint>
#include <memory>
#include <vector>
#include <functional>

namespace ara {
namespace core {
template<typename T>
class Future {
public:
    Future() = default;
    T get() { return T{}; }
};
// template<>
// class Future<void> {
// public:
//     void get() {}
// };

template<typename T>
struct Result {
    static Result<T> FromValue(const T&) { return {}; }
};
template<>
struct Result<void> {
    static Result<void> FromValue() { return {}; }
};
} // namespace core

namespace com {
struct InstanceIdentifier { };
struct InstanceIdentifierContainer : public std::vector<InstanceIdentifier> { };
enum class MethodCallProcessingMode : uint8_t { kEvent=0 };
template<typename T, typename... Args>
struct SkeletonMethod { };
template<typename T, bool = true, bool = false, bool = true>
struct SkeletonField {
    using ValueType = T;
    T value{};
};
template<typename T>
struct SkeletonField<T> {
    using ValueType = T;
    T value{};
};
} // namespace com

namespace ucm {
namespace pkgmgr {
namespace vdi {
namespace skeleton {

// Dummy types normally generated from common header
struct OutputCancelCampaign { };
struct OutputAllowCampaign { };
struct OutputDriverApproval { };
struct OutputGetCampaignHistory { };
struct OutputGetSwClusterDescription { };
struct OutputGetSwPackageDescription { };
struct OutputGetSwProcessProgress { };
struct OutputGetSwTransferProgress { };

using SafetyStatesVectorType      = std::vector<uint8_t>;
using SafetyConditionsVectorType  = std::vector<uint8_t>;
using CampaignStateType           = uint8_t;

// Methods namespace mocks
namespace methods {
using ExecuterClassCancelCampaign         = ara::com::SkeletonMethod<OutputCancelCampaign, bool>;
using ExecuterClassAllowCampaign          = ara::com::SkeletonMethod<OutputAllowCampaign>;
using ExecuterClassDriverApproval         = ara::com::SkeletonMethod<OutputDriverApproval, bool, SafetyStatesVectorType>;
using ExecuterClassGetCampaignHistory     = ara::com::SkeletonMethod<OutputGetCampaignHistory, uint64_t, uint64_t>;
using ExecuterClassGetSwClusterDescription= ara::com::SkeletonMethod<OutputGetSwClusterDescription>;
using ExecuterClassGetSwPackageDescription= ara::com::SkeletonMethod<OutputGetSwPackageDescription>;
using ExecuterClassGetSwProcessProgress   = ara::com::SkeletonMethod<OutputGetSwProcessProgress>;
using ExecuterClassGetSwTransferProgress  = ara::com::SkeletonMethod<OutputGetSwTransferProgress>;
} // namespace methods

// Fields namespace mocks
namespace fields {
using ApprovalRequired  = ara::com::SkeletonField<bool>;
using CampaignState     = ara::com::SkeletonField<CampaignStateType>;
using SafetyConditions  = ara::com::SkeletonField<SafetyConditionsVectorType>;
using SafetyState       = ara::com::SkeletonField<SafetyStatesVectorType>;
} // namespace fields

class VehicleDriverApplicationSkeleton {
public:
    using CancelCampaignOutput         = OutputCancelCampaign;
    using AllowCampaignOutput          = OutputAllowCampaign;
    using DriverApprovalOutput         = OutputDriverApproval;
    using GetCampaignHistoryOutput     = OutputGetCampaignHistory;
    using GetSwClusterDescriptionOutput= OutputGetSwClusterDescription;
    using GetSwPackageDescriptionOutput= OutputGetSwPackageDescription;
    using GetSwProcessProgressOutput   = OutputGetSwProcessProgress;
    using GetSwTransferProgressOutput  = OutputGetSwTransferProgress;

    VehicleDriverApplicationSkeleton(const ara::com::InstanceIdentifier&,
                                     ara::com::MethodCallProcessingMode = ara::com::MethodCallProcessingMode::kEvent) {}
    // VehicleDriverApplicationSkeleton(const ara::core::InstanceSpecifier&,
    //                                  ara::com::MethodCallProcessingMode = ara::com::MethodCallProcessingMode::kEvent) {}
    VehicleDriverApplicationSkeleton(const ara::com::InstanceIdentifierContainer&,
                                     ara::com::MethodCallProcessingMode = ara::com::MethodCallProcessingMode::kEvent) {}
    virtual ~VehicleDriverApplicationSkeleton() = default;

    ara::core::Result<void> OfferService() { return ara::core::Result<void>::FromValue(); }
    void StopOfferService() {}

    virtual ara::core::Future<OutputCancelCampaign> CancelCampaign(const bool) {
        return {};
    }
    virtual ara::core::Future<OutputAllowCampaign> AllowCampaign() {
        return {};
    }
    virtual ara::core::Future<OutputDriverApproval> DriverApproval(const bool,
                                                                   const SafetyStatesVectorType) {
        return {};
    }
    virtual ara::core::Future<OutputGetCampaignHistory> GetCampaignHistory(const uint64_t,
                                                                           const uint64_t) {
        return {};
    }
    virtual ara::core::Future<OutputGetSwClusterDescription> GetSwClusterDescription() {
        return {};
    }
    virtual ara::core::Future<OutputGetSwPackageDescription> GetSwPackageDescription() {
        return {};
    }
    virtual ara::core::Future<OutputGetSwProcessProgress> GetSwProcessProgress() {
        return {};
    }
    virtual ara::core::Future<OutputGetSwTransferProgress> GetSwTransferProgress() {
        return {};
    }

    // Field instances
    fields::ApprovalRequired  ApprovalRequired{};
    fields::CampaignState     CampaignState{};
    fields::SafetyConditions  SafetyConditions{};
    fields::SafetyState       SafetyState{};
};

} // namespace skeleton
} // namespace vdi
} // namespace pkgmgr
} // namespace ucm
} // namespace ara

#endif