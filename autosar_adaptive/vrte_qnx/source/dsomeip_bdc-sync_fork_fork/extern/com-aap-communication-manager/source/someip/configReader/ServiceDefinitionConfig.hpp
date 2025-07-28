/// @copyright : 2022 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.

#ifndef SERVICE_DEFINITION_CONFIG_HPP
#define SERVICE_DEFINITION_CONFIG_HPP
#include "COMFlatBuffer/com_flatcfg_generated.h"
#include "ConfigSecOcTypes.hpp"
#include "ara/core/map.h"
#include "ara/core/result.h"
#include "ara/core/vector.h"
#include "com-someip/primitive_types.h"

#include <cstdlib>
#include <vector>

namespace com
{
namespace someip
{
/// @brief Struct for the Event Definition.
/// @param eventInterface The event interface rule context key.
/// @param eventId Event ID.
/// @param serializationSize Serialization size of the Event.
/// @param publisherSlots Number of slots used by pipc publisher.
/// @param subscriberSlots Number of slots used by pipc subscriber.
/// @param isSignalBased True if Event Definition is SignalBased.
/// @param transportProtocol The transport protocol of the event.
/// @param maximumSegmentLength The length in bytes of the SomeIP segment.
/// @param secOcConfig SecOC configuration.
struct EventDefinition
{
    std::string eventInterface{};
    ara::com::someip::event_t eventId{};
    size_t serializationSize{};
    size_t publisherSlots{};
    size_t subscriberSlots{};
    bool isSignalBased{};
    COMFlatBuffer::TransportLayerProtocolEnum transportProtocol{};
    uint32_t maximumSegmentLength{};
    com::someip::ElementSecOcConfig secOcConfig{};

    /** @brief Equal operator. */
    bool operator==(const EventDefinition& other) const
    {
        return (other.eventInterface == eventInterface) && (other.eventId == eventId)
               && (other.serializationSize == serializationSize) && (other.publisherSlots == publisherSlots)
               && (other.subscriberSlots == subscriberSlots) && (other.isSignalBased == isSignalBased)
               && (other.transportProtocol == transportProtocol) && (other.secOcConfig == secOcConfig)
               && (other.maximumSegmentLength == maximumSegmentLength);
    }
};

/// @brief Struct for the Method Definition.
/// @param methodName Name of the Method.
/// @param methodId Method ID.
/// @param requestSerializationSize Serialization size of the Request Method.
/// @param responseSerializationSize Serialization size of the Response Method.
/// @param isFireAndForget True if method is fire and forget.
/// @param maxSlots No. of sample slots for the Method.
struct MethodDefinition
{
    std::string methodName{};
    ara::com::someip::method_t methodId{};
    size_t requestSerializationSize{};
    size_t responseSerializationSize{};
    bool isFireAndForget{};
    size_t maxSlots{};

    /** @brief Equal operator. */
    bool operator==(const MethodDefinition& other) const
    {
        return (other.methodName == methodName) && (other.methodId == methodId)
               && (other.requestSerializationSize == requestSerializationSize)
               && (other.responseSerializationSize == responseSerializationSize)
               && (other.isFireAndForget == isFireAndForget) && (other.maxSlots == maxSlots);
    }
};

/// @brief Struct for the Field Definition.
/// @param fieldName Name of the Field.
/// @param fieldNotifierId Field Notifier ID.
/// @param fieldGetterId Field Getter ID.
/// @param fieldSetterId Field Setter ID.
/// @param fieldHasNotifierGetterSetter Value used to check if a Field has Notifier, Setter or Getter.
/// @param serializationSize Serialization size of the Field.
/// @param publisherSlots Number of slots used by Notifier - pipc publisher.
/// @param subscriberSlots Number of slots used by Notifier - pipc subscriber.
/// @param maxSlots No. of sample slots for the field Getter and Setter.
struct FieldDefinition
{
    enum class FieldCapability : uint8_t
    {
        Notifier = 1U,
        Getter   = 1U << 1U,
        Setter   = 1U << 2U
    };

    std::string fieldName{};
    ara::com::someip::event_t fieldNotifierId{};
    ara::com::someip::method_t fieldGetterId{};
    ara::com::someip::method_t fieldSetterId{};
    uint8_t fieldHasNotifierGetterSetter{};
    size_t serializationSize{};
    size_t publisherSlots{};
    size_t subscriberSlots{};
    size_t maxSlots{};

    /** @brief returns true if this Field Definition has Notifier. */
    bool hasNotifier() const
    {
        return (fieldHasNotifierGetterSetter & static_cast<uint8_t>(FieldCapability::Notifier)) > 0U;
    }

    /** @brief returns true if this Field Definition has Getter. */
    bool hasGetter() const
    {
        return (fieldHasNotifierGetterSetter & static_cast<uint8_t>(FieldCapability::Getter)) > 0U;
    }

    /** @brief returns true if this Field Definition has Setter. */
    bool hasSetter() const
    {
        return (fieldHasNotifierGetterSetter & static_cast<uint8_t>(FieldCapability::Setter)) > 0U;
    }

    /** @brief Equal operator. */
    bool operator==(const FieldDefinition& other) const
    {
        return (other.fieldName == fieldName) && (other.fieldNotifierId == fieldNotifierId)
               && (other.fieldGetterId == fieldGetterId) && (other.fieldSetterId == fieldSetterId)
               && (other.fieldHasNotifierGetterSetter == fieldHasNotifierGetterSetter)
               && (other.serializationSize == serializationSize) && (other.publisherSlots == publisherSlots)
               && (other.subscriberSlots == subscriberSlots) && (other.maxSlots == maxSlots);
    }
};

/// @brief Class to hold configuration data.
///
/// The content of this class is the configuration of the SomeIP services.
class ServiceDefinition
{
public:
    /// @brief Constructor.
    // clang-format off
    // RULECHECKER_comment(2, 5, check_max_parameters, "Constructor for all members of data-class with getters only.", true)
    // clang-format on
    ServiceDefinition(ara::com::someip::service_t serviceId,
                      ara::com::someip::major_version_t majorVer,
                      ara::com::someip::minor_version_t minorVer,
                      ara::com::someip::instance_id_t instanceId,
                      bool isProvided)
        : serviceId_(serviceId),
          majorVer_(majorVer),
          minorVer_(minorVer),
          instanceId_(instanceId),
          isProvided_(isProvided)
    {
    }

    /// @brief Sets the SecOc configuration to the Instance.
    /// @param cfg SecOc configuration to be set.
    /// @param protocol The protocol that the SecOC cfg should be used for.
    void setInstanceSecOcCfgParameters(const InstanceSecOcConfig& cfg,
                                       COMFlatBuffer::TransportLayerProtocolEnum protocol)
    {
        for (auto& event : eventDefinitions_)
        {
            if ((event.secOcConfig.secOCState > 0U) && (event.transportProtocol == protocol))
            {
                event.secOcConfig.authAlgorithm               = cfg.authAlgorithm;
                event.secOcConfig.authInfoTxLength            = cfg.authInfoTxLength;
                event.secOcConfig.freshnessValueLength        = cfg.freshnessValueLength;
                event.secOcConfig.freshnessValueTxLength      = cfg.freshnessValueTxLength;
                event.secOcConfig.authenticationBuildAttempts = cfg.authenticationBuildAttempts;
                event.secOcConfig.verificationBuildAttempts   = cfg.verificationBuildAttempts;
                event.secOcConfig.secOCState |= static_cast<uint8_t>(SecOCState::kInstanceSecOCSet);
            }
        }
    }

    /// @brief Reads the Service ID of this Instance.
    /// @retval Service ID.
    ara::com::someip::service_t getServiceID() const
    {
        return serviceId_;
    }

    /// @brief Reads the Instance ID of this Instance.
    /// @retval Instance ID.
    ara::com::someip::instance_id_t getInstanceID() const
    {
        return instanceId_;
    }

    /// @brief Returns true if the service definition is a Providing service.
    bool getIsProvided() const
    {
        return isProvided_;
    }

    /// @brief Returns the event definition list.
    ara::core::Vector<EventDefinition>& getEventDefinitions()
    {
        return eventDefinitions_;
    }

    /// @brief Returns the event definition list.
    const ara::core::Vector<EventDefinition>& getEventDefinitions() const
    {
        return eventDefinitions_;
    }

    /// @brief Returns the method definition list.
    ara::core::Vector<MethodDefinition>& getMethodDefinitions()
    {
        return methodDefinitions_;
    }

    /// @brief Returns the method definition list.
    const ara::core::Vector<MethodDefinition>& getMethodDefinitions() const
    {
        return methodDefinitions_;
    }

    /// @brief Returns the field definition list.
    ara::core::Vector<FieldDefinition>& getFieldDefinitions()
    {
        return fieldDefinitions_;
    }

    /// @brief Returns the field definition list.
    const ara::core::Vector<FieldDefinition>& getFieldDefinitions() const
    {
        return fieldDefinitions_;
    }

    /// @brief Reads the Major Version of this Instance.
    /// @retval Major Version.
    ara::com::someip::major_version_t getMajorVersion() const
    {
        return majorVer_;
    }

    /// @brief Reads the Minor Version of this Instance.
    /// @retval Minor Version.
    ara::com::someip::minor_version_t getMinorVersion() const
    {
        return minorVer_;
    }

private:
    ara::com::someip::service_t serviceId_;
    ara::com::someip::major_version_t majorVer_;
    ara::com::someip::minor_version_t minorVer_;
    ara::com::someip::instance_id_t instanceId_;
    bool isProvided_;
    ara::core::Vector<EventDefinition> eventDefinitions_{};
    ara::core::Vector<MethodDefinition> methodDefinitions_{};
    ara::core::Vector<FieldDefinition> fieldDefinitions_{};
};

} /* end namespace someip */
} /* end namespace com */

#endif /* SERVICE_DEFINITION_CONFIG_HPP */
