//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_ARA_ON_PIPC_DAEMON_HPP
#define COM_ARA_ON_PIPC_DAEMON_HPP

#include "binding_pipc/ProviderId.hpp"
#include "iam/Iam.hpp"
#include "pipc/daemon/DaemonBase.hpp"
#include "pipc/rte/ProviderId.hpp"
#include "sd/Config.hpp"
#include "sd/Server.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace daemon
{
/**
 * @brief COM's daemon for providing ARA & PIPC services.
 *
 * This daemon incorporates all functionalities of the PIPC daemon
 * and extends it with ARA Service Discovery for IPC deployments.
 */
class AraOnPipcDaemon final : public pipc::daemon::DaemonBase
{
    using BaseClass = pipc::daemon::DaemonBase;
    using Logger    = com::utils::Logger;

public:
    /** @brief Constructor. */
    AraOnPipcDaemon(std::shared_ptr<iam::Iam> iamChecker)
        : BaseClass(),
          araImplicitSdServer_(sd::SdPortImplicitIpc,
                               sd::Config::ProviderIdImplicitIpc,
                               iamChecker,
                               NetworkBindingEnum::IMPLICIT),
          araExplicitSdServer_(sd::SdPortExplicitIpc,
                               sd::Config::ProviderIdExplicitIpc,
                               iamChecker,
                               NetworkBindingEnum::IPC),
          iamChecker_(iamChecker)
    {
        araImplicitSdServer_.doRegistration();
        araExplicitSdServer_.doRegistration();
    }

    /** @brief Copy constructor not allowed. */
    AraOnPipcDaemon(const AraOnPipcDaemon&) = delete;

    /** @brief Move constructor not allowed. */
    AraOnPipcDaemon(AraOnPipcDaemon&&) = delete;

    /** @brief Destructor. */
    ~AraOnPipcDaemon()
    {
        araImplicitSdServer_.doUnregistration();
        araExplicitSdServer_.doUnregistration();
        // HINT:
        // Thread sync is only possible with a PIPC SD runtime,
        // which is not available in the daemon.
        // We don't need it here, as the daemon's stop() function is called prior
        // to destruction, which joins all listener threads.
    }

    /** @brief Copy assignment operator not allowed. */
    AraOnPipcDaemon& operator=(const AraOnPipcDaemon&) = delete;

    /** @brief Move assignment operator not allowed. */
    AraOnPipcDaemon& operator=(AraOnPipcDaemon&&) = delete;

protected:
    /**
     * @brief Check if a request for registering a provider is granted using IAM lib
     *
     * @param uid        The UID of the provider
     * @param providerId The provider id of the request
     * @return true      If provider request is granted
     * @return false     Otherwise
     */
    bool checkRegisterProviderRequestGranted(uid_t uid, pipc::session::ProviderId providerId) override
    {
        Logger::GetInstance().LogVerbose()
            << "checkProviderComponentGranted for ProviderId " << providerId.toString() << "and uid " << uid;

        // Only check for IPC
        if (providerId.getContext() != static_cast<uint8_t>(NetworkBindingEnum::IPC))
        {
            return true;
        }

        // IAM check
        iam::ComponentGrantInfo componentGrantInfo{extractIpcComponentGrantInfo(providerId)};
        // Strip component id, as we perform an offer check for provider components
        iam::OfferGrantInfo offerGrantInfo{uid,
                                           componentGrantInfo.instanceId,
                                           componentGrantInfo.serviceId,
                                           componentGrantInfo.binding};

        if (iamChecker_->isOfferGranted(offerGrantInfo))
        {
            // grant provided
            return true;
        }
        else
        {
            // grant not provided
            Logger::GetInstance().LogError()
                << "Component tried to offer although the service has denied grant (uid: " << uid
                << ", instanceId: " << componentGrantInfo.instanceId << ", serviceId: " << componentGrantInfo.serviceId
                << ", componentId: " << componentGrantInfo.componentId << ")!";
            return false;
        }
    }

    /**
     * @brief Check if a request for registering a user is granted using IAM lib
     *
     * @param uid        The UID of the user
     * @param providerId The provider id of the request
     * @return true      If user request is granted
     * @return false     Otherwise
     */
    bool checkRegisterUserRequestGranted(uid_t uid, pipc::session::ProviderId providerId) override
    {
        Logger::GetInstance().LogVerbose()
            << "checkRequiredComponentGranted for ProviderId " << providerId.toString() << "and uid " << uid;

        // Only check for IPC
        if (providerId.getContext() != static_cast<uint8_t>(NetworkBindingEnum::IPC))
        {
            return true;
        }

        // IAM check
        iam::ComponentGrantInfo grantInfo{extractIpcComponentGrantInfo(providerId)};
        grantInfo.uid = uid;

        if (iamChecker_->isRequiredComponentGranted(grantInfo))
        {
            // grant provided
            return true;
        }
        else
        {
            // grant not provided
            Logger::GetInstance().LogError()
                << "receiveRegisterUserRequest: action not granted (uid: " << uid
                << ", instanceId: " << grantInfo.instanceId << ", serviceId: " << grantInfo.serviceId
                << ", componentId: " << grantInfo.componentId << ").";
            return false;
        }
    }

private:
    static iam::ComponentGrantInfo extractIpcComponentGrantInfo(const pipc::session::ProviderId& providerId)
    {
        iam::ComponentGrantInfo grantInfo{};

        const com::binding_pipc::IpcProviderId* ipcProviderId{
            com::binding_pipc::IpcProviderId::fromProviderId(providerId)};
        if (ipcProviderId != nullptr) // defensive check
        {
            auto ipcProviderIdFormat{ipcProviderId->value()};
            grantInfo.instanceId  = ipcProviderIdFormat.instanceId;
            grantInfo.serviceId   = ipcProviderIdFormat.serviceId;
            //remove the event mask from the pipc identifier
            grantInfo.componentId = ipcProviderIdFormat.componentId & 0x7FFFU;
        }
        else
        {
            Logger::GetInstance().LogError()
                << "extractComponentGrantInfo: programming error: context of providerId is "
                   "ara::com::NetworkBindingEnum::IPC but cannot be converted to com::binding_pipc::IpcProviderId";
        }
        grantInfo.binding = NetworkBindingEnum::IPC;

        return grantInfo;
    }

    void processProcDisconnect(pipc::daemon::ProcEntry& disconnectedProc) override
    {
        araImplicitSdServer_.onSocketOffline(disconnectedProc.socket);
        araExplicitSdServer_.onSocketOffline(disconnectedProc.socket);
        BaseClass::processProcDisconnect(disconnectedProc);
    }

    /** @brief The server for Implicit ARA Service Discovery. */
    sd::Server araImplicitSdServer_;
    /** @brief The server for Explicit ARA Service Discovery. */
    sd::Server araExplicitSdServer_;
    /** @brief IAM grant checker. */
    std::shared_ptr<iam::Iam> iamChecker_;
};

} // namespace daemon
} // namespace com

#endif // COM_ARA_ON_PIPC_DAEMON_HPP
