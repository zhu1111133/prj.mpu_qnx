//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

// Unit Under Test
#include "ara/com/exceptions.hpp"

#include <string>

//
#include "gtest/gtest.h"

class ApplicationErrorExceptionTest : public ara::com::ApplicationErrorException
{
public:
    const char* what() const noexcept override
    {
        return "ServiceNotAvailableException Message";
    }
};

TEST(ServiceNotAvailableException, CoverageReport)
{
    ara::com::ServiceNotAvailableException service("ServiceNotAvailableException Message");
    std::string msg = service.what();
    ASSERT_EQ(msg, "ServiceNotAvailableException Message");
}

TEST(ApplicationErrorExceptionTest, CoverageReport)
{
    ApplicationErrorExceptionTest app;
}
