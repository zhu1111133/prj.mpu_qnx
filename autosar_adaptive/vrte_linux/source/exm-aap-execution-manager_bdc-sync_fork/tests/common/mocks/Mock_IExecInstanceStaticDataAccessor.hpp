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
/// @file   Mock_IExecInstanceStaticDataAccessor.hpp
/// @brief  Mocking IExecInstanceStaticDataAccessor class
//=============================================================================


#ifndef _MOCK_IEXECINSTANCESTATICDATAACCESSOR_HPP_
#define _MOCK_IEXECINSTANCESTATICDATAACCESSOR_HPP_

#include <stdint.h>

#include "prd_base/IExecInstanceStaticDataAccessor.hpp"
#include "gmock/gmock.h"

#include "utils/StdReturnType.hpp"
#include "utils/AppInstId.hpp"
#include "utils/ProcessStaticAttributes.hpp"

namespace exm {
namespace testing {

class Mock_IExecInstanceStaticDataAccessor : public prd::IExecInstanceStaticDataAccessor {
public:
    MOCK_METHOD2(GetAppInfo, StdReturnType(AppInstId appId, utils::ApplicationInfo& appinfo));
    MOCK_METHOD2(GetExecutableName, StdReturnType(AppInstId appId, utils::exeString& executableName));
    MOCK_METHOD5(GetProcessStaticAttributes, StdReturnType(AppInstId appId, size_t appCwdsize, uint8_t max_arguments, uint8_t max_envvars, utils::ProcessStaticAttributes& attr));
};

}}


#endif
