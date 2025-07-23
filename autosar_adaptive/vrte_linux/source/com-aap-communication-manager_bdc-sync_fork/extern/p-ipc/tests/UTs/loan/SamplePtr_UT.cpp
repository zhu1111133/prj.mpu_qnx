/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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
using namespace ::testing;

namespace test
{
namespace loan_ut
{
/**
 * @brief Basic function test.
 */
class SamplePtr_UT : public ::testing::Test
{
public:
    using MySamplePtr = SamplePtr<uint32_t>;

    /** @brief Wrapper to call the mocked function deleter. */
    static ReturnCode CallDeleter(SamplePtr_UT* obj, SampleId sampleId)
    {
        return obj->deleter.Call(sampleId);
    }

    /** @brief Some test data. */
    SampleId sampleId = 42U;
    /** @brief Mocked function for the deleter. */
    MockFunction<ReturnCode(SampleId)> deleter;
    /** @brief The deleter. */
    MySamplePtr::deleter_type del{&CallDeleter, this, sampleId};
};

/** @test SampleDeleter class. */
TEST_F(SamplePtr_UT, SampleDeleter)
{
    EXPECT_EQ(del.getSampleId(), sampleId);
    EXPECT_CALL(deleter, Call(sampleId));
    del(nullptr);
}

} // namespace loan_ut
} // namespace test
