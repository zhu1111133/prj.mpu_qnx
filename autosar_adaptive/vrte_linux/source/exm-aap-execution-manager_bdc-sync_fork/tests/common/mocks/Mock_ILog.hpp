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

#ifndef MOCK_ILOG_HPP_
#define MOCK_ILOG_HPP_

#include "log/ILog.hpp"
#include "gmock/gmock.h"


namespace exm {
namespace testing {

class Mock_ILog: public log::ILog
{
public:
    MOCK_METHOD2(Log, void(const Severity severity, const log::MessageString& message));
    MOCK_METHOD0(Lock, StdReturnType());
    MOCK_METHOD0(Unlock, StdReturnType());
};

}}

#endif
