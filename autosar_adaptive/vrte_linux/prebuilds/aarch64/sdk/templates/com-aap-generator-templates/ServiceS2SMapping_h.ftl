<#include "HelperMacros.ftl" ignore_missing=true>

<#function getDataIdModeEnum value>
    <#switch value>
        <#case "ALL-16-BIT">
        <#return "::com::e2e::DataIdMode::ALL_16_BIT">
        <#case "ALTERNATING-8-BIT">
        <#return "::com::e2e::DataIdMode::ALTERNATING_8_BIT">
        <#case "LOWER-8-BIT">
        <#return "::com::e2e::DataIdMode::LOWER_8_BIT">
        <#case "LOWER-12-BIT">
        <#return "::com::e2e::DataIdMode::LOWER_12_BIT">
        <#default>
        <#return "::com::e2e::DataIdMode::INVALID">
    </#switch>
</#function>

<#function getDataPolicyEnum value>
    <#switch value>
        <#case "LEGACY">
        <#return "::com::s2s::DataTypePolicyEnum::legacy">
        <#case "NETWORK-REPRESENTATION-FROM-COM-SPEC">
        <#return "::com::s2s::DataTypePolicyEnum::networkRepresentationFromComSpec">
        <#case "OVERRIDE">
        <#return "::com::s2s::DataTypePolicyEnum::override">
        <#case "TRANSFORMING-I-SIGNAL">
        <#return "::com::s2s::DataTypePolicyEnum::transformingISignal">
        <#default>
        <#return "#error Invalid DataPolicy Enum!">
    </#switch>
</#function>

<#function getByteOrderEnum value>
    <#switch value>
        <#case "MOST-SIGNIFICANT-BYTE-FIRST">
        <#return "::com::s2s::ByteOrderEnum::mostSignificantByteFirst">
        <#case "MOST-SIGNIFICANT-BYTE-LAST">
        <#return "::com::s2s::ByteOrderEnum::mostSignificantByteLast">
        <#case "OPAQUE">
        <#return "::com::s2s::ByteOrderEnum::opaque">
        <#default>
        <#return "#error Invalid ByteOrder Enum!">
    </#switch>
</#function>

<#function getISignalTypeEnum value>
    <#switch value>
        <#case "ARRAY">
        <#return "::com::s2s::ISignalTypeEnum::array">
        <#case "PRIMITIVE">
        <#return "::com::s2s::ISignalTypeEnum::primitive">
        <#default>
        <#return "#error Invalid ISignalType Enum!">
    </#switch>
</#function>

<#-- Generated COM c++ mappings based on ftl mappings -->

<#assign namespaces><#list namespaceList as namespace>${namespace.symbol?upper_case}_</#list></#assign>
#ifndef ${namespaces}${name?upper_case}_S2S_MAPPING_HPP_INCLUDED
#define ${namespaces}${name?upper_case}_S2S_MAPPING_HPP_INCLUDED


#include "ara/com/types.h"
#include "e2e/E2EFactory.hpp"
#include "e2e/E2EProfiles.hpp"
#include "s2s/s2s_e2e_factory.hpp"
#include "s2s/s2s_types.hpp"
#include "s2s/s2s_validation.hpp"

<#list namespaceList as namespace>
namespace ${namespace.symbol?lower_case} {
</#list>

<#if serviceId != "0x0">
    <@generateS2SMappings />
    <@generateCPPMappings />
</#if>

<#macro generateCPPMappings>
static const std::map<std::tuple<uint32_t, uint32_t, uint32_t>, std::vector<std::string>> serviceInstanceToSignalMapping_${name} = {
    <#list s2s_eventMappings as entry>
        {std::make_tuple(${serviceId}, ${entry.instance_id}, ${entry.event_id}), {
        <#list entry.i_signal_names as event_signals>
            "${event_signals.name}",
        </#list>
        }},
    </#list>
};

static const std::map<std::string, ::com::s2s::ISignal> iSignals_${name} = {
    <#list s2s_signalList as entry> 
    {"${entry.name}", ::com::s2s::ISignal{ ${getDataPolicyEnum(entry.data_type_policy)}, ${entry.length}, ${getISignalTypeEnum(entry.i_signal_type)}}},
    </#list> 
};

static const std::map<std::string, ::com::s2s::ISignalGroup> iSignalGroups_${name} = {
    <#list s2s_signalGroupList as entry>
    {"${entry.name}", ::com::s2s::ISignalGroup{ {
        <#list entry.i_signal_names as signal>
        "${signal.name}",
        </#list>
    }}, },
    </#list>
};

static const std::vector<::com::s2s::IPdu> iSignalIPdus_${name} = {
    <#list s2s_PDUMappings as entry>
        <#assign signal_num = 0>
        <#list entry.i_signal_group_to_pdu_mappings as pdu_signal_groups>
            <#assign signal_num += pdu_signal_groups.signal_num_for_e2e_header>
        </#list>
    ::com::s2s::IPdu{"${entry.name}", ${entry.length}, ${entry.unused_bit_pattern}, ${signal_num},
    {
        <#list entry.i_signal_to_pdu_mappings as pdu_signals>
        { "${pdu_signals.name}",
          ::com::s2s::ISignalToIPduMapping{ ${getByteOrderEnum(pdu_signals.packing_byte_order)}, ${pdu_signals.start_position} } },
        </#list>
    },
    {
        <#list entry.i_signal_group_to_pdu_mappings as pdu_signal_groups>
            <#assign startPosition = 0>
            <#assign length = 0>
            <#list entry.i_signal_group_start_position as startPos>
                <#if startPos.name == pdu_signal_groups.name>
                    <#assign startPosition = startPos.startPosition>
                </#if>
            </#list>
            <#list pdu_signal_groups.comBasedTransformation as comBased>
                <#assign length = comBased.bufferSize> 
            </#list>
        ::com::s2s::S2SE2EConfig
        {
            "${pdu_signal_groups.name}", ${startPosition}, ${length},
            ::com::s2s::EndToEndTransformationDescription
            {
              <#list pdu_signal_groups.e2eTransformation as e2e_trans>
                ${e2e_trans.clearFromValidToInvalid}, // clearFromValidToInvalid
                ${e2e_trans.counterOffset}, // counterOffset
                ${e2e_trans.crcOffset}, // crcOffset
                ${getDataIdModeEnum(e2e_trans.dataIdMode)}, // dataIdMode
                ${e2e_trans.dataIdNibbleOffset}, // dataIdNibbleOffset
                ${e2e_trans.maxDeltaCounter}, // maxDeltaCounter
                ${e2e_trans.maxErrorStateInit}, // maxErrorStateInit
                ${e2e_trans.maxErrorStateInvalid}, // maxErrorStateInvalid
                ${e2e_trans.maxErrorStateValid}, // maxErrorStateValid
                ${e2e_trans.maxNoNewOrRepeatedData}, // maxNoNewOrRepeatedData
                ${e2e_trans.minOkStateInit}, // minOkStateInit
                ${e2e_trans.minOkStateInvalid}, // minOkStateInvalid
                ${e2e_trans.minOkStateValid}, // minOkStateValid
                ${e2e_trans.offset}, // offset
                "${e2e_trans.profileBehavior}", // profileBehavior
                "${e2e_trans.profileName}", // profileName
                ${e2e_trans.syncCounterInit}, // syncCounterInit
                ${e2e_trans.upperHeaderBitsToShift}, // upperHeaderBitsToShift
                ${e2e_trans.windowSizeInit}, // windowSizeInit
                ${e2e_trans.windowSizeInvalid}, // windowSizeInvalid
                ${e2e_trans.windowSizeValid}, // windowSizeValid
              </#list>
            },
            ::com::s2s::EndToEndTransformationISignalProps
            {
              <#list pdu_signal_groups.e2eTransformationISignalProps as e2e_trans>
                {
                  <#list e2e_trans.dataId as dataId>
                    ${dataId}, // dataId
                  </#list>
                },
                ${e2e_trans.dataLength}, // dataLength
                ${e2e_trans.maxDataLength}, // maxDataLength
                ${e2e_trans.minDataLength}, // minDataLength
                ${e2e_trans.sourceId}, // sourceId
              </#list>
            }
        },
        </#list>
    }},
    </#list>
};

static inline ::com::s2s::S2SEventConfig getS2SEventConfig_${name}(uint16_t instanceId, const uint32_t eventId)
{
    
    const uint32_t serviceId = ${serviceId}U;

    return ::com::s2s::getAndValidateEventConfig(serviceId, instanceId, eventId, serviceInstanceToSignalMapping_${name}, iSignals_${name}, iSignalGroups_${name}, iSignalIPdus_${name});
}

static inline std::vector<::com::s2s::S2SE2EProtectorConfig> getS2SE2EProtectorConfigs_${name}(uint16_t instanceId, const uint32_t eventId)
{
    std::vector<::com::s2s::S2SE2EProtectorConfig> protectorConfigs;
    const uint32_t serviceId = ${serviceId}U;

    auto eventSignalsMap = serviceInstanceToSignalMapping_${name}.find(std::make_tuple(serviceId, instanceId, eventId));
    const ::com::s2s::IPdu* eventPdu = nullptr;
    if (eventSignalsMap != serviceInstanceToSignalMapping_${name}.end())
    {
        eventPdu = ::com::s2s::getPdu(eventSignalsMap->second, iSignalIPdus_${name});
    }

    if (eventPdu != nullptr)
    {
        for (uint32_t i = 0U; i < eventPdu->e2eConfigs.size(); i++)
        {
            auto protector = ::com::s2s::getProtector(eventPdu->e2eConfigs[i]);
            if (protector != nullptr)
            {
                ::com::s2s::S2SE2EProtectorConfig config;
                config.startPosition = eventPdu->e2eConfigs[i].startPosition;
                config.length = eventPdu->e2eConfigs[i].length;
                config.protector.reset(std::move(protector));
                protectorConfigs.push_back(std::move(config));
            }
        }
    }
    return protectorConfigs;
}

static inline std::vector<::com::s2s::S2SE2ECheckerConfig> getS2SE2ECheckerConfigs_${name}(uint16_t instanceId, const uint32_t eventId)
{
    std::vector<::com::s2s::S2SE2ECheckerConfig> checkerConfigs;
    const uint32_t serviceId = ${serviceId}U;

    auto eventSignalsMap = serviceInstanceToSignalMapping_${name}.find(std::make_tuple(serviceId, instanceId, eventId));
    const ::com::s2s::IPdu* eventPdu = nullptr;
    if (eventSignalsMap != serviceInstanceToSignalMapping_${name}.end())
    {
        eventPdu = ::com::s2s::getPdu(eventSignalsMap->second, iSignalIPdus_${name});
    }

    if (eventPdu != nullptr)
    {
        for (uint32_t i = 0U; i < eventPdu->e2eConfigs.size(); i++)
        {
            auto checker = ::com::s2s::getChecker(eventPdu->e2eConfigs[i]);
            if (checker != nullptr)
            {
                ::com::s2s::S2SE2ECheckerConfig config;
                config.startPosition = eventPdu->e2eConfigs[i].startPosition;
                config.length = eventPdu->e2eConfigs[i].length;
                config.checker.reset(std::move(checker));
                checkerConfigs.push_back(std::move(config));
            }
        }
    }
    return checkerConfigs;
}

</#macro>
<#list revnamespaceList as namespace>
} // namespace ${namespace.symbol?lower_case}
</#list>

#endif // SERVICE_${name?upper_case}_S2S_MAPPING_HPP_INCLUDED
