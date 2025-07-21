//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// @copyright (c) 2022-2025 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================================

#ifndef COM_SD_EXPLICITCLIENT_HPP
#define COM_SD_EXPLICITCLIENT_HPP

#include "PipcClient.hpp"
#include "com/Types.hpp"
#include "pipc/rte/StandaloneRuntime.hpp"
#include "pipc/utils/Semaphore.hpp"
#include "sd/FindServiceDispatcher.hpp"

#include <cstdint>

namespace com
{
namespace sd
{
/**
 * @brief Implementation for ARA SD with ExplicitIpcClient deployments.
 *
 * This implementation realizes the Client side of the ARA SD protocol via PIPC & PIMP Sockets.
 * It is directly utilized for IPC deployments, in which case the ARA SD Server lies with in
 * the com daemon and is always available.
 *
 * @todo
 * Add the IApp interface, we need it for handling SocketOfflineNotification.
 */
class ExplicitIpcClient : public PipcClient
{
public:
    using BaseClass  = PipcClient;

public:
    /** @brief Constructor with registration at the pipc Runtime. */
    ExplicitIpcClient(FindServiceDispatcher& findServiceDispatcher,
                   pipc::network::Socket& socket,
                   pipc::transport::Port port);

    /**
     * @brief Do a registration at the pipc runtime.
     */
    void doRegistration() override;

    /**
     * @brief Do an unregistration at the pipc runtime.
     */
    void doUnregistration() override;

    /**
     * @brief Register a skeleton.
     *
     * @param ProvidedInstance
     * @return Result<void> Whether the registration was successful.
     */
    Result<void> registerSkeleton(const com::config::ProvidedInstance& instance) override;

    /**
     * @brief Unregister a skeleton.
     *
     * @param ProvidedInstance
     */
    void unregisterSkeleton(const com::config::ProvidedInstance& instance) override;

    /**
     * @brief Register a proxy.
     *
     * @remark Stub for future implementations
     *
     * @param RequiredInstance
     * @return Result<void> Whether the registration was successful.
     */
    Result<void> registerProxy(const com::config::RequiredInstance& instance) override;
    
    /**
     * @brief Start offering a service.
     *
     * @param ProvidedInstance
     */
    void offerService(const com::config::ProvidedInstance& instance) override;

    /**
     * @brief Stop offering a service.
     *
     * @param ProvidedInstance
     */
    void stopOfferService(const com::config::ProvidedInstance& instance) override;

    /**
     * @brief Request FindService with an RequiredServiceIntance.
     *
     * @param RequiredInstance
     * @return Result<ServiceHandleContainer> Returned service handles.
     */
    Result<ServiceHandleContainer> findService(const com::config::RequiredInstance& instance) override;

    /**
     * @brief Request FindService with an RequiredServiceIntance.
     *
     * @param InstanceIdentifierContainer
     * @param char*
     * @return Result<ServiceHandleContainer> Returned service handles.
     */
    Result<ServiceHandleContainer> findService(const ara::com::InstanceIdentifierContainer& instanceIdentifiers, const char* interfaceName) override;

    /**
     * @brief Request StartFindService with a RequiredVersionedInstanceIdContainer.
     *
     * @param findServiceHandler
     * @param RequiredInstance
     * @return Result<FindServiceHandle> The received find service handle.
     */
    Result<FindServiceHandle> startFindService(const FindServiceHandler& findServiceHandler,
                                           const com::config::RequiredInstance& instance) override;

    /**
     * @brief Request StartFindService with a RequiredVersionedInstanceIdContainer.
     *
     * @param findServiceHandler
     * @param InstanceIdentifierContainer
     * @param char*
     * @return Result<FindServiceHandle> The received find service handle.
     */
    Result<FindServiceHandle> startFindService(const FindServiceHandler& findServiceHandler,
                                           const ara::com::InstanceIdentifierContainer& instanceIdentifiers,
                                           const char* interfaceName) override;
    /**
     * @brief Stop finding a service.
     *
     * @param findServiceHandle
     */
    void stopFindService(FindServiceHandle findServiceHandle) override;

    /**
     * @brief Synchronize with a SD synchronization.
     *
     * The SD synchronization sets up a synchronization point with the server
     * and waits for it to acknowledge the synchronization.
     * This mechanism can be used to reduce backpressure on the SD socket.
     */
    void sdSync() override;

    /**
     * @brief IAM check to tell if the User is granted access for creating a Proxy.
     *
     * @param RequiredInstance
     * @return Result<void> returns kGrantEnforcementError if "Find" was not granted, otherwise reutrns void.
     */
    Result<void> checkProxyGrant(const com::config::RequiredInstance& instance) override;

private:
       /**
     * @brief Resolve a list of instance identifiers to a list of required IPC service instances.
     *
     * Translates a list of instance identifiers to a list of required IPC service instances.
     *
     * Returns an error if no instances were found or if any of the instance identifiers cannot be
     * resolved to a valid required instance.
     *
     * @param instanceIdentifiers The list of instance identifiers.
     * @param interfaceName The name of the interface.
     * @return Result<IpcRequiredServiceInstanceContainer> List of required service instances or the error.
     */
    static Result<IpcRequiredServiceInstanceContainer> GetRequiredServiceInstances(
        const ara::com::InstanceIdentifierContainer& instanceIdentifiers,
        const char* interfaceName);
};

} // namespace sd
} // namespace com

#endif // COM_SD_EXPLICITCLIENT_HPP
