//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

//!  \file        Mock_IExecInfo.hpp
//!  \brief       mocking IExecInfo class
//!  \copyright   Robert Bosch GmbH 2018
//!  \author
//!  \version
//!  \remarks     to be changed by user: no<BR>
//!               platform dependent:    no
//!    <B>Description</B>
//!    - mocking IExecInfo class

#ifndef TEST_COMPONENT_PRD_MOCKS_MOCK_IEXECINFO_HPP_
#define TEST_COMPONENT_PRD_MOCKS_MOCK_IEXECINFO_HPP_

#include "prd_base/IExecInfo.hpp"
#include "gmock/gmock.h"

namespace exm
{
namespace testing
{

class Mock_IExecInfo : public prd::IExecInfo
{
public:
    MOCK_METHOD0(getMutex, utils::Mutex&());
    MOCK_METHOD1(getAppId, AppInstId(pid_t pid));
    MOCK_METHOD2(getPid, StdReturnType(AppInstId appId, pid_t& pid));
    MOCK_METHOD2(setPidUnsafe, StdReturnType(AppInstId appId, pid_t pid));
    MOCK_METHOD1(resetPid, StdReturnType(AppInstId appId));
};
}
}

#endif
