//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <LogManager.h>
#include <NmConfigValidator.h>
#include <NmJsonStorerImp.h>
#include <algorithm>
#include <iterator>

namespace nm
{
CNmJsonStorerImp::CNmJsonStorerImp(const CNmConfigValidator& f_configValidator,
                                   const CNmConfigDefaultValueProvider& f_configDefaultValueProvider,
                                   CMachineDesignConfig& f_machineDesign,
                                   ara::core::Vector<CNmInstantiationConfig>& f_nmInstantiation,
                                   ara::core::Vector<CUdpNmClusterConfig>& f_udpNmCluster,
                                   CSystemConfig& f_system,
                                   ara::core::Vector<CPncMappingConfig>& f_pncMapping)
    : JsonStorerInterface(),
      m_machineDesignObject(f_machineDesign),
      m_nmInstantiationObject(f_nmInstantiation),
      m_udpNmClusterObject(f_udpNmCluster),
      m_systemObject(f_system),
      m_pncMappingObject(f_pncMapping),
      m_currentNodePath{""},
      m_parsedConfigInfoMap{{CFG_PNC_PREPARE_SLEEP_TIMER, {ENmConfigValueType::nmDouble, true}},
                            {CFG_PN_RESET_TIMER, {ENmConfigValueType::nmDouble, true}},
                            {CFG_INSTANTIATION, {ENmConfigValueType::nmArray, false}},
                            {CFG_SERVICE_INSTANCE_ID, {ENmConfigValueType::nmUint32, false}},
                            {CFG_PARTIAL_NETWORK, {ENmConfigValueType::nmArray, true}},
                            {CFG_PARTIAL_NETWORK_IDENT, {ENmConfigValueType::nmString, false}},
                            {CFG_VLAN, {ENmConfigValueType::nmArray, true}},
                            {CFG_VLAN_IPV4_ADDRESS, {ENmConfigValueType::nmString, false}},
                            {CFG_UDP_NM_CLUSTER, {ENmConfigValueType::nmArray, false}},
                            {CFG_NM_PNC_PARTICIPATION, {ENmConfigValueType::nmBool, true}},
                            {CFG_NETWORK_CONFIG, {ENmConfigValueType::nmObject, false}},
                            {CFG_MULTICAST_ADDRESS, {ENmConfigValueType::nmString, false}},
                            {CFG_MULTICAST_PORT, {ENmConfigValueType::nmUint32, false}},
                            {CFG_CBV_POSITION, {ENmConfigValueType::nmInt32, true}},
                            {CFG_IMMEDIATE_NM_CYCLE_TIME, {ENmConfigValueType::nmDouble, true}},
                            {CFG_IMMEDIATE_NM_TRANSMISSIONS, {ENmConfigValueType::nmUint32, true}},
                            {CFG_MSG_CYCLE_TIME, {ENmConfigValueType::nmDouble, true}},
                            {CFG_NW_TIMEOUT, {ENmConfigValueType::nmDouble, true}},
                            {CFG_NID_POSITION, {ENmConfigValueType::nmInt32, true}},
                            {CFG_REPEAT_MSG_TIME, {ENmConfigValueType::nmDouble, true}},
                            {CFG_USER_DATA_LENGTH, {ENmConfigValueType::nmInt32, true}},
                            {CFG_USER_DATA_OFFSET, {ENmConfigValueType::nmUint32, true}},
                            {CFG_WAIT_BUS_SLEEP_TIME, {ENmConfigValueType::nmDouble, true}},
                            {CFG_UDP_NM_NODE, {ENmConfigValueType::nmArray, false}},
                            {CFG_NODE_ID, {ENmConfigValueType::nmInt32, false}},
                            {CFG_ALL_NM_MESSAGES_KEEP_AWAKE, {ENmConfigValueType::nmBool, true}},
                            {CFG_COMMUNICATION_CONNECTOR, {ENmConfigValueType::nmObject, false}},
                            {CFG_CONNECTOR_IPV4_ADDRESS, {ENmConfigValueType::nmString, false}},
                            {CFG_CYCLE_OFFSET, {ENmConfigValueType::nmDouble, true}},
                            {CFG_PN_HANDLE_MULTIPLE_NETWORK_REQUESTS, {ENmConfigValueType::nmBool, true}},
                            {CFG_PNC_VECTOR_LENGTH, {ENmConfigValueType::nmUint32, true}},
                            {CFG_PNC_VECTOR_OFFSET, {ENmConfigValueType::nmUint32, true}},
                            {CFG_PNC_MAPPING, {ENmConfigValueType::nmArray, true}},
                            {CFG_PHYSICAL_CHANNEL, {ENmConfigValueType::nmArray, false}},
                            {CFG_NETWORK_ENDPOINT, {ENmConfigValueType::nmArray, false}},
                            {CFG_PNC_MAPPING_IPV4_ADDRESS, {ENmConfigValueType::nmString, false}},
                            {CFG_PNC_IDENTIFIER, {ENmConfigValueType::nmUint32, false}},
                            {CFG_PNC_MAPPING_IDENT, {ENmConfigValueType::nmString, false}}},
      m_configValidator(f_configValidator),
      m_configDefaultValueProvider(f_configDefaultValueProvider)
{
}

CNmJsonStorerImp::~CNmJsonStorerImp()
{
}

bool CNmJsonStorerImp::CreateAndEnterSubnodeArrayToObject(const char* name) noexcept
{
    addToCurrentNodePath(name);
    return true;
}

bool CNmJsonStorerImp::CreateAndEnterSubnodeObjectToObject(const char* name) noexcept
{
    addToCurrentNodePath(name);
    return true;
}

bool CNmJsonStorerImp::CreateAndEnterSubnodeObjectToArray() noexcept
{
    // create array elements.
    bool ret = addArrayElement(m_currentNodePath);
    if (!ret)
    {
        nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__} << "could not load '"
                                                 << m_currentNodePath << "' : fail to add array element";
    }
    return ret;
}

bool CNmJsonStorerImp::CreateAndEnterSubnodeArrayToArray() noexcept
{
    nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__} << "Unexpected call";
    return false;
}

bool CNmJsonStorerImp::CloseArrayAndLeaveSubnode() noexcept
{
    auto currentNodeInfo = m_parsedConfigInfoMap.find(m_currentNodePath);
    if (m_parsedConfigInfoMap.end() == currentNodeInfo)
    {
        nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__}
                                                 << "unknown configuration detected. configPath :" << m_currentNodePath;
        return false;
    }

    // check validation of array configuration after parsing.
    bool ret = (hasArrayElement(m_currentNodePath) || m_parsedConfigInfoMap[m_currentNodePath].m_isOptional) ? true
                                                                                                             : false;

    /* RULECHECKER_comment(1, 2, check_enum_usage, "Enum value is not used in operand of operation.", false) */
    m_parsedConfigInfoMap[m_currentNodePath].m_parseState = ret ? ENmConfigParseState::valid
                                                                : ENmConfigParseState::invalid;

    popFromCurrentNodePath();

    return ret;
}

bool CNmJsonStorerImp::complementAndCheckParsingResult(
    const ara::core::Vector<const ara::core::String*>& f_configPathList)
{
    // Set default value for notParsed configuration
    for (auto& configPath : f_configPathList)
    {
        auto& configInfo = m_parsedConfigInfoMap[*configPath];
        if (configInfo.m_parseState != ENmConfigParseState::notParsed)
        {
            // Skip already parsed configs
            continue;
        }

        if (setDefaultValue(*configPath, configInfo))
        {
            nm::s_logManager.getLogger()->LogWarn()
                << CLogPrefix{__func__, __FILE__, __LINE__} << "could not load '" << *configPath
                << "' : parameter is not defined, default value is set";
            configInfo.m_parseState = ENmConfigParseState::valid;
        }
        else
        {
            // Default value is not defined
            if (configInfo.m_isOptional)
            {
                // Optional configurations other than array type configurations should have default values.
                // Therefore this route is only passed for array type configurations.
                configInfo.m_parseState = ENmConfigParseState::valid;
            }
            else
            {
                nm::s_logManager.getLogger()->LogFatal()
                    << CLogPrefix{__func__, __FILE__, __LINE__} << "could not load '" << *configPath
                    << "' : parameter is not defined.";
                configInfo.m_parseState = ENmConfigParseState::invalid;
            }
        }
    }

    // Check parsing result
    bool isSucceeded = std::all_of(f_configPathList.begin(),
                                   f_configPathList.end(),
                                   [this](const ara::core::String* const f_configPath) {
                                       return (m_parsedConfigInfoMap[*f_configPath].m_parseState
                                               == ENmConfigParseState::valid);
                                   });

    return isSucceeded;
}

bool CNmJsonStorerImp::CloseObjectAndLeaveSubnode() noexcept
{
    if (m_currentNodePath.empty())
    {
        return true;
    }
    auto currentNodeInfo = m_parsedConfigInfoMap.find(m_currentNodePath);
    if (m_parsedConfigInfoMap.end() == currentNodeInfo)
    {
        nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__}
                                                 << "unknown configuration detected. configPath :" << m_currentNodePath;
        return false;
    }

    // Validate configuration after parsing.
    // (Checks whether the child elements has been successfully parsed or not.)
    ara::core::Vector<const ara::core::String*> childPathList;
    getChildPath(m_currentNodePath, 1U, childPathList);
    bool parseIsSucceeded = complementAndCheckParsingResult(childPathList);

    if (currentNodeInfo->second.m_type == ENmConfigValueType::nmArray)
    {
        if (!parseIsSucceeded)
        {
            // Remove data object
            static_cast<void>(removeArrayElement(m_currentNodePath));
        }

        // Clear parseState of child elements for next element parsing.
        ara::core::Vector<const ara::core::String*> childPathListAll;
        getChildPath(m_currentNodePath, std::numeric_limits<uint16_t>::max(), childPathListAll);
        for (const auto& childPath : childPathListAll)
        {
            m_parsedConfigInfoMap[*childPath].m_parseState = ENmConfigParseState::notParsed;
        }
        // The state of array is updated by CloseArrayAndLeaveSubnode() after parsing all array elements, so it is not done here.
    }
    else
    {
        /* RULECHECKER_comment(1, 2, check_enum_usage, "Enum value is not used in operand of operation.", false) */
        currentNodeInfo->second.m_parseState = parseIsSucceeded ? ENmConfigParseState::valid
                                                                : ENmConfigParseState::invalid;
        popFromCurrentNodePath();
    }

    return parseIsSucceeded;
}

bool CNmJsonStorerImp::AddInt32ToObject(const char* name, const int32_t value) noexcept
{
    return addNumericValueToObject<int32_t>(name, value);
}

bool CNmJsonStorerImp::AddDoubleToObject(const char* name, const double value) noexcept
{
    return addNumericValueToObject<double>(name, value);
}

bool CNmJsonStorerImp::AddStringToObject(const char* name, const char* value) noexcept
{
    // create target config path
    ara::core::String configPath = createNodePath(m_currentNodePath, name);
    // get config info
    auto configInfo = m_parsedConfigInfoMap.find(configPath);
    if (m_parsedConfigInfoMap.end() == configInfo)
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "unknown configuration detected. configPath :" << configPath;
        return false;
    }
    if (configInfo->second.m_parseState != ENmConfigParseState::notParsed)
    {
        nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__}
                                                 << "this configuration is already parsed. configPath :" << configPath;
        return false;
    }

    if (nullptr == value)
    {
        nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__} << "could not load '"
                                                 << configPath << "' : configuration value is null";
        return false;
    }
    ara::core::String configValue(value);

    bool ret = false;
    switch (configInfo->second.m_type)
    {
    case ENmConfigValueType::nmString:
    {
        ret = addValueToObject<ara::core::String&>(configPath, configValue);
        break;
    }
    case ENmConfigValueType::nmInt32:
    {
        bool isValid   = false;
        int32_t _value = getValueFromHexString<int32_t>(configValue, isValid);
        if (isValid)
        {
            ret = addValueToObject<int32_t>(configPath, _value);
        }
        break;
    }
    case ENmConfigValueType::nmUint32:
    {
        bool isValid    = false;
        uint32_t _value = getValueFromHexString<uint32_t>(configValue, isValid);
        if (isValid)
        {
            ret = addValueToObject<uint32_t>(configPath, _value);
        }
        break;
    }
    case ENmConfigValueType::nmDouble:
    {
        bool isValid  = false;
        double _value = getValueFromHexString<double>(configValue, isValid);
        if (isValid)
        {
            ret = addValueToObject<double>(configPath, _value);
        }
        break;
    }
    default:
    {
        ret = false;
        break;
    }
    }

    if (!ret)
    {
        if (setDefaultValue(configPath, configInfo->second))
        {
            nm::s_logManager.getLogger()->LogWarn() << CLogPrefix{__func__, __FILE__, __LINE__} << "could not load '"
                                                    << configPath << "' : value is invalid. (" << value << ")"
                                                    << ", default value is set";
            ret = true;
        }
        else
        {
            nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__} << "could not load '"
                                                     << configPath << "' : value is invalid. (" << value << ")";
            ret = false;
        }
    }

    /* RULECHECKER_comment(1, 1, check_enum_usage, "Enum value is not used in operand of operation.", false) */
    configInfo->second.m_parseState = ret ? ENmConfigParseState::valid : ENmConfigParseState::invalid;
    return ret;
}

bool CNmJsonStorerImp::AddBoolToObject(const char* name, const bool value) noexcept
{
    // create target config path
    ara::core::String configPath = createNodePath(m_currentNodePath, name);
    // get config info
    auto configInfo = m_parsedConfigInfoMap.find(configPath);
    if (m_parsedConfigInfoMap.end() == configInfo)
    {
        nm::s_logManager.getLogger()->LogFatal()
            << CLogPrefix{__func__, __FILE__, __LINE__} << "unknown configuration detected. configPath :" << configPath;
        return false;
    }
    if (configInfo->second.m_parseState != ENmConfigParseState::notParsed)
    {
        nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__}
                                                 << "this configuration is already parsed. configPath :" << configPath;
        return false;
    }

    bool ret = false;
    if (configInfo->second.m_type == ENmConfigValueType::nmBool)
    {
        ret = addValueToObject<bool>(configPath, value);
    }

    if (!ret)
    {
        if (setDefaultValue(configPath, configInfo->second))
        {
            nm::s_logManager.getLogger()->LogWarn() << CLogPrefix{__func__, __FILE__, __LINE__} << "could not load '"
                                                    << configPath << "' : value is invalid. (" << value << ")"
                                                    << ", default value is set";
            ret = true;
        }
        else
        {
            nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__} << "could not load '"
                                                     << configPath << "' : value is invalid. (" << value << ")";
            ret = false;
        }
    }

    /* RULECHECKER_comment(1, 1, check_enum_usage, "Enum value is not used in operand of operation.", false) */
    configInfo->second.m_parseState = ret ? ENmConfigParseState::valid : ENmConfigParseState::invalid;
    return ret;
}

bool CNmJsonStorerImp::AddNullToObject(const char*) noexcept
{
    // Continue parsing to allow null specification of non-required configuration values.
    return true;
}

bool CNmJsonStorerImp::AddStringToArray(const char*) noexcept
{
    nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__} << "Unexpected call";
    return false;
}
bool CNmJsonStorerImp::AddBoolToArray(const bool) noexcept
{
    nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__} << "Unexpected call";
    return false;
}
bool CNmJsonStorerImp::AddDoubleToArray(const double) noexcept
{
    nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__} << "Unexpected call";
    return false;
}
bool CNmJsonStorerImp::AddInt32ToArray(const int32_t) noexcept
{
    nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__} << "Unexpected call";
    return false;
}
bool CNmJsonStorerImp::AddNullToArray() noexcept
{
    // Continue parsing to allow null specification of non-required configuration values.
    return true;
}

bool CNmJsonStorerImp::complementUnspecifiedConfigs()
{
    // Completing only the root node,
    // because non-root node have already been complemented when CloseObjectAndLeaveSubnode is called.
    ara::core::Vector<const ara::core::String*> rootConfigPathList;
    getRootConfigPath(rootConfigPathList);
    bool isSucceeded = complementAndCheckParsingResult(rootConfigPathList);
    return isSucceeded;
}

void CNmJsonStorerImp::getRootConfigPath(ara::core::Vector<const ara::core::String*>& f_rootConfigPathList)
{
    f_rootConfigPathList.clear();
    for (const auto& parsedConfigInfo : m_parsedConfigInfoMap)
    {
        bool isRootConfig = (0
                             == std::count(parsedConfigInfo.first.begin(),
                                           parsedConfigInfo.first.end(),
                                           CFG_CONFIG_PATH_DELIMITER));
        if (isRootConfig)
        {
            f_rootConfigPathList.push_back(&parsedConfigInfo.first);
        }
    }
}

ara::core::String CNmJsonStorerImp::createNodePath(const ara::core::String& f_parentPath, const char* f_nodeName)
{
    ara::core::String nodePath(f_parentPath);
    if (f_nodeName == nullptr)
    {
        return nodePath;
    }

    if (nodePath.empty())
    {
        static_cast<void>(nodePath.append(f_nodeName));
    }
    else
    {
        static_cast<void>(nodePath.append(CFG_CONFIG_PATH_DELIMITER).append(f_nodeName));
    }

    return nodePath;
}

void CNmJsonStorerImp::addToCurrentNodePath(const char* f_name)
{
    m_currentNodePath = createNodePath(m_currentNodePath, f_name);
}

void CNmJsonStorerImp::popFromCurrentNodePath()
{
    ara::core::String::size_type dotPos = m_currentNodePath.rfind(CFG_CONFIG_PATH_DELIMITER);
    if (ara::core::String::npos != dotPos)
    {
        static_cast<void>(m_currentNodePath.erase(dotPos));
    }
    else
    {
        m_currentNodePath = "";
    }
}

void CNmJsonStorerImp::getChildPath(const ara::core::String& f_configPath,
                                    const uint16_t f_depth,
                                    ara::core::Vector<const ara::core::String*>& f_childPathList)
{
    f_childPathList.clear();
    if ((m_parsedConfigInfoMap[f_configPath].m_type != ENmConfigValueType::nmObject)
        && (m_parsedConfigInfoMap[f_configPath].m_type != ENmConfigValueType::nmArray))
    {
        nm::s_logManager.getLogger()->LogWarn()
            << CLogPrefix{__func__, __FILE__, __LINE__} << f_configPath << "has no child.";
        return;
    }

    for (const auto& configInfoPair : m_parsedConfigInfoMap)
    {
        if (configInfoPair.first.size() <= f_configPath.size())
        {
            continue;
        }

        if (startsWith(configInfoPair.first, f_configPath))
        {
            size_t depth = static_cast<size_t>(
                std::count(configInfoPair.first.begin() + static_cast<int64_t>(f_configPath.size()),
                           configInfoPair.first.end(),
                           CFG_CONFIG_PATH_DELIMITER));
            if (depth <= f_depth)
            {
                f_childPathList.push_back(&configInfoPair.first);
            }
        }
    }
}

bool CNmJsonStorerImp::startsWith(const ara::core::String& f_string, const ara::core::String& f_prefix)
{
    if (f_string.size() < f_prefix.size())
    {
        return false;
    }
    return std::equal(std::begin(f_prefix), std::end(f_prefix), std::begin(f_string));
}

bool CNmJsonStorerImp::addArrayElement(const ara::core::String& f_arrayPath)
{
    bool ret = false;
    // create array elements.
    if (f_arrayPath == CFG_INSTANTIATION)
    {
        m_nmInstantiationObject.emplace_back();
        ret = true;
    }
    else if (f_arrayPath == CFG_PARTIAL_NETWORK)
    {
        if (!m_nmInstantiationObject.empty())
        {
            m_nmInstantiationObject.back().m_partialNetworkList.emplace_back();
            ret = true;
        }
    }
    else if (f_arrayPath == CFG_VLAN)
    {
        if (!m_nmInstantiationObject.empty())
        {
            m_nmInstantiationObject.back().m_vlanList.emplace_back();
            ret = true;
        }
    }
    else if (f_arrayPath == CFG_UDP_NM_CLUSTER)
    {
        m_udpNmClusterObject.emplace_back();
        ret = true;
    }
    else if (f_arrayPath == CFG_UDP_NM_NODE)
    {
        if (!m_udpNmClusterObject.empty())
        {
            m_udpNmClusterObject.back().m_udpNmNodeList.emplace_back();
            ret = true;
        }
    }
    else if (f_arrayPath == CFG_PNC_MAPPING)
    {
        m_pncMappingObject.emplace_back();
        ret = true;
    }
    else if (f_arrayPath == CFG_PHYSICAL_CHANNEL)
    {
        if (!m_pncMappingObject.empty())
        {
            m_pncMappingObject.back().m_physicalChannelList.emplace_back();
            ret = true;
        }
    }
    else if (f_arrayPath == CFG_NETWORK_ENDPOINT)
    {
        if (!m_pncMappingObject.empty() && !m_pncMappingObject.back().m_physicalChannelList.empty())
        {
            m_pncMappingObject.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
            ret = true;
        }
    }
    else
    {
        ret = false;
    }

    return ret;
}

bool CNmJsonStorerImp::removeArrayElement(const ara::core::String& f_arrayPath)
{
    bool ret = false;
    if (f_arrayPath == CFG_INSTANTIATION)
    {
        if (!m_nmInstantiationObject.empty())
        {
            m_nmInstantiationObject.pop_back();
            ret = true;
        }
    }
    else if (f_arrayPath == CFG_PARTIAL_NETWORK)
    {
        if (!m_nmInstantiationObject.empty() && !m_nmInstantiationObject.back().m_partialNetworkList.empty())
        {
            m_nmInstantiationObject.back().m_partialNetworkList.pop_back();
            ret = true;
        }
    }
    else if (f_arrayPath == CFG_VLAN)
    {
        if (!m_nmInstantiationObject.empty() && !m_nmInstantiationObject.back().m_vlanList.empty())
        {
            m_nmInstantiationObject.back().m_vlanList.pop_back();
            ret = true;
        }
    }
    else if (f_arrayPath == CFG_UDP_NM_CLUSTER)
    {
        if (!m_udpNmClusterObject.empty())
        {
            m_udpNmClusterObject.pop_back();
            ret = true;
        }
    }
    else if (f_arrayPath == CFG_UDP_NM_NODE)
    {
        if (!m_udpNmClusterObject.empty() && !m_udpNmClusterObject.back().m_udpNmNodeList.empty())
        {
            m_udpNmClusterObject.back().m_udpNmNodeList.pop_back();
            ret = true;
        }
    }
    else if (f_arrayPath == CFG_PNC_MAPPING)
    {
        if (!m_pncMappingObject.empty())
        {
            m_pncMappingObject.pop_back();
            ret = true;
        }
    }
    else if (f_arrayPath == CFG_PHYSICAL_CHANNEL)
    {
        if (!m_pncMappingObject.empty() && !m_pncMappingObject.back().m_physicalChannelList.empty())
        {
            m_pncMappingObject.back().m_physicalChannelList.pop_back();
            ret = true;
        }
    }
    else if (f_arrayPath == CFG_NETWORK_ENDPOINT)
    {
        if (!m_pncMappingObject.empty() && !m_pncMappingObject.back().m_physicalChannelList.empty()
            && !m_pncMappingObject.back().m_physicalChannelList.back().m_networkEndpointList.empty())
        {
            m_pncMappingObject.back().m_physicalChannelList.back().m_networkEndpointList.pop_back();
            ret = true;
        }
    }
    else
    {
        ret = false;
    }

    return ret;
}

bool CNmJsonStorerImp::hasArrayElement(const ara::core::String& f_arrayPath)
{
    bool hasElement = false;
    if (f_arrayPath == CFG_INSTANTIATION)
    {
        hasElement = !m_nmInstantiationObject.empty();
    }
    else if (f_arrayPath == CFG_PARTIAL_NETWORK)
    {
        hasElement = !m_nmInstantiationObject.empty() && !m_nmInstantiationObject.back().m_partialNetworkList.empty();
    }
    else if (f_arrayPath == CFG_VLAN)
    {
        hasElement = !m_nmInstantiationObject.empty() && !m_nmInstantiationObject.back().m_vlanList.empty();
    }
    else if (f_arrayPath == CFG_UDP_NM_CLUSTER)
    {
        hasElement = !m_udpNmClusterObject.empty();
    }
    else if (f_arrayPath == CFG_UDP_NM_NODE)
    {
        hasElement = !m_udpNmClusterObject.empty() && !m_udpNmClusterObject.back().m_udpNmNodeList.empty();
    }
    else if (f_arrayPath == CFG_PNC_MAPPING)
    {
        hasElement = !m_pncMappingObject.empty();
    }
    else if (f_arrayPath == CFG_PHYSICAL_CHANNEL)
    {
        hasElement = !m_pncMappingObject.empty() && !m_pncMappingObject.back().m_physicalChannelList.empty();
    }
    else if (f_arrayPath == CFG_NETWORK_ENDPOINT)
    {
        hasElement = !m_pncMappingObject.empty() && !m_pncMappingObject.back().m_physicalChannelList.empty()
                     && !m_pncMappingObject.back().m_physicalChannelList.back().m_networkEndpointList.empty();
    }
    else
    {
        hasElement = false;
    }

    return hasElement;
}

bool CNmJsonStorerImp::setDefaultValue(const ara::core::String& f_configPath, const CNmConfigValueInfo& f_configInfo)
{
    if (!f_configInfo.m_isOptional)
    {
        return false;
    }

    bool defaultIsSet = false;
    switch (f_configInfo.m_type)
    {
    case ENmConfigValueType::nmInt32:
        defaultIsSet = setDefaultValue<int32_t>(f_configPath);
        break;
    case ENmConfigValueType::nmUint32:
        defaultIsSet = setDefaultValue<uint32_t>(f_configPath);
        break;
    case ENmConfigValueType::nmDouble:
        defaultIsSet = setDefaultValue<double>(f_configPath);
        break;
    case ENmConfigValueType::nmBool:
        defaultIsSet = setDefaultValue<bool>(f_configPath);
        break;
    case ENmConfigValueType::nmString:
        defaultIsSet = setDefaultValue<ara::core::String>(f_configPath);
        break;
    default:
        defaultIsSet = false;
        break;
    }
    return defaultIsSet;
}

bool CNmJsonStorerImp::setValue(const ara::core::String& f_configPath, const int32_t f_value)
{
    bool ret = false;
    if (f_configPath == CFG_CBV_POSITION)
    {
        if (!m_udpNmClusterObject.empty())
        {
            m_udpNmClusterObject.back().m_nmCbvPosition = f_value;
            ret                                         = true;
        }
    }
    else if (f_configPath == CFG_NID_POSITION)
    {
        if (!m_udpNmClusterObject.empty())
        {
            m_udpNmClusterObject.back().m_nmNidPosition = f_value;
            ret                                         = true;
        }
    }
    else if (f_configPath == CFG_USER_DATA_LENGTH)
    {
        if (!m_udpNmClusterObject.empty())
        {
            m_udpNmClusterObject.back().m_nmUserDataLength = f_value;
            ret                                            = true;
        }
    }
    else if (f_configPath == CFG_NODE_ID)
    {
        if (!m_udpNmClusterObject.empty() && !m_udpNmClusterObject.back().m_udpNmNodeList.empty())
        {
            m_udpNmClusterObject.back().m_udpNmNodeList.back().m_nmNodeId = f_value;
            ret                                                           = true;
        }
    }
    else
    {
        // unknown configuration
        nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__}
                                                 << "unknown configuration detected. configPath :" << f_configPath;
        ret = false;
    }

    return ret;
}

bool CNmJsonStorerImp::setValue(const ara::core::String& f_configPath, const uint32_t f_value)
{
    bool ret = false;
    if (f_configPath == CFG_SERVICE_INSTANCE_ID)
    {
        if (!m_nmInstantiationObject.empty())
        {
            m_nmInstantiationObject.back().m_serviceInstanceId = f_value;
            ret                                                = true;
        }
    }
    else if (f_configPath == CFG_MULTICAST_PORT)
    {
        if (!m_udpNmClusterObject.empty())
        {
            m_udpNmClusterObject.back().m_networkConfigurarionList.m_udpPort = f_value;
            ret                                                              = true;
        }
    }
    else if (f_configPath == CFG_IMMEDIATE_NM_TRANSMISSIONS)
    {
        if (!m_udpNmClusterObject.empty())
        {
            m_udpNmClusterObject.back().m_nmImmediateNmTransmissions = f_value;
            ret                                                      = true;
        }
    }
    else if (f_configPath == CFG_USER_DATA_OFFSET)
    {
        if (!m_udpNmClusterObject.empty())
        {
            m_udpNmClusterObject.back().m_nmUserDataOffset = f_value;
            ret                                            = true;
        }
    }
    else if (f_configPath == CFG_PNC_VECTOR_LENGTH)
    {
        m_systemObject.m_pncVectorLength = f_value;
        ret                              = true;
    }
    else if (f_configPath == CFG_PNC_VECTOR_OFFSET)
    {
        m_systemObject.m_pncVectorOffset = f_value;
        ret                              = true;
    }
    else if (f_configPath == CFG_PNC_IDENTIFIER)
    {
        if (!m_pncMappingObject.empty())
        {
            m_pncMappingObject.back().m_pncIdentifier = f_value;
            ret                                       = true;
        }
    }
    else
    {
        // unknown configuration
        nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__}
                                                 << "unknown configuration detected. configPath :" << f_configPath;
        ret = false;
    }

    return ret;
}

bool CNmJsonStorerImp::setValue(const ara::core::String& f_configPath, const double f_value)
{
    bool ret = false;
    if (f_configPath == CFG_PNC_PREPARE_SLEEP_TIMER)
    {
        m_machineDesignObject.m_pncPrepareSleepTimer = f_value;
        ret                                          = true;
    }
    else if (f_configPath == CFG_PN_RESET_TIMER)
    {
        m_machineDesignObject.m_pnResetTimer = f_value;
        ret                                  = true;
    }
    else if (f_configPath == CFG_IMMEDIATE_NM_CYCLE_TIME)
    {
        if (!m_udpNmClusterObject.empty())
        {
            m_udpNmClusterObject.back().m_nmImmediateNmCycleTime = f_value;
            ret                                                  = true;
        }
    }
    else if (f_configPath == CFG_MSG_CYCLE_TIME)
    {
        if (!m_udpNmClusterObject.empty())
        {
            m_udpNmClusterObject.back().m_nmMsgCycleTime = f_value;
            ret                                          = true;
        }
    }
    else if (f_configPath == CFG_NW_TIMEOUT)
    {
        if (!m_udpNmClusterObject.empty())
        {
            m_udpNmClusterObject.back().m_nmNetworkTimeout = f_value;
            ret                                            = true;
        }
    }
    else if (f_configPath == CFG_REPEAT_MSG_TIME)
    {
        if (!m_udpNmClusterObject.empty())
        {
            m_udpNmClusterObject.back().m_nmRepeatMessageTime = f_value;
            ret                                               = true;
        }
    }
    else if (f_configPath == CFG_WAIT_BUS_SLEEP_TIME)
    {
        if (!m_udpNmClusterObject.empty())
        {
            m_udpNmClusterObject.back().m_nmWaitBusSleepTime = f_value;
            ret                                              = true;
        }
    }
    else if (f_configPath == CFG_CYCLE_OFFSET)
    {
        if (!m_udpNmClusterObject.empty() && !m_udpNmClusterObject.back().m_udpNmNodeList.empty())
        {
            m_udpNmClusterObject.back().m_udpNmNodeList.back().m_nmMsgCycleOffset = f_value;
            ret                                                                   = true;
        }
    }
    else
    {
        // unknown configuration
        nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__}
                                                 << "unknown configuration detected. configPath :" << f_configPath;
        ret = false;
    }

    return ret;
}

bool CNmJsonStorerImp::setValue(const ara::core::String& f_configPath, const bool f_value)
{
    bool ret = false;
    if (f_configPath == CFG_NM_PNC_PARTICIPATION)
    {
        if (!m_udpNmClusterObject.empty())
        {
            m_udpNmClusterObject.back().m_nmPncParticipation = f_value;
            ret                                              = true;
        }
    }
    else if (f_configPath == CFG_ALL_NM_MESSAGES_KEEP_AWAKE)
    {
        if (!m_udpNmClusterObject.empty() && !m_udpNmClusterObject.back().m_udpNmNodeList.empty())
        {
            m_udpNmClusterObject.back().m_udpNmNodeList.back().m_allNmMessagesKeepAwake = f_value;
            ret                                                                         = true;
        }
    }
    else if (f_configPath == CFG_PN_HANDLE_MULTIPLE_NETWORK_REQUESTS)
    {
        if (!m_udpNmClusterObject.empty() && !m_udpNmClusterObject.back().m_udpNmNodeList.empty())
        {
            m_udpNmClusterObject.back().m_udpNmNodeList.back().m_nmPnHandleMultipleNetworkRequests = f_value;
            ret                                                                                    = true;
        }
    }
    else
    {
        // unknown configuration
        nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__}
                                                 << "unknown configuration detected. configPath :" << f_configPath;
        ret = false;
    }

    return ret;
}

bool CNmJsonStorerImp::setValue(const ara::core::String& f_configPath, const ara::core::String& f_value)
{
    bool ret = false;
    if (f_configPath == CFG_PARTIAL_NETWORK_IDENT)
    {
        if (!m_nmInstantiationObject.empty() && !m_nmInstantiationObject.back().m_partialNetworkList.empty())
        {
            m_nmInstantiationObject.back().m_partialNetworkList.back().m_ident = f_value;
            ret                                                                = true;
        }
    }
    else if (f_configPath == CFG_VLAN_IPV4_ADDRESS)
    {
        if (!m_nmInstantiationObject.empty() && !m_nmInstantiationObject.back().m_vlanList.empty())
        {
            m_nmInstantiationObject.back().m_vlanList.back().m_ipv4Address = f_value;
            ret                                                            = true;
        }
    }
    else if (f_configPath == CFG_MULTICAST_ADDRESS)
    {
        if (!m_udpNmClusterObject.empty())
        {
            m_udpNmClusterObject.back().m_networkConfigurarionList.m_ipv4MulticastIpAddress = f_value;
            ret                                                                             = true;
        }
    }
    else if (f_configPath == CFG_CONNECTOR_IPV4_ADDRESS)
    {
        if (!m_udpNmClusterObject.empty() && !m_udpNmClusterObject.back().m_udpNmNodeList.empty())
        {
            m_udpNmClusterObject.back().m_udpNmNodeList.back().m_ipv4Address = f_value;
            ret                                                              = true;
        }
    }
    else if (f_configPath == CFG_PNC_MAPPING_IDENT)
    {
        if (!m_pncMappingObject.empty())
        {
            m_pncMappingObject.back().m_ident = f_value;
            ret                               = true;
        }
    }
    else if (f_configPath == CFG_PNC_MAPPING_IPV4_ADDRESS)
    {
        if (!m_pncMappingObject.empty() && !m_pncMappingObject.back().m_physicalChannelList.empty()
            && !m_pncMappingObject.back().m_physicalChannelList.back().m_networkEndpointList.empty())
        {
            m_pncMappingObject.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = f_value;
            ret                                                                                               = true;
        }
    }
    else
    {
        // unknown configuration
        nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__}
                                                 << "unknown configuration detected. configPath :" << f_configPath;
        ret = false;
    }

    return ret;
}

} // namespace nm
