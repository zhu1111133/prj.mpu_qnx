//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Unit Under Test
#define private public
#define protected public
#include "pipc/loan/SamplePtr.hpp"
#undef protected
#undef private

// Other includes
#include "pipc/utils/Optional.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace pipc;
using namespace loan;
using namespace internal;
using namespace ::testing;

namespace test
{
namespace loan_ut
{
/// @defgroup SamplePtr_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SamplePtr_UT
///     :id: TS_UT_SamplePtr
///     :status: accepted
///     :tests: SC_PIPC_LOAN
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of SamplePtr.
///
///     **Test Design**
///
///         Construct a new SamplePtr instance, call its methods, and check the results.
///
///     .. doxygengroup:: SamplePtr_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class SamplePtr_UT : public ::testing::Test
{
public:
    using MySamplePtr = SamplePtr<uint32_t>;

    /** @brief Wrapper to call the mocked function deleter. */
    static ReturnCode CallDeleter(SamplePtr_UT& obj, SampleId sampleId)
    {
        return obj.deleter.Call(sampleId);
    }

    /** @brief Some test data. */
    SampleId sampleId = 42U;
    /** @brief Mocked function for the deleter. */
    MockFunction<ReturnCode(SampleId)> deleter;
    /** @brief The deleter. */
    MySamplePtr::deleter_type del{MySamplePtr::deleter_type::Command::create<decltype(&CallDeleter), &CallDeleter>(
                                      *this),
                                  sampleId};
};

/** @test SampleDeleter class. */
TEST_F(SamplePtr_UT, SampleDeleter)
{
    EXPECT_EQ(del.getSampleId(), sampleId);
    EXPECT_CALL(deleter, Call(sampleId));
    del(nullptr);
}

/// @addtogroup SamplePtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: SampleDeleterUntyped cast to SampleDeleter.**
///
/// **Test Steps**
///  1. Value of SampleDeleter is cast to SampleDeleterUntyped, then cast and copied to SampleDeleter value.
///
/// **Expected Result**
///  1. sampleId is copied.
///
/// @endverbatim
TEST_F(SamplePtr_UT, SampleDeleterUntyped)
{
    SampleDeleter<uint32_t> copyDeleter = static_cast<SampleDeleter<uint32_t>&>(static_cast<SampleDeleterUntyped>(del));
    EXPECT_EQ(copyDeleter.getSampleId(), sampleId);
}

} // namespace loan_ut
} // namespace test
