//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_SOMEIP_GATEWAYSERVER_HPP
#define COM_SOMEIP_GATEWAYSERVER_HPP

#include "FlatCfgReader.hpp"
#include "ProxyDelegate.hpp"
#include "Runtime.hpp"
#include "ServiceDeployment.hpp"
#include "SkeletonDelegate.hpp"
#include "VerificationStatusServices.hpp"
#include "WorkerThreadMsgs.hpp"
#include "ara/log/logger.h"
#include "iam/Iam.hpp"
#include "pipc/queue/MpScQueue.hpp"
#include "pipc/utils/FastSemaphore.hpp"
#include "pipc/utils/Optional.hpp"
#include "sd/Server.hpp"

#include <mutex>
#include <set>

namespace com
{
namespace someip
{
class Gateway : public sd::Server
{
public:
    using BaseClass = sd::Server;

    /** @brief Constructor. */
    Gateway(std::shared_ptr<iam::Iam> iamChecker);

    /**
     * @brief Start offering the gateway.
     */
    void start();

    /**
     * @brief Stop offering the gateway.
     */
    void stop();

    /** @brief Overrides of the pipc::rte::IApp interface. */
    void onSocketOffline(Socket& socket) override;

private:
    /** @brief Handle a registration of a service. */
    bool handleRegistration(sd::VersionedServiceId&, sd::VersionedInstanceId instanceId) override;

    /** @brief Handle a start offer of a service. */
    void handleStartOffer(const ServiceInfo& service,
                          sd::VersionedServiceId versionedServiceId,
                          sd::VersionedInstanceId instanceId) override;

    /** @brief Handle a stop offer of a service. */
    void handleStopOffer(const ServiceInfo& service,
                         sd::VersionedServiceId versionedServiceId,
                         sd::VersionedInstanceId instanceId) override;

    /** @brief Send a FindServiceReply message. */
    void sendFindServiceReply(pipc::network::Socket& socket,
                              sd::VersionedServiceId versionedServiceId,
                              sd::Server::PendingRequestInstances::Iterator requestedVersionedInstanceIdsIt) override;

    /** @brief Send a StartFindServiceReply message. */
    void sendStartFindServiceReply(pipc::network::Socket& socket,
                                   sd::VersionedServiceId versionedServiceId,
                                   sd::Server::PendingRequestInstances::Iterator requestedVersionedInstanceIdsIt) override;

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
    void addAvailabilityHandler(sd::VersionedServiceId versionedServiceId, sd::RequiredVersionedInstanceId instanceId);

    /**
     * @brief Handle a service availability change from the some/ip lib.
     *
     * @param serviceId
     * @param instanceId
     * @param available
     */
    void onSomeIpAvailabilityChange(sd::VersionedServiceId versionedServiceId,
                                    sd::VersionedInstanceId versionedInstanceId,
                                    bool available);

    /**
     * @brief Handle a start offer notification on the network.
     *
     * @param serviceId The some/ip service id.
     * @param instanceId The some/ip instance id.
     */
    void handleRemoteStartOffer(sd::VersionedServiceId versionedServiceId,
                                InstanceId instanceId,
                                const ServiceDefinition& serviceDefinition);

    /**
     * @brief Handle a stop offer notification on the network.
     *
     * @param serviceId The some/ip service id.
     * @param instanceId The some/ip instance id.
     */
    void handleRemoteStopOffer(sd::VersionedServiceId versionedServiceId, InstanceId instanceId);

    /**
     * @brief Initializes COM SecOC services.
     *
     */
    void initSecOCServices();

    /**
     * @brief Function that will be executed by workerThread_.
     */
    void runWorkerThread();

    /** @brief Logger used for the gateway server. */
    ara::log::Logger& logger_;
    /**
     * @brief Service definitions from ecucfg.
     *
     * @remark
     * Assumption: Never changed after creation.
     */
    std::vector<ServiceDefinition> serviceDefinitions_{};
    /** @brief The some/ip runtime used to communicate to the some/ip lib. */
    pipc::utils::Optional<Runtime> someIpRuntime_{};
    /** @brief Mutex for availability handlers. */
    std::mutex availabilityHandlersMutex_{};
    /**
     * @brief List of currently registered availability handlers.
     *
     * Availability handlers are registered once upon first request and then stay
     * active indefinitely.
     */
    std::set<ServiceDeployment> availabilityHandlers_{};
    /** @brief Mutex for accessing the delegates. */
    std::mutex delegatesMutex_{};
    /** @brief Map with all proxy delegate units. */
    ara::core::Map<ServiceDeployment, ProxyDelegate> proxyDelegates_{};
    /** @brief Map with all skeleton delegate units. */
    ara::core::Map<ServiceDeployment, SkeletonDelegate> skeletonDelegates_{};
    /** @brief The verification status skeleton. */
    VerificationStatus verificationStatusSkeleton_;
    /** @brief The verification status configuration by data id skeleton. */
    VerificationStatusConfigurationByDataId verificationStatusConfigurationByDataId_;
    /** @brief The verification status configuration by freshness id skeleton. */
    VerificationStatusConfigurationByFreshnessId verificationStatusConfigurationByFreshnessId_;
    /** @brief Max amount of messages that the workerMsgs_ queue can store. */
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] The value assigned to this variable is used.
    static constexpr size_t WORKER_THREAD_MAX_MESSAGES{128U};
    /** @brief Queue where the workerThread_ messages are stored. */
    pipc::queue::MpScQueue<ThreadMsgVariant, WORKER_THREAD_MAX_MESSAGES> workerMsgs_{};
    /** @brief Semaphore used to wakeup the workerThread_. */
    pipc::utils::FastSemaphore workerSemaphore_{0, false};
    /** @brief Worker thread that will process onSocketOffline and onSomeIpAvailabilityChange messages. */
    std::thread workerThread_{};
};

} // namespace someip
} // namespace com

#endif // COM_SOMEIP_GATEWAYSERVER_HPP
