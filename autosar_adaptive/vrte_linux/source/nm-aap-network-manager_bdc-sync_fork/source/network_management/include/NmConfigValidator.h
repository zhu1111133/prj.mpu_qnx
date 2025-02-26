//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef NMCONFIGVALIDATOR_H_INCLUDED
#define NMCONFIGVALIDATOR_H_INCLUDED

#include <ara/core/map.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <config_types.h>
#include <functional>

#define CFG_DELIMITER "." ///< Defines the macro for the ip address delimiter.
#define CFG_MULTICAST_ADDRESS_MAX_RANGE \
    0xEFFFFFFFU ///< Defines the macro for ipv4MulticastIpAddress max range (4026531839 = 239.255.255.255).
#define CFG_MULTICAST_ADDRESS_MIN_RANGE \
    0xE0000000U ///< Defines the macro for ipv4MulticastIpAddress min range (3758096384 = 224.0.0.0).
#define CFG_NW_ADDRESS_MAX_RANGE \
    0xDFFFFFFFU ///< Defines the macro for nmNetworkAddress max range (3758096383 = 223.255.255.255).
#define CFG_NW_ADDRESS_MIN_RANGE 0U         ///< Defines the macro for nmNetworkAddress min range (0.0.0.0).
#define CFG_PNC_IDENTIFIER_MAX_RANGE 511U   ///< Defines the macro for pncIdentifier max range.
#define CFG_PNC_IDENTIFIER_MIN_RANGE 8U     ///< Defines the macro for pncIdentifier min range.
#define CFG_PNC_VECTOR_LENGTH_MAX_RANGE 63U ///< Defines the macro for pncVectorLength max range.
#define CFG_PNC_VECTOR_LENGTH_MIN_RANGE 1U  ///< Defines the macro for pncVectorLength min range.
#define CFG_PNC_VECTOR_OFFSET_MAX_RANGE 63U ///< Defines the macro for pncVectorOffset max range.
#define CFG_PNC_VECTOR_OFFSET_MIN_RANGE 1U  ///< Defines the macro for pncVectorOffset min range.

#define CFG_NUMERIC "0123456789"  ///< Defines the macro for valid numeric characters.
#define CFG_HEX "abcdefABCDEF"    ///< Defines the macro for valid hex characters.
#define CFG_PORT_MAX_RANGE 65535U ///< Defines the macro for max range of udpPort config parameter.
#define BYTE_0 0                  ///< Defines the macro for byte 0.
#define BYTE_1 1                  ///< Defines the macro for byte 1.
#define VALID_OCTET_COUNT 4U      ///< Macro for valid octet count of ip address
#define BYTE_SIZE 8U              ///< Macro for byte size to shift in ip address
#define MAX_VALID_OCTET 0xFF      ///< Macro for maximum value of valid octet

namespace nm
{

///@brief Class for checking NM configuration according to Autosar specifications.
class CNmConfigValidator
{
public:
    CNmConfigValidator();
    virtual ~CNmConfigValidator();
    // rule of five
    CNmConfigValidator(const CNmConfigValidator&)            = delete;
    CNmConfigValidator(CNmConfigValidator&&)                 = delete;
    CNmConfigValidator& operator=(const CNmConfigValidator&) = delete;
    CNmConfigValidator& operator=(CNmConfigValidator&&)      = delete;

    //=============================================================================================
    /// Check configuration value of type int32_t.
    ///
    /// \param[in] f_configPath configuration path
    /// \param[in] f_value configuration value
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    bool checkValidation(const ara::core::String& f_configPath, const int32_t f_value) const;

    //=============================================================================================
    /// Check configuration value of type uint32_t.
    ///
    /// \param[in] f_configPath configuration path
    /// \param[in] f_value configuration value
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    bool checkValidation(const ara::core::String& f_configPath, const uint32_t f_value) const;

    //=============================================================================================
    /// Check configuration value of type double.
    ///
    /// \param[in] f_configPath configuration path
    /// \param[in] f_value configuration value
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    bool checkValidation(const ara::core::String& f_configPath, const double f_value) const;

    //=============================================================================================
    /// Check configuration value of type String.
    ///
    /// \param[in] f_configPath configuration path
    /// \param[in] f_value configuration value
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    bool checkValidation(const ara::core::String& f_configPath, const ara::core::String& f_value) const;

    //=============================================================================================
    /// Check configuration value of type bool.
    ///
    /// \param[in] f_configPath configuration path
    /// \param[in] f_value configuration value
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    bool checkValidation(const ara::core::String& f_configPath, const bool f_value) const;

    //=============================================================================================
    /// Check consistency between parsed configuration value.
    ///
    /// \param[in] f_machineDesign parsed Data of MachineDesign
    /// \param[in] f_nmInstantiation parsed Data of NmInstantiation
    /// \param[in] f_udpNmCluster parsed Data of UdpNmCluster
    /// \param[in] f_system parsed Data of System
    /// \param[in] f_pncMapping parsed Data of PncMapping
    /// \return check result (true: valid, false: invalid)
    ///
    /// This function must be called after parsing the NM configuration file.
    //---------------------------------------------------------------------------------------------
    virtual bool checkValidation(CMachineDesignConfig& f_machineDesign,
                                 ara::core::Vector<CNmInstantiationConfig>& f_nmInstantiation,
                                 ara::core::Vector<CUdpNmClusterConfig>& f_udpNmCluster,
                                 CSystemConfig& f_system,
                                 ara::core::Vector<CPncMappingConfig>& f_pncMapping) const;

protected:
    //=============================================================================================
    /// Check pncPrepareSleepTimer value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkPncPrepareSleepTimer(const double f_value) const;

    //=============================================================================================
    /// Check pnResetTimer value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkPnResetTimer(const double f_value) const;

    //=============================================================================================
    /// Check NmInstantiation.serviceInstanceId value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkServiceInstanceId(const uint32_t) const;

    //=============================================================================================
    /// Check NmInstantiation.partialNetwork.ident value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkPnIdent(const ara::core::String& f_value) const;

    //=============================================================================================
    /// Check NmInstantiation.vlan.ipv4Address value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkVlanIpv4Addr(const ara::core::String& f_value) const;

    //=============================================================================================
    /// Check UdpNmCluster.nmPncParticipation value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkNmPncParticipation(const bool) const;

    //=============================================================================================
    /// Check UdpNmCluster.networkConfiguration.ipv4MulticastIpAddress value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkIpv4MulticastIpAddress(const ara::core::String& f_value) const;

    //=============================================================================================
    /// Check UdpNmCluster.networkConfiguration.udpPort value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkUdpPort(const uint32_t f_value) const;

    //=============================================================================================
    /// Check UdpNmCluster.nmCbvPosition value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkCbvPosition(const int32_t f_value) const;

    //=============================================================================================
    /// Check UdpNmCluster.nmImmediateNmCycleTime value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkNmImmediateNmCycleTime(const double f_value) const;

    //=============================================================================================
    /// Check UdpNmCluster.nmImmediateNmTransmissions value
    ///
    /// \param[in] value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkNmImmediateNmTransmissions(const uint32_t) const;

    //=============================================================================================
    /// Check UdpNmCluster.nmMsgCycleTime value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkNmMsgCycleTime(const double f_value) const;

    //=============================================================================================
    /// Check UdpNmCluster.nmNetworkTimeout value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkNmNetworkTimeout(const double f_value) const;

    //=============================================================================================
    /// Check UdpNmCluster.nmNidPosition value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkNidPosition(const int32_t f_value) const;

    //=============================================================================================
    /// Check UdpNmCluster.nmRepeatMessageTime value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkNmRepeatMessageTime(const double f_value) const;

    //=============================================================================================
    /// Check UdpNmCluster.nmUserDataLength value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkNmUserDataLength(const int32_t f_value) const;

    //=============================================================================================
    /// Check UdpNmCluster.nmUserDataOffset value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkNmUserDataOffset(const uint32_t f_value) const;

    //=============================================================================================
    /// Check UdpNmCluster.nmWaitBusSleepTime value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkNmWaitBusSleepTime(const double f_value) const;

    //=============================================================================================
    /// Check UdpNmCluster.UdpNmNode.nmNodeId value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkNmNodeId(const int32_t f_value) const;

    //=============================================================================================
    /// Check UdpNmCluster.UdpNmNode.allNmMessagesKeepAwake value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkAllNmMessagesKeepAwake(const bool) const;

    //=============================================================================================
    /// Check UdpNmCluster.UdpNmNode.communicationConnector.ipv4Address value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkCommunicationConnectorIpv4Addr(const ara::core::String& f_value) const;

    //=============================================================================================
    /// Check UdpNmCluster.UdpNmNode.nmMsgCycleOffset value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkNmMsgCycleOffset(const double f_value) const;

    //=============================================================================================
    /// Check UdpNmCluster.UdpNmNode.nmPnHandleMultipleNetworkRequests value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkNmPnHandleMultipleNetworkRequests(const bool) const;

    //=============================================================================================
    /// Check pncVectorLength value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkPncVectorLength(const uint32_t f_value) const;

    //=============================================================================================
    /// Check pncVectorOffset value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkPncVectorOffset(const uint32_t f_value) const;

    //=============================================================================================
    /// Check PncMapping.ident value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkPncMappingIdent(const ara::core::String& f_value) const;

    //=============================================================================================
    /// Check PncMapping.physicalChannel.networkEndpoint.ipv4Address value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkPncMappingIpv4Addr(const ara::core::String& f_value) const;

    //=============================================================================================
    /// Check PncMapping.pncIdentifier value
    ///
    /// \param[in] f_value value to be checked
    /// \return check result (true: valid, false: invalid)
    //---------------------------------------------------------------------------------------------
    virtual bool checkPncIdentifier(const uint32_t f_value) const;

private:
    //=============================================================================================
    /// Checks if the ip address is valid and within its range
    ///
    /// \param[in] f_ipAddress ip address to check
    /// \param[in] f_isMulticastAddress whether f_ipAddress is multicast address or not (true: multicast, false: not
    /// multicast) \return True if valid, otherwise False
    ///
    /// isValidAddress() passes the f_ipAddress to convertIpv4AddressFromString() to validate as
    /// ipv4 address. f_ipAddress is then checked if it is within its range according to f_addressType.
    //---------------------------------------------------------------------------------------------
    static bool isValidAddress(const ara::core::String& f_ipAddress, const bool f_isMulticastAddress);

    //=============================================================================================
    /// Converts the ip address to integer notation
    ///
    /// \param[in] f_ipAddress ip address to convert
    /// \param[out] f_isValid true if the ip address is valid, otherwise false
    /// \return uint32_t (converted ip address)
    ///
    /// convertIpv4AddressFromString() is used in isValidAddress() to convert the f_ipAddress string
    /// to integer notation by checking each octet.
    //---------------------------------------------------------------------------------------------
    static uint32_t convertIpv4AddressFromString(const ara::core::String& f_ipAddress, bool& f_isValid);

    //=============================================================================================
    /// Splits the ip address into octets
    ///
    /// \param[in] f_ipAddress ip address to split
    /// \return string vector that contains the octets
    ///
    /// This function is used in convertIpv4AddressFromString() to split ip addresses into octets
    /// for validation. splitIpAddress() uses CFG_DELIMITER to split the ip address into a vector
    /// of string.
    //---------------------------------------------------------------------------------------------
    static ara::core::Vector<ara::core::String> splitIpAddress(const ara::core::String& f_ipAddress);

    //=============================================================================================
    /// Checks if the string is numeric
    ///
    /// \param[in] f_stringValue string to check
    /// \return True if numeric, otherwise False
    ///
    /// isNumber() is used by convertIpv4AddressFromString() on f_ipAddress to validate if each
    /// octet is of numerical value.
    //---------------------------------------------------------------------------------------------
    static bool isNumber(const ara::core::String& f_stringValue);

    //=============================================================================================
    /// Checks if the value is in range
    ///
    /// \param[in] f_min acceptable minimum value
    /// \param[in] f_max acceptable maximum value
    /// \param[in] f_value value to check within the
    /// \return True if within range, otherwise False
    ///
    /// isInRange() checks if value is in range according to minimum and maximum values provided.
    /// This function is used by isValidAddress() to verify if f_ipAddress is within its range.
    //---------------------------------------------------------------------------------------------
    static bool isInRange(const uint32_t f_min, const uint32_t f_max, const uint32_t f_value);

    //=============================================================================================
    /// Checks if The same address is set to the same network handle
    ///
    /// \param[in] f_nmInstantiation struct vector of NmInstantiation
    /// \param[in] f_pncMapping struct vector of PncMapping
    /// \return true if the parameter is invalid, otherwise false
    ///
    /// This function is used by loadConfig () to verify that the same address is set in
    /// the same network handle.
    //---------------------------------------------------------------------------------------------
    static bool checkSameAddressNetworkHandle(const ara::core::Vector<CNmInstantiationConfig>& f_nmInstantiation,
                                              const ara::core::Vector<CPncMappingConfig>& f_pncMapping);

    //=============================================================================================
    /// Validate the cbvposition and nidposition settings
    ///
    /// \param[in, out] f_nidPosition position of node id
    /// \param[in, out] f_cbvPosition position of cbv
    /// \return ok if the parameter is valid, otherwise invalidFormat
    ///
    /// This function is used by loadUdpNmCluster () to validate the cbvposition and nidposition
    /// settings.
    //---------------------------------------------------------------------------------------------
    static bool isValidPosition(const int32_t f_nidPosition, const int32_t f_cbvPosition);

private:
    /* RULECHECKER_comment(1, 1, check_clean_global_namespace, "Already included in the namespace.", false) */
    ara::core::Map<ara::core::String, std::function<bool(const int32_t)>> m_checkFunctionInt32Map;
    /* RULECHECKER_comment(1, 1, check_clean_global_namespace, "Already included in the namespace.", false) */
    ara::core::Map<ara::core::String, std::function<bool(const uint32_t)>> m_checkFunctionUint32Map;
    /* RULECHECKER_comment(1, 1, check_clean_global_namespace, "Already included in the namespace.", false) */
    ara::core::Map<ara::core::String, std::function<bool(const double)>> m_checkFunctionDoubleMap;
    /* RULECHECKER_comment(1, 1, check_clean_global_namespace, "Already included in the namespace.", false) */
    ara::core::Map<ara::core::String, std::function<bool(const ara::core::String&)>> m_checkFunctionStringMap;
    /* RULECHECKER_comment(1, 1, check_clean_global_namespace, "Already included in the namespace.", false) */
    ara::core::Map<ara::core::String, std::function<bool(const bool)>> m_checkFunctionBoolMap;
};

///@brief Classes to customize checks for the Autosar specification
class CNmConfigValidatorExt : public CNmConfigValidator
{
public:
    CNmConfigValidatorExt() : CNmConfigValidator()
    {
    }
};

} // namespace nm

#endif
