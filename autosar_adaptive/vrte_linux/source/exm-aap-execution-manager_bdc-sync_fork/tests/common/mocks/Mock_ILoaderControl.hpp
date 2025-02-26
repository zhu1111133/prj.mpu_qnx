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

#ifndef MOCK_ILOADERCONTROL_HPP_
#define MOCK_ILOADERCONTROL_HPP_

#include "ldr/ILoaderControl.hpp"
#include "gmock/gmock.h"


namespace exm {
namespace testing {

class Mock_ILoaderControl: public ldr::ILoaderControl
{
public:
    MOCK_METHOD1(start, StdReturnType(ldr::ILoaderRegistrar&));
    MOCK_METHOD0(join, StdReturnType());
    MOCK_METHOD0(cancel, StdReturnType());
    MOCK_METHOD2(get_em_sched, StdReturnType(Integer& sch_policy, sched_param& sch_param));
    MOCK_METHOD0(getISecurityPolicy, utils::ISecurityPolicy*());
};

}}

#endif
