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
/// @file      Mock_ManifestFrontEnd.hpp
/// @brief     Mock for the ManifestFrontEnd class
/// @author    Arnaud Riess
//====================================================================================

#ifndef _MOCK_ManifestFrontEnd_HPP_INCLUDED
#define _MOCK_ManifestFrontEnd_HPP_INCLUDED

#include "mfe/ManifestFrontEnd.hpp"
#include "utils/Mutex.hpp"

#include "Mock_IMutex.hpp"
#include "gmock/gmock.h"
#include <stdint.h>

namespace exm
{
namespace testing
{

class Mock_ManifestFrontEnd : public ::exm::mfe::ManifestFrontEnd
{
public:
    Mock_ManifestFrontEnd() : mfe::ManifestFrontEnd(mlock) {}

    MOCK_METHOD3(
            GetFuncGroupState,
            StdReturnType(FuncGroupId funcGroupId, FuncGroupStateId funcGroupStateId, fga::FuncGroupStateArPath& funcGroupStateName));
    MOCK_METHOD2(
            GetAppCurrentStartupConfigurationName,
            StdReturnType(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName& configurationName));
    MOCK_METHOD3(
            GetStartupConfigurationNameFromState,
            StdReturnType(
                    const AppInstId appId,
                    const FuncGroupStateId stateId,
                    cfgldr::IConfigLoaderDriver::ShortName& configurationName));
    MOCK_METHOD2(
            SetAppCurrentStartupConfigurationNameFromStateId,
            StdReturnType(const AppInstId appId, const FuncGroupStateId stateId));

    MOCK_METHOD1(GetAppInstanceByName, ldr::InstanceIf*(const char* name));
    MOCK_METHOD1(FuncGroup_GetOrCreate, FuncGroupId(const char* FG_name));
    MOCK_METHOD2(FuncGroupState_GetOrCreate, FuncGroupStateId(const char* FGState_name, FuncGroupId ReferencedFG_name));
    MOCK_METHOD0(getNewInstance, ldr::InstanceIf*());
    MOCK_METHOD2(getNewInstance, ldr::InstanceIf*(const char* name_, const char* path_));
    MOCK_METHOD1(registerInstance, int32_t(ldr::InstanceIf* inst));
    MOCK_METHOD1(GetFuncGroupId, FuncGroupId(const char* const functionGroup));
    MOCK_METHOD2(GetFuncGroupStateId, FuncGroupStateId(FuncGroupId funcGroupId, const char* const funcGroupState));

    MOCK_METHOD2(GetExecutableName, StdReturnType(AppInstId appid, utils::exeString& exename));
    MOCK_METHOD2(GetExecInstancePath, StdReturnType(AppInstId appid, utils::exeString& path));
    MOCK_METHOD3(GetCurrentWorkingDir, StdReturnType(AppInstId appid, utils::wdString& cwd, size_t arrsize));
    MOCK_METHOD4(GetExecInstanceArgv, StdReturnType(AppInstId appid, char** argv, uint8_t maxargs, uint32_t& argvcount));
    MOCK_METHOD4(GetExecInstanceEnvp, StdReturnType(AppInstId appid, char** envp, uint8_t maxenvs, uint32_t& envcount));
    MOCK_METHOD2(GetExecInstanceAttr, StdReturnType(AppInstId appid, utils::ExecInstanceAttr& info));
    MOCK_METHOD5(
            GetProcessStaticAttributes,
            StdReturnType(
                    AppInstId appid,
                    size_t appCwdsize,
                    uint8_t max_arguments,
                    uint8_t max_envvars,
                    utils::ProcessStaticAttributes& attributes));
    MOCK_METHOD1(GetAppInstanceById, ldr::InstanceIf*(const ldr::id_t id));
    MOCK_METHOD1(GetEmProcessConfig, StdReturnType(cfgldr::EmProcessConfig& emProcessConfig));

    utils::Mutex mlock;
    // Functions for redirection to the real methods
    StdReturnType GetExecutableName_real(AppInstId appid, utils::exeString& exename)
    {
        return exm::mfe::ManifestFrontEnd::GetExecutableName(appid, exename);
    }

    StdReturnType GetProcessStaticAttributes_real(
            AppInstId appid, utils::ProcessStaticAttributes& attributes, prd::ListEnvVariablesAndArguments& listEnvAndArg)
    {
        return exm::mfe::ManifestFrontEnd::GetProcessStaticAttributes(appid, attributes, listEnvAndArg);
    }
    StdReturnType GetEmProcessConfig_real(cfgldr::EmProcessConfig& emProcessConfig)
    {
        return exm::mfe::ManifestFrontEnd::GetEmProcessConfig(emProcessConfig);
    }
};

} // namespace testing
} // namespace exm
#endif
