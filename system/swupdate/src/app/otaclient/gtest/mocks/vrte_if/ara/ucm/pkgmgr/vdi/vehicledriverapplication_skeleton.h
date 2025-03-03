/*
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2020. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
*/
/**
 * \\file  vehicledriverapplication_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for VehicleDriverApplication
 *
 */
#ifndef SERVICE_VEHICLEDRIVERAPPLICATION_SKELETON_H_INCLUDED
#define SERVICE_VEHICLEDRIVERAPPLICATION_SKELETON_H_INCLUDED

#include <string>
#include <functional>

#include "types.hpp"

namespace ara
{
namespace ucm
{
namespace pkgmgr
{
namespace vdi
{
/**
 * Definition of output structures for methods
 */
/** Output structure for CancelCampaign **/
using OutputCancelCampaign = struct OutputCancelCampaign
{
    ApplicationErrorType error_code;
};

/** Output structure for AllowCampaign **/
using OutputAllowCampaign = struct OutputAllowCampaign
{
    ApplicationErrorType error_code;
};

/** Output structure for DriverApproval **/
using OutputDriverApproval = struct OutputDriverApproval
{
    ApplicationErrorType error_code;
};

/** Output structure for GetCampaignHistory **/
using OutputGetCampaignHistory = struct OutputGetCampaignHistory
{
    CampaignHistoryType history;
};

/** Output structure for GetSwClusterDescription **/
using OutputGetSwClusterDescription = struct OutputGetSwClusterDescription
{
    SwDescVectorType SoftwareClusterDescriptions;
};

/** Output structure for GetSwPackageDescription **/
using OutputGetSwPackageDescription = struct OutputGetSwPackageDescription
{
    SwDescVectorType Packages;
};

/** Output structure for GetSwProcessProgress **/
using OutputGetSwProcessProgress = struct OutputGetSwProcessProgress
{
    std::uint8_t progress;
};

/** Output structure for GetSwTransferProgress **/
using OutputGetSwTransferProgress = struct OutputGetSwTransferProgress
{
    std::uint8_t progress;
};
namespace skeleton
{
namespace fields
{
using CampaignState = ara::com::Decorator<CampaignStateType>;
using SafetyConditions = ara::com::Decorator<SafetyConditionsVectorType>;
using ApprovalRequired = ara::com::Decorator<bool>;
using SafetyState = ara::com::Decorator<SafetyStatesVectorType>;

}  // namespace fields

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
struct VehicleDriverApplicationSkeleton
{
    explicit VehicleDriverApplicationSkeleton(const ara::com::InstanceIdentifier&,
                                              ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
    {
        (void)mode;
    }

    ~VehicleDriverApplicationSkeleton() = default;

    void OfferService();

    void StopOfferService();

    fields::CampaignState CampaignState;
    fields::SafetyConditions SafetyConditions;
    fields::ApprovalRequired ApprovalRequired;
    fields::SafetyState SafetyState;

    virtual ara::core::Future<OutputCancelCampaign> CancelCampaign(const bool input0) = 0;
    virtual ara::core::Future<OutputAllowCampaign> AllowCampaign(void) = 0;
    virtual ara::core::Future<OutputDriverApproval> DriverApproval(const bool input0,
                                                                   const SafetyStatesVectorType input1) = 0;
    virtual ara::core::Future<OutputGetCampaignHistory> GetCampaignHistory(const std::uint64_t input0, const std::uint64_t input1) = 0;
    virtual ara::core::Future<OutputGetSwClusterDescription> GetSwClusterDescription(void) = 0;
    virtual ara::core::Future<OutputGetSwPackageDescription> GetSwPackageDescription(void) = 0;
    virtual ara::core::Future<OutputGetSwProcessProgress> GetSwProcessProgress(void) = 0;
    virtual ara::core::Future<OutputGetSwTransferProgress> GetSwTransferProgress(void) = 0;

    static bool OfferService_throw_;
    static bool OfferService_custom_throw_;
};
#pragma GCC diagnostic pop

}  // namespace skeleton
}  // namespace vdi
}  // namespace pkgmgr
}  // namespace ucm
}  // namespace ara

#endif  // SERVICE_VEHICLEDRIVERAPPLICATION_SKELETON_H_INCLUDED
