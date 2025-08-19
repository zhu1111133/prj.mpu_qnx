/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Unit Under Test
#define private public
#define protected public
#include "pipc/loan/LoanedSamplePtr.hpp"
#undef private
#undef protected
#include "DataContainer.hpp"

// Other includes
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace pipc::loan;
using namespace ::testing;

namespace test
{
namespace loan_ut
{
/**
 * @brief Basic function test.
 */
class LoanedSamplePtr_UT : public ::testing::Test
{
public:
    using MyLoanedPtr = LoanedSamplePtr<uint32_t>;

    /** @brief Wrapper to call the mocked function deleter. */
    static void CallDeleter(LoanedSamplePtr_UT* obj, LoanId loanId)
    {
        obj->deleter.Call(loanId);
    }

    /** @brief Some test data. */
    LoanId loanId = 42U;
    /** @brief Mocked function for the deleter. */
    MockFunction<void(LoanId)> deleter;
    /** @brief The deleter. */
    MyLoanedPtr::deleter_type del{&CallDeleter, this, loanId};
};

/** @test LoanedSampleDeleter class. */
TEST_F(LoanedSamplePtr_UT, LoanedSampleDeleter)
{
    EXPECT_EQ(del.getLoanId(), loanId);
    EXPECT_CALL(deleter, Call(loanId));
    del(nullptr);
}

} // namespace loan_ut
} // namespace test
