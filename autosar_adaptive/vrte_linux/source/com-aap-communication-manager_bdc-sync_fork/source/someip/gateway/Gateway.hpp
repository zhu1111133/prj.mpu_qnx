/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef COM_SOMEIP_GATEWAYSERVER_HPP
#define COM_SOMEIP_GATEWAYSERVER_HPP

#include "FlatCfgReader.hpp"
#include "ProxyDelegate.hpp"
#include "Runtime.hpp"
#include "ServiceDeployment.hpp"
#include "SkeletonDelegate.hpp"
#include "VerificationStatusServices.hpp"
#include "ara/log/logger.h"
#include "pipc/utils/Optional.hpp"
#include "sd/Server.hpp"

#include <mutex>

namespace com
{
namespace someip
{
class Gateway : public sd::Server
{
public:
    using BaseClass = sd::Server;

    /** @brief Constructor. */
    Gateway();

    /**
     * @brief Start offering the gateway.
     */
    void start();

    /**
     * @brief Stop offering the gateway.
     */
    void stop();

    /** @brief Overrides of the pipc::rte::IApp interface. */
    const ProviderId& getProviderId() override;

private:
    /** @brief Handle a registration of a service. */
    bool handleRegistration(sd::VersionedServiceId&, sd::VersionedInstanceId instanceId) override;

    /** @brief Handle a start offer of a service. */
    void handleStartOffer(const ServiceInfo& service,
                          const sd::VersionedServiceId& versionedServiceId,
                          sd::VersionedInstanceId instanceId) override;

    /** @brief Handle a stop offer of a service. */
    void handleStopOffer(const ServiceInfo& service,
                         const sd::VersionedServiceId& versionedServiceId,
                         sd::VersionedInstanceId instanceId) override;

    /** @brief Send a FindServiceReply message. */
    void sendFindServiceReply(pipc::network::Socket& socket,
                              const sd::VersionedServiceId& versionedServiceId,
                              const sd::RequiredVersionedInstanceIdContainer& requestedVersionedInstanceIds) override;

    /** @brief Send a StartFindServiceReply message. */
    void sendStartFindServiceReply(pipc::network::Socket& socket,
                                   const sd::VersionedServiceId& versionedServiceId,
                                   sd::RequiredVersionedInstanceIdContainer& requestedVersionedInstanceIds) override;

    /** @brief Read everything from the ecucfg. */
    bool setConfigData();

    /**
     * @brief Get a provided service definition from the config reader.
     *
     * @param serviceId The Some/Ip service id.
     * @param majorVer The major version.
     * @param minorVer The minor version.
     * @param instanceId The Some/Ip instance id.
     * @return const ServiceDefinition* Pointer to a config if found, nullptr otherwise.
     */
    const ServiceDefinition* getProvidedServiceDefinition(ServiceId serviceId,
                                                          MajorVersion majorVer,
                                                          MinorVersion minorVer,
                                                          InstanceId instanceId);
    /**
     * @brief Get a required service definition with the newest minor version from the config reader.
     *
     * @param serviceId The Some/Ip service id.
     * @param majorVer The major version.
     * @param instanceId The Some/Ip instance id.
     * @return const ServiceDefinition* Pointer to a config if found, nullptr otherwise.
     */
    const ServiceDefinition* getRequiredServiceDefinition(ServiceId serviceId,
                                                          MajorVersion majorVer,
                                                          InstanceId instanceId);

    /**
     * @brief Add an availability handler in the some/ip lib.
     *
     * @param serviceId
     * @param instanceId
     */
    void addAvailabilityHandler(const sd::VersionedServiceId& versionedServiceId,
                                sd::RequiredVersionedInstanceId instanceId);

    /**
     * @brief Handle a service availability change from the some/ip lib.
     *
     * @param serviceId
     * @param instanceId
     * @param available
     * @param doFindServiceUpdates
     */
    void onSomeIpAvailabilityChange(const sd::VersionedServiceId& versionedServiceId,
                                    sd::VersionedInstanceId versionedInstanceId,
                                    bool available,
                                    bool doFindServiceUpdates);

    /**
     * @brief Handle a start offer notification on the network.
     *
     * @param serviceId The some/ip service id.
     * @param instanceId The some/ip instance id.
     */
    void handleRemoteStartOffer(const sd::VersionedServiceId& versionedServiceId, InstanceId instanceId);

    /**
     * @brief Handle a stop offer notification on the network.
     *
     * @param serviceId The some/ip service id.
     * @param instanceId The some/ip instance id.
     */
    void handleRemoteStopOffer(const sd::VersionedServiceId& versionedServiceId, InstanceId instanceId);

    /**
     * @brief Initializes COM SecOC services.
     *
     */
    void initSecOCServices();

    /** @brief Logger used for the gateway server. */
    ara::log::Logger& logger_;
    /**
     * @brief Service definitions from ecucfg.
     *
     * @remark
     * Assumption: Never changed after creation.
     */
    std::vector<ServiceDefinition> serviceDefinitions_;
    /** @brief The some/ip runtime used to communicate to the some/ip lib. */
    pipc::utils::Optional<Runtime> someIpRuntime_;
    /** @brief Mutex for availability handlers. */
    std::mutex availabilityHandlersMutex_;
    /**
     * @brief List of currently registered availability handlers.
     *
     * Availability handlers are registered once upon first request and then stay
     * active indefinitely.
     *
     * The bool value represents the initialization phase after registering the handler to the someip runtime:
     * Upon initial registration and synchronuous firing of the availability handlers, handling of
     * FindServiceNotifications is suppressed.
     */
    ara::core::Map<ServiceDeployment, bool> availabilityHandlers_;
    /** @brief Mutex to protect SecOC calls. */
    std::mutex secOcMutex_;
    /** @brief Mutex for accessing the delegates. */
    std::mutex delegatesMutex_;
    /** @brief Map with all proxy delegate units. */
    ara::core::Map<ServiceDeployment, ProxyDelegate> proxyDelegates_;
    /** @brief Map with all skeleton delegate units. */
    ara::core::Map<ServiceDeployment, SkeletonDelegate> skeletonDelegates_;
    /** @brief Info whether the gateway is currently running. */
    bool isRunning_;
    /** @brief The verification status skeleton. */
    VerificationStatus verificationStatusSkeleton_;
    /** @brief The verification status configuration by data id skeleton. */
    VerificationStatusConfigurationByDataId verificationStatusConfigurationByDataId_;
    /** @brief The verification status configuration by freshness id skeleton. */
    VerificationStatusConfigurationByFreshnessId verificationStatusConfigurationByFreshnessId_;
};

} // namespace someip
} // namespace com

#endif // COM_SOMEIP_GATEWAYSERVER_HPP
