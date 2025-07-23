//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   Mock_ILoaderRegistrar.hpp
/// @brief  Definition of class Mock_ILoaderRegistrar
//=============================================================================

#ifndef _MOCK_INSTANCEIF_HPP_
#define _MOCK_INSTANCEIF_HPP_

#include "gmock/gmock.h"

#include "ldr/InstanceIf.hpp"

namespace exm {
namespace testing {

class Mock_InstanceIf : public ldr::InstanceIf
{
public:
    MOCK_METHOD2(init, int32_t(const char* name_, const char* path_));
    MOCK_METHOD1(reportsProcessState, void(bool isReportingFlag));
    MOCK_METHOD2(setTimeout, void(uint32_t startTimeout, uint32_t stopTimeout));
    MOCK_METHOD0(setOneShot, void());
    MOCK_METHOD0(setRoleAsEarlyProcess, void());
    MOCK_METHOD0(setRoleAsSM, void());
    MOCK_METHOD0(setRoleAsPHM, void());
    MOCK_METHOD0(setRoleAsECUCFG, void());
    MOCK_METHOD2(add_dependency, int8_t(InstanceIf* instance, const ldr::Dependency::Type type));
    MOCK_METHOD2(AddToFunctionGroupState, int32_t(FuncGroupId fgId, FuncGroupStateId stateId));
    MOCK_METHOD2(RemoveFromFunctionGroupState, int32_t(FuncGroupId fgId, FuncGroupStateId stateId));
    MOCK_METHOD1(SetResourceGroup, StdReturnType(ResourceGroupId resGrpId));
    MOCK_METHOD0(GetResourceGroupId, ResourceGroupId());
    MOCK_METHOD2(setCredentials, void(const uid_t uid, const gid_t gid));
    MOCK_METHOD2(setCredentialsByName, int32_t(const char* p_user_name, const char* p_group_name));
    MOCK_METHOD1(pushSupplementaryGroup, StdReturnType(const gid_t gid));
    MOCK_METHOD1(set_qnx_secpol_type, StdReturnType(const char* secpol_type_name_));
    MOCK_METHOD1(setLogTraceDefaultLogLevel, StdReturnType(const char* logTraceDefaultLogLevel_));
    MOCK_METHOD1(setLogTraceFilePath, StdReturnType(const char* logTraceFilePath_));
    MOCK_METHOD1(setLogTraceFileSize, StdReturnType(const char* logTraceFileSize_));
    MOCK_METHOD1(setLogTraceLogMode, StdReturnType(const char* logTraceLogMode_));
    MOCK_METHOD1(setLogTraceProcessDesc, StdReturnType(const char* logTraceProcessDesc_));
    MOCK_METHOD1(setLogTraceProcessId, StdReturnType(const char* logTraceProcessId_));
    MOCK_METHOD1(SetProcessLimit, StdReturnType(const utils::ProcessLimit& plimit));
    MOCK_METHOD1(does_dependency_exist, bool(InstanceIf* inst));
    MOCK_METHOD0(get_dependency_cnt, uint32_t());
    MOCK_METHOD1(get_dependency, ldr::Dependency&(uint32_t deps_idx));
    MOCK_METHOD0(isInstalled, bool());
    MOCK_METHOD1(setExecutableVersion, StdReturnType(const char *exeVersion));
    MOCK_METHOD1(SetProcessExecutionError, StdReturnType(const uint32_t& executionError));
};

}} // namespaces

#endif /* header include protection */
