//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         ucm/ara/api/packagemanagement_skeleton_ar-21-11.h
/// @brief
/// @copyright    Robert Bosch GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_PKGMANAGER_ARA_API_PACKAGEMANAGEMENT_SKELETON_AR2111_H_
#define UCM_AAP_PKGMANAGER_ARA_API_PACKAGEMANAGEMENT_SKELETON_AR2111_H_

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wshadow"
#pragma GCC diagnostic ignored "-Wconversion"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wswitch-enum"
#pragma GCC diagnostic ignored "-Wswitch-default"
#pragma GCC diagnostic ignored "-Wold-style-cast"
#pragma GCC diagnostic ignored "-Wstack-protector"
#pragma GCC diagnostic ignored "-Wstrict-overflow"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wnon-virtual-dtor"
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#pragma GCC diagnostic ignored "-Weffc++"
#include "types.hpp"
#include "impl_type_bytevectortype.h"
#include "impl_type_transferidtype.h"
#include "impl_type_swnamevectortype.h"
#include "impl_type_ucmidentifiertype.h"
#include "impl_type_swclusterinfovectortype.h"
#include "impl_type_packagemanagementstatustype.h"
#include "impl_type_swclusterinfotype.h"
#include "impl_type_swpackageinfovectortype.h"
#include "impl_type_swdescvectortype.h"
#include "impl_type_swdescvectortype.h"
#include "impl_type_gethistorytype.h"
#include "impl_type_gethistoryvectortype.h"
#pragma GCC diagnostic pop

namespace ara {
namespace ucm {

/** Output structure for GetSwPackages **/
using OutputGetSwPackages = struct OutputGetSwPackages
{
    SwPackageInfoVectorType swpackage_info{};
};

/** Output structure for RevertProcessedSwPackages **/
using OutputRevertProcessedSwPackages = struct OutputRevertProcessedSwPackages
{
    UCMErrorErrc error_code;
};

/** Output structure for DeleteTransfer **/
using OutputDeleteTransfer = struct OutputDeleteTransfer
{
    UCMErrorErrc error_code;
};

using OutputTransferData = struct OutputTransferData
{
    UCMErrorErrc error_code;
};

/** Output structure for TransferExit **/
using OutputTransferExit = struct OutputTransferExit
{
    UCMErrorErrc error_code;
};

/** Output structure for TransferStart **/
using OutputTransferStart = struct OutputTransferStart
{
    TransferIdType id;
    uint32_t BlockSize;
    UCMErrorErrc error_code;
};

/** Output structure for ProcessSwPackage **/
using OutputProcessSwPackage = struct OutputProcessSwPackage
{
    UCMErrorErrc error_code;
};

/** Output structure for GetId **/
using OutputGetId = struct OutputGetId
{
    UCMIdentifierType get_id{};
};

/** Output structure for Activate **/
using OutputActivate = struct OutputActivate
{
    UCMErrorErrc error_code;
};

/** Output structure for Finish **/
using OutputFinish = struct OutputFinish
{
    UCMErrorErrc error_code{};
};

/** Output structure for Cancel **/
using OutputCancel = struct OutputCancel
{
    UCMErrorErrc error_code{};
};

/** Output structure for Rollback **/
using OutputRollback = struct OutputRollback
{
    UCMErrorErrc error_code{};
};

/** Output structure for GetSwClusterChangeInfo **/
using OutputGetSwClusterChangeInfo = struct OutputGetSwClusterChangeInfo
{
    SwClusterInfoVectorType swcluster_info{};
};

/** Output structure for GetSwClusterInfo **/
using OutputGetSwClusterInfo = struct OutputGetSwClusterInfo
{
    SwClusterInfoVectorType swcluster_info{};
};

/** Output structure for GetSwProcessProgress **/
using OutputGetSwProcessProgress = struct OutputGetSwProcessProgress
{
    uint8_t progress;
};

/** Output structure for GetSwClusterDescription **/
using OutputGetSwClusterDescription = struct OutputGetSwClusterDescription
{
    SwDescVectorType swclusterdesc_info{};
};

using OutputGetHistory = struct OutputGetHistory
{
    GetHistoryVectorType history;
};

namespace skeleton {
namespace fields {

using CurrentStatus = ara::com::Decorator<PackageManagementStatusType>;

}  // namespace fields

struct PackageManagementSkeleton
{
    PackageManagementSkeleton(const ara::com::InstanceIdentifier&) {}

    PackageManagementSkeleton(const ara::com::InstanceIdentifier&, const ara::com::MethodCallProcessingMode) {}
    
    PackageManagementSkeleton(const ara::core::InstanceSpecifier&, ara::com::MethodCallProcessingMode) {}

    virtual ~PackageManagementSkeleton() = default;

    virtual ::ara::core::Future<OutputTransferStart>
    TransferStart(const uint64_t input0) = 0;

    virtual ::ara::core::Future<OutputTransferData>
    TransferData(const TransferIdType input0, const ByteVectorType input1,
                 const uint64_t input2) = 0;

    virtual ::ara::core::Future<OutputTransferExit>
    TransferExit(const TransferIdType input0) = 0;

    virtual ara::core::Future<OutputProcessSwPackage>
    ProcessSwPackage(const TransferIdType input0) = 0;

    virtual ara::core::Future<OutputGetId> GetId(void) = 0;

    virtual ::ara::core::Future<OutputActivate> Activate() = 0;

    virtual ::ara::core::Future<OutputFinish> Finish() = 0;

    virtual ::ara::core::Future<OutputCancel>
    Cancel(const TransferIdType input0) = 0;

    virtual ::ara::core::Future<OutputRollback> Rollback() = 0;

    virtual ::ara::core::Future<OutputGetSwClusterChangeInfo>
    GetSwClusterChangeInfo() = 0;

    virtual ::ara::core::Future<OutputGetSwClusterInfo> GetSwClusterInfo() = 0;

    virtual ::ara::core::Future<OutputGetSwPackages> GetSwPackages(void) = 0;

    virtual ::ara::core::Future<OutputRevertProcessedSwPackages>
    RevertProcessedSwPackages(void) = 0;

    virtual ::ara::core::Future<OutputDeleteTransfer>
    DeleteTransfer(const TransferIdType input0) = 0;

    virtual ::ara::core::Future<OutputGetSwProcessProgress>
    GetSwProcessProgress(const TransferIdType input0) = 0;

    virtual ::ara::core::Future<OutputGetSwClusterDescription>
    GetSwClusterDescription(void) = 0;

    virtual ara::core::Future<OutputGetHistory>
    GetHistory(const uint64_t input0, const uint64_t input1) = 0;

    /*fields*/
    fields::CurrentStatus CurrentStatus{};

    void OfferService() {}
    void StopOfferService() {}
};

}  // namespace skeleton
}  // namespace ucm
}  // namespace ara

#endif  // UCM_AAP_PKGMANAGER_ARA_API_PACKAGEMANAGEMENT_SKELETON_AR2111_H_
