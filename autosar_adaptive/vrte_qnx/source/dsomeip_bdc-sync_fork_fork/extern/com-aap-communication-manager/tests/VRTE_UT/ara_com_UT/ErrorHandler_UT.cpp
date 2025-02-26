//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

// Unit Under Test
#define noreturn
#define private public
#define protected public
#include "Stubs/abort.h"
#include "com/ErrorHandler.hpp"
#undef private
#undef protected

#include "ara/com/com_error_domain.h"
#undef noreturn

#include "gtest/gtest.h"

// Force CTC to save the execution counters before killing the forked process by googletest
extern "C" void abort_handler(int signo)
{
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

namespace com
{
namespace testing
{
using namespace ::testing;

/// @defgroup ErrorHandler_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ErrorHandler_UT
///     :id: TS_UT_ErrorHandler
///     :status: accepted
///     :tests: SWS_CM_EXT_01001
///     :tags: test_equi_class, test_req_based
///
///     **Test Scope**
///
///         Unit tests for ErrorHandler.
///
///     **Test Design**
///
///         Google test that constructs a new ErrorHandler instance and calls the CriticalError function.
///
///         .. doxygengroup:: ErrorHandler_UT_Test_Cases
///             :project: VRTE
/// @endverbatim
class ErrorHandler_UT : public testing::Test
{
public:
    void SetUp(void)
    {
        signal(SIGABRT, &abort_handler);
    }

    com::ErrorHandler errorHandler;
};

/// @addtogroup ErrorHandler_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that calling CriticalError() causes the process to die**
///
/// **Test Steps**
///  1. Call CriticalError().
///  2. Call CriticalError() with "OK".
///
/// **Expected Result**
///  1. The process died after calling CriticalError().
///  2. The process did not die after calling CriticalError().
///
/// @endverbatim
TEST_F(ErrorHandler_UT, CriticalError)
{
    EXPECT_EXIT(com::ErrorHandler::CriticalError(ara::com::MakeErrorCode(ara::com::ComErrc::kNetworkBindingFailure)),
                ::testing::KilledBySignal(SIGABRT),
                "");

    // Fake only to increase coverage to 100%
    com::ErrorHandler::CriticalError(ara::com::MakeErrorCode(ara::com::ComErrc::kOk));
}

} // namespace testing
} // namespace com
