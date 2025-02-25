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
 * \\file  vehiclepackagemanagement_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for VehiclePackageManagement
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */

#ifndef SERVICE_VEHICLEPACKAGEMANAGEMENT_PROXY_H_INCLUDED
#define SERVICE_VEHICLEPACKAGEMANAGEMENT_PROXY_H_INCLUDED

#include <string>
#include <functional>

#include "types.hpp"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-parameter"

namespace ara
{
namespace ucm
{
namespace vpkgmgr
{
namespace proxy
{
struct TransferStateType
{
    TransferStateType() = default;

    template <class T>
    TransferStateType(T&&)
    {
    }
};

namespace fields
{
using TransferState = ara::com::Decorator<TransferStateType>;

}  // namespace fields

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
struct VehiclePackageManagementProxy
{
    class HandleType
    {
    public:
        HandleType(const ara::com::InstanceIdentifier&)
        {
        }
        ~HandleType() = default;
    };

    explicit VehiclePackageManagementProxy(const HandleType& f_handle)
    {
    }
    ~VehiclePackageManagementProxy() = default;

    /*fields*/
    fields::TransferState TransferState;
};
#pragma GCC diagnostic pop

}  // namespace proxy
}  // namespace vpkgmgr
}  // namespace ucm
}  // namespace ara

#pragma GCC diagnostic pop

#endif
