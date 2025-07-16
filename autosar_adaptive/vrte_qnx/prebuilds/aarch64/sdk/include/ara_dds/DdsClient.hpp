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

#ifndef COM_SD_DDSCLIENT_HPP
#define COM_SD_DDSCLIENT_HPP

#include "com/Types.hpp"
#include "sd/IClient.hpp"
#include "sd/FindServiceDispatcher.hpp"

#include <cstdint>

namespace com
{
namespace aradds
{
using namespace com::sd;

using DdsRequiredServiceInstanceContainer = Vector<const com::config::aradds::RequiredServiceInstance*>;

/**
 * @brief Implementation for ARA SD with DDS deployments.
 *
 *
 */
class DdsClient : public IClient
{
public:
    /**
     * @brief Disallow copying of objects for singleton class.
     */
    DdsClient(const DdsClient&) = delete;

    /**
     * @brief Disallow assignment of objects for singleton class.
     */
    DdsClient& operator=(const DdsClient&) = delete;

    /**
     * @brief Returns the DdsClient instance.
     */
    static std::shared_ptr<DdsClient> GetInstance();

    /**
     * @brief Do a registration at the pipc runtime.
     *
     * @remark It is doing nothing in DdsClient
     *
     */
    void doRegistration() override;

    /**
     * @brief Do an unregistration at the pipc runtime.
     *
     * @remark It is doing nothing in DdsClient
     *
     */
    void doUnregistration() override;

    /**
     * @brief Register a skeleton.
     *
     * @remark It is doing nothing in DdsClient
     *
     * @param ProvidedInstance
     * @return Result<void> Whether the registration was successful.
     */
    Result<void> registerSkeleton(const com::config::ProvidedInstance& instance) override;

    /**
     * @brief Unregister a skeleton.
     *
     * @remark It is doing nothing in DdsClient
     *
     * @param ProvidedInstance
     */
    void unregisterSkeleton(const com::config::ProvidedInstance& instance) override;

    /**
     * @brief Register a proxy.
     *
     * @remark It is doing nothing in DdsClient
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
    Result<ServiceHandleContainer> findService(const ara::com::InstanceIdentifierContainer& instanceIdentifiers,
                                               const char* interfaceName) override;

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
     * @remark StartFindService/StopFindService not supported in DdsClient, calling it results in an abort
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
     * @remark StartFindService/StopFindService not supported in DdsClient, calling it results in an abort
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
     *
     * @remark It is doing nothing in DdsClient
     *
     */
    void sdSync() override;

    /**
     * @brief IAM check to tell if the User is granted access for creating a Proxy.
     *
     * @remark It is doing nothing in DdsClient
     *
     * @param RequiredInstance
     * @return Result<void> returns kGrantEnforcementError if "Find" was not granted, otherwise reutrns void.
     */
    Result<void> checkProxyGrant(const com::config::RequiredInstance& instance) override;

private:
    /**
     * @brief Delete default constructor for singleton class.
     */
    DdsClient();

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
     * @return Result<DdsRequiredServiceInstanceContainer> List of required service instances or the error.
     */
    static Result<DdsRequiredServiceInstanceContainer> GetRequiredServiceInstances(
        const ara::com::InstanceIdentifierContainer& instanceIdentifiers,
        const char* interfaceName);
};

} // namespace aradds
} // namespace com

#endif // COM_SD_DDSCLIENT_HPP
