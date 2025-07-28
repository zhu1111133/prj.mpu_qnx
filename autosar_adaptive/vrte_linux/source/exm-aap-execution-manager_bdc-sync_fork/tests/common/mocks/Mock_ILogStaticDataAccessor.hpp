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
/// @file   Mock_ILogStaticDataAccessor.hpp
/// @brief  Mocking ILogStaticDataAccessor class
//=============================================================================


#ifndef _MOCK_ILOGSTATICDATAACCESSOR_HPP_
#define _MOCK_ILOGSTATICDATAACCESSOR_HPP_

#include <stdint.h>

#include "log/ILogStaticDataAccessor.hpp"
#include "gmock/gmock.h"

#include "utils/StdReturnType.hpp"
#include "utils/AppInstId.hpp"

namespace exm {
namespace testing {

class Mock_ILogStaticDataAccessor : public log::ILogStaticDataAccessor {
public:
    MOCK_METHOD2(GetProcessName, StdReturnType(AppInstId appId, char** processName));
};

}}


#endif
