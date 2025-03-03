//===============================================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//===============================================================================================

#ifndef COM_SD_SERVER_HPP
#define COM_SD_SERVER_HPP

#include "ClientMsg.hpp"
#include "FirstLevelRegistry.hpp"
#include "SecondLevelRegistry.hpp"
#include "ServerMsg.hpp"
#include "ara/core/map.h"
#include "iam/Iam.hpp"
#include "pipc/rte/StandaloneRuntime.hpp"
#include "pipc/utils/FastSemaphore.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace sd
{
/**
 * @brief Default implementation for a ARA SD Server.
 *
 * This is the most basic implementation of an ARA SD Server, which is used
 * for IPC deployments and sitting in the arapipcd.
 *
 * @todo
 * Try this class out with CRTP instead of virtual of selected functions.
 */
class Server : public pipc::rte::IApp
{
protected:
    struct InstanceInfo;
    struct AllInstanceRequester;
    struct SomeInstanceRequester;
    struct ServiceInfo;
    struct PendingRequest;
    using ServicesRegistry               = FirstLevelRegistry<VersionedServiceId, ServiceInfo, COM_MAX_SD_SERVICES>;
    using InstancesRegistry              = SecondLevelRegistry<ServiceInfo, InstanceInfo, COM_MAX_SD_INSTANCES>;
    using AllInstanceRequestersRegistry  = SecondLevelRegistry<ServiceInfo, AllInstanceRequester, COM_MAX_SD_REQUESTS>;
    using SomeInstanceRequestersRegistry = SecondLevelRegistry<ServiceInfo, SomeInstanceRequester, COM_MAX_SD_REQUESTS>;
    using PendingRequestsRegistry = FirstLevelRegistry<pipc::network::Socket*, PendingRequest, COM_MAX_SD_REQUESTS>;
    using PendingRequestInstances = SecondLevelRegistry<PendingRequest, RequiredVersionedInstanceId, COM_MAX_SD_REQUESTS>;

public:
    /**
     * @brief Constructor.
     */
    Server(pipc::transport::Port port,
           const ProviderId& providerId,
           std::shared_ptr<iam::Iam> iamChecker,
           NetworkBindingEnum binding,
           pipc::rte::IRuntime& runtime = pipc::rte::StandaloneRuntime::GetInstance());

    /**
     * @brief Do a registration at the pipc runtime.
     */
    void doRegistration();

    /**
     * @brief Do an unregistration at the pipc runtime.
     */
    void doUnregistration();

    /** @brief Overrides of the pipc::rte::IApp interface. */
    const ProviderId& getProviderId() override;
    Port getPort() const override;
    /** @brief Get the segment size. */
    size_t getSegmentSize() const override;
    bool isProvider() override;
    void init(bool standalone = false) override;
    void onProviderOnline(Socket& socket, Port port) override;
    void onProviderOffline() override;
    void onSocketOffline(Socket& socket) override;
    /** @brief Get grant flag. This method should be used by the com-layer. */
    bool isGrantDenied() const override;
    /** @brief Set that the grant has been denied. */
    void setGrantDenied() override;

protected:
    /**
     * @brief Struct for storing a pending request.
     *
     * This struct is used to buffer the information of requests
     * consisting of multi-part messages,
     * so that the Server cannot be indefinitely blocked by a client
     * sending an incomplete multi-part message.
     */
    struct PendingRequest
    {
        /**
         * @brief Getter for the first entry of the requested instances registry.
         *
         * @remark
         * This method should only be used by the 2nd registry to get the head of the list.
         * For getting the first entry in sd::Server, requiredInstances_.getFirstMember(PendingRequest) should be used
         */
        template<typename T, typename std::enable_if_t<std::is_same<T, RequiredVersionedInstanceId>::value, int> = 0>
        typename PendingRequestInstances::EntryInfo* getFirstEntry() const
        {
            return instancesFirstEntry;
        }

        /**
         * @brief Setter for the first entry of the required instances registry.
         *
         * @remark
         * This method should only be used by the 2nd registry to set the head of the list.
         */
        void setFirstEntry(PendingRequestInstances::EntryInfo* entry)
        {
            instancesFirstEntry = entry;
        }

        /** @brief The initial message of the request. */
        ClientMsg msg{};
        /** @brief The first instance from the requested instances registry associated to the PendingRequest. */
        PendingRequestInstances::EntryInfo* instancesFirstEntry{nullptr};
        /** @brief Counter for the remaining instanceIds. */
        uint8_t remainingInstanceIds{};
        /** @brief Flag for whether the request doesn't have all requested instances due to overflow. */
        bool error{false};
    };

    /**
     * @brief Helper method to insert a pending request in the registry.
     *
     * Adds or replaces the entry with the given information.
     * If the entry already exists, prints an error message.
     */
    template<typename TMsg>
    bool addOrReplacePendingRequest(pipc::network::Socket& socket, const TMsg& msg);

    /** @brief Struct for storing instance-related info. */
    struct InstanceInfo
    {
        /** @brief The provider app, identified by its socket to the server. */
        pipc::network::Socket* socket{nullptr};
        /** @brief The related instanceId. */
        VersionedInstanceId versionedInstanceId{};
        /** @brief Info whether the instance is currently offered. */
        bool isOffered{};
    };

    /** @brief Struct for storing a requester for all available service instances. */
    struct AllInstanceRequester
    {
        /** @brief The requester app, identified by its socket to the server. */
        pipc::network::Socket* socket{nullptr};
        /** @brief The minor version. */
        MinorVersion minorVersion{};
        /** @brief The minimum minor version flag. */
        bool minimumMinorVersionFlag{};
    };

    /** @brief Struct for storing a requester for all available service instances. */
    struct SomeInstanceRequester
    {
        /** @brief The requester app, identified by its socket to the server. */
        pipc::network::Socket* socket{nullptr};
        /** @brief The first instance of an instance ids list. */
        PendingRequestInstances::EntryInfo firstInstance{};
    };

    /** @brief Helper method to check whether a requester wants to know about the given instanceId. */
    bool requesterHasInstanceId(SomeInstanceRequester& requester, InstanceId id);

    /** @brief Struct for storing service-related info. */
    struct ServiceInfo
    {
        /**
         * @brief Getter for the first entry of the instances registry.
         *
         * @remark
         * This method should only be used by the 2nd registry to get the head of the list.
         * For getting the first entry in sd::Server, instances_.getFirstMember(ServiceInfo) should be used
         */
        template<typename T, typename std::enable_if_t<std::is_same<T, InstanceInfo>::value, int> = 0>
        typename InstancesRegistry::EntryInfo* getFirstEntry() const
        {
            return instancesFirstEntry;
        }

        /**
         * @brief Getter for the first entry of the all instance requesters registry.
         *
         * @remark
         * This method should only be used by the 2nd registry to get the head of the list.
         * For getting the first entry in sd::Server, allInstanceRequesters_.getFirstMember(ServiceInfo) should be used
         */
        template<typename T, typename std::enable_if_t<std::is_same<T, AllInstanceRequester>::value, int> = 0>
        typename AllInstanceRequestersRegistry::EntryInfo* getFirstEntry() const
        {
            return allRequestersFirstEntry;
        }

        /**
         * @brief Getter for the first entry of the some instance requesters registry.
         *
         * @remark
         * This method should only be used by the 2nd registry to get the head of the list.
         * For getting the first entry in sd::Server, someInstanceRequesters_.getFirstMember(ServiceInfo) should be used
         */
        template<typename T, typename std::enable_if_t<std::is_same<T, SomeInstanceRequester>::value, int> = 0>
        typename SomeInstanceRequestersRegistry::EntryInfo* getFirstEntry() const
        {
            return someRequestersFirstEntry;
        }

        /**
         * @brief Setter for the first entry of the instances registry.
         *
         * @remark
         * This method should only be used by the 2nd registry to set the head of the list.
         */
        void setFirstEntry(InstancesRegistry::EntryInfo* entry)
        {
            instancesFirstEntry = entry;
        }

        /**
         * @brief Setter for the first entry of the all instance requesters registry.
         *
         * @remark
         * This method should only be used by the 2nd registry to set the head of the list.
         */
        void setFirstEntry(AllInstanceRequestersRegistry::EntryInfo* entry)
        {
            allRequestersFirstEntry = entry;
        }

        /**
         * @brief Setter for the first entry of the some instance requesters registry.
         *
         * @remark
         * This method should only be used by the 2nd registry to set the head of the list.
         */
        void setFirstEntry(SomeInstanceRequestersRegistry::EntryInfo* entry)
        {
            someRequestersFirstEntry = entry;
        }

        /** @brief The first instance from the instances registry associated to the ServiceInfo. */
        InstancesRegistry::EntryInfo* instancesFirstEntry{nullptr};
        /** @brief The first requester from the all requesters registry associated to the ServiceInfo. */
        AllInstanceRequestersRegistry::EntryInfo* allRequestersFirstEntry{nullptr};
        /** @brief The first requester from the some requesters registry associated to the ServiceInfo. */
        SomeInstanceRequestersRegistry::EntryInfo* someRequestersFirstEntry{nullptr};
    };

    /** @brief Helper method to find an instance from the instances registries by an instance id. */
    InstancesRegistry::Iterator findInstanceFromService(const ServiceInfo& service, InstanceId id);

    /**
     * @brief Add a new requester to be considered for availability updates.
     *
     * @return The FindServiceId of the requester.
     */
    // clang-format off
    /* RULECHECKER_comment(2, 3, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on
    FindServiceId addServiceRequester(ServiceInfo& service,
                                      pipc::network::Socket& socket,
                                      PendingRequestInstances::Iterator requestedInstanceIdsIt);

    /**
     * @brief Removes the requester(s) that are linked to the given serviceInfo and socket.
     *
     * @param service The service
     * @param socket  The socket
     */
    void removeServiceRequesterBySocket(ServiceInfo& service, pipc::network::Socket& socket);

    /**
     * @brief Fill availableInstanceIds array with available instances of a service.
     *
     * @remark
     * In case no instances are available, the container holds one item with NO_INSTANCE_IDS.
     *
     * @return Number of available instances.
     */
    size_t fillAvailableInstanceIds(VersionedInstanceIdArray& availableInstanceIds,
                                    VersionedServiceId versionedServiceId,
                                    PendingRequestInstances::Iterator requestedVersionedInstanceIdsIt);

    /** @brief Wrapper to receive a msg. */
    static void Receive(Server& obj, pipc::network::Socket& socket, pipc::transport::Datagram<ClientMsg>& msg);

    /** @brief Function to receive a SD message. */
    void receive(pipc::network::Socket& socket, pipc::transport::Datagram<ClientMsg>& msg);

    /** @brief Logic for receiving a RegisterServiceRequest message. */
    void receiveRegisterServiceRequest(pipc::network::Socket& socket, const ClientMsgs::RegisterServiceRequest& msg);


    /** @brief Logic for receiving a UnregisterServiceNotification message. */
    void receiveUnregisterServiceNotification(pipc::network::Socket& socket,
                                              const ClientMsgs::UnregisterServiceNotification& msg);


    /** @brief Logic for receiving a StartOfferServiceNotification message. */
    void receiveStartOfferServiceNotification(pipc::network::Socket& socket,
                                              const ClientMsgs::StartOfferServiceNotification& msg);


    /** @brief Logic for receiving a StopOfferServiceNotification message. */
    void receiveStopOfferServiceNotification(pipc::network::Socket& socket,
                                             const ClientMsgs::StopOfferServiceNotification& msg);


    /** @brief Logic for receiving a FindServiceRequest message. */
    void receiveFindServiceRequest(pipc::network::Socket& socket, const ClientMsgs::FindServiceRequest& msg);

    /** @brief Logic for receiving a StartFindServiceRequest message. */
    void receiveStartFindServiceRequest(pipc::network::Socket& socket, const ClientMsgs::StartFindServiceRequest& msg);

    // clang-format off
    /* RULECHECKER_comment(3, 1, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on HERE
    /** @brief Logic for receiving a StopFindServiceNotification message. */
    void receiveStopFindServiceNotification(pipc::network::Socket& socket, ClientMsgs::StopFindServiceNotification msg);

    /** @brief Logic for receiving a InstanceIdList message. */
    void receiveInstanceIdList(pipc::network::Socket& socket, const ClientMsgs::VersionedInstanceIdList& msg);

    /** @brief Logic for receiving a SyncIndication message. */
    void receiveSyncIndication(pipc::network::Socket& socket);

    // clang-format off
    /* RULECHECKER_comment(3, 1, check_union_object, "Union is used for achieving desired behavior.", true); */
    // clang-format on
    /** @brief Logic for receiving a checkProxyGrant message. */
    void receiveCheckProxyGrant(pipc::network::Socket& socket, const ClientMsgs::CheckProxyGrant& msg);

    /** @brief Handle a registration of a service. */
    virtual bool handleRegistration(VersionedServiceId&, VersionedInstanceId);

    /**
     * @brief Handle a start offer of a service.
     *
     * @remark
     * This function is only called if the service is already registered and
     * the sender of the start offer message is verified.
     */
    virtual void handleStartOffer(const ServiceInfo& service,
                                  VersionedServiceId versionedServiceId,
                                  VersionedInstanceId instanceId);

    /**
     * @brief Handle a stop offer of a service.
     *
     * @remark
     * This function is only called if the service is already registered and
     * the sender of the stop offer message is verified.
     */
    virtual void handleStopOffer(const ServiceInfo& service,
                                 VersionedServiceId versionedServiceId,
                                 VersionedInstanceId instanceId);

    /** @brief Go through active requesters and send FindServiceNotifications, if necessary. */
    void handleFindServiceNotifications(const ServiceInfo& service,
                                        VersionedServiceId versionedServiceId,
                                        InstanceId changedInstanceId);

    /** @brief Send a FindServiceReply message. */
    virtual void sendFindServiceReply(pipc::network::Socket& socket,
                                      VersionedServiceId versionedServiceId,
                                      PendingRequestInstances::Iterator requestedVersionedInstanceIdsIt);

    /** @brief Send a StartFindServiceReply message. */
    virtual void sendStartFindServiceReply(pipc::network::Socket& socket,
                                           VersionedServiceId versionedServiceId,
                                           PendingRequestInstances::Iterator requestedVersionedInstanceIdsIt);

    /** @brief Send a message to a client. */
    static void send(pipc::network::Socket& socket, pipc::transport::Datagram<ServerMsg>& msg);

    /**
     * @brief Send messages with remaining instanceIds to the client.
     *
     * If there is more than one element in instanceIds,
     * starts with the second element and keeps sending InstanceIdList messages,
     * until all InstanceIdentifiers are transmitted.
     */
    void sendRemainingInstanceIds(pipc::network::Socket& socket,
                                  const VersionedInstanceIdArray& instanceIds,
                                  size_t instanceIdsSize);

    /**
     * @brief Check if a grant exist for all service instances.
     */
    bool checkFindGrants(pipc::network::Socket& socket,
                         VersionedServiceId versionedServiceId,
                         PendingRequestInstances::Iterator requestedVersionedInstanceIdsIt) const;

    /** @brief Server provider id. */
    const ProviderId& providerId_;
    /** @brief IAM checker. */
    std::shared_ptr<iam::Iam> iamChecker_;
    /** @brief The Iam binding to distinguish the binding for grant checks*/
    NetworkBindingEnum binding_;
    /** @brief The PIPC Runtime. */
    pipc::rte::IRuntime& runtime_;
    /** @brief The services registry. */
    ServicesRegistry services_{};
    /** @brief The instances registry. */
    InstancesRegistry instances_{};
    /** @brief The all instances requesters registry. */
    AllInstanceRequestersRegistry allInstanceRequesters_{};
    /** @brief The some instances requesters registry. */
    SomeInstanceRequestersRegistry someInstanceRequesters_{};
    /** @brief Mutex for accessing the service map. */
    std::recursive_mutex servicesMutex_{};
    /** @brief The pending requests registry. */
    PendingRequestsRegistry pendingRequests_{};
    /** @brief The required instances registry. */
    PendingRequestInstances requiredInstances_{};
    /** @brief Mutex for accessing the pending requests list. */
    std::mutex pendingRequestsMutex_{};
    /**
     * @brief Mutex for sending multi-part messages.
     *
     * @remark
     * A multi-part FindServiceNotification could interleave with
     * a multi-part (Start-)FindServiceReply without this mutex.
     */
    std::mutex txMutex_{};
    /** @brief The PIPC Port used to communicate to the SD Clients. */
    pipc::transport::Port port_;

private:
    /** @brief IAM grant flag. */
    bool grantDenied_{false};
};

} // namespace sd
} // namespace com

#endif // COM_SD_SERVER_HPP
