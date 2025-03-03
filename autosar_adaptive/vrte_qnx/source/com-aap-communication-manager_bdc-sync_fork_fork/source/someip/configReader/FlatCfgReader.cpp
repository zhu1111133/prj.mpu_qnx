//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2022-2024, Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "FlatCfgReader.hpp"

#include "ara/core/result.h"
#include "flatcfg/flatcfg.h"

namespace com
{
namespace someip
{
using namespace ara::core;

FlatCfgReader::FlatCfgReader()
    : logger_(ara::log::CreateLogger(StringView(std::string("GGCR")),
                                     StringView(std::string("Logging context for Com generic Gateway Config Reader"))))
{
    logger_.LogDebug() << "ctor";
}

bool FlatCfgReader::prepareServiceInstances()
{
    flatcfg::FlatCfg comFlatCfg(flatbuffers::vrte::COM{});

    Result<Vector<String>> listSwClusters{comFlatCfg.getSwClusterList()};

    if (!listSwClusters)
    {
        logger_.LogError() << "Could not get cluster list!";
        return false;
    }

    if (listSwClusters.Value().empty())
    {
        logger_.LogError() << "Cluster list is empty!";
        return false;
    }

    String swClusterToLoad{listSwClusters.Value()[0UL]};
    Result<std::shared_ptr<void>> configResult{comFlatCfg.load(swClusterToLoad)};
    if (!configResult)
    {
        logger_.LogError() << "Error loading cluster!";
        return false;
    }

    // Convert the loaded data to a usable flatbuffers-structure
    const COMFlatBuffer::COMEcuCfg* comFb = COMFlatBuffer::GetCOMEcuCfg(configResult.Value().get());
    collectConfig(comFb);
    return true;
}

std::vector<ServiceDefinition>& FlatCfgReader::getServiceInstances()
{
    return serviceDefinitions_;
}

// clang-format off
// coverity[autosar_cpp14_a8_4_10_violation] comFb can not be null here, converting to reference implies refactoring the configuration collection, all values used from within comFb are checked for nullptr in the functions that are called on these values
void FlatCfgReader::collectConfig(const COMFlatBuffer::COMEcuCfg* comFb)
// clang-format on
{
    std::map<std::string, ElementSecOcConfig> elementSecureComConfigs;
    collectCryptoKeySlotMapping(comFb->ComSecOcToCryptoKeySlotMappings(), elementSecureComConfigs);

    std::map<std::string, size_t> serviceToIndex;

    if (comFb->SomeipServiceInstances() != nullptr)
    {
        size_t serviceIndex{0UL};
        for (auto serviceInstance : *comFb->SomeipServiceInstances())
        {
            auto deployment{serviceInstance->serviceInterfaceDeployment()};
            auto ruleContextKey{serviceInstance->ruleContextKey()};
            if ((deployment == nullptr) || (ruleContextKey == nullptr))
            {
                continue;
            }

            // rational for the rulecheckers below: looking at the SOME/IP header, data is grouped by its
            // representation: 32 bits (service and instance ID), 8 bits (interface version: major or minor)

            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because both source and destination types are uint32_t.
            ara::com::someip::instance_id_t instanceId{static_cast<ara::com::someip::instance_id_t>(serviceInstance->serviceInstanceId())};
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because both source and destination types are uint32_t.
            ara::com::someip::service_t serviceId{static_cast<ara::com::someip::service_t>(deployment->serviceInterfaceId())};
            // clang-format on
            bool isProvider{static_cast<bool>(serviceInstance->isProvider())};
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because both source and destination types are uint8_t.
            ara::com::someip::major_version_t majorVersion{static_cast<ara::com::someip::major_version_t>(deployment->majorVersion())};
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because both source and destination types are uint8_t.
            ara::com::someip::minor_version_t minorVersion{static_cast<ara::com::someip::minor_version_t>(deployment->minorVersion())};
            // clang-format on
            if (!isProvider)
            {
                minorVersion = static_cast<ara::com::someip::minor_version_t>(serviceInstance->requiredMinorVersion());
            }

            ServiceDefinition serviceDefinition(serviceId, majorVersion, minorVersion, instanceId, isProvider);
            collectEvents(deployment->eventDeployments(), serviceDefinition);
            collectMethods(deployment->methodDeployments(), serviceDefinition);
            collectFields(deployment->fieldDeployments(), serviceDefinition);
            collectSecOCElementConfig(serviceInstance->elementSecOcConfigs(),
                                      serviceDefinition,
                                      elementSecureComConfigs);

            serviceDefinitions_.emplace_back(std::move(serviceDefinition));
            serviceToIndex[ruleContextKey->c_str()] = serviceIndex;
            // clang-format off
            // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t.
            serviceIndex++;
            // clang-format on
        }
    }

    collectSecOCInstanceConfig(comFb->SomeipServiceInstanceToMachineMappings(), serviceToIndex);

    // S2S SecOC
    std::map<std::string, std::vector<EventDefinition*>> triggeringToEvents;
    collectISignalMappings(comFb->ServiceInstanceToSignalMappings(), triggeringToEvents, serviceToIndex);
    collectSecuredIPdus(comFb->SecuredIPdus(), triggeringToEvents);
}

void FlatCfgReader::collectEvents(
    const flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SomeipEventDeployment>>* events,
    ServiceDefinition& serviceDefinition)
{
    if (!events)
        return;

    auto& eventList = serviceDefinition.getEventDefinitions();

    for (auto event : *events)
    {
        auto eventDeploy{event->event()};
        if (eventDeploy == nullptr)
        {
            continue;
        }
        auto eventInterface{eventDeploy->ruleContextKey()};
        if (eventInterface == nullptr)
        {
            continue;
        }
        auto id{event->eventId()};
        auto serializationSize{event->serializationSize()};
        auto publisherSlots{event->publisherSlots()};
        auto subscriberSlots{event->subscriberSlots()};
        auto isSignalBased{event->signalBased()};
        auto transportProtocol{event->transportProtocol()};
        auto maximumSegmentLength{event->maximumSegmentLength()};

        EventDefinition eventDefinition{eventInterface->c_str(),
                                        // clang-format off
                                        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t
                                        static_cast<ara::com::someip::event_t>(id),
                                        // clang-format on
                                        static_cast<size_t>(serializationSize),
                                        static_cast<size_t>(publisherSlots),
                                        static_cast<size_t>(subscriberSlots),
                                        isSignalBased,
                                        transportProtocol,
                                        maximumSegmentLength,
                                        ElementSecOcConfig{}};
        eventList.emplace_back(std::move(eventDefinition));
    }
}
void FlatCfgReader::collectMethods(
    const flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SomeipMethodDeployment>>* methods,
    ServiceDefinition& serviceDefinition)
{
    if (!methods)
        return;

    auto& methodList = serviceDefinition.getMethodDefinitions();

    for (auto method : *methods)
    {
        auto name{method->shortName()};
        if (name == nullptr)
        {
            continue;
        }
        auto id{method->methodId()};
        auto requestSerializationSize{method->requestSerializationSize()};
        auto responseSerializationSize{method->responseSerializationSize()};
        auto isFireAndForget{method->isFireAndForget()};
        auto maxSlots{method->maxSlots()};

        MethodDefinition methodDefinition{name->c_str(),
                                          // clang-format off
                                          // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of size_t. 
                                          static_cast<ara::com::someip::method_t>(id),
                                          // clang-format on
                                          static_cast<size_t>(requestSerializationSize),
                                          static_cast<size_t>(responseSerializationSize),
                                          isFireAndForget,
                                          static_cast<size_t>(maxSlots)};
        methodList.emplace_back(std::move(methodDefinition));
    }
}

void FlatCfgReader::collectFields(
    const flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SomeipFieldDeployment>>* fields,
    ServiceDefinition& serviceDefinition)
{
    if (!fields)
        return;

    auto& fieldList = serviceDefinition.getFieldDefinitions();

    for (auto field : *fields)
    {
        auto name{field->shortName()};
        auto notifierId{field->notifier_eventId()};
        auto setterId{field->set_methodId()};
        auto getterId{field->get_methodId()};
        auto serializationSize{field->serializationSize()};
        auto publisherSlots{field->publisherSlots()};
        auto subscriberSlots{field->subscriberSlots()};
        auto maxSlots{field->maxSlots()};

        auto interfaceField{field->field()};
        if ((interfaceField == nullptr) || (name == nullptr))
        {
            continue;
        }
        uint8_t fieldCapability{0U};

        if (interfaceField->hasGetter())
        {
            fieldCapability |= static_cast<uint8_t>(FieldDefinition::FieldCapability::Getter);
        }
        if (interfaceField->hasNotifier())
        {
            fieldCapability |= static_cast<uint8_t>(FieldDefinition::FieldCapability::Notifier);
        }
        if (interfaceField->hasSetter())
        {
            fieldCapability |= static_cast<uint8_t>(FieldDefinition::FieldCapability::Setter);
        }
        // rational for the rulecheckers below: in the SOME/IP header, the events and the method IDs are represented on
        // 32 bits, so if there is a data loss, it is intended to be capped to the max value of uint32_t.
        FieldDefinition fieldDefinition{name->c_str(),
                                        // clang-format off
                                        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t
                                        static_cast<ara::com::someip::event_t>(notifierId),
                                        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t
                                        static_cast<ara::com::someip::method_t>(getterId),
                                        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint32_t
                                        static_cast<ara::com::someip::method_t>(setterId),
                                        // clang-format on
                                        fieldCapability,
                                        static_cast<size_t>(serializationSize),
                                        static_cast<size_t>(publisherSlots),
                                        static_cast<size_t>(subscriberSlots),
                                        static_cast<size_t>(maxSlots)};

        fieldList.emplace_back(std::move(fieldDefinition));
    }
}

void FlatCfgReader::collectSecOCElementConfig(
    const flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ServiceInterfaceElementSecureComConfig>>*
        elementSecureComConfig,
    ServiceDefinition& serviceDefinition,
    const std::map<std::string, ElementSecOcConfig>& elementSecureComConfigs)
{
    if (!elementSecureComConfig)
        return;

    for (auto config : *elementSecureComConfig)
    {
        auto ruleContextKey{config->ruleContextKey()};
        if (ruleContextKey == nullptr)
        {
            logger_.LogError() << "ServiceInterfaceElementSecureComConfig has no valid ruleContextKey.";
            continue;
        }
        auto elementSecOcConfigIt{elementSecureComConfigs.find(ruleContextKey->c_str())};
        if (elementSecOcConfigIt == elementSecureComConfigs.end())
        {
            logger_.LogError() << "SecOCElementConfig does not have a ComSecOcToCryptoKeySlotMapping!";
            continue;
        }
        if (!config->event())
        {
            logger_.LogError() << "SecOC is only supported for events!";
            continue;
        }

        auto elementSecOcConfig{elementSecOcConfigIt->second};
        auto freshnessValueId{config->freshnessValueId()};
        auto dataId{config->dataId()};
        auto eventId{config->event()->eventId()};

        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t.
        elementSecOcConfig.dataID           = static_cast<uint16_t>(dataId);
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t.
        elementSecOcConfig.freshnessValueId = static_cast<uint16_t>(freshnessValueId);
        // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t.
        elementSecOcConfig.secOCState |= static_cast<uint8_t>(SecOCState::kElementSecOCSet);
        // clang-format on

        for (auto& event : serviceDefinition.getEventDefinitions())
        {
            if (event.eventId == eventId)
            {
                event.secOcConfig = elementSecOcConfig;
                break;
            }
        }
    }
}

void FlatCfgReader::collectCryptoKeySlotMapping(
    const flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ComSecOcToCryptoKeySlotMapping>>* cryptoKeySlotMapping,
    std::map<std::string, ElementSecOcConfig>& elementSecureComConfigs)
{
    if (!cryptoKeySlotMapping)
        return;

    for (auto mapping : *cryptoKeySlotMapping)
    {
        auto elementConfig{mapping->serviceElementSecureComConfig()};
        auto mappingContextKey{mapping->ruleContextKey()};
        if ((elementConfig == nullptr) || (mappingContextKey == nullptr) || (mappingContextKey->size() == 0UL))
        {
            logger_.LogError() << "ServiceInterfaceElementSecureComConfig has no valid serviceElementSecureComConfig, "
                                  "or ComSecOcToCryptoKeySlotMapping has no valid ruleContextKey.";
            continue;
        }

        auto secSpecifier{mappingContextKey->c_str()};

        // rational for the coverity comment below: the solution of getting rid of the warning
        // would stand for using STL iterators and operations. But they lead to poor performance
        // comparing to the current use case.

        // skip the first '/'

        // clang-format off
        // coverity[autosar_cpp14_m5_0_15_violation] Pointer arithmetic is the most efficient approach in this case for getting rid of the first character.
        secSpecifier++;
        // clang-format on
          
        ElementSecOcConfig elementSecureComConfig;
        elementSecureComConfig.keySlotSpecifier = ara::core::InstanceSpecifier{ara::core::StringView{secSpecifier}};
        elementSecureComConfig.secOCState |= static_cast<uint8_t>(SecOCState::kCryptoKeySlotSet);
        auto ruleContextKey{elementConfig->ruleContextKey()};

        if (ruleContextKey == nullptr)
        {
            logger_.LogError() << "ServiceInterfaceElementSecureComConfig has no valid ruleContextKey.";
            continue;
        }
        if (elementSecureComConfigs.find(ruleContextKey->c_str()) != elementSecureComConfigs.end())
        {
            logger_.LogError() << "ElementSecureComConfig already has a crypto key slot mapping!";
            continue;
        }

        elementSecureComConfigs[ruleContextKey->c_str()] = elementSecureComConfig;
    }
}

void FlatCfgReader::collectSecOCInstanceConfig(
    const flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SomeipServiceInstanceToMachineMapping>>*
        instanceMappings,
    const std::map<std::string, size_t>& serviceToIndex)
{
    if (!instanceMappings)
        return;

    for (auto mapping : *instanceMappings)
    {
        collectSecOcSecureComProps(mapping->secureTcp(),
                                   mapping->serviceInstances(),
                                   serviceToIndex,
                                   COMFlatBuffer::TransportLayerProtocolEnum::Tcp);
        collectSecOcSecureComProps(mapping->secureUdp(),
                                   mapping->serviceInstances(),
                                   serviceToIndex,
                                   COMFlatBuffer::TransportLayerProtocolEnum::Udp);
    }
}
// clang-format off
// RULECHECKER_comment(2, 4, check_max_parameters, "Procedure FlatCfgReader() of the collectSecOcSecureComProps class exceeds the maximum number of allowed parameters intentionally to accommodate specific AUTOSAR requirements.", true)
// clang-format on
void FlatCfgReader::collectSecOcSecureComProps( const COMFlatBuffer::SecOcSecureComProps* secureProps,
                                                const flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ServiceInstanceRef>>* services,
                                                const std::map<std::string, size_t>& serviceToIndex,
                                                COMFlatBuffer::TransportLayerProtocolEnum protocol)
{
    if (!secureProps || !services)
        return;

    InstanceSecOcConfig instanceConfig;
    // clang-format off
    // coverity[cert_str51_cpp_violation] The Adaptive Studio will check for valid configuration so deployment cannot be nullptr in the code.
    instanceConfig.authAlgorithm               = secureProps->authAlgorithm()->c_str();
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t. 
    instanceConfig.authInfoTxLength            = static_cast<uint16_t>(secureProps->authInfoTxLength());
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t. 
    instanceConfig.freshnessValueLength        = static_cast<uint16_t>(secureProps->freshnessValueLength());
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t. 
    instanceConfig.freshnessValueTxLength      = static_cast<uint16_t>(secureProps->freshnessValueTxLength());
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t. 
    instanceConfig.authenticationBuildAttempts = static_cast<uint16_t>(secureProps->authenticationBuildAttempts());
    // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t. 
    instanceConfig.verificationBuildAttempts   = static_cast<uint16_t>(secureProps->authenticationRetries());
    // clang-format on
    for (auto serviceInstance : *services)
    {
        auto instance{serviceInstance->serviceInstance()};
        if (instance == nullptr)
        {
            logger_.LogError() << "ServiceInstanceRef has no valid serviceInstance.";
            continue;
        }
        auto ruleContextKey{instance->ruleContextKey()};
        if (ruleContextKey == nullptr)
        {
            logger_.LogError() << "SomeipServiceInstance has no valid ruleContextKey.";
            continue;
        }
        auto serviceIndex{serviceToIndex.find(ruleContextKey->c_str())};
        if (serviceIndex == serviceToIndex.end())
        {
            logger_.LogError() << "Service index not found!";
            continue;
        }
        serviceDefinitions_.at(serviceIndex->second).setInstanceSecOcCfgParameters(instanceConfig, protocol);
    }
}

void FlatCfgReader::collectISignalMappings(
    const flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ServiceInstanceToSignalMapping>>* iSignalMappings,
    std::map<std::string, std::vector<EventDefinition*>>& triggeringToEvents,
    const std::map<std::string, size_t>& serviceToIndex)
{
    if (!iSignalMappings)
        return;

    for (auto iSignalMapping : *iSignalMappings)
    {
        auto serviceInstance{iSignalMapping->serviceInstance()};
        if (serviceInstance == nullptr)
        {
            logger_.LogError() << "ServiceInstanceToSignalMapping has no valid serviceInstance.";
            continue;
        }
        auto ruleContextKey{serviceInstance->ruleContextKey()};
        if (ruleContextKey == nullptr)
        {
            logger_.LogError() << "SomeipServiceInstance has no valid ruleContextKey.";
            continue;
        }
        std::string serviceContextKey{ruleContextKey->c_str()};
        auto serviceIndex{serviceToIndex.find(serviceContextKey)};
        if (serviceIndex == serviceToIndex.end())
        {
            logger_.LogError() << "Service index not found!";
            continue;
        }

        auto& events = serviceDefinitions_.at(serviceIndex->second).getEventDefinitions();

        for (auto signalBasedMapping : *iSignalMapping->signalBasedMappings())
        {
            auto iSignalTriggering{signalBasedMapping->iSignalTriggering()};
            auto mappingEvent{signalBasedMapping->event()};
            if ((iSignalTriggering == nullptr) || (mappingEvent == nullptr))
            {
                logger_.LogError()
                    << "SignalBasedEventElementToISignalTriggeringMapping has no valid iSignalTriggering, or "
                       "SignalBasedEventElementToISignalTriggeringMapping has no valid event.";
                continue;
            }
            auto triggeringContextKey{iSignalTriggering->ruleContextKey()};
            auto eventContextKey{mappingEvent->ruleContextKey()};
            if ((triggeringContextKey == nullptr) || (eventContextKey == nullptr))
            {
                logger_.LogError() << "iSignalTriggering has no valid ruleContextKey, or ServiceInterfaceEvent has no "
                                      "valid ruleContextKey.";
                continue;
            }
            std::string iSignalTriggeringContexKey{triggeringContextKey->c_str()};
            std::string eventRuleContextKey{eventContextKey->c_str()};

            for (auto& event : events)
            {
                if (event.eventInterface == eventRuleContextKey)
                {
                    triggeringToEvents[iSignalTriggeringContexKey].push_back(&event);
                    break;
                }
            }
        }
    }
}

void FlatCfgReader::collectSecuredIPdus(
    const flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::SecuredIPdu>>* securedIPdus,
    const std::map<std::string, std::vector<EventDefinition*>>& triggeringToEvents)
{
    if (!securedIPdus)
        return;

    for (auto securedIPdu : *securedIPdus)
    {
        auto authInfoTxLength{securedIPdu->authInfoTxLength()};
        auto freshnessValueLength{securedIPdu->freshnessValueLength()};
        auto freshnessValueTxLength{securedIPdu->freshnessValueTxLength()};
        auto dataId{securedIPdu->dataId()};
        auto freshnessValueId{securedIPdu->freshnessValueId()};
        auto authenticationBuildAttempts{securedIPdu->authenticationBuildAttempts()};
        auto authenticationRetries{securedIPdu->authenticationRetries()};

        auto payload{securedIPdu->payload()};
        if (payload == nullptr)
        {
            logger_.LogError() << "SecuredIPdu has no valid payload.";
            continue;
        }
        auto iSignalTriggeringRefs{payload->iSignalTriggeringsRefs()};
        for (auto iSignalTriggeringRef : *iSignalTriggeringRefs)
        {
            auto iSignalTriggering{iSignalTriggeringRef->iSignalTriggering()};
            if (iSignalTriggering == nullptr)
            {
                logger_.LogError() << "ISignalTriggeringRef has no valid iSignalTriggering.";
                continue;
            }
            auto triggeringContextKey{iSignalTriggering->ruleContextKey()};
            if (triggeringContextKey == nullptr)
            {
                logger_.LogError() << "ISignalTriggering has no valid ruleContextKey.";
                continue;
            }
            auto eventList{triggeringToEvents.find(triggeringContextKey->c_str())};
            if (eventList == triggeringToEvents.end())
            {
                logger_.LogError() << "Service definition for ISignalTriggering not found!";
                continue;
            }
            for (auto& event : eventList->second)
            {
                // clang-format off
                // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t
                event->secOcConfig.dataID                      = static_cast<uint16_t>(dataId);
                // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t
                event->secOcConfig.freshnessValueId            = static_cast<uint16_t>(freshnessValueId);
                // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t
                event->secOcConfig.authInfoTxLength            = static_cast<uint16_t>(authInfoTxLength);
                // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t
                event->secOcConfig.freshnessValueLength        = static_cast<uint16_t>(freshnessValueLength);
                // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t
                event->secOcConfig.freshnessValueTxLength      = static_cast<uint16_t>(freshnessValueTxLength);
                // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t
                event->secOcConfig.authenticationBuildAttempts = static_cast<uint16_t>(authenticationBuildAttempts);
                // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t
                event->secOcConfig.verificationBuildAttempts   = static_cast<uint16_t>(authenticationRetries);
                // coverity[autosar_cpp14_a4_7_1_violation] This calculation should not cause wrap around because there is no case the arg is over the max of uint16_t
                event->secOcConfig.secOCState |= static_cast<uint8_t>(SecOCState::kS2SSecOCSet);
                // clang-format on
            }
        }
    }
}

} // namespace someip
} // namespace com
