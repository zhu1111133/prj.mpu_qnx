/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#define private public
#include "pipc/loan/Creditor.hpp"
#include "pipc/loan/Debitor.hpp"
#include "pipc/loan/SamplePool.hpp"
#undef private
#include "DataContainer.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <iostream>

using TEST_DATA = DataContainer<8U, true>;

using namespace pipc;
using namespace loan;
using namespace ::testing;

namespace test
{
namespace loan_ut
{
/**
 * @brief Test of correct inter-play between the creditor and debitor class.
 */
class Debitor_UT : public ::testing::Test
{
public:
    Debitor_UT()
    {
        samplePool.create(0600);
        debitor.openSampleStorage();
    }

    /** @brief Wrapper to call the mocked function deleter. */
    static void CallDeleter(Debitor_UT* obj, LoanId loanId)
    {
        obj->deleter.Call(loanId);
    }

    /** @brief Some test data. */
    TEST_DATA testData;
    /** @brief Mocked function for the deleter. */
    MockFunction<void(LoanId)> deleter;
    /** @brief The SamplePool. */
    SamplePool<TEST_DATA, 2U> samplePool{"my_topic__my_samples"};
    /** @brief The creditor. */
    Creditor<2U> creditor;
    /** @brief Unit Under Test. */
    Debitor<TEST_DATA, 2U> debitor{"my_topic__my_samples"};
};

/**
 * @test Good case of a single loan and restitute through both logics.
 */
TEST_F(Debitor_UT, LoanRestitute_OK)
{
    // Allocate a sample and loan it
    auto sample = samplePool.allocate();
    ASSERT_TRUE(sample);
    sample->payload[0] = 42;
    auto loanId        = creditor.loan(sample, 1U);
    ASSERT_FALSE(sample);
    // Convert to a loaned sample and check correct functionality
    {
        EXPECT_CALL(deleter, Call(loanId));
        LoanedSamplePtr<TEST_DATA>::deleter_type del{&CallDeleter, this, loanId};
        auto loanedSample = debitor.getSamplePtr(del);
        ASSERT_TRUE(loanedSample);
        ASSERT_EQ(loanedSample->payload[0], 42);
    }
    // Restitute and check destructor has been called
    ASSERT_EQ(creditor.restitute(loanId), ReturnCode::kOk);
    ASSERT_TRUE(samplePool.freeList_.full());
}

/**
 * @test Test the default constructor and the init function.
 */
TEST_F(Debitor_UT, DefaultConstructor_and_init)
{
    // Default constructor
    Debitor<TEST_DATA, 2U> debitor1;
    ASSERT_EQ(debitor1.stride_, sizeof(TEST_DATA));

    // Test init function on the intance created above
    const utils::StringView path("my_topic__my_samples");
    debitor1.init(path);
    ASSERT_EQ(debitor1.sampleStorage_.name_, "/" + path);
}

/**
 * @test Error at converting a loan ID to a loaned sample.
 */
TEST_F(Debitor_UT, getSamplePtr_nOk)
{
    // Use a loan Id with the sample Id out of the storage range , getSamplePtr shall return a nullptr
    LoanId loanId(3);
    LoanedSamplePtr<TEST_DATA>::deleter_type del{&CallDeleter, this, loanId};
    auto loanedSample = debitor.getSamplePtr(del);
    ASSERT_FALSE(loanedSample);
}

} // namespace loan_ut
} // namespace test
