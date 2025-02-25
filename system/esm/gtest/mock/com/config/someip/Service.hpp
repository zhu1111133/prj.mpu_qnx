/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef COM_CONFIG_SOMEIP_SERVICE_HPP
#define COM_CONFIG_SOMEIP_SERVICE_HPP

#include "ara/com/types.h"
#include "config/Common.hpp"
#include "utils/array_ref.hpp"

namespace com
{
namespace config
{
namespace someip
{
/** @brief SOME/IP event config. */
struct Event
{
    const char* eventName;         ///< SHORT-NAME of the event
    uint16_t eventId;              ///< SOME/IP event ID. Allowed range is 0..32767, while 0 and 32767 is reserved.
    uint32_t maxSerializationSize; ///< Max Serialization size
    bool sessionHandling;
    ara::com::TransportLayerProtocolEnum transportProtocol;
    uint32_t eventSegmentLength;
    // Not yet supported
    // ara::com::SerializationTechnologyEnum serializer; ///< Argument to select the serialization technology for the event.
};

/** @brief SOME/IP method config. */
struct Method
{
    const char* methodName; ///< SHORT-NAME of the method
    uint16_t methodId;      ///< SOME/IP method ID. Allowed range is 0..32767, while 0 and 32767 is reserved.
    uint32_t requestMaxSerializationSize;  ///< Max Serialization size for request
    uint32_t responseMaxSerializationSize; ///< Max Serialization size for response
};

/** @brief SOME/IP field config. */
struct Field
{
    const char* fieldName; ///< SHORT-NAME of the field
    bool hasGetter;        ///< Indication if the field has a getter.
    bool hasSetter;        ///< Indication if the field has a setter.
    bool hasNotifier;      ///< Indication if the field has a notifier.
    Method getter;         ///< Getter method configuration.
    Method setter;         ///< Setter method configuration.
    Event notifier;        ///< Notification event configuration.
};

/**
 * @brief Context of a SOME/IP deployment config.
 *
 * The context is a container, which consists of all information relevant
 * to the deployment, but not specific to Events, Fields or Methods.
 */
// TODO: Check replacement of instanceId with integer
struct DeploymentContext
{
    const char* serviceName;     ///< The name of the deployed service.
    uint16_t instanceId;         ///< The Instance ID.
    uint16_t serviceInterfaceId; ///< The SOME/IP Service Interface ID.
    uint8_t majorVer;            ///< The SOME/IP Service Interface Major Version.
};

/** @brief Service interface for a SOME/IP service. */
struct ServiceInterface
{
    using EventConfigs  = utils::const_array_ref<Event>;
    using MethodConfigs = utils::const_array_ref<Method>;
    using FieldConfigs  = utils::const_array_ref<Field>;

    /** @brief Return the service interface id and major version. */
    VersionedServiceId getVersionedServiceId()
    {
        return VersionedServiceId{serviceInterfaceId, majorVer};
    }

    /** @brief Return an event config identified by its name. */
    const Event& getEvent(const char* name) const
    {
        const Event* res = nullptr;
        for (auto& element : eventConfigs)
        {
            if (strcmp(element.eventName, name) == 0)
            {
                res = &element;
                break;
            }
        }
        return *res;
    }

    /** @brief Return a method config identified by its name. */
    const Method& getMethod(const char* name) const
    {
        const Method* res = nullptr;
        for (auto& element : methodConfigs)
        {
            if (strcmp(element.methodName, name) == 0)
            {
                res = &element;
                break;
            }
        }
        return *res;
    }

    /** @brief Return a field config identified by its name. */
    const Field& getField(const char* name) const
    {
        const Field* res = nullptr;
        for (auto& element : fieldConfigs)
        {
            if (strcmp(element.fieldName, name) == 0)
            {
                res = &element;
                break;
            }
        }
        return *res;
    }

    /**
     * @brief Unique identifier to identify the ServiceInterface in SOME/IP.
     *
     * This ID corresponds to the Service ID in SOME/IP Service Discovery messages.
     */
    const uint16_t serviceInterfaceId;
    /** @brief Major version of the service interface. */
    const uint8_t majorVer;
    /** @brief Minor version of the service interface. */
    const uint32_t minorVer;
    /** @brief List of all event configurations. */
    const EventConfigs eventConfigs;
    /** @brief List of all method configurations. */
    const MethodConfigs methodConfigs;
    /** @brief List of all field configurations. */
    const FieldConfigs fieldConfigs;
};

/**
 * @brief Provided Service Instance configuration of a SOME/IP deployment.
 */
struct ProvidedServiceInstance
{
    /**
     * @brief Return the instance id with minor version information.
     */
    VersionedInstanceId getVersionedInstanceId() const
    {
        return VersionedInstanceId{instanceId, serviceInterface->minorVer};
    }

    /** @brief Pointer to the service interface. */
    ServiceInterface* serviceInterface;
    /** @brief The instance id. */
    uint16_t instanceId;
};

/**
 * @brief Required Service Instance configuration of a SOME/IP deployment.
 */
struct RequiredServiceInstance
{
    /**
     * @brief Return the instance id with additional information for required minor versions.
     */
    RequiredVersionedInstanceId getRequiredVersionedInstanceId() const
    {
        if (instanceId == ALL_INSTANCE_IDS_SOMEIP)
        {
            return RequiredVersionedInstanceId{ALL_INSTANCE_IDS, minorVersion, minimumMinorVersionFlag};
        }
        return RequiredVersionedInstanceId{instanceId, minorVersion, minimumMinorVersionFlag};
    }

    /** @brief Pointer to the service interface. */
    ServiceInterface* serviceInterface;
    /** @brief The instance id. */
    uint16_t instanceId;
    /** @brief Required minor version. */
    uint32_t minorVersion;
    /** @brief Flag which decides to search for minimum or exact minor version. */
    bool minimumMinorVersionFlag;
    /** @brief List of minor versions not to be considered. */
    std::vector<uint32_t> blacklistedVersions;
};

} // namespace someip
} // namespace config
} // namespace com

#endif // COM_CONFIG_SOMEIP_SERVICE_HPP
