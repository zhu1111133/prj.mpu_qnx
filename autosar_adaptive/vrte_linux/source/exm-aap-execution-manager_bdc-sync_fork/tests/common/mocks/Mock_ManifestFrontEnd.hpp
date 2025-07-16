//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief     
 *  \copyright Robert Bosch GmbH  2021
 *  \author    Anjana Devi Narayanan
 */

#ifndef _MOCK_ManifestFrontEnd_HPP_INCLUDED
#define _MOCK_ManifestFrontEnd_HPP_INCLUDED

#include "mfe/ManifestFrontEnd.hpp"
#include "utils/Mutex.hpp"

#include "mocks/Mock_IMutex.hpp"
#include "gmock/gmock.h"
#include <stdint.h>

namespace exm
{
namespace testing
{

class Mock_ManifestFrontEnd : public ::exm::mfe::ManifestFrontEnd
{
public:
    Mock_ManifestFrontEnd(): mfe::ManifestFrontEnd(mlock){}

    MOCK_METHOD3(GetFuncGroupState, StdReturnType(FuncGroupId funcGroupId, FuncGroupStateId funcGroupStateId, fga::FuncGroupStateName& funcGroupStateName));
    MOCK_METHOD2(GetAppCurrentStartupConfigurationName, StdReturnType(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName& configurationName));
    MOCK_METHOD3(GetStartupConfigurationNameFromState, StdReturnType(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName fgState, cfgldr::IConfigLoaderDriver::ShortName& configurationName));
    MOCK_METHOD2(SetAppCurrentStartupConfigurationNameFromStateName, StdReturnType(const AppInstId appId, cfgldr::IConfigLoaderDriver::ShortName fgState));

    MOCK_METHOD1(GetAppInstanceByName, ldr::InstanceIf*(const char* name));
    MOCK_METHOD1(FuncGroup_GetOrCreate, FuncGroupId(const char* FG_name));
    MOCK_METHOD2(FuncGroupState_GetOrCreate, FuncGroupStateId(const char* FGState_name, FuncGroupId ReferencedFG_name));
    MOCK_METHOD0(getNewInstance, ldr::InstanceIf*());
    MOCK_METHOD2(getNewInstance, ldr::InstanceIf*(const char* name_, const char* path_));
    MOCK_METHOD1(registerInstance, int32_t(ldr::InstanceIf *inst));
    MOCK_METHOD1( GetFuncGroupId, FuncGroupId(const char* const functionGroup));
    MOCK_METHOD2( GetFuncGroupStateId, FuncGroupStateId(FuncGroupId funcGroupId, const char* const funcGroupState));

    MOCK_METHOD2(GetExecutableName, StdReturnType(AppInstId appid, utils::exeString& exename));
    MOCK_METHOD2(GetExecInstancePath, StdReturnType(AppInstId appid, utils::exeString& path));
    MOCK_METHOD3(GetCurrentWorkingDir, StdReturnType(AppInstId appid, utils::wdString& cwd, size_t arrsize));
    MOCK_METHOD4(GetExecInstanceArgv, StdReturnType(AppInstId appid, char** argv, uint8_t maxargs, uint32_t& argvcount));
    MOCK_METHOD4(GetExecInstanceEnvp, StdReturnType(AppInstId appid, char** envp, uint8_t maxenvs, uint32_t& envcount));
    MOCK_METHOD2(GetExecInstanceAttr, StdReturnType(AppInstId appid, utils::ExecInstanceAttr& info));
    MOCK_METHOD5(GetProcessStaticAttributes, StdReturnType(AppInstId appid, size_t appCwdsize, uint8_t max_arguments, uint8_t max_envvars, utils::ProcessStaticAttributes& attributes));
    utils::Mutex mlock;
    // Functions for redirection to the real methods
    StdReturnType GetExecutableName_real(AppInstId appid, utils::exeString& exename)
    {
        return exm::mfe::ManifestFrontEnd::GetExecutableName(appid, exename);
    }

    StdReturnType GetExecInstancePath_real(AppInstId appid, utils::exeString& path)
    {
        return exm::mfe::ManifestFrontEnd::GetExecInstancePath(appid, path);
    }

    StdReturnType GetCurrentWorkingDir_real(AppInstId appid, utils::wdString& cwd, size_t cwdsize)
    {
        return exm::mfe::ManifestFrontEnd::GetCurrentWorkingDir(appid, cwd, cwdsize);
    }

StdReturnType GetExecInstanceArgv_real(AppInstId appid, char** argv, uint8_t arrsize, uint32_t& argvcount)
    {
        return exm::mfe::ManifestFrontEnd::GetExecInstanceArgv(appid, argv, arrsize, argvcount);
    }

    StdReturnType GetExecInstanceEnvp_real(AppInstId appid, char** envp, uint8_t maxenvs, uint32_t& envcount)
    {
        return exm::mfe::ManifestFrontEnd::GetExecInstanceEnvp(appid, envp, maxenvs, envcount);
    }

    StdReturnType GetExecInstanceAttr_real(AppInstId appid, utils::ExecInstanceAttr& info)
    {
        return exm::mfe::ManifestFrontEnd::GetExecInstanceAttr(appid, info);
    }
    StdReturnType GetProcessStaticAttributes_real(AppInstId appid, size_t appCwdsize, uint8_t max_arguments, uint8_t max_envvars, utils::ProcessStaticAttributes& attributes)
    {
        return exm::mfe::ManifestFrontEnd::GetProcessStaticAttributes(appid, appCwdsize, max_arguments, max_envvars, attributes);
    }
};

}
}
#endif