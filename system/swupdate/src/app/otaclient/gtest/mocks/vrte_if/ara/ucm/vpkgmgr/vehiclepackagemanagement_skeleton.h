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
 * \\file  vehiclepackagemanagement_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for VehiclePackageManagement
 *
 */
#ifndef SERVICE_VEHICLEPACKAGEMANAGEMENT_SKELETON_H_INCLUDED
#define SERVICE_VEHICLEPACKAGEMANAGEMENT_SKELETON_H_INCLUDED

#include <string>
#include <functional>

#include "types.hpp"

namespace ara
{
namespace ucm
{
namespace vpkgmgr
{
using OutputGetSwClusterInfo = struct OutputGetSwClusterInfo
{
    SwClusterInfoVectorType swcluster_info;
};

/** Output structure for GetSwPackages **/
using OutputGetSwPackages = struct OutputGetSwPackages
{
    SwPackageInfoVectorType swpackage_info;
};

/** Output structure for AllowCampaign **/
using OutputAllowCampaign = struct OutputAllowCampaign
{
    ApplicationErrorType error_code;
};

/** Output structure for CancelCampaign **/
using OutputCancelCampaign = struct OutputCancelCampaign
{
    ApplicationErrorType error_code;
};

/** Output structure for TransferStart **/
using OutputTransferStart = struct OutputTransferStart
{
    TransferIdType transfer_id;
    std::uint32_t BlockSize;
};

/** Output structure for TransferVehiclePackage **/
using OutputTransferVehiclePackage = struct OutputTransferVehiclePackage
{
    TransferIdType transfer_id;
    std::uint32_t block_size;
};

/** Output structure for TransferData **/
using OutputTransferData = struct OutputTransferData
{
    ApplicationErrorType error_code;
};

/** Output structure for TransferExit **/
using OutputTransferExit = struct OutputTransferExit
{
    ApplicationErrorType error_code;
};

/** Output structure for DeleteTransfer **/
using OutputDeleteTransfer = struct OutputDeleteTransfer
{
    ApplicationErrorType error_code;
};

/** Output structure for Cancel **/
using OutputCancel = struct OutputCancel
{
    ApplicationErrorType error_code;
};

/** Output structure for GetCampaignHistory **/
using OutputGetCampaignHistory = struct OutputGetCampaignHistory
{
    GetHistoryVectorType history;
};

/** Output structure for SwPackageInventory **/
using OutputSwPackageInventory = struct OutputSwPackageInventory
{
    SwNameVersionVectorType RequiredSoftwarePackages;
};
namespace skeleton
{
namespace fields
{
using TransferState = ara::com::Decorator<TransferStateType>;
using RequestedPackage = ara::com::Decorator<SwNameVersionType>;
using SafetyState = ara::com::Decorator<SafetyStatesVectorType>;
using SafetyConditions = ara::com::Decorator<SafetyConditionsVectorType>;

}  // namespace fields

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
struct VehiclePackageManagementSkeleton
{
    explicit VehiclePackageManagementSkeleton(const ara::com::InstanceIdentifier&,
                                              ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
    {
        (void)mode;
    }

    ~VehiclePackageManagementSkeleton() = default;

    void OfferService();

    void StopOfferService();

    fields::TransferState TransferState;
    fields::RequestedPackage RequestedPackage;
    fields::SafetyConditions SafetyConditions;
    fields::SafetyState SafetyState;

    virtual ara::core::Future<OutputSwPackageInventory> SwPackageInventory(const SwNameVersionVectorType input0) = 0;
    virtual ara::core::Future<OutputGetSwClusterInfo> GetSwClusterInfo(void) = 0;
    virtual ara::core::Future<OutputGetSwPackages> GetSwPackages(void) = 0;
    virtual ara::core::Future<OutputAllowCampaign> AllowCampaign(void) = 0;
    virtual ara::core::Future<OutputCancelCampaign> CancelCampaign(bool) = 0;
    virtual ara::core::Future<OutputTransferStart> TransferStart(const SwNameType input0) = 0;
    virtual ara::core::Future<OutputTransferVehiclePackage> TransferVehiclePackage(const std::uint64_t input0) = 0;
    virtual ara::core::Future<OutputTransferData> TransferData(const TransferIdType input0,
                                                               const ByteVectorType input1,
                                                               const std::uint64_t input2) = 0;
    virtual ara::core::Future<OutputTransferExit> TransferExit(const TransferIdType input0) = 0;
    virtual ara::core::Future<OutputDeleteTransfer> DeleteTransfer(const TransferIdType input0) = 0;
    virtual ara::core::Future<OutputCancel> Cancel(const TransferIdType input0) = 0;
    virtual ara::core::Future<OutputGetCampaignHistory> GetCampaignHistory(const std::uint64_t input0, const std::uint64_t input1) = 0;

    static bool OfferService_throw_;
    static bool OfferService_custom_throw_;
};
#pragma GCC diagnostic pop

}  // namespace skeleton
}  // namespace vpkgmgr
}  // namespace ucm
}  // namespace ara

#endif  // SERVICE_VEHICLEDRIVERAPPLICATION_SKELETON_H_INCLUDED
