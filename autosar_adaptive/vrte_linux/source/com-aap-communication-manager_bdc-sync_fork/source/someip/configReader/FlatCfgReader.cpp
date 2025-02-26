/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "FlatCfgReader.hpp"

#include "ara/core/result.h"
#include "flatcfg/flatcfg.h"

using namespace ara::core;

namespace com
{
namespace someip
{
FlatCfgReader::FlatCfgReader()
    : logger_(ara::log::CreateLogger(std::string("GGCR"),
                                     std::string("Logging context for Com generic Gateway Config Reader")))
{
    logger_.LogDebug() << "ctor";
}

bool FlatCfgReader::prepareServiceInstances()
{
    flatcfg::FlatCfg comFlatCfg(flatbuffers::vrte::COM{});

    Result<Vector<String>> listSwClusters = comFlatCfg.getSwClusterList();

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

    String swClusterToLoad                     = listSwClusters.Value()[0UL];
    Result<std::shared_ptr<void>> configResult = comFlatCfg.load(swClusterToLoad);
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

void FlatCfgReader::collectConfig(const COMFlatBuffer::COMEcuCfg* comFb)
{
    std::map<std::string, ElementSecOcConfig> elementSecureComConfigs;
    collectCryptoKeySlotMapping(comFb->ComSecOcToCryptoKeySlotMappings(), elementSecureComConfigs);

    std::map<std::string, size_t> serviceToIndex;
    size_t serviceIndex = 0UL;

    if (comFb->SomeipServiceInstances())
    {
        for (auto serviceInstance : *comFb->SomeipServiceInstances())
        {
            auto deployment   = serviceInstance->serviceInterfaceDeployment();
            auto instanceId   = static_cast<ara::com::someip::instance_id_t>(serviceInstance->serviceInstanceId());
            auto serviceId    = static_cast<ara::com::someip::service_t>(deployment->serviceInterfaceId());
            auto isProvider   = static_cast<bool>(serviceInstance->isProvider());
            auto majorVersion = static_cast<ara::com::someip::major_version_t>(deployment->majorVersion());
            auto minorVersion = static_cast<ara::com::someip::minor_version_t>(deployment->minorVersion());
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
            serviceToIndex[serviceInstance->ruleContextKey()->c_str()] = serviceIndex;
            serviceIndex++;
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
        auto eventInterface       = event->event()->ruleContextKey();
        auto id                   = event->eventId();
        auto serializationSize    = event->serializationSize();
        auto isSignalBased        = event->signalBased();
        auto transportProtocol    = event->transportProtocol();
        auto maximumSegmentLength = event->maximumSegmentLength();

        EventDefinition eventDefinition{eventInterface->c_str(),
                                        static_cast<ara::com::someip::event_t>(id),
                                        static_cast<size_t>(serializationSize),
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
        auto name              = method->shortName();
        auto id                = method->methodId();
        auto serializationSize = method->serializationSize();
        auto isFireAndForget   = method->isFireAndForget();

        MethodDefinition methodDefinition{name->c_str(),
                                          static_cast<ara::com::someip::method_t>(id),
                                          static_cast<size_t>(serializationSize),
                                          isFireAndForget};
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
        auto name              = field->shortName();
        auto notifierId        = field->notifier_eventId();
        auto setterId          = field->set_methodId();
        auto getterId          = field->get_methodId();
        auto serializationSize = field->serializationSize();

        auto interfaceField     = field->field();
        uint8_t fieldCapability = 0U;

        if (interfaceField->hasGetter())
        {
            fieldCapability |= FieldDefinition::FieldCapability::Getter;
        }
        if (interfaceField->hasNotifier())
        {
            fieldCapability |= FieldDefinition::FieldCapability::Notifier;
        }
        if (interfaceField->hasSetter())
        {
            fieldCapability |= FieldDefinition::FieldCapability::Setter;
        }

        FieldDefinition fieldDefinition{name->c_str(),
                                        static_cast<ara::com::someip::event_t>(notifierId),
                                        static_cast<ara::com::someip::method_t>(getterId),
                                        static_cast<ara::com::someip::method_t>(setterId),
                                        fieldCapability,
                                        static_cast<size_t>(serializationSize)};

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
        auto elementSecOcConfigIt = elementSecureComConfigs.find(config->ruleContextKey()->c_str());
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

        auto elementSecOcConfig = elementSecOcConfigIt->second;
        auto freshnessValueId   = config->freshnessValueId();
        auto dataId             = config->dataId();
        auto eventId            = config->event()->eventId();

        elementSecOcConfig.dataID           = static_cast<uint16_t>(dataId);
        elementSecOcConfig.freshnessValueId = static_cast<uint16_t>(freshnessValueId);
        elementSecOcConfig.secOCState |= SecOCState::kElementSecOCSet;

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
        auto cryptoProvider = mapping->crypto_provider();
        auto keySlot        = mapping->key_slot();
        auto elementConfig  = mapping->serviceElementSecureComConfig();

        ElementSecOcConfig elementSecureComConfig;
        elementSecureComConfig.cryptoProvider = cryptoProvider->c_str();
        elementSecureComConfig.keySlot        = keySlot->c_str();
        elementSecureComConfig.secOCState |= SecOCState::kCryptoKeySlotSet;
        auto ruleContextKey = elementConfig->ruleContextKey();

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
                                   COMFlatBuffer::TransportLayerProtocolEnum_Tcp);
        collectSecOcSecureComProps(mapping->secureUdp(),
                                   mapping->serviceInstances(),
                                   serviceToIndex,
                                   COMFlatBuffer::TransportLayerProtocolEnum_Udp);
    }
}

void FlatCfgReader::collectSecOcSecureComProps(
    const COMFlatBuffer::SecOcSecureComProps* secureProps,
    const flatbuffers::Vector<flatbuffers::Offset<COMFlatBuffer::ServiceInstanceRef>>* services,
    const std::map<std::string, size_t>& serviceToIndex,
    COMFlatBuffer::TransportLayerProtocolEnum protocol)
{
    if (!secureProps || !services)
        return;

    InstanceSecOcConfig instanceConfig;
    instanceConfig.authAlgorithm               = secureProps->authAlgorithm()->c_str();
    instanceConfig.authInfoTxLength            = static_cast<uint16_t>(secureProps->authInfoTxLength());
    instanceConfig.freshnessValueLength        = static_cast<uint16_t>(secureProps->freshnessValueLength());
    instanceConfig.freshnessValueTxLength      = static_cast<uint16_t>(secureProps->freshnessValueTxLength());
    instanceConfig.authenticationBuildAttempts = static_cast<uint16_t>(secureProps->authenticationBuildAttempts());
    instanceConfig.verificationBuildAttempts   = static_cast<uint16_t>(secureProps->authenticationRetries());

    for (auto serviceInstance : *services)
    {
        auto serviceIndex = serviceToIndex.find(serviceInstance->serviceInstance()->ruleContextKey()->c_str());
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
        std::string serviceContextKey = iSignalMapping->serviceInstance()->ruleContextKey()->c_str();

        auto serviceIndex = serviceToIndex.find(serviceContextKey);
        if (serviceIndex == serviceToIndex.end())
        {
            logger_.LogError() << "Service index not found!";
            continue;
        }

        auto& events = serviceDefinitions_.at(serviceIndex->second).getEventDefinitions();

        for (auto signalBasedMapping : *iSignalMapping->signalBasedMappings())
        {
            std::string iSignalTriggeringContexKey = signalBasedMapping->iSignalTriggering()->ruleContextKey()->c_str();
            std::string eventRuleContextKey        = signalBasedMapping->event()->ruleContextKey()->c_str();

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
        auto authInfoTxLength            = securedIPdu->authInfoTxLength();
        auto freshnessValueLength        = securedIPdu->freshnessValueLength();
        auto freshnessValueTxLength      = securedIPdu->freshnessValueTxLength();
        auto dataId                      = securedIPdu->dataId();
        auto freshnessValueId            = securedIPdu->freshnessValueId();
        auto authenticationBuildAttempts = securedIPdu->authenticationBuildAttempts();
        auto authenticationRetries       = securedIPdu->authenticationRetries();

        auto iSignalTriggeringRefs = securedIPdu->payload()->iSignalTriggeringsRefs();
        for (auto iSignalTriggeringRef : *iSignalTriggeringRefs)
        {
            auto triggeringContextKey = iSignalTriggeringRef->iSignalTriggering()->ruleContextKey();
            auto eventList            = triggeringToEvents.find(triggeringContextKey->c_str());
            if (eventList == triggeringToEvents.end())
            {
                logger_.LogError() << "Service definition for ISignalTriggering not found!";
                continue;
            }
            for (auto& event : eventList->second)
            {
                event->secOcConfig.dataID                      = static_cast<uint16_t>(dataId);
                event->secOcConfig.freshnessValueId            = static_cast<uint16_t>(freshnessValueId);
                event->secOcConfig.authInfoTxLength            = static_cast<uint16_t>(authInfoTxLength);
                event->secOcConfig.freshnessValueLength        = static_cast<uint16_t>(freshnessValueLength);
                event->secOcConfig.freshnessValueTxLength      = static_cast<uint16_t>(freshnessValueTxLength);
                event->secOcConfig.authenticationBuildAttempts = static_cast<uint16_t>(authenticationBuildAttempts);
                event->secOcConfig.verificationBuildAttempts   = static_cast<uint16_t>(authenticationRetries);
                event->secOcConfig.secOCState |= SecOCState::kS2SSecOCSet;
            }
        }
    }
}

} // namespace someip
} // namespace com
