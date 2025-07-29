//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      Mock_FlatCfg.hpp
/// @brief     Mock for the FlatCfg class
/// @author    Arnaud Riess
//====================================================================================

#ifndef _MOCK_FLATCFG_HPP_INCLUDED
#define _MOCK_FLATCFG_HPP_INCLUDED

#include "bosch/vrte/ecucfg/EcuCfgClientInclude.h"
#include "gmock/gmock.h"
#include <stdint.h>

namespace exm
{
namespace testing
{

class Mock_IDataNode : public bosch::vrte::ecucfg::IDataNode
{
public:
    MOCK_CONST_METHOD1(associationExists, bool(int p_associationIndex));
    MOCK_CONST_METHOD1(associationIsValid, bool(int p_associationIndex));
    MOCK_CONST_METHOD1(attributeExists, bool(int p_associationIndex));
    MOCK_CONST_METHOD1(attributeIsEmpty, bool(int p_associationIndex));
    MOCK_CONST_METHOD1(attributeIsInt, bool(int p_associationIndex));
    MOCK_CONST_METHOD1(attributeIsValid, bool(int p_associationIndex));
    MOCK_CONST_METHOD1(containerChildCount, int(int p_associationIndex));
    MOCK_CONST_METHOD1(containerExists, bool(int p_associationIndex));
    MOCK_CONST_METHOD1(getAssociation, const bosch::vrte::ecucfg::IDataNodeAssociation*(int p_associationIndex));
    MOCK_CONST_METHOD1(getAssociationTargetKey, const char*(int p_associationIndex));
    MOCK_CONST_METHOD1(getAssociationTargetNode, const IDataNode*(int p_associationIndex));
    MOCK_CONST_METHOD1(getAttribute, const bosch::vrte::ecucfg::IDataNodeAttribute*(int p_associationIndex));
    MOCK_CONST_METHOD1(getAttributeIntValue, int(int p_associationIndex));
    MOCK_CONST_METHOD1(getAttributeValue, const char*(int p_associationIndex));
    MOCK_CONST_METHOD1(getContainer, const bosch::vrte::ecucfg::IDataNodeContainer*(int p_associationIndex));
    MOCK_CONST_METHOD2(getContainerChildNode, const IDataNode*(int p_associationIndex, const char* p_contextKey));
    MOCK_CONST_METHOD2(getContainerChildNode, const IDataNode*(int p_associationIndex, int p_rowIndex));
    MOCK_CONST_METHOD0(getContextKey, const char*());
    MOCK_CONST_METHOD0(getDataNodeStructure, const bosch::vrte::ecucfg::IDataNodeStructure*());
    MOCK_CONST_METHOD1(getAttributeNumericalValueIndicator, bosch::vrte::ecucfg::IEcuCfgEnums::ValueIndicatorEnum(int p_attributeIndex));
    MOCK_CONST_METHOD1(getAttributeRealValue, double(int p_attributeIndex));
};

class Mock_IDataNodeAttribute : public bosch::vrte::ecucfg::IDataNodeAttribute
{
public:
    MOCK_CONST_METHOD0(getDataNodeAttributeStructure, const bosch::vrte::ecucfg::IDataNodeAttributeStructure*());
    MOCK_CONST_METHOD0(getIntValue, int());
    MOCK_CONST_METHOD0(getValue, const char*());
    MOCK_CONST_METHOD0(isEmpty, bool());
    MOCK_CONST_METHOD0(isInt, bool());
    MOCK_CONST_METHOD0(isValid, bool());
    MOCK_CONST_METHOD0(getNumericalValueIndicator, bosch::vrte::ecucfg::IEcuCfgEnums::ValueIndicatorEnum());
    MOCK_CONST_METHOD0(getRealValue, double());
};

class Mock_IDataNodeContainer : public bosch::vrte::ecucfg::IDataNodeContainer
{
public:
    MOCK_CONST_METHOD0(childCount, int());
    MOCK_CONST_METHOD1(getChildNode, const bosch::vrte::ecucfg::IDataNode*(int p_rowIndex));
    MOCK_CONST_METHOD1(getChildNode, const bosch::vrte::ecucfg::IDataNode*(const char* p_contextKey));
    MOCK_CONST_METHOD0(getDataNodeContainerStructure, const bosch::vrte::ecucfg::IDataNodeContainerStructure*());
};

class Mock_FlatCfgUtils : public ::exm::cfgldr::FlatCfgUtils
{
public:
    Mock_FlatCfgUtils() : FlatCfgUtils() {}

    MOCK_METHOD1(getModeGroupARPaths, StdReturnType(FGsArPathList& modeGroupARPaths));
    MOCK_METHOD1(getModeGroupNodeFromShortname, const bosch::vrte::ecucfg::IDataNode*(const ShortName& shortname));
    MOCK_METHOD2(getModeDeclarationsOfModeGroup, StdReturnType(const AutosarArPath& modeGroupShortname, FGSsArPathList& modeDeclarations));
    MOCK_METHOD1(getProcessShortnames, StdReturnType(ShortNames& processShortnames));
    MOCK_METHOD2(
            getProcessNodeFromShortname, StdReturnType(const ShortName& shortname, const bosch::vrte::ecucfg::IDataNode*& processNode));
    MOCK_METHOD2(
            getStartupConfigShortnamesOfProcess,
            StdReturnType(
                    const cfgldr::FlatCfgUtils::ShortName& processShortname, cfgldr::FlatCfgUtils::ShortNames& startupConfigShortnames));
    MOCK_METHOD2(getProcessConfig, StdReturnType(const ShortName& processShortname, cfgldr::ProcessConfig& processConfig));
    MOCK_METHOD1(getEmProcessConfig, StdReturnType(cfgldr::EmProcessConfig& emProcessConfig));
    MOCK_METHOD2(
            getProcessConfigExecInfo,
            StdReturnType(const bosch::vrte::ecucfg::IDataNode& processNode, cfgldr::ProcessConfig& processConfig));
    MOCK_METHOD2(
            getProcessConfigExecClientInfo,
            StdReturnType(const bosch::vrte::ecucfg::IDataNode& processNode, cfgldr::ProcessConfig& processConfig));
    MOCK_METHOD2(
            getProcessConfigSecurity,
            StdReturnType(const bosch::vrte::ecucfg::IDataNode& processNode, cfgldr::ProcessConfig& processConfig));
    MOCK_METHOD2(
            getProcessConfigSecurityGroups,
            StdReturnType(const bosch::vrte::ecucfg::IDataNode& processNode, cfgldr::ProcessConfig& processConfig));
    MOCK_METHOD3(
            getStartupConfigNodeFromShortnames,
            StdReturnType(
                    const ShortName& processShortname,
                    const ShortName& startupConfigShortname,
                    const bosch::vrte::ecucfg::IDataNode*& startupConfig));
    MOCK_METHOD3(
            getStartupConfigEnvVars,
            StdReturnType(const char* const processShortname, const char* const startupConfigShortname, EnvVars& envVars));
    MOCK_METHOD3(
            getStartupConfigExecutionDependencies,
            StdReturnType(const char* const processShortname, const char* const startupConfigShortname, Dependencies& deps));
    MOCK_METHOD3(
            getStartupConfigLimits,
            StdReturnType(const ShortName& processShortname, const ShortName& startupConfigShortname, Limits& limits));
    MOCK_METHOD3(
            getStartupConfigModeDependencies,
            StdReturnType(const char* const processShortname, const char* const startupConfigShortname, FGDependencies& deps));
    MOCK_METHOD3(
            getStartupConfigOptions,
            StdReturnType(const char* const processShortname, const char* const startupConfigShortname, Options& options));
    MOCK_METHOD3(
            getStartupConfigScheduling,
            StdReturnType(const ShortName& processShortname, const ShortName& startupConfigShortname, cfgldr::Scheduling& scheduling));
    MOCK_METHOD3(
            getStartupConfigTimeouts,
            StdReturnType(const ShortName& processShortname, const ShortName& startupConfigShortname, cfgldr::Timeout& timeouts));
    MOCK_METHOD3(
            getStartupConfigExecutionError,
            StdReturnType(const ShortName& processShortname, const ShortName& startupConfigShortname, uint32_t& error));
    MOCK_METHOD3(
            getStartupConfigTerminationBehavior,
            StdReturnType(
                    const ShortName& processShortname,
                    const ShortName& startupConfigShortname,
                    cfgldr::ProcessConfig& processConfigTerminationBhvr));
    MOCK_METHOD2(parseAndSplitArguments, StdReturnType(const char* input, Options& output));
    MOCK_METHOD0(isOperational, bool());

    // Functions for redirection to the real methods
    StdReturnType getProcessConfig_real(const ShortName& processShortname, cfgldr::ProcessConfig& processConfig)
    {
        return FlatCfgUtils::getProcessConfig(processShortname, processConfig);
    }

    StdReturnType getProcessConfigSecurity_real(const EXMFlatBuffer::Process* processNode, cfgldr::ProcessConfig& processConfig)
    {
        return FlatCfgUtils::getProcessConfigSecurity(processNode, processConfig);
    }

    StdReturnType
    getStartupConfigEnvVars_real(const char* const processShortname, const char* const startupConfigShortname, EnvVars& envVars)
    {
        return FlatCfgUtils::getStartupConfigEnvVars(processShortname, startupConfigShortname, envVars);
    }

    StdReturnType getStartupConfigLimits_real(const ShortName& processShortname, const ShortName& startupConfigShortname, Limits& limits)
    {
        return FlatCfgUtils::getStartupConfigLimits(processShortname, startupConfigShortname, limits);
    }

    StdReturnType getStartupConfigNodeFromShortnames_real(
            const ShortName& processShortname,
            const ShortName& startupConfigShortname,
            const EXMFlatBuffer::ProcessStartupConfig*& startupConfig)
    {
        return FlatCfgUtils::getStartupConfigNodeFromShortnames(processShortname, startupConfigShortname, startupConfig);
    }

    StdReturnType getStartupConfigScheduling_real(
            const ShortName& processShortname, const ShortName& startupConfigShortname, cfgldr::Scheduling& scheduling)
    {
        return FlatCfgUtils::getStartupConfigScheduling(processShortname, startupConfigShortname, scheduling);
    }

    StdReturnType
    getStartupConfigTimeouts_real(const ShortName& processShortname, const ShortName& startupConfigShortname, cfgldr::Timeout& timeouts)
    {
        return FlatCfgUtils::getStartupConfigTimeouts(processShortname, startupConfigShortname, timeouts);
    }
    StdReturnType
    getStartupConfigExecutionError_real(const ShortName& processShortname, const ShortName& startupConfigShortname, uint32_t& error)
    {
        return FlatCfgUtils::getStartupConfigExecutionError(processShortname, startupConfigShortname, error);
    }
    StdReturnType getStartupConfigTerminationBehavior_real(
            const ShortName& processShortname, const ShortName& startupConfigShortname, cfgldr::ProcessConfig& processConfigTerminationBhvr)
    {
        return FlatCfgUtils::getStartupConfigTerminationBehavior(processShortname, startupConfigShortname, processConfigTerminationBhvr);
    }
};

} // namespace testing
} // namespace exm

#endif
