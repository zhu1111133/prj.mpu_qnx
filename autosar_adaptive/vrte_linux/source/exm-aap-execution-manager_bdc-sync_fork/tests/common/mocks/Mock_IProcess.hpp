//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

//!  \file        Mock_IProcess.hpp
//!  \brief       mocking IProcess class
//!  \copyright   Robert Bosch GmbH 2018
//!  \author

#ifndef TEST_COMPONENT_PRD_MOCKS_MOCK_IPROCESS_HPP_
#define TEST_COMPONENT_PRD_MOCKS_MOCK_IPROCESS_HPP_

#include "gmock/gmock.h"

#include "apl/IProcess.hpp"

namespace exm {
namespace testing {

class Mock_IProcess: public apl::IProcess {
public:
    MOCK_METHOD1(running,     void (const AppInstId appid));
    MOCK_METHOD1(terminating, void (const AppInstId appid));
    MOCK_METHOD3(terminated,  void (AppInstId appid, apl::IProcess::AppTermState status, const siginfo_t* const errorinfo));
};

}}

#endif
