//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_DAEMON_HPP
#define PIPC_DAEMON_HPP

#include "pipc/daemon/DaemonBase.hpp"

namespace pipc
{
namespace daemon
{
/**
 * @brief The daemon's main class.
 */
class Daemon final : public DaemonBase
{
public:
    // inherit constructors
    using DaemonBase::DaemonBase;

protected:
    /**
     * @brief Check if a request for registering a provider is granted.
     *        It always returns true here.
     *
     * @param uid        The UID of the provider
     * @param providerId The provider id of the request
     * @return true      If provider request is granted
     * @return false     Otherwise
     */
    bool checkRegisterProviderRequestGranted(uid_t, pipc::session::ProviderId) override
    {
        return true;
    }

    /**
     * @brief Check if a request for registering a user is granted.
     *        It always returns true here.
     *
     * @param uid        The UID of the user
     * @param providerId The provider id of the request
     * @return true      If user request is granted
     * @return false     Otherwise
     */
    bool checkRegisterUserRequestGranted(uid_t, pipc::session::ProviderId) override
    {
        return true;
    }
};

} // namespace daemon
} // namespace pipc

#endif // PIPC_DAEMON_HPP
