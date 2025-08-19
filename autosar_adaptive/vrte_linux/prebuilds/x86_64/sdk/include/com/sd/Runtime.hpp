/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SD_RUNTIME_HPP
#define COM_SD_RUNTIME_HPP

#include "Client.hpp"
#include "GatewayClient.hpp"
#include "IRuntime.hpp"
#include "pipc/utils/Optional.hpp"
#include "sd/FindServiceDispatcher.hpp"

namespace com
{
namespace sd
{
/**
 * @brief Runtime class for ARA SD.
 *
 * This implementation is most commonly used in all ara::com User Apps.
 * It realizes the Client side of the ARA SD protocol via PIPC & PIMP Sockets.
 */
class Runtime : public IRuntime
{
protected:
    /** @brief Constructor with setup of the SD Clients. */
    Runtime();

    /** @brief Destructor. */
    ~Runtime();

public:
    /**
     * @brief Returns the runtime instance.
     */
    static Runtime& GetInstance();

    /** @brief Overrides of the ARA SD IRuntime interface. */
    Result<void> registerSkeleton(const InstanceIdentifier& instance, const Service& serviceCfg) override;
    void unregisterSkeleton(const InstanceIdentifier& instance, const Service& serviceCfg) override;
    /** @brief Stub for future implementations. */
    Result<void> registerProxy(const InstanceIdentifier& instance, const Service& serviceCfg) override;
    void offerService(const InstanceIdentifier& instance, const Service& serviceCfg) override;
    void stopOfferService(const InstanceIdentifier& instance, const Service& serviceCfg) override;
    Result<ServiceHandleContainer> findService(const InstanceIdentifier& instance, const Service& serviceCfg) override;
    Result<ServiceHandleContainer> findService(const InstanceSpecifier& specifier, const Service& serviceCfg) override;
    Result<FindServiceHandle> startFindService(const FindServiceHandler& findServiceHandler,
                                               const InstanceIdentifier& instance,
                                               const Service& serviceCfg) override;
    Result<FindServiceHandle> startFindService(const FindServiceHandler& findServiceHandler,
                                               const InstanceSpecifier& specifier,
                                               const Service& serviceCfg) override;
    void stopFindService(FindServiceHandle findServiceHandle) override;

private:
    /**
     * @brief Resolve the instance specifier to a list of required SOME/IP service instances.
     *
     * Translates the instance specifier to a list of required SOME/IP service instances.
     *
     * Returns an error if no instances were found or if any of the instance identifiers cannot be
     * resolved to a valid required instance.
     *
     * @param specifier The instance specifier.
     * @param config The service configuration.
     * @return Result<SomeIpRequiredServiceInstanceContainer> List of required service instances or the error.
     */
    static Result<SomeIpRequiredServiceInstanceContainer> GetSomeIpRequiredServiceInstances(
        const InstanceSpecifier& specifier,
        const Service& serviceCfg);

    /**
     * @brief Translate a list of SomeIpRequiredServiceInstances to a list of RequiredVersionedInstanceIds.
     *
     * This helper function is required to make a find service request generic
     * (as there is no clean separation between requesting IPC and SOME/IP instances).
     *
     * @param someIpRequiredServiceInstances The SOME/IP required service instances.
     * @return RequiredVersionedInstanceIdContainer The generic required service instance ids.
     */
    static RequiredVersionedInstanceIdContainer GetRequiredVersionedInstanceIds(
        const SomeIpRequiredServiceInstanceContainer& someIpRequiredServiceInstances);

    /** @brief Dispatcher to handle calling of FindServiceHandlers. */
    FindServiceDispatcher findServiceDispatcher_;
    /** @brief The SD Client for Ipc deployments. */
    Client ipcClient_;
    /** @brief The SD Client for Some/Ip deployments. */
    GatewayClient someIpClient_;
};

} // namespace sd
} // namespace com

#endif // COM_SD_RUNTIME_HPP
