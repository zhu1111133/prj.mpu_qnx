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

#include "gtest/gtest.h"
#include <string>

/// @defgroup Exceptions_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Exceptions_UT
///     :id: TS_UT_Exceptions
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of Exceptions.
///
///     **Test Design**
///
///         Construct a new Exceptions instance and call the various member functions.
///
///     .. doxygengroup:: Exceptions_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim

/// @addtogroup Exceptions_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Constructor of ServiceNotAvailableException.**
///
/// **Test Steps**
///  1. Instantiate an exception of type ServiceNotAvailableException
///
/// **Expected Result**
///  1. Expect that the error message (what()) is correct
///
/// @endverbatim
TEST(ServiceNotAvailableException_UT, Constructor)
{
    const std::string errorMessage{"ServiceNotAvailableException Message"};

    ara::com::ServiceNotAvailableException service(errorMessage);
    std::string msg = service.what();
    ASSERT_EQ(msg, errorMessage);
}

/// @addtogroup Exceptions_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Constructor of ApplicationErrorException.**
///
/// **Test Steps**
///  1. Instantiate an exception of type ApplicationErrorException
///
/// **Expected Result**
///  1. Expect that the UT does not crash
///
/// @endverbatim
TEST(ApplicationErrorException_UT, Constructor)
{
    ara::com::ApplicationErrorException app;
}
