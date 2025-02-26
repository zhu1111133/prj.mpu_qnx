//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Note: Loan_UT intends to use Stub_atomic instead of std::atomic.
// But there are the cases in which the other UT uses std::atomic
// activates std::atomic in Loan.hpp through Loan_UT.
// The size of std::atomic and of Stub_atomic is different, so it causes
// Loan_UT fail by the address gap defined variable after the atomic value.
// Therefore, the UTs using Loan.hpp needs to use Stub_atomic
// intead of std::atomic to avoid the fail.
#include "stubs/Stub_atomic.hpp"
#define atomic Stub_atomic
#define private public
#include "pipc/loan/Creditor.hpp"
#include "pipc/loan/Debitor.hpp"
#undef atomic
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
/// @defgroup Debitor_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Debitor_UT
///     :id: TS_UT_Debitor
///     :status: accepted
///     :tests: SC_PIPC_LOAN
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing correct interplay between the creditor and debitor class.
///
///     **Test Design**
///
///         Construct a new Debitor instance, call its methods, and check the results.
///
///     .. doxygengroup:: Debitor_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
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
    SamplePool<TEST_DATA, 2U> samplePool{pipc::utils::StringView{"my_topic__my_samples"}, 2U};
    /** @brief The creditor. */
    Creditor<2U> creditor;
    /** @brief Unit Under Test. */
    Debitor<TEST_DATA> debitor{utils::StringView{"my_topic__my_samples"}, sizeof(TEST_DATA), 2U};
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
    Debitor<TEST_DATA> debitor1;
    ASSERT_EQ(debitor1.stride_, sizeof(TEST_DATA));

    // Test init function on the intance created above
    const utils::StringView path("my_topic__my_samples");
    debitor1.init(path, sizeof(TEST_DATA), 2U);
    ASSERT_EQ(debitor1.sampleStorage_.name_, pipc::utils::StringView{"/my_topic__my_samples"});
}

/**
 * @test Test the constructor with custom values for stride and no. of slots..
 */
TEST_F(Debitor_UT, CustomConstructor)
{
    // Custom constructor
    const utils::StringView path2("my_topic__my_samples2");
    Debitor<TEST_DATA> debitor2{path2, sizeof(TEST_DATA), 2U};
    ASSERT_EQ(debitor2.sampleStorage_.name_, pipc::utils::StringView{"/my_topic__my_samples2"});
    ASSERT_EQ(debitor2.stride_, sizeof(TEST_DATA));
    ASSERT_EQ(debitor2.sampleSlots_, 2U);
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

/// @addtogroup Debitor_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: call openSampleStorage method returns error and call closeSampleStorage.**
///
/// **Test Steps**
///  1. Call openSampleStorage with wrong parameter.
///  2. Call closeSampleStorage.
///
/// **Expected Result**
///  1. openSampleStorage returns false.
///  2. It completes without error and sampleStorage\_.get() returns nullptr.
///
/// @endverbatim
TEST_F(Debitor_UT, errorOpenSampleStorageAndClose)
{
    // openSampleStorage error
    Debitor<TEST_DATA> debitor2{pipc::utils::StringView{"my_topic__my_samples2"}, sizeof(TEST_DATA), 2U};
    ASSERT_FALSE(debitor2.openSampleStorage());

    debitor2.closeSampleStorage();
    ASSERT_EQ(debitor2.sampleStorage_.get(), nullptr);
}

} // namespace loan_ut
} // namespace test
