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
#include <algorithm>
#include <cmath>
#include <utility>

namespace nm
{

CNmConfigValidator::CNmConfigValidator()
    : m_checkFunctionInt32Map{{CFG_CBV_POSITION,
                               [this](const int32_t f_value) -> bool { return checkCbvPosition(f_value); }},
                              {CFG_NID_POSITION,
                               [this](const int32_t f_value) -> bool { return checkNidPosition(f_value); }},
                              {CFG_USER_DATA_LENGTH,
                               [this](const int32_t f_value) -> bool { return checkNmUserDataLength(f_value); }},
                              {CFG_NODE_ID, [this](const int32_t f_value) -> bool { return checkNmNodeId(f_value); }}},
      m_checkFunctionUint32Map{
          {CFG_SERVICE_INSTANCE_ID, [this](const uint32_t f_value) -> bool { return checkServiceInstanceId(f_value); }},
          {CFG_MULTICAST_PORT, [this](const uint32_t f_value) -> bool { return checkUdpPort(f_value); }},
          {CFG_IMMEDIATE_NM_TRANSMISSIONS,
           [this](const uint32_t f_value) -> bool { return checkNmImmediateNmTransmissions(f_value); }},
          {CFG_USER_DATA_OFFSET, [this](const uint32_t f_value) -> bool { return checkNmUserDataOffset(f_value); }},
          {CFG_PNC_VECTOR_LENGTH, [this](const uint32_t f_value) -> bool { return checkPncVectorLength(f_value); }},
          {CFG_PNC_VECTOR_OFFSET, [this](const uint32_t f_value) -> bool { return checkPncVectorOffset(f_value); }},
          {CFG_PNC_IDENTIFIER, [this](const uint32_t f_value) -> bool { return checkPncIdentifier(f_value); }}},
      m_checkFunctionDoubleMap{
          {CFG_PNC_PREPARE_SLEEP_TIMER,
           [this](const double f_value) -> bool { return checkPncPrepareSleepTimer(f_value); }},
          {CFG_PN_RESET_TIMER, [this](const double f_value) -> bool { return checkPnResetTimer(f_value); }},
          {CFG_IMMEDIATE_NM_CYCLE_TIME,
           [this](const double f_value) -> bool { return checkNmImmediateNmCycleTime(f_value); }},
          {CFG_MSG_CYCLE_TIME, [this](const double f_value) -> bool { return checkNmMsgCycleTime(f_value); }},
          {CFG_NW_TIMEOUT, [this](const double f_value) -> bool { return checkNmNetworkTimeout(f_value); }},
          {CFG_REPEAT_MSG_TIME, [this](const double f_value) -> bool { return checkNmRepeatMessageTime(f_value); }},
          {CFG_WAIT_BUS_SLEEP_TIME, [this](const double f_value) -> bool { return checkNmWaitBusSleepTime(f_value); }},
          {CFG_CYCLE_OFFSET, [this](const double f_value) -> bool { return checkNmMsgCycleOffset(f_value); }}},
      m_checkFunctionStringMap{
          {CFG_PARTIAL_NETWORK_IDENT,
           [this](const ara::core::String& f_value) -> bool { return checkPnIdent(f_value); }},
          {CFG_VLAN_IPV4_ADDRESS,
           [this](const ara::core::String& f_value) -> bool { return checkVlanIpv4Addr(f_value); }},
          {CFG_MULTICAST_ADDRESS,
           [this](const ara::core::String& f_value) -> bool { return checkIpv4MulticastIpAddress(f_value); }},
          {CFG_CONNECTOR_IPV4_ADDRESS,
           [this](const ara::core::String& f_value) -> bool { return checkCommunicationConnectorIpv4Addr(f_value); }},
          {CFG_PNC_MAPPING_IDENT,
           [this](const ara::core::String& f_value) -> bool { return checkPncMappingIdent(f_value); }},
          {CFG_PNC_MAPPING_IPV4_ADDRESS,
           [this](const ara::core::String& f_value) -> bool { return checkPncMappingIpv4Addr(f_value); }}},
      m_checkFunctionBoolMap{{CFG_NM_PNC_PARTICIPATION,
                              [this](const bool f_value) -> bool { return checkNmPncParticipation(f_value); }},
                             {CFG_ALL_NM_MESSAGES_KEEP_AWAKE,
                              [this](const bool f_value) -> bool { return checkAllNmMessagesKeepAwake(f_value); }},
                             {CFG_PN_HANDLE_MULTIPLE_NETWORK_REQUESTS, [this](const bool f_value) -> bool {
                                  return checkNmPnHandleMultipleNetworkRequests(f_value);
                              }}}

{
}

CNmConfigValidator::~CNmConfigValidator()
{
}

bool CNmConfigValidator::checkValidation(const ara::core::String& f_configPath, const int32_t f_value) const
{
    auto _checkFunc = m_checkFunctionInt32Map.find(f_configPath);
    if (m_checkFunctionInt32Map.end() == _checkFunc)
    {
        return false;
    }
    return _checkFunc->second(f_value);
}

bool CNmConfigValidator::checkValidation(const ara::core::String& f_configPath, const uint32_t f_value) const
{
    auto _checkFunc = m_checkFunctionUint32Map.find(f_configPath);
    if (m_checkFunctionUint32Map.end() == _checkFunc)
    {
        return false;
    }
    return _checkFunc->second(f_value);
}

bool CNmConfigValidator::checkValidation(const ara::core::String& f_configPath, const double f_value) const
{
    auto _checkFunc = m_checkFunctionDoubleMap.find(f_configPath);
    if (m_checkFunctionDoubleMap.end() == _checkFunc)
    {
        return false;
    }
    return _checkFunc->second(f_value);
}

bool CNmConfigValidator::checkValidation(const ara::core::String& f_configPath, const ara::core::String& f_value) const
{
    auto _checkFunc = m_checkFunctionStringMap.find(f_configPath);
    if (m_checkFunctionStringMap.end() == _checkFunc)
    {
        return false;
    }
    return _checkFunc->second(f_value);
}

bool CNmConfigValidator::checkValidation(const ara::core::String& f_configPath, const bool f_value) const
{
    auto _checkFunc = m_checkFunctionBoolMap.find(f_configPath);
    if (m_checkFunctionBoolMap.end() == _checkFunc)
    {
        return false;
    }
    return _checkFunc->second(f_value);
}

/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkValidation(CMachineDesignConfig& f_machineDesign,
                                         ara::core::Vector<CNmInstantiationConfig>& f_nmInstantiation,
                                         ara::core::Vector<CUdpNmClusterConfig>& f_udpNmCluster,
                                         CSystemConfig& f_system,
                                         ara::core::Vector<CPncMappingConfig>& f_pncMapping) const
{
    for (const auto& udpNmCluster : f_udpNmCluster)
    {
        // Varify required only if the value of m_nmPncParticipation is true (that is PN enabled)
        if (udpNmCluster.m_nmPncParticipation)
        {
            // Verify CBV and NID settings
            if (udpNmCluster.m_nmCbvPosition == CFG_OFF_HEX)
            {
                nm::s_logManager.getLogger()->LogFatal()
                    << CLogPrefix{__func__, __FILE__, __LINE__} << "could not load '" << CFG_CBV_POSITION
                    << "' :" << CFG_CBV_POSITION << "is invalid and" << CFG_NM_PNC_PARTICIPATION << "is valid.";
                return false;
            }
            if (f_system.m_pncVectorOffset <= static_cast<uint32_t>(udpNmCluster.m_nmCbvPosition))
            {
                nm::s_logManager.getLogger()->LogFatal()
                    << CLogPrefix{__func__, __FILE__, __LINE__} << "'" << CFG_PNC_VECTOR_OFFSET
                    << "' is less than or equal to '" << CFG_CBV_POSITION << "' {" << CFG_PNC_VECTOR_OFFSET << ":"
                    << f_system.m_pncVectorOffset << "," << CFG_CBV_POSITION << ":" << udpNmCluster.m_nmCbvPosition
                    << "}";
                return false;
            }

            if (udpNmCluster.m_nmNidPosition != CFG_OFF_HEX)
            {
                if (f_system.m_pncVectorOffset <= static_cast<uint32_t>(udpNmCluster.m_nmNidPosition))
                {
                    nm::s_logManager.getLogger()->LogFatal()
                        << CLogPrefix{__func__, __FILE__, __LINE__} << "'" << CFG_PNC_VECTOR_OFFSET
                        << "' is less than or equal to '" << CFG_NID_POSITION << "' {" << CFG_PNC_VECTOR_OFFSET << ":"
                        << f_system.m_pncVectorOffset << "," << CFG_NID_POSITION << ":" << udpNmCluster.m_nmNidPosition
                        << "}";
                    return false;
                }
            }

            // Verify timer settings
            if (f_machineDesign.m_pnResetTimer <= udpNmCluster.m_nmMsgCycleTime)
            {
                nm::s_logManager.getLogger()->LogFatal()
                    << CLogPrefix{__func__, __FILE__, __LINE__} << "'" << CFG_PN_RESET_TIMER
                    << "' is less than or equal to '" << CFG_MSG_CYCLE_TIME << "' {" << CFG_PN_RESET_TIMER << ":"
                    << f_machineDesign.m_pnResetTimer << "," << CFG_MSG_CYCLE_TIME << ":"
                    << udpNmCluster.m_nmMsgCycleTime << "}";
                return false;
            }
            if ((f_machineDesign.m_pncPrepareSleepTimer + f_machineDesign.m_pnResetTimer)
                >= udpNmCluster.m_nmNetworkTimeout)
            {
                nm::s_logManager.getLogger()->LogFatal()
                    << CLogPrefix{__func__, __FILE__, __LINE__} << "'" << CFG_NW_TIMEOUT
                    << "' is less than or equal to the sum '" << CFG_PNC_PREPARE_SLEEP_TIMER << "' and '"
                    << CFG_PN_RESET_TIMER << "' {" << CFG_NW_TIMEOUT << ":" << udpNmCluster.m_nmNetworkTimeout << ","
                    << CFG_PNC_PREPARE_SLEEP_TIMER << ":" << f_machineDesign.m_pncPrepareSleepTimer << ","
                    << CFG_PN_RESET_TIMER << ":" << f_machineDesign.m_pnResetTimer << "}";
                return false;
            }

            if (f_pncMapping.empty())
            {
                nm::s_logManager.getLogger()->LogFatal()
                    << CLogPrefix{__func__, __FILE__, __LINE__} << "could not load '" << CFG_PNC_MAPPING
                    << "' : parameter is not defined.";
                return false;
            }
        }

        // Verify CBV and NID settings
        if (!isValidPosition(udpNmCluster.m_nmNidPosition, udpNmCluster.m_nmCbvPosition))
        {
            nm::s_logManager.getLogger()->LogFatal()
                << CLogPrefix{__func__, __FILE__, __LINE__} << "illegal combination of" << CFG_CBV_POSITION << "("
                << udpNmCluster.m_nmCbvPosition << ") and" << CFG_NID_POSITION << "(" << udpNmCluster.m_nmNidPosition
                << ")";
            return false;
        }

        // Verify settings related to NM message size
        bool isNmMessageEmpty = false;
        if (udpNmCluster.m_nmPncParticipation)
        {
            isNmMessageEmpty = (udpNmCluster.m_nmCbvPosition == CFG_OFF_HEX)
                               && (udpNmCluster.m_nmNidPosition == CFG_OFF_HEX)
                               && (udpNmCluster.m_nmUserDataLength == 0) && (f_system.m_pncVectorLength == 0U);
        }
        else
        {
            isNmMessageEmpty = (udpNmCluster.m_nmCbvPosition == CFG_OFF_HEX)
                               && (udpNmCluster.m_nmNidPosition == CFG_OFF_HEX)
                               && (udpNmCluster.m_nmUserDataLength == 0);
        }
        if (isNmMessageEmpty)
        {
            nm::s_logManager.getLogger()->LogFatal()
                << CLogPrefix{__func__, __FILE__, __LINE__}
                << "NM message payload cannot be empty. Check the setting of" << CFG_CBV_POSITION << "/"
                << CFG_NID_POSITION << "/" << CFG_USER_DATA_LENGTH << "/" << CFG_PNC_VECTOR_LENGTH;
            return false;
        }

        // Verify timer settings
        if (udpNmCluster.m_nmNetworkTimeout <= udpNmCluster.m_nmMsgCycleTime)
        {
            nm::s_logManager.getLogger()->LogFatal()
                << CLogPrefix{__func__, __FILE__, __LINE__} << "'" << CFG_NW_TIMEOUT << "' is less than or equal to '"
                << CFG_MSG_CYCLE_TIME << "' {" << CFG_NW_TIMEOUT << ":" << udpNmCluster.m_nmNetworkTimeout << ","
                << CFG_MSG_CYCLE_TIME << ":" << udpNmCluster.m_nmMsgCycleTime << "}";
            return false;
        }
        if (fmod(udpNmCluster.m_nmNetworkTimeout, udpNmCluster.m_nmMsgCycleTime) != 0.0)
        {
            nm::s_logManager.getLogger()->LogFatal()
                << CLogPrefix{__func__, __FILE__, __LINE__} << "'" << CFG_NW_TIMEOUT << "' is not a multiple of '"
                << CFG_MSG_CYCLE_TIME << "' {" << CFG_NW_TIMEOUT << ":" << udpNmCluster.m_nmNetworkTimeout << ","
                << CFG_MSG_CYCLE_TIME << ":" << udpNmCluster.m_nmMsgCycleTime << "}";
            return false;
        }
        if (fmod(udpNmCluster.m_nmRepeatMessageTime, udpNmCluster.m_nmMsgCycleTime) != 0.0)
        {
            nm::s_logManager.getLogger()->LogFatal()
                << CLogPrefix{__func__, __FILE__, __LINE__} << "'" << CFG_REPEAT_MSG_TIME << "' is not a multiple of '"
                << CFG_MSG_CYCLE_TIME << "' {" << CFG_REPEAT_MSG_TIME << ":" << udpNmCluster.m_nmRepeatMessageTime
                << "," << CFG_MSG_CYCLE_TIME << ":" << udpNmCluster.m_nmMsgCycleTime << "}";
            return false;
        }

        // Verify UdpNmNode settings
        for (const auto& udpNmNode : udpNmCluster.m_udpNmNodeList)
        {
            if (udpNmCluster.m_nmMsgCycleTime <= udpNmNode.m_nmMsgCycleOffset)
            {
                nm::s_logManager.getLogger()->LogFatal()
                    << CLogPrefix{__func__, __FILE__, __LINE__} << "'" << CFG_MSG_CYCLE_TIME
                    << "' is less than or equal to '" << CFG_CYCLE_OFFSET << "' {" << CFG_MSG_CYCLE_TIME << ":"
                    << udpNmCluster.m_nmMsgCycleTime << "," << CFG_CYCLE_OFFSET << ":" << udpNmNode.m_nmMsgCycleOffset
                    << "}";
                return false;
            }
        }
    }

    if (checkSameAddressNetworkHandle(f_nmInstantiation, f_pncMapping))
    {
        return false;
    }

    return true;
}

/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkPncPrepareSleepTimer(const double f_value) const
{
    return (f_value >= 0.0);
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkPnResetTimer(const double f_value) const
{
    return (f_value > 0.0);
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkServiceInstanceId(const uint32_t) const
{
    return true;
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkPnIdent(const ara::core::String& f_value) const
{
    return !f_value.empty();
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkVlanIpv4Addr(const ara::core::String& f_value) const
{
    return isValidAddress(f_value, false);
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkNmPncParticipation(const bool) const
{
    return true;
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkIpv4MulticastIpAddress(const ara::core::String& f_value) const
{
    return isValidAddress(f_value, true);
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkUdpPort(const uint32_t f_value) const
{
    return (f_value <= CFG_PORT_MAX_RANGE);
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkCbvPosition(const int32_t f_value) const
{
    return ((f_value == BYTE_0) || (f_value == BYTE_1) || (f_value == CFG_OFF_HEX));
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkNmImmediateNmCycleTime(const double f_value) const
{
    return (f_value >= 0.0);
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkNmImmediateNmTransmissions(const uint32_t) const
{
    return true;
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkNmMsgCycleTime(const double f_value) const
{
    return (f_value > 0.0);
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkNmNetworkTimeout(const double f_value) const
{
    return (f_value > 0.0);
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkNidPosition(const int32_t f_value) const
{
    return ((f_value == BYTE_0) || (f_value == BYTE_1) || (f_value == CFG_OFF_HEX));
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkNmRepeatMessageTime(const double f_value) const
{
    return (f_value > 0.0);
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkNmUserDataLength(const int32_t f_value) const
{
    // UserData is the setting value specified by OEM.
    // Therefore specific check should be implemented on the CNmConfigValidatorExt.
    return (f_value == 0);
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkNmUserDataOffset(const uint32_t f_value) const
{
    // UserData is the setting value specified by OEM.
    // Therefore specific check should be implemented on the CNmConfigValidatorExt.
    return (f_value == 0U);
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkNmWaitBusSleepTime(const double f_value) const
{
    return (f_value >= 0.0);
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkNmNodeId(const int32_t f_value) const
{
    return (f_value >= 0);
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkAllNmMessagesKeepAwake(const bool) const
{
    return true;
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkCommunicationConnectorIpv4Addr(const ara::core::String& f_value) const
{
    return isValidAddress(f_value, false);
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkNmMsgCycleOffset(const double f_value) const
{
    // NmMsgCycleOffset is currently not supported.
    return (f_value == 0.0);
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkNmPnHandleMultipleNetworkRequests(const bool) const
{
    return true;
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkPncVectorLength(const uint32_t f_value) const
{
    return isInRange(CFG_PNC_VECTOR_LENGTH_MIN_RANGE, CFG_PNC_VECTOR_LENGTH_MAX_RANGE, f_value);
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkPncVectorOffset(const uint32_t f_value) const
{
    return isInRange(CFG_PNC_VECTOR_OFFSET_MIN_RANGE, CFG_PNC_VECTOR_OFFSET_MAX_RANGE, f_value);
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkPncMappingIdent(const ara::core::String& f_value) const
{
    return !f_value.empty();
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkPncMappingIpv4Addr(const ara::core::String& f_value) const
{
    return isValidAddress(f_value, false);
}
/* RULECHECKER_comment(1, 1, check_member_function_missing_static, "To be designed to override to OEM specifications.", true) */
bool CNmConfigValidator::checkPncIdentifier(const uint32_t f_value) const
{
    return isInRange(CFG_PNC_IDENTIFIER_MIN_RANGE, CFG_PNC_IDENTIFIER_MAX_RANGE, f_value);
}

bool CNmConfigValidator::isValidAddress(const ara::core::String& f_ipAddress, const bool f_isMulticastAddress)
{
    if (f_ipAddress.empty())
    {
        return false;
    }

    bool isValidAddressResult{false};
    uint32_t ipAddress{convertIpv4AddressFromString(f_ipAddress, isValidAddressResult)};

    if (isValidAddressResult)
    {
        if (f_isMulticastAddress)
        {
            isValidAddressResult = isInRange(CFG_MULTICAST_ADDRESS_MIN_RANGE,
                                             CFG_MULTICAST_ADDRESS_MAX_RANGE,
                                             ipAddress);
        }
        else
        {
            isValidAddressResult = isInRange(CFG_NW_ADDRESS_MIN_RANGE, CFG_NW_ADDRESS_MAX_RANGE, ipAddress);
        }
    }
    return isValidAddressResult;
}

uint32_t CNmConfigValidator::convertIpv4AddressFromString(const ara::core::String& f_ipAddress, bool& f_isValid)
{
    uint32_t ipAddress{0U};
    ara::core::Vector<ara::core::String> octetList = splitIpAddress(f_ipAddress);

    f_isValid = true;

    if (octetList.size() == VALID_OCTET_COUNT)
    {
        uint32_t iterator{1U};

        for (ara::core::String octet : octetList)
        {
            int octetValue{0};

            if (!isNumber(octet))
            {
                ipAddress = 0U;
                f_isValid = false;
                break;
            }

            octetValue = ara::core::stoi(octet.c_str());
            if (octetValue > MAX_VALID_OCTET)
            {
                ipAddress = 0U;
                f_isValid = false;
                break;
            }

            ipAddress |= static_cast<uint32_t>(octetValue);
            if (iterator < VALID_OCTET_COUNT)
            {
                ipAddress = ipAddress << BYTE_SIZE;
                iterator++;
            }
        }
    }
    else
    {
        f_isValid = false;
    }

    return ipAddress;
}

ara::core::Vector<ara::core::String> CNmConfigValidator::splitIpAddress(const ara::core::String& f_ipAddress)
{
    size_t startPosition = 0U;
    ara::core::Vector<ara::core::String> ipAddressList;

    size_t delimiterPosition = f_ipAddress.find(CFG_DELIMITER);

    while (delimiterPosition != ara::core::String::npos)
    {
        ipAddressList.emplace_back(f_ipAddress.substr(startPosition, delimiterPosition - startPosition));
        ++delimiterPosition;
        startPosition     = delimiterPosition;
        delimiterPosition = f_ipAddress.find(CFG_DELIMITER, delimiterPosition);
    }

    ipAddressList.emplace_back(f_ipAddress.substr(startPosition, f_ipAddress.length()));

    return ipAddressList;
}

bool CNmConfigValidator::isNumber(const ara::core::String& f_stringValue)
{
    return (!f_stringValue.empty()) && (f_stringValue.find_first_not_of(CFG_NUMERIC) == ara::core::String::npos);
}

bool CNmConfigValidator::isInRange(const uint32_t f_min, const uint32_t f_max, const uint32_t f_value)
{
    return ((f_value >= f_min) && (f_value <= f_max));
}

bool CNmConfigValidator::checkSameAddressNetworkHandle(const ara::core::Vector<CNmInstantiationConfig>& f_nmInstantiation,
                                                       const ara::core::Vector<CPncMappingConfig>& f_pncMapping)
{
    ara::core::Vector<ara::core::String> nmInstantiationIpAddressList;

    for (auto& nmInstantiation : f_nmInstantiation)
    {
        for (auto& partialNetwork : nmInstantiation.m_partialNetworkList)
        {
            for (auto& pncMapping : f_pncMapping)
            {
                if (partialNetwork.m_ident == pncMapping.m_ident)
                {
                    for (auto& physicalChannel : pncMapping.m_physicalChannelList)
                    {
                        for (auto& networkEndpoint : physicalChannel.m_networkEndpointList)
                        {
                            nmInstantiationIpAddressList.push_back(networkEndpoint.m_ipv4Address);
                        }
                    }
                }
            }
        }

        for (auto& vlanList : nmInstantiation.m_vlanList)
        {
            nmInstantiationIpAddressList.push_back(vlanList.m_ipv4Address);
        }

        for (size_t i = 0U; i < nmInstantiationIpAddressList.size(); i++)
        {
            auto itr = std::find(nmInstantiationIpAddressList.begin() + static_cast<int64_t>(i) + 1,
                                 nmInstantiationIpAddressList.end(),
                                 nmInstantiationIpAddressList[i]);
            if (itr != nmInstantiationIpAddressList.end())
            {
                nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__}
                                                         << "The same address is set to the same network handle. ("
                                                         << nmInstantiationIpAddressList[i] << ")";
                return true;
            }
        }
        nmInstantiationIpAddressList.clear();
    }
    return false;
}

bool CNmConfigValidator::isValidPosition(const int32_t f_nidPosition, const int32_t f_cbvPosition)
{
    ara::core::Vector<std::pair<int32_t, int32_t>> validCombinationOfPosition = {std::make_pair(CFG_OFF_HEX,
                                                                                                CFG_OFF_HEX),
                                                                                 std::make_pair(BYTE_0, BYTE_1),
                                                                                 std::make_pair(BYTE_1, BYTE_0),
                                                                                 std::make_pair(CFG_OFF_HEX, BYTE_0),
                                                                                 std::make_pair(BYTE_0, CFG_OFF_HEX),
                                                                                 std::make_pair(CFG_OFF_HEX, BYTE_1),
                                                                                 std::make_pair(BYTE_1, CFG_OFF_HEX)};

    auto itr = std::find(validCombinationOfPosition.begin(),
                         validCombinationOfPosition.end(),
                         std::make_pair(f_nidPosition, f_cbvPosition));
    return (validCombinationOfPosition.end() != itr);
}

} // namespace nm
