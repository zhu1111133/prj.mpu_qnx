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
 * \\file  vehicledriverapplication_proxy.h
 *
 * \\authors  This file was generated with VRTE Flexible Safety - Manifest to Adaptive Runtime API Generator
 *
 * \\brief  Function block model for VehicleDriverApplication
 *
 * The proxy is the representative of the (eventually remote) service instance.
 * It is used on the client application side to communicate with the service instance.
 *
 */

#ifndef SERVICE_VEHICLEDRIVERAPPLICATION_PROXY_H_INCLUDED
#define SERVICE_VEHICLEDRIVERAPPLICATION_PROXY_H_INCLUDED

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
namespace vdi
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
using CampaignState = ara::com::Decorator<CampaignStateType>;
using SafetyConditions = ara::com::Decorator<SafetyConditionsVectorType>;
using ApprovalRequired = ara::com::Decorator<bool>;
using SafetyState = ara::com::Decorator<bool>;

}  // namespace fields

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"
struct VehicleDriverApplicationProxy
{
    class HandleType
    {
    public:
        HandleType(const ara::com::InstanceIdentifier&)
        {
        }
        ~HandleType() = default;
    };

    explicit VehicleDriverApplicationProxy(const HandleType& f_handle)
    {
    }
    ~VehicleDriverApplicationProxy() = default;

    /*fields*/
    fields::CampaignState CampaignState;
    fields::SafetyConditions SafetyConditions;
    fields::ApprovalRequired ApprovalRequired;
    fields::SafetyState SafetyState;
};
#pragma GCC diagnostic pop

}  // namespace proxy
}  // namespace vdi
}  // namespace pkgmgr
}  // namespace ucm
}  // namespace ara

#pragma GCC diagnostic pop

#endif
