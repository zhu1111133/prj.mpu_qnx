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

#ifndef COM_COM_DDS_SERVICEDISCOVERTOPIC_HPP
#define COM_COM_DDS_SERVICEDISCOVERTOPIC_HPP

#include "DdsServiceAnnouncementMessage.hpp"
#include "com/Types.hpp"
#include "config/Common.hpp"
#include "dds/dds.hpp"

namespace com
{
namespace aradds
{
/**
 * @brief class for ServiceDiscover based on Topic.
 *
 * This implementation is most commonly used in all ara::com User Apps.
 * It realizes the Client side of the ARA SD protocol via PIPC & PIMP Sockets.
 */
class ServiceDiscoverTopic
{
public:
    /**
     * @brief Delete default constructor for singleton class.
     */
    ServiceDiscoverTopic() = delete;

    /**
     * @brief Disallow copying of objects for singleton class.
     */
    ServiceDiscoverTopic(const ServiceDiscoverTopic&) = delete;

    /**
     * @brief Disallow assignment of objects for singleton class.
     */
    ServiceDiscoverTopic& operator=(const ServiceDiscoverTopic&) = delete;

    /**
     * @brief Get a singleton instance of the ServiceDiscoveryTopic class.
     *
     * This function provides a singleton instance of the ServiceDiscoveryTopic class,
     * which can be used for DDS service discovery purposes.
     * The returned instance is specific to the given DDS domain ID.
     *
     * @param domainId The DDS domain id where the service is offered.
     * @return A shared pointer to an instance of the ServiceDiscoverTopic class.
     */
    static std::shared_ptr<ServiceDiscoverTopic> getInstance(uint32_t domainId);

    /**
     * @brief Offer a service on the DDS domain.
     *
     * This function offers a DDS topic by sending a service announcement message,.
     * so that other participations in DDS domain can find it.
     *
     * @param versionedServiceId The service ID.
     * @param versionedInstanceId The instance ID.
     * @param identifierType The resource identifier type, see TPS_MANI_03650.
     */
    void offerService(com::config::VersionedServiceId versionedServiceId,
                      com::config::VersionedInstanceId versionedInstanceId,
                      int8_t identifierType);

    /**
     * @brief Stop offering a service.
     *
     * This function stops the offering of a service on the DDS domain.
     *
     * @param versionedServiceId The service ID.
     * @param versionedInstanceId The instance ID.
     */
    void stopOfferService(com::config::VersionedServiceId versionedServiceId,
                          com::config::VersionedInstanceId versionedInstanceId);

    /**
     * @brief Find a service by its instance and service ID.
     *
     * This function finds and returns a handle to a service with a specific instance ID and service ID on the DDS domain.
     *
     * @param versionedServiceId The service ID.
     * @param versionedInstanceId The instance ID.
     *
     * @return A Result containing a ServiceHandleContainer if found, or empty otherwise.
     */
    Result<ServiceHandleContainer> findService(com::config::VersionedServiceId versionedServiceId,
                                               com::config::VersionedInstanceId versionedInstanceId);

private:
    static const std::string TOPIC_SERVICEDISCOVERY_NAME;

    /**
     * @brief Private constructor for ServiceDiscoverTopic class.
     *
     * Initializes the object with a domain participant.
     *
     * @param dp Domain participant object.
     */
    ServiceDiscoverTopic(dds::domain::DomainParticipant& dp);

    /**
     * @brief Returns the sd topic map.
     *
     * @return The reference to the sd topic map.
     */
    static std::shared_ptr<std::map<uint32_t, std::shared_ptr<ServiceDiscoverTopic>>> get_topic_map();

    /**
     * @brief Set the instance handle for a service to the map according to the service id and instance id.
     *
     * @param versionedServiceId The service ID.
     * @param versionedInstanceId The instance ID.
     * @param instance_handle The DDS instance handle to add to map.
     */
    void set_instance_handle(com::config::VersionedServiceId versionedServiceId,
                             com::config::VersionedInstanceId versionedInstanceId,
                             dds::core::InstanceHandle instance_handle);

    /**
     * @brief Returns the instance handle from the map for a given service ID and instance ID.
     *
     * @param versionedServiceId The service ID.
     * @param versionedInstanceId The instance ID.
     *
     * @return The instance handle.
     */
    dds::core::InstanceHandle& get_instance_handle(com::config::VersionedServiceId versionedServiceId,
                                                   com::config::VersionedInstanceId versionedInstanceId);

    /**
     * @brief Removes the instance handle from the map for a given service ID and instance ID.
     *
     * @param versionedServiceId The service ID.
     * @param versionedInstanceId The instance ID.
     *
     */
    void remove_instance_handle(com::config::VersionedServiceId versionedServiceId,
                                com::config::VersionedInstanceId versionedInstanceId);

    static std::map<uint32_t, std::shared_ptr<ServiceDiscoverTopic>> sd_topic_map_;

    dds::domain::DomainParticipant& domain_participant_;
    dds::topic::Topic<::aradds::ara::com::ServiceAnnouncementMessage> sd_topic_;

    std::shared_ptr<dds::pub::Publisher> sd_pub_;
    std::shared_ptr<dds::sub::Subscriber> sd_sub_;
    std::shared_ptr<dds::pub::DataWriter<::aradds::ara::com::ServiceAnnouncementMessage>> sd_writer_;
    std::shared_ptr<dds::sub::DataReader<::aradds::ara::com::ServiceAnnouncementMessage>> sd_reader_;

    std::map<std::tuple<uint64_t, uint32_t>, dds::core::InstanceHandle> instance_handle_map_;
};

} // namespace aradds
} // namespace com

#endif // COM_COM_DDS_SERVICEDISCOVERTOPIC_HPP
