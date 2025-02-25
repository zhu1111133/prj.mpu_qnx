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
 * \\file  vehiclestatemanager_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for VehicleStateManager
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */

#ifndef SERVICE_VEHICLESTATEMANAGER_PROXY_H_INCLUDED
#define SERVICE_VEHICLESTATEMANAGER_PROXY_H_INCLUDED

#include <string>
#include <functional>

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
namespace fields
{
using SafeToUpdate = ara::com::Decorator<bool>;

}  // namespace fields

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
struct VehicleStateManagerProxy
{
    class HandleType
    {
    public:
        HandleType(const ara::com::InstanceIdentifier&)
        {
        }
        ~HandleType() = default;
    };

    explicit VehicleStateManagerProxy(const HandleType& f_handle)
    {
    }
    ~VehicleStateManagerProxy() = default;

    /*fields*/
    fields::SafeToUpdate SafeToUpdate;
};
#pragma GCC diagnostic pop

}  // namespace proxy
}  // namespace pkgmgr
}  // namespace ucm
}  // namespace ara

#pragma GCC diagnostic pop

#endif
