//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef NMJSONSTORERIMP_H_INCLUDED
#define NMJSONSTORERIMP_H_INCLUDED

#include "json/json_storer_interface.h"
#include <LogManager.h>
#include <NmConfigDefaultValueProvider.h>
#include <NmConfigValidator.h>
#include <ara/core/map.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <cmath>
#include <config_types.h>
#include <functional>
#include <limits>

#define HEX_PREFIX_LENGTH 2U ///< Macro for prefix length to be used in validating hexadecimal values
#define HEX_BASE 16          ///< Macro for base parameter of hexadecimal conversion using strtoul

namespace nm
{

/// @brief Enum class that defines the internal type of NM configuration
enum class ENmConfigValueType : std::uint32_t
{
    nmInt32,
    nmUint32,
    nmDouble,
    nmString,
    nmBool,
    nmObject,
    nmArray,
};

/// @brief Enum class that defines the parsing state of NM configuration
enum class ENmConfigParseState : std::uint32_t
{
    notParsed,
    valid,
    invalid,
};

/// @brief Class for storing NM configuration information
class CNmConfigValueInfo
{
public:
    CNmConfigValueInfo()
        : m_type(ENmConfigValueType::nmInt32), m_isOptional(false), m_parseState(ENmConfigParseState::notParsed)
    {
    }

    CNmConfigValueInfo(const CNmConfigValueInfo& f_obj)
        : m_type(f_obj.m_type), m_isOptional(f_obj.m_isOptional), m_parseState(f_obj.m_parseState)
    {
    }

    CNmConfigValueInfo(ENmConfigValueType f_type, bool f_isOptional)
        : m_type(f_type), m_isOptional(f_isOptional), m_parseState(ENmConfigParseState::notParsed)
    {
    }

    // rule of five
    ~CNmConfigValueInfo()                                    = default;
    CNmConfigValueInfo(CNmConfigValueInfo&&)                 = delete;
    CNmConfigValueInfo& operator=(const CNmConfigValueInfo&) = delete;
    CNmConfigValueInfo& operator=(CNmConfigValueInfo&&)      = delete;

public:
    /* RULECHECKER_comment(1, 3, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    ENmConfigValueType m_type;
    bool m_isOptional;
    ENmConfigParseState m_parseState;
};

/// @brief Implimentation of JsonStorerInterface
class CNmJsonStorerImp : public bosch::vrte::json::JsonStorerInterface
{
public:
    CNmJsonStorerImp(const CNmConfigValidator& f_configValidator,
                     const CNmConfigDefaultValueProvider& f_configDefaultValueProvider,
                     CMachineDesignConfig& f_machineDesign,
                     ara::core::Vector<CNmInstantiationConfig>& f_nmInstantiation,
                     ara::core::Vector<CUdpNmClusterConfig>& f_udpNmCluster,
                     CSystemConfig& f_system,
                     ara::core::Vector<CPncMappingConfig>& f_pncMapping);
    ~CNmJsonStorerImp() override;
    // rule of five
    CNmJsonStorerImp()                                   = delete;
    CNmJsonStorerImp(const CNmJsonStorerImp&)            = delete;
    CNmJsonStorerImp(CNmJsonStorerImp&&)                 = delete;
    CNmJsonStorerImp& operator=(const CNmJsonStorerImp&) = delete;
    CNmJsonStorerImp& operator=(CNmJsonStorerImp&&)      = delete;

    // The following functions is interfaces defined by JsonStorerInterface
    bool CreateAndEnterSubnodeArrayToObject(const char* name) noexcept override;
    bool CreateAndEnterSubnodeObjectToObject(const char* name) noexcept override;
    bool CreateAndEnterSubnodeObjectToArray() noexcept override;
    bool CreateAndEnterSubnodeArrayToArray() noexcept override;
    bool CloseArrayAndLeaveSubnode() noexcept override;
    bool CloseObjectAndLeaveSubnode() noexcept override;
    bool AddInt32ToObject(const char* name, const int32_t value) noexcept override;
    bool AddDoubleToObject(const char* name, const double value) noexcept override;
    bool AddStringToObject(const char* name, const char* value) noexcept override;
    bool AddBoolToObject(const char* name, const bool value) noexcept override;
    /* RULECHECKER_comment(1, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA. It is also allowed in the A0-1-5 example.", false) */
    bool AddNullToObject(const char*) noexcept override;
    /* RULECHECKER_comment(1, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA. It is also allowed in the A0-1-5 example.", false) */
    bool AddInt32ToArray(const int32_t) noexcept override;
    /* RULECHECKER_comment(1, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA. It is also allowed in the A0-1-5 example.", false) */
    bool AddDoubleToArray(const double) noexcept override;
    /* RULECHECKER_comment(1, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA. It is also allowed in the A0-1-5 example.", false) */
    bool AddStringToArray(const char*) noexcept override;
    /* RULECHECKER_comment(1, 1, check_parameter_name_match, "The relationship between base and derived classes is not mentioned in MISRA. It is also allowed in the A0-1-5 example.", false) */
    bool AddBoolToArray(const bool) noexcept override;
    bool AddNullToArray() noexcept override;

    //=============================================================================================
    /// Completes configuration values not specified in the NM configuration file
    ///
    /// \return completion result (true: success, false: failure)
    ///
    /// This function must be called after parsing the NM configuration file.
    //---------------------------------------------------------------------------------------------
    bool complementUnspecifiedConfigs();

public:
    /* RULECHECKER_comment(1, 10, check_non_private_non_pod_field, "Making member variables private and implementing Setter/Getter will increase complexity and decrease performance.", true) */
    /// A CMachineDesignConfig struct containing the config parameters of MachineDesign.
    CMachineDesignConfig& m_machineDesignObject;
    /// A CNmInstantiationConfig struct vector containing the config parameters of NmInstantiation.
    ara::core::Vector<CNmInstantiationConfig>& m_nmInstantiationObject;
    /// A CUdpNmClusterConfig struct vector containing the config parameters of UdpNmCluster.
    ara::core::Vector<CUdpNmClusterConfig>& m_udpNmClusterObject;
    /// A CSystemConfig struct containing the config parameters of System.
    CSystemConfig& m_systemObject;
    /// A CPncMappingConfig struct vector containing the config parameters of PncMapping.
    ara::core::Vector<CPncMappingConfig>& m_pncMappingObject;

private:
    //=============================================================================================
    /// Create a string representing the configuration node path
    ///
    /// \param[in] f_parentPath parent path of f_nodeName
    /// \param[in] f_nodeName configuration node name
    /// \return configuration node path
    //---------------------------------------------------------------------------------------------
    static ara::core::String createNodePath(const ara::core::String& f_parentPath, const char* f_nodeName);

    //=============================================================================================
    ///  Append the string specified in the argument to current parse position
    ///
    /// \param[in] f_name json node name
    //---------------------------------------------------------------------------------------------
    void addToCurrentNodePath(const char* f_name);

    //=============================================================================================
    ///  Move up current parse position
    //---------------------------------------------------------------------------------------------
    void popFromCurrentNodePath();

    //=============================================================================================
    /// Get child nodes of the specified configuration
    ///
    /// \param[in] f_configPath configuration path
    /// \param[in] f_depth depth of child node
    /// \param[out] f_childPathList child nodes of f_configPath
    //---------------------------------------------------------------------------------------------
    void getChildPath(const ara::core::String& f_configPath,
                      uint16_t f_depth,
                      ara::core::Vector<const ara::core::String*>& f_childPathList);

    //=============================================================================================
    /// Get list of root node path of NM configuration
    ///
    /// \param[out] f_rootConfigPathList list of root node path
    //---------------------------------------------------------------------------------------------
    void getRootConfigPath(ara::core::Vector<const ara::core::String*>& f_rootConfigPathList);

    //=============================================================================================
    /// Checks if the first argument string starts with the second argument string
    ///
    /// \param[in] f_string string to be checked
    /// \param[in] f_prefix prefix string
    /// \return check result (true: is started, false: is not started)
    //---------------------------------------------------------------------------------------------
    static bool startsWith(const ara::core::String& f_string, const ara::core::String& f_prefix);

    //=============================================================================================
    /// Add array element to container of NM configuration
    ///
    /// \param[in] f_arrayPath configuration node path
    /// \return result (true: success, false: failure)
    //---------------------------------------------------------------------------------------------
    bool addArrayElement(const ara::core::String& f_arrayPath);

    //=============================================================================================
    /// Remove array element from container of NM configuration
    ///
    /// \param[in] f_arrayPath configuration node path
    /// \return result (true: success, false: failure)
    //---------------------------------------------------------------------------------------------
    bool removeArrayElement(const ara::core::String& f_arrayPath);

    //=============================================================================================
    /// Checks whether an array has elements
    ///
    /// \param[in] f_arrayPath array path to be checked
    /// \return result (true: has element, false: no elements)
    //---------------------------------------------------------------------------------------------
    bool hasArrayElement(const ara::core::String& f_arrayPath);

    //=============================================================================================
    /// Complement unspecified configuration with default values and then checks the result of parsing
    ///
    /// \param[in] f_configPathList list of configuration path
    /// \return result (true: success, false: failure)
    //---------------------------------------------------------------------------------------------
    bool complementAndCheckParsingResult(const ara::core::Vector<const ara::core::String*>& f_configPathList);

    //=============================================================================================
    /// Set default value of NM configurations
    ///
    /// \param[in] f_configPath configuration node path
    /// \param[in] f_configInfo configuration info of f_configPath
    /// \return result (true: success, false: failure)
    //---------------------------------------------------------------------------------------------
    bool setDefaultValue(const ara::core::String& f_configPath, const CNmConfigValueInfo& f_configInfo);

    //=============================================================================================
    /// Set default value of NM configurations
    ///
    /// \param[in] f_configPath configuration node path
    /// \return result (true: success, false: failure)
    //---------------------------------------------------------------------------------------------
    template<typename ValueType>
    bool setDefaultValue(const ara::core::String& f_configPath)
    {
        bool ret = false;
        ValueType defaultValue;
        if (m_configDefaultValueProvider.getDefaultValue(f_configPath, defaultValue))
        {
            ret = setValue(f_configPath, defaultValue);
        }

        return ret;
    }

    //=============================================================================================
    /// Set value of NM configurations of type int32_t to configuration container
    ///
    /// \param[in] f_configPath configuration node path
    /// \param[in] f_value value of configuration
    /// \return result (true: success, false: failure)
    //---------------------------------------------------------------------------------------------
    bool setValue(const ara::core::String& f_configPath, const int32_t f_value);

    //=============================================================================================
    /// Set value of NM configurations of type uint32_t to configuration container
    ///
    /// \param[in] f_configPath configuration node path
    /// \param[in] f_value value of configuration
    /// \return result (true: success, false: failure)
    //---------------------------------------------------------------------------------------------
    bool setValue(const ara::core::String& f_configPath, const uint32_t f_value);

    //=============================================================================================
    /// Set value of NM configurations of type double to configuration container
    ///
    /// \param[in] f_configPath configuration node path
    /// \param[in] f_value value of configuration
    /// \return result (true: success, false: failure)
    //---------------------------------------------------------------------------------------------
    bool setValue(const ara::core::String& f_configPath, const double f_value);

    //=============================================================================================
    /// Set value of NM configurations of type bool to configuration container
    ///
    /// \param[in] f_configPath configuration node path
    /// \param[in] f_value value of configuration
    /// \return result (true: success, false: failure)
    //---------------------------------------------------------------------------------------------
    bool setValue(const ara::core::String& f_configPath, const bool f_value);

    //=============================================================================================
    /// Set value of NM configurations of type String to configuration container
    ///
    /// \param[in] f_configPath configuration node path
    /// \param[in] f_value value of configuration
    /// \return result (true: success, false: failure)
    //---------------------------------------------------------------------------------------------
    bool setValue(const ara::core::String& f_configPath, const ara::core::String& f_value);

    //=============================================================================================
    /// Set value of NM configurations (validate before setting values)
    ///
    /// \param[in] f_configPath configuration node path
    /// \param[in] f_value value of configuration
    /// \return result (true: success, false: failure)
    //---------------------------------------------------------------------------------------------
    template<typename ValueType>
    bool addValueToObject(const ara::core::String& f_configPath, const ValueType f_value)
    {
        bool ret = false;
        if (m_configValidator.checkValidation(f_configPath, f_value))
        {
            ret = setValue(f_configPath, f_value);
        }

        return ret;
    }

    //=============================================================================================
    /// Set value of NM configurations of numeric type to configuration container
    ///
    /// \param[in] f_name configuration node name
    /// \param[in] f_value value of configuration
    /// \return result (true: success, false: failure)
    //---------------------------------------------------------------------------------------------
    template<typename ValueType>
    bool addNumericValueToObject(const char* f_name, const ValueType f_value)
    {
        // create target config path
        ara::core::String configPath = createNodePath(m_currentNodePath, f_name);
        // get config info
        auto configInfo = m_parsedConfigInfoMap.find(configPath);
        if (m_parsedConfigInfoMap.end() == configInfo)
        {
            nm::s_logManager.getLogger()->LogFatal() << CLogPrefix{__func__, __FILE__, __LINE__}
                                                     << "unknown configuration detected. configPath :" << configPath;
            return false;
        }
        if (configInfo->second.m_parseState != ENmConfigParseState::notParsed)
        {
            nm::s_logManager.getLogger()->LogFatal()
                << CLogPrefix{__func__, __FILE__, __LINE__}
                << "this configuration is alread parsed. configPath :" << configPath;
            return false;
        }

        bool ret = false;
        switch (configInfo->second.m_type)
        {
        case ENmConfigValueType::nmInt32:
            if (isInteger(static_cast<double>(f_value))
                && (static_cast<double>(f_value) >= static_cast<double>(std::numeric_limits<int32_t>::min()))
                && (static_cast<double>(f_value) <= static_cast<double>(std::numeric_limits<int32_t>::max())))
            {
                ret = addValueToObject<int32_t>(configPath, static_cast<int32_t>(f_value));
            }
            break;
        case ENmConfigValueType::nmUint32:
            if (isInteger(static_cast<double>(f_value))
                && (static_cast<double>(f_value) >= static_cast<double>(std::numeric_limits<uint32_t>::min()))
                && (static_cast<double>(f_value) <= static_cast<double>(std::numeric_limits<uint32_t>::max())))
            {
                ret = addValueToObject<uint32_t>(configPath, static_cast<uint32_t>(f_value));
            }
            break;
        case ENmConfigValueType::nmDouble:
            ret = addValueToObject<double>(configPath, static_cast<double>(f_value));
            break;
        default:
            ret = false;
            break;
        }

        if (!ret)
        {
            if (setDefaultValue(configPath, configInfo->second))
            {
                nm::s_logManager.getLogger()->LogWarn()
                    << CLogPrefix{__func__, __FILE__, __LINE__} << "could not load '" << configPath
                    << "' : value is invalid. (" << f_value << ")"
                    << ", default value is set";
                ret = true;
            }
            else
            {
                nm::s_logManager.getLogger()->LogFatal()
                    << CLogPrefix{__func__, __FILE__, __LINE__} << "could not load '" << configPath
                    << "' : value is invalid. (" << f_value << ")";
                ret = false;
            }
        }

        /* RULECHECKER_comment(1, 1, check_enum_usage, "Enum value is not used in operand of operation.", false) */
        configInfo->second.m_parseState = ret ? ENmConfigParseState::valid : ENmConfigParseState::invalid;
        return ret;
    }

    //=============================================================================================
    /// Retrieves the int from the specified hex parameter
    ///
    /// \param[in] f_stringValue string that contains hex value
    /// \param[out] f_isValid true if successful, otherwise false
    /// \return retrieved ValueType value
    ///
    /// getValueFromHexString() is used to retrieve the int from a string with a valid hex value,
    /// upon validation of isHex(). getValueFromHexString() is used on arithmetic type.
    //---------------------------------------------------------------------------------------------
    template<typename ValueType>
    static ValueType getValueFromHexString(const ara::core::String& f_stringValue, bool& f_isValid)
    {
        ValueType resultValue;
        char* endPtr;
        f_isValid = true;

        if ((f_stringValue.empty()) || (!isHex(f_stringValue)))
        {
            f_isValid = false;
            return static_cast<ValueType>(0);
        }

        errno = 0;
        if (std::is_signed<ValueType>::value)
        {
            resultValue = static_cast<ValueType>(strtol(f_stringValue.c_str(), &endPtr, HEX_BASE));
        }
        else
        {
            resultValue = static_cast<ValueType>(strtoul(f_stringValue.c_str(), &endPtr, HEX_BASE));
        }
        if ((errno != 0) || (*endPtr != '\0'))
        {
            f_isValid = false;
        }

        return resultValue;
    }

    //=============================================================================================
    /// Checks if the string is in hex format
    ///
    /// \param[in] f_stringValue string to check
    /// \return True if hexadecimal, otherwise False
    ///
    /// isHex() is used on config parameters that accepts values in hex format, i.e., nmNodeId,
    /// nmCbvPosition, and nmNidPosition.
    //---------------------------------------------------------------------------------------------
    static bool isHex(const ara::core::String& f_stringValue)
    {
        bool isHexResult{false};

        if (f_stringValue.length() > HEX_PREFIX_LENGTH)
        {
            if (f_stringValue.substr(HEX_PREFIX_LENGTH)
                    .find_first_not_of(ara::core::String(CFG_NUMERIC) + ara::core::String(CFG_HEX))
                == ara::core::String::npos)
            {
                isHexResult = ((f_stringValue[0U] == '0') && ((f_stringValue[1U] == 'x') || (f_stringValue[1U] == 'X')));
            }
        }

        return isHexResult;
    }

    //=============================================================================================
    /// Checks if a number of type double is an integer or not
    ///
    /// \param[in] f_value value to be checked
    /// \return result (true: is integer, false: is not integer)
    //---------------------------------------------------------------------------------------------
    static bool isInteger(const double f_value)
    {
        return std::floor(f_value) == f_value;
    }

private:
    ara::core::String m_currentNodePath;
    ara::core::Map<ara::core::String, CNmConfigValueInfo> m_parsedConfigInfoMap;
    const CNmConfigValidator& m_configValidator;
    const CNmConfigDefaultValueProvider& m_configDefaultValueProvider;
};
} // namespace nm

#endif
