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
 * \\file  packagemanagement_skeleton.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for PackageManagement
 *
 */
#ifndef SERVICE_PACKAGEMANAGEMENT_SKELETON_H_INCLUDED
#define SERVICE_PACKAGEMANAGEMENT_SKELETON_H_INCLUDED

#include <string>
#include <functional>

#include "types.hpp"

namespace ara
{
namespace ucm
{
namespace pkgmgr
{
namespace skeleton
{
namespace fields
{
using CurrentStatus = ara::com::Decorator<PackageManagementStatusType>;

}  // namespace fields

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
struct PackageManagementSkeleton
{
    explicit PackageManagementSkeleton(const ara::com::InstanceIdentifier&,
                                       ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent)
    {
        (void)mode;
    }

    ~PackageManagementSkeleton() = default;

    void OfferService();

    void StopOfferService();

    fields::CurrentStatus CurrentStatus;

    virtual ara::core::Future<OutputGetId> GetId(void) = 0;
    virtual ara::core::Future<OutputFinish> Finish(void) = 0;
    virtual ara::core::Future<OutputCancel> Cancel(const TransferIdType input0) = 0;
    virtual ara::core::Future<OutputRollback> Rollback(void) = 0;
    virtual ara::core::Future<OutputActivate> Activate(void) = 0;
    virtual ara::core::Future<OutputTransferStart> TransferStart(const std::uint64_t input0) = 0;
    virtual ara::core::Future<OutputTransferData> TransferData(const TransferIdType input0,
                                                               const ByteVectorType input1,
                                                               const std::uint64_t input2) = 0;
    virtual ara::core::Future<OutputTransferExit> TransferExit(const TransferIdType input0) = 0;
    virtual ara::core::Future<OutputProcessSwPackage> ProcessSwPackage(const TransferIdType input0) = 0;
    virtual ara::core::Future<OutputGetSwProcessProgress> GetSwProcessProgress(const TransferIdType input0) = 0;
    virtual ara::core::Future<OutputGetSwClusterChangeInfo> GetSwClusterChangeInfo(void) = 0;
    virtual ara::core::Future<OutputDeleteTransfer> DeleteTransfer(const TransferIdType input0) = 0;
    virtual ara::core::Future<OutputGetSwClusterInfo> GetSwClusterInfo(void) = 0;
    virtual ara::core::Future<OutputGetSwPackages> GetSwPackages(void) = 0;
    virtual ara::core::Future<OutputRevertProcessedSwPackages> RevertProcessedSwPackages(void) = 0;

    static bool OfferService_throw_;
    static bool OfferService_custom_throw_;
};
#pragma GCC diagnostic pop

}  // namespace skeleton
}  // namespace pkgmgr
}  // namespace ucm
}  // namespace ara

#endif  // SERVICE_VEHICLEDRIVERAPPLICATION_SKELETON_H_INCLUDED
