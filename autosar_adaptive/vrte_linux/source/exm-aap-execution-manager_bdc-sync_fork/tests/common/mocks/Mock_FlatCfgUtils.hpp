//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      Mock_FlatCfgUtils.hpp
/// @brief     Mock for the Flatbuffer Parser class
/// @copyright DENSO Corporation 2022
/// @author    Andreea Matis
//=============================================================================

#ifndef MOCK_FLATCFGUTILS_HPP_INCLUDED
#define MOCK_FLATCFGUTILS_HPP_INCLUDED

#include "gmock/gmock.h"
#include "cfgldr/FlatCfgUtils.hpp"
#include <stdint.h>

namespace exm
{
namespace testing
{

class Mock_FlatCfgUtils : public ::exm::cfgldr::FlatCfgUtils {
    public:
        Mock_FlatCfgUtils() : EcuCfgUtils() {}

        MOCK_METHOD0(LoadConfiguration,
            void());
        MOCK_METHOD0(isOperational,
            bool());    
        MOCK_METHOD1(getModeGroupShortnames,
            StdReturnType(::cfgldr::IConfigLoaderDriver::ShortNames& modeGroupShortnames));
        MOCK_METHOD2(getModeDeclarationsOfModeGroup,
            StdReturnType(const ::cfgldr::IConfigLoaderDriver::ShortName& modeGroupShortname, ::cfgldr::IConfigLoaderDriver::ShortNames& modeDeclarations));
        MOCK_METHOD1(getProcessShortnames,
            StdReturnType(::cfgldr::IConfigLoaderDriver::ShortNames& processShortnames));
        MOCK_METHOD2(getProcessConfig,
            StdReturnType(const ::cfgldr::IConfigLoaderDriver::ShortName& processShortname, ProcessConfig& processConfig));
        MOCK_METHOD3(getStartupConfigEnvVars,
            StdReturnType(const char* const processShortname, const char* const startupConfigShortname, EnvVars& envVars));        
        MOCK_METHOD3(getStartupConfigNodeFromStrings,
            StdReturnType(const char* const processShortname, const char* const startupConfigShortname, const EXMFlatBuffer::ProcessStartupConfig* startupConfig));            
        MOCK_METHOD3(getStartupConfigExecutionDependencies,
            StdReturnType(const char* const processShortname,const char* const startupConfigShortname, Dependencies& deps));
        MOCK_METHOD3(getStartupConfigLimits,
            StdReturnType(const ShortName& processShortname, const ::cfgldr::IConfigLoaderDriver::ShortName& startupConfigShortname, Limits& limits));
        MOCK_METHOD3(getStartupConfigModeDependencies,
            StdReturnType(const char* const processShortname, const char* const startupConfigShortname, FGDependencies& deps));
        MOCK_METHOD3(getStartupConfigOptions,
            StdReturnType(const char* const processShortname, const char* const startupConfigShortname, Options& options));
        MOCK_METHOD3(getStartupConfigScheduling,
            StdReturnType(const ::cfgldr::IConfigLoaderDriver::ShortName& processShortname, const ::cfgldr::IConfigLoaderDriver::ShortName& startupConfigShortname, Scheduling& scheduling));   
        MOCK_METHOD3(getStartupConfigTerminationBehavior,
            StdReturnType(const ::cfgldr::IConfigLoaderDriver::ShortName& processShortname, const ::cfgldr::IConfigLoaderDriver::ShortName& startupConfigShortname, ProcessConfig& processConfigTerminationBhvr));
        MOCK_METHOD2(getStartupConfigShortnamesOfProcess,
            StdReturnType(const ::cfgldr::IConfigLoaderDriver::ShortName& processShortname, ::cfgldr::IConfigLoaderDriver::ShortNames& startupConfigShortnames));
        MOCK_METHOD3(getStartupConfigTimeouts,
            StdReturnType(const ::cfgldr::IConfigLoaderDriver::ShortName& processShortname, const ::cfgldr::IConfigLoaderDriver::ShortName& startupConfigShortname, Timeout& timeouts));
        MOCK_METHOD2(getNumberOfRestartAttempts,
            StdReturnType(const ::cfgldr::IConfigLoaderDriver::ShortName& processShortname, uint32_t& numberOfRestartAttempts));
        MOCK_METHOD3(getStartupConfigExecutionError,
            StdReturnType(const ::cfgldr::IConfigLoaderDriver::ShortName& processShortname, const ::cfgldr::IConfigLoaderDriver::ShortName& startupConfigShortname, uint32_t& executionError));                                                                     
        MOCK_METHOD2(parseAndSplitArguments,
            StdReturnType(const char* input, Options& output));
        }

        void FlatCfgUtils::LoadConfiguration_real(){
            return FlatCfgUtils::LoadConfiguration();
        }

        bool FlatCfgUtils::isOperational_real(){
            return FlatCfgUtils::isOperational();
        }

        StdReturnType getModeGroupShortnames_real(::cfgldr::IConfigLoaderDriver::ShortNames& modeGroupShortnames)
        {
            return FlatCfgUtils::getModeGroupShortnames(modeGroupShortnames);
        }

        StdReturnType getModeDeclarationsOfModeGroup_real(const ::cfgldr::IConfigLoaderDriver::ShortName& modeGroupShortname, ::cfgldr::IConfigLoaderDriver::ShortNames& container){
            return FlatCfgUtils::getModeDeclarationsOfModeGroup(modeGroupShortname, container);
        }

        StdReturnType getProcessShortnames_real(::cfgldr::IConfigLoaderDriver::ShortNames& processShortnames)
        {
            return FlatCfgUtils::getProcessShortnames(processShortnames);
        }

        StdReturnType getProcessConfig_real(const ::cfgldr::IConfigLoaderDriver::ShortName& processShortname, ProcessConfig& processConfig)
        {
            return FlatCfgUtils::getProcessConfig(processShortname, processConfig);
        }

        StdReturnType getStartupConfigEnvVars_real(const char* const processShortname, const char* const startupConfigShortname, EnvVars& envVars){
            return FlatCfgUtils::getStartupConfigEnvVars(processShortname, startupConfigShortname, envVars);
        }

        StdReturnType getStartupConfigNodeFromStrings_real(const char* const processShortname, const char* const startupConfigShortname, const ProcessStartupConfig* startupConfig){
            return FlatCfgUtils::getStartupConfigNodeFromStrings(processShortname, startupConfigShortname, startupConfig);
        }

        StdReturnType getStartupConfigExecutionDependencies_real(const char* const processShortname, const char* const startupConfigShortname, Dependencies& deps){
            return FlatCfgUtils::getStartupConfigExecutionDependencies(processShortname, startupConfigShortname, deps);
        }

        StdReturnType getStartupConfigLimits_real(const ::cfgldr::IConfigLoaderDriver::ShortName& processShortname, const ::cfgldr::IConfigLoaderDriver::ShortName& startupConfigShortname, Limits& limits){
            return FlatCfgUtils::getStartupConfigLimits(processShortname, startupConfigShortname, limits);
        }

        StdReturnType getStartupConfigModeDependencies_real(const char* const processShortname, const char* const startupConfigShortname, FGDependencies& deps){           
            return FlatCfgUtils::getStartupConfigModeDependencies(processShortname, startupConfigShortname, deps);
        }

        StdReturnType getStartupConfigOptions_real(const char* const processShortname, const char* const startupConfigShortname, Options& options){
            return FlatCfgUtils::getStartupConfigOptions(processShortname, startupConfigShortname, options);
        }

        StdReturnType getStartupConfigScheduling_real(const ::cfgldr::IConfigLoaderDriver::ShortName& processShortname, const ::cfgldr::IConfigLoaderDriver::ShortName& startupConfigShortname, Scheduling& scheduling){
            return FlatCfgUtils::getStartupConfigScheduling(processShortname, startupConfigShortname, scheduling);
        }

        StdReturnType getStartupConfigTerminationBehavior_real(const ::cfgldr::IConfigLoaderDriver::ShortName& processShortname, const ::cfgldr::IConfigLoaderDriver::ShortName& startupConfigShortname, ProcessConfig& processConfig){
           return FlatCfgUtils::getStartupConfigTerminationBehavior(processShortname, startupConfigShortname, processConfig);
        }

        StdReturnType getStartupConfigShortnamesOfProcess_real(const ::cfgldr::IConfigLoaderDriver::ShortName& processShortname, ::cfgldr::IConfigLoaderDriver::ShortNames& startupConfigShortnames){
            return FlatCfgUtils::getStartupConfigShortnamesOfProcess(processShortname, startupConfigShortnames);
        }

        StdReturnType getStartupConfigTimeouts_real(const ::cfgldr::IConfigLoaderDriver::ShortName& processShortname, const ::cfgldr::IConfigLoaderDriver::ShortName& startupConfigShortname, Timeout& timeouts){
            return FlatCfgUtils::getStartupConfigTimeouts(processShortname, startupConfigShortname,timeouts);
        }

        StdReturnType getNumberOfRestartAttempts_real(const ::cfgldr::IConfigLoaderDriver::ShortName& processShortname, uint32_t& numberOfRestartAttempts) {
            return FlatCfgUtils::getNumberOfRestartAttempts(processShortname, numberOfRestartAttempts);
        }

        StdReturnType getStartupConfigExecutionError_real(const ::cfgldr::IConfigLoaderDriver::ShortName& processShortname, const ::cfgldr::IConfigLoaderDriver::ShortName& startupConfigShortname, uint32_t& executionError){
            return FlatCfgUtils::getStartupConfigExecutionError(processShortname, startupConfigShortname, executionError);
        }

        StdReturnType parseAndSplitArguments_real(const char* input, Options& output){
            return FlatCfgUtils::parseAndSplitArguments(input, output);
        }
};
}

#endif