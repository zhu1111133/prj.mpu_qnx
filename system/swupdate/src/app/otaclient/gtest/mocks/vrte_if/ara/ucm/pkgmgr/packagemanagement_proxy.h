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
 * \\file  packagemanagement_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for PackageManagement
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */

#ifndef SERVICE_PACKAGEMANAGEMENT_PROXY_H_INCLUDED
#define SERVICE_PACKAGEMANAGEMENT_PROXY_H_INCLUDED

#include <string>
#include <functional>

#include "gmock/gmock.h"

#include "types.hpp"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"

namespace ara
{
namespace ucm
{
namespace pkgmgr
{
namespace proxy
{
namespace methods
{
using GetId = ara::com::ProxyMethod<OutputGetId>;
using Finish = ara::com::ProxyMethod<OutputFinish>;
using Cancel = ara::com::ProxyMethod<OutputCancel, TransferIdType>;
using Rollback = ara::com::ProxyMethod<OutputRollback>;
using Activate = ara::com::ProxyMethod<OutputActivate>;
using TransferStart = ara::com::ProxyMethod<OutputTransferStart, std::uint64_t>;
using TransferData = ara::com::ProxyMethod<OutputTransferData, TransferIdType, ByteVectorType, std::uint64_t>;
using TransferExit = ara::com::ProxyMethod<OutputTransferExit, TransferIdType>;
using ProcessSwPackage = ara::com::ProxyMethod<OutputProcessSwPackage, TransferIdType>;
using GetSwProcessProgress = ara::com::ProxyMethod<OutputGetSwProcessProgress, TransferIdType>;
using GetSwClusterChangeInfo = ara::com::ProxyMethod<OutputGetSwClusterChangeInfo>;
using DeleteTransfer = ara::com::ProxyMethod<OutputDeleteTransfer, TransferIdType>;
using GetSwClusterInfo = ara::com::ProxyMethod<OutputGetSwClusterInfo>;
using GetSwPackages = ara::com::ProxyMethod<OutputGetSwPackages>;
using RevertProcessedSwPackages = ara::com::ProxyMethod<OutputRevertProcessedSwPackages>;

}  // namespace methods
namespace fields
{
using CurrentStatus = ara::com::Decorator<PackageManagementStatusType>;

}  // namespace fields

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
#pragma GCC diagnostic ignored "-Wreturn-local-addr"
struct PackageManagementProxy
{
    struct HandleType
    {
        HandleType(const std::uint32_t id)
            : id_{id}
        {
        }
        HandleType(const HandleType& other)
            : id_{other.id_}
        {
        }
        inline bool operator==(const HandleType& other) const
        {
            return id_ == other.id_;
        }
        const ara::com::InstanceIdentifier& GetInstanceId() const
        {
            return id_;
        }

        ara::com::InstanceIdentifier id_;
    };

    explicit PackageManagementProxy(const HandleType& f_handle)
    {
    }
    ~PackageManagementProxy() = default;

    /*fields*/
    fields::CurrentStatus CurrentStatus;

    MOCK_METHOD0(GetId, ara::core::Future<OutputGetId>(void));
    MOCK_METHOD0(Finish, ara::core::Future<OutputFinish>(void));
    MOCK_CONST_METHOD1(Cancel, ara::core::Future<OutputCancel>(const TransferIdType));
    MOCK_METHOD0(Rollback, ara::core::Future<OutputRollback>(void));
    MOCK_METHOD0(Activate, ara::core::Future<OutputActivate>(void));
    MOCK_CONST_METHOD1(TransferStart, ara::core::Future<OutputTransferStart>(const std::uint64_t));
    MOCK_CONST_METHOD1(TransferExit, ara::core::Future<OutputTransferExit>(const TransferIdType));
    MOCK_CONST_METHOD1(ProcessSwPackage, ara::core::Future<OutputProcessSwPackage>(const TransferIdType));
    MOCK_CONST_METHOD1(GetSwProcessProgress, ara::core::Future<OutputGetSwProcessProgress>(const TransferIdType));
    MOCK_METHOD0(GetSwClusterChangeInfo, ara::core::Future<OutputGetSwClusterChangeInfo>(void));
    MOCK_CONST_METHOD1(DeleteTransfer, ara::core::Future<OutputDeleteTransfer>(const TransferIdType));
    MOCK_METHOD0(GetSwClusterInfo, ara::core::Future<OutputGetSwClusterInfo>(void));
    MOCK_METHOD0(GetSwPackages, ara::core::Future<OutputGetSwPackages>(void));
    MOCK_METHOD0(RevertProcessedSwPackages, ara::core::Future<OutputRevertProcessedSwPackages>(void));

    MOCK_CONST_METHOD3(TransferData, ara::core::Future<OutputTransferData>(const TransferIdType, const ByteVectorType, const std::uint64_t));

    static void StopFindService(ara::com::FindServiceHandle handle);

    static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> FindService(
        ara::com::InstanceIdentifier);

    static ara::core::Result<ara::com::ServiceHandleContainer<HandleType>> FindService();

    static bool StopFindService_throw;
    static bool StopFindService_custom_throw_;

    static bool invalidateOutput;
};
#pragma GCC diagnostic pop

}  // namespace proxy
}  // namespace pkgmgr
}  // namespace ucm
}  // namespace ara

#pragma GCC diagnostic pop

#endif
