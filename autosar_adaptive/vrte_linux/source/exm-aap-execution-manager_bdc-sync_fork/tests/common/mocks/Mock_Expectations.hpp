//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

//!  \file        Mock_Expectations.hpp
//!  \brief       mocking Expectations class
//!  \copyright   Robert Bosch GmbH 2019
//!  \author
//!  \version
//!  \remarks     to be changed by user: no<BR>
//!               platform dependent:    no
//!    <B>Description</B>
//!    - mocking Expectations class

#ifndef TEST_COMPONENT_PRD_MOCKS_MOCK_EXPECTATIONS_HPP_
#define TEST_COMPONENT_PRD_MOCKS_MOCK_EXPECTATIONS_HPP_

#include "utils/Expectations.hpp"
#include "gmock/gmock.h"


namespace exm {
namespace testing {

class Mock_Expectations: public utils::Expectations
{
public:
    MOCK_METHOD0(BroadcastOneCall, StdReturnType());
};

}}

#endif
