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

#ifndef MOCK_IEARLYAPPACCESSOR_HPP_
#define MOCK_IEARLYAPPACCESSOR_HPP_

#include "em_base/IEarlyAppAccessor.hpp"
#include "gmock/gmock.h"


namespace exm {
namespace testing {

class Mock_IEarlyAppAccessor: public exm::em::IEarlyAppAccessor
{
public:
    MOCK_METHOD2(GetListOfAppByRole, StdReturnType(utils::AppRole role, AppInstIds& appInstIds));
    MOCK_METHOD1(GetFullListOfApps, StdReturnType(AppInstIds& appInstIds));
};

}}


#endif // MOCK_IEARLYAPPACCESSOR_HPP_
