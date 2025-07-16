//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef COM_CONFIG_IMPLICIT_SERVICE_HPP
#define COM_CONFIG_IMPLICIT_SERVICE_HPP

#include "ara/com/types.h"
#include "config/Common.hpp"
#include "utils/array_ref.hpp"

namespace com
{
namespace config
{
namespace implicit
{
/**
 * @brief Literal string wrapper to be able to simulate the same syntax as the flatbuffer string.
 */
struct BasicString
{
    const char* c_str() const
    {
        return str_;
    }
    const char* str_{};
};

/** @brief IMPLICIT event config. */
struct Event
{
    /** @brief Name getter to simulate the same syntax as flatbuffers. */
    const BasicString* name() const
    {
        return &name_;
    }
    /** @brief Id getter to simulate the same syntax as flatbuffers. */
    uint16_t id() const
    {
        return id_;
    }
    /** @brief MaxSerializationSize getter to simulate the same syntax as flatbuffers. */
    uint32_t maxSerializationSize() const
    {
        return maxSerializationSize_;
    }
    /** @brief MaxPublisherSlots getter to simulate the same syntax as flatbuffers. */
    size_t maxPublisherSlots() const
    {
        return maxPublisherSlots_;
    }
    /** @brief MaxSubscriberSlots getter to simulate the same syntax as flatbuffers. */
    size_t maxSubscriberSlots() const
    {
        return maxSubscriberSlots_;
    }
    /** @brief operator-> to simulate the same syntax as flatbuffers. */
    const Event* operator->() const
    {
        return this;
    }
    /** @brief Conversion to Event* to simulate the same syntax as flatbuffers. */
    explicit operator const Event*() const
    {
        return this;
    }

    BasicString name_{};              ///< Name/ID of the event.
    uint16_t id_{};                   ///< ID of the event.
    uint32_t maxSerializationSize_{}; ///< Max Serialization size
    size_t maxPublisherSlots_{};      ///< Max Slots for pipc publisher.
    size_t maxSubscriberSlots_{};     ///< Max Slots for pipc subscriber.
};

/** @brief IMPLICIT method config. */
struct Method
{
    /** @brief Name getter to simulate the same syntax as flatbuffers. */
    const BasicString* name() const
    {
        return &name_;
    }
    /** @brief Id getter to simulate the same syntax as flatbuffers. */
    uint16_t id() const
    {
        return id_;
    }
    /** @brief RequestMaxSerializationSize getter to simulate the same syntax as flatbuffers. */
    uint32_t requestMaxSerializationSize() const
    {
        return requestMaxSerializationSize_;
    }
    /** @brief ResponseMaxSerializationSize getter to simulate the same syntax as flatbuffers. */
    uint32_t responseMaxSerializationSize() const
    {
        return responseMaxSerializationSize_;
    }
    /** @brief MaxSlots getter to simulate the same syntax as flatbuffers. */
    size_t maxSlots() const
    {
        return maxSlots_;
    }
    /** @brief operator-> to simulate the same syntax as flatbuffers. */
    const Method* operator->() const
    {
        return this;
    }
    /** @brief Conversion to Event* to simulate the same syntax as flatbuffers. */
    explicit operator const Method*() const
    {
        return this;
    }

    BasicString name_{};                      ///< Name/ID of the method.
    uint16_t id_{};                           ///< ID of the method.
    uint32_t requestMaxSerializationSize_{};  ///< Max Serialization size
    uint32_t responseMaxSerializationSize_{}; ///< Max Serialization size
    size_t maxSlots_{};                       ///< No. of sample slots
};

/** @brief IMPLICIT field config. */
struct Field
{
    /** @brief Name getter to simulate the same syntax as flatbuffers. */
    const BasicString* name() const
    {
        return &name_;
    }
    /** @brief HasGetter getter to simulate the same syntax as flatbuffers. */
    bool hasGetter() const
    {
        return hasGetter_;
    }
    /** @brief HasSetter getter to simulate the same syntax as flatbuffers. */
    bool hasSetter() const
    {
        return hasSetter_;
    }
    /** @brief HasNotifier getter to simulate the same syntax as flatbuffers. */
    bool hasNotifier() const
    {
        return hasNotifier_;
    }
    /** @brief Getter getter to simulate the same syntax as flatbuffers. */
    const Method* getter() const
    {
        return &getter_;
    }
    /** @brief Setter getter to simulate the same syntax as flatbuffers. */
    const Method* setter() const
    {
        return &setter_;
    }
    /** @brief Notifier getter to simulate the same syntax as flatbuffers. */
    const Event* notifier() const
    {
        return &notifier_;
    }
    /** @brief operator-> to simulate the same syntax as flatbuffers. */
    const Field* operator->() const
    {
        return this;
    }
    /** @brief Conversion to Event* to simulate the same syntax as flatbuffers. */
    explicit operator const Field*() const
    {
        return this;
    }

    BasicString name_{}; ///< Name of the field.
    bool hasGetter_{};   ///< Indication if the field has a getter.
    bool hasSetter_{};   ///< Indication if the field has a setter.
    bool hasNotifier_{}; ///< Indication if the field has a notifier.
    Method getter_{};    ///< Getter method configuration.
    Method setter_{};    ///< Setter method configuration.
    Event notifier_{};   ///< Notification event configuration.
};

/** @brief Deployment for a IMPLICIT service. */
struct Deployment
{
    using Events  = utils::const_array_ref<Event>;
    using Methods = utils::const_array_ref<Method>;
    using Fields  = utils::const_array_ref<Field>;

    /** @brief ServiceInterfaceName getter to simulate the same syntax as flatbuffers. */
    const BasicString* serviceInterfaceName() const
    {
        return &serviceInterfaceName_;
    }
    /** @brief ServiceId getter to simulate the same syntax as flatbuffers. */
    ServiceId serviceId() const
    {
        return serviceInterfaceId_;
    }
    /** @brief MajorVersion getter to simulate the same syntax as flatbuffers. */
    MajorVersion majorVersion() const
    {
        // For implicit this will always be 1.
        return 1U;
    }
    /** @brief MinorVersion getter to simulate the same syntax as flatbuffers. */
    MinorVersion minorVersion() const
    {
        // For implicit this will always be 0.
        return 0U;
    }
    /** @brief Events getter to simulate the same syntax as flatbuffers. */
    const Events* events() const
    {
        return &eventConfigs_;
    }
    /** @brief Methods getter to simulate the same syntax as flatbuffers. */
    const Methods* methods() const
    {
        return &methodConfigs_;
    }
    /** @brief Fields getter to simulate the same syntax as flatbuffers. */
    const Fields* fields() const
    {
        return &fieldConfigs_;
    }

    /** @brief Name of the service interface. */
    BasicString serviceInterfaceName_{};
    /** @brief Unique identifier to identify the ServiceInterface. */
    const uint64_t serviceInterfaceId_{};
    /** @brief List of all event configurations. */
    const Events eventConfigs_{};
    /** @brief List of all method configurations. */
    const Methods methodConfigs_{};
    /** @brief List of all field configurations. */
    const Fields fieldConfigs_{};
};

/**
 * @brief IMPLICIT Provided Service Instance configuration.
 */
struct ProvidedServiceInstance
{
    /** @brief InstanceId getter to simulate the same syntax as flatbuffers. */
    const Deployment* deployment() const
    {
        return deployment_;
    }
    /** @brief InstanceId getter to simulate the same syntax as flatbuffers. */
    InstanceId instanceId() const
    {
        return instanceId_;
    }
    /** @brief Pointer to the implicit deployment. */
    Deployment* deployment_{};
    /** @brief InstanceId of the provided service. */
    InstanceId instanceId_{};
};

/**
 * @brief IMPLICIT Required Service Instance configuration.
 */
struct RequiredServiceInstance
{
    /** @brief Deployment getter to simulate the same syntax as flatbuffers. */
    const Deployment* deployment() const
    {
        return deployment_;
    }
    /** @brief InstanceId getter to simulate the same syntax as flatbuffers. */
    InstanceId instanceId() const
    {
        return instanceId_;
    }
    /** @brief RequiredMinVersion getter to simulate the same syntax as flatbuffers. */
    MinorVersion requiredMinVersion() const
    {
        // This will always be 0 for Implicit.
        return 0U;
    }
    /** @brief MinimumMinorVersionFlag getter to simulate the same syntax as flatbuffers. */
    bool minimumMinorVersionFlag() const
    {
        // This will always be false for Implicit.
        return false;
    }

    /** @brief Pointer to the service interface. */
    Deployment* deployment_{};
    /** @brief InstanceId of the required service. */
    InstanceId instanceId_{};
};

} // namespace implicit
} // namespace config
} // namespace com

#endif // COM_CONFIG_IMPLICIT_SERVICE_HPP
