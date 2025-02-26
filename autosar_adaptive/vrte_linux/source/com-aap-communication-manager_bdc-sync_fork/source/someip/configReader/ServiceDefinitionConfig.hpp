/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef SERVICE_DEFINITION_CONFIG_HPP
#define SERVICE_DEFINITION_CONFIG_HPP
#include "COMFlatBuffer/com_flatcfg_generated.h"
#include "ConfigSecOcTypes.hpp"
#include "ara/core/map.h"
#include "ara/core/result.h"
#include "ara/core/set.h"
#include "ara/core/vector.h"
#include "com-someip/primitive_types.h"

#include <cstdlib>
#include <string.h>
#include <vector>

/// @brief Struct for the Event Definition.
/// @param eventInterface The event interface rule context key.
/// @param eventId Event ID.
/// @param serializationSize Serialization size of the Event.
/// @param isSignalBased True if Event Definition is SignalBased.
/// @param transportProtocol The transport protocol of the event.
/// @param maximumSegmentLength The length in bytes of the SomeIP segment.
/// @param secOcConfig SecOC configuration.
struct EventDefinition
{
    std::string eventInterface;
    ara::com::someip::event_t eventId;
    size_t serializationSize;
    bool isSignalBased;
    COMFlatBuffer::TransportLayerProtocolEnum transportProtocol;
    uint32_t maximumSegmentLength;
    com::someip::ElementSecOcConfig secOcConfig;

    /** @brief Equal operator. */
    bool operator==(const EventDefinition& other) const
    {
        return (other.eventInterface == eventInterface) && (other.eventId == eventId)
               && (other.serializationSize == serializationSize) && (other.isSignalBased == isSignalBased)
               && (other.transportProtocol == transportProtocol) && (other.secOcConfig == secOcConfig)
               && (other.maximumSegmentLength == maximumSegmentLength);
    }
};

/// @brief Struct for the Method Definition.
/// @param methodName Name of the Method.
/// @param methodId Method ID.
/// @param serializationSize Serialization size of the Method.
/// @param isFireAndForget True if method is fire and forget.
struct MethodDefinition
{
    std::string methodName;
    ara::com::someip::method_t methodId;
    size_t serializationSize;
    bool isFireAndForget;

    /** @brief Equal operator. */
    bool operator==(const MethodDefinition& other) const
    {
        return (other.methodName == methodName) && (other.methodId == methodId)
               && (other.serializationSize == serializationSize) && (other.isFireAndForget == isFireAndForget);
    }
};

/// @brief Struct for the Field Definition.
/// @param fieldName Name of the Field.
/// @param fieldNotifierId Field Notifier ID.
/// @param fieldGetterId Field Getter ID.
/// @param fieldSetterId Field Setter ID.
/// @param fieldHasNotifierGetterSetter Value used to check if a Field has Notifier, Setter or Getter.
/// @param serializationSize Serialization size of the Field.
struct FieldDefinition
{
    enum FieldCapability : uint8_t
    {
        Notifier = 1U,
        Getter   = 1U << 1U,
        Setter   = 1U << 2U
    };

    std::string fieldName;
    ara::com::someip::event_t fieldNotifierId;
    ara::com::someip::method_t fieldGetterId;
    ara::com::someip::method_t fieldSetterId;
    uint8_t fieldHasNotifierGetterSetter;
    size_t serializationSize;

    /** @brief returns true if this Field Definition has Notifier. */
    bool hasNotifier() const
    {
        return (fieldHasNotifierGetterSetter & FieldCapability::Notifier) > 0;
    }

    /** @brief returns true if this Field Definition has Getter. */
    bool hasGetter() const
    {
        return (fieldHasNotifierGetterSetter & FieldCapability::Getter) > 0;
    }

    /** @brief returns true if this Field Definition has Setter. */
    bool hasSetter() const
    {
        return (fieldHasNotifierGetterSetter & FieldCapability::Setter) > 0;
    }

    /** @brief Equal operator. */
    bool operator==(const FieldDefinition& other) const
    {
        return (other.fieldName == fieldName) && (other.fieldNotifierId == fieldNotifierId)
               && (other.fieldGetterId == fieldGetterId) && (other.fieldSetterId == fieldSetterId)
               && (other.fieldHasNotifierGetterSetter == fieldHasNotifierGetterSetter)
               && (other.serializationSize == serializationSize);
    }
};

namespace com
{
namespace someip
{
/// @brief Class to hold configuration data.
///
/// The content of this class is the configuration of the SomeIP services.
class ServiceDefinition
{
public:
    const static uint16_t ANY_SERVICE_INSTANCE_ID = 0xFFFFU;
    /// @brief Constructor.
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
            if (event.secOcConfig.secOCState > 0U && event.transportProtocol == protocol)
            {
                event.secOcConfig.authAlgorithm               = cfg.authAlgorithm;
                event.secOcConfig.authInfoTxLength            = cfg.authInfoTxLength;
                event.secOcConfig.freshnessValueLength        = cfg.freshnessValueLength;
                event.secOcConfig.freshnessValueTxLength      = cfg.freshnessValueTxLength;
                event.secOcConfig.authenticationBuildAttempts = cfg.authenticationBuildAttempts;
                event.secOcConfig.verificationBuildAttempts   = cfg.verificationBuildAttempts;
                event.secOcConfig.secOCState |= SecOCState::kInstanceSecOCSet;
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
    ara::core::Vector<EventDefinition> eventDefinitions_;
    ara::core::Vector<MethodDefinition> methodDefinitions_;
    ara::core::Vector<FieldDefinition> fieldDefinitions_;
};

} /* end namespace someip */
} /* end namespace com */

#endif /* SERVICE_DEFINITION_CONFIG_HPP */
