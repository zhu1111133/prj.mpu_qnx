/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef COM_CONFIG_IPC_SERVICE_HPP
#define COM_CONFIG_IPC_SERVICE_HPP

#include "ara/com/types.h"
#include "config/Common.hpp"
#include "utils/array_ref.hpp"

namespace com
{
namespace config
{
namespace ipc
{
/** @brief IPC event config. */
struct Event
{
    const char* eventName;         ///< Name/ID of the event.
    uint16_t eventId;              ///< ID of the event.
    bool useSerialization;         ///< True if we need to use serialization
    uint32_t maxSerializationSize; ///< Max Serialization size
};

/** @brief IPC method config. */
struct Method
{
    const char* methodName;                ///< Name/ID of the method.
    uint16_t methodId;                     ///< ID of the method.
    bool useSerialization;                 ///< True if we need to use serialization
    uint32_t requestMaxSerializationSize;  ///< Max Serialization size
    uint32_t responseMaxSerializationSize; ///< Max Serialization size
};

/** @brief IPC field config. */
struct Field
{
    const char* fieldName; ///< Name of the field.
    bool hasGetter;        ///< Indication if the field has a getter.
    bool hasSetter;        ///< Indication if the field has a setter.
    bool hasNotifier;      ///< Indication if the field has a notifier.
    Method getter;         ///< Getter method configuration.
    Method setter;         ///< Setter method configuration.
    Event notifier;        ///< Notification event configuration.
};

/**
 * @brief Context of a IPC deployment config.
 *
 * The context is a container, which consists of all information relevant
 * to the deployment, but not specific to Events, Fields or Methods.
 */
struct DeploymentContext
{
    const char* serviceName;     ///< The name of the deployed service.
    uint32_t instanceId;         ///< The Instance ID.
    uint64_t serviceInterfaceId; ///< The IPC Service Interface ID.
};

/** @brief Service interface for a IPC service. */
struct ServiceInterface
{
    using Events  = utils::const_array_ref<Event>;
    using Methods = utils::const_array_ref<Method>;
    using Fields  = utils::const_array_ref<Field>;

    /** @brief Return the service interface id and major version. */
    VersionedServiceId getVersionedServiceId()
    {
        return VersionedServiceId{serviceInterfaceId, 1U};
    }

    /** @brief Return an event config identified by its name. */
    const Event& getEvent(const char* name)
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
    const Method& getMethod(const char* name)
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
    const Field& getField(const char* name)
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
     * @brief Unique identifier to identify the ServiceInterface.
     */
    const uint64_t serviceInterfaceId;
    /** @brief List of all event configurations. */
    const Events eventConfigs;
    /** @brief List of all method configurations. */
    const Methods methodConfigs;
    /** @brief List of all field configurations. */
    const Fields fieldConfigs;
};

/**
 * @brief Provided Service Instance configuration of an IPC deployment.
 */
struct ProvidedServiceInstance
{
    /**
     * @brief Return the instance id with minor version information.
     */
    VersionedInstanceId getVersionedInstanceId(const InstanceIdentifier& instanceIdentifier) const
    {
        return VersionedInstanceId{static_cast<uint32_t>(instanceIdentifier), 0U};
    }

    /** @brief Pointer to the service interface. */
    ServiceInterface* serviceInterface;
};

/**
 * @brief Required Service Instance configuration of an IPC deployment.
 */
struct RequiredServiceInstance
{
    /**
     * @brief Return the instance id with additional information for required minor versions.
     */
    RequiredVersionedInstanceId getRequiredVersionedInstanceId(const InstanceIdentifier& instanceIdentifier) const
    {
        return RequiredVersionedInstanceId{instanceIdentifier, 0U, false};
    }

    /** @brief Pointer to the service interface. */
    ServiceInterface* serviceInterface;
};

} // namespace ipc
} // namespace config
} // namespace com

#endif // COM_CONFIG_IPC_SERVICE_HPP
