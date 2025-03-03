//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      sample_ptr_UT.cpp
/// @brief     test cases of "SamplePtr" class
/// @author    MTK2ABT
//=============================================================================
// utils for API signature tests
#include "utils/type_traits_utils.hpp"

// File under test
#include "ara/com/SamplePtr.hpp"

#include "gmock/gmock.h"
#include "gtest/gtest.h"
namespace ara
{
namespace com
{
namespace testing
{
using namespace ::testing;
using namespace ara::com::internal;

/// @defgroup SamplePtr_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SamplePtr_UT
///     :id: TS_UT_SamplePtr
///     :status: accepted
///     :tests: SWS_CM_EXT_00306
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Unit tests for SamplePtr.
///
///     **Test Design**
///
///         Check the various member functions of SamplePtr.
///
///         .. doxygengroup:: SamplePtr_UT_Test_Cases
///             :project: VRTE
/// @endverbatim
class SamplePtrFixture : public ::testing::Test
{
public:
    struct SampleType
    {
        int a;
    };

    using PipcLoanedSamplePtr = pipc::loan::LoanedSamplePtr<SampleType>;
    using SamplePtr           = ::ara::com::internal::SamplePtr<SampleType>;

    static void DeleteObject(SamplePtrFixture*, pipc::loan::LoanId)
    {
    }

    PipcLoanedSamplePtr::deleter_type pipcDeleter_{&SamplePtrFixture::DeleteObject, this, 42U};
};

/// @addtogroup SamplePtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that the signatures of API functions are as expected**
///
/// **Test Steps**
///  1. Check the function signatures.
///
/// **Expected Result**
///  The return types and argument types are as expected.
///
/// @endverbatim
// @ID{[SWS_CM_EXT_00306]}
TEST_F(SamplePtrFixture, API_Signatures)
{
    SamplePtr samplePtr = SamplePtr();

    // Default constructor
    EXPECT_TRUE(std::is_nothrow_default_constructible<SamplePtr>::value);

    // Equivalent to default constructor
    EXPECT_TRUE((std::is_nothrow_constructible<SamplePtr, std::nullptr_t>::value));

    // Deleted copy constructor
    EXPECT_FALSE(std::is_copy_constructible<SamplePtr>::value);

    // Move constructor
    EXPECT_TRUE(std::is_nothrow_move_constructible<SamplePtr>::value);

    // Destructor
    EXPECT_TRUE(std::is_nothrow_destructible<SamplePtr>::value);

    // Deleted default copy assignment operator
    EXPECT_FALSE(std::is_copy_assignable<SamplePtr>::value);

    // Assignment of nullptr_t
    EXPECT_TRUE((std::is_same<decltype(std::declval<SamplePtr>() = nullptr), SamplePtr&>::value));

    // Move assignment operator
    EXPECT_TRUE(std::is_nothrow_move_assignable<SamplePtr>::value);

    // Dereferencing operators
    using OperatorArrowTraits = function_traits<decltype(&SamplePtr::operator->)>;
    EXPECT_TRUE((is_same_v<OperatorArrowTraits::return_type, SampleType*>));
    using OperatorStarTraits = function_traits<decltype(&SamplePtr::operator*)>;
    EXPECT_TRUE((is_same_v<OperatorStarTraits::return_type, SampleType&>));

    // conversion operator
    using OperatorBoolTraits = function_traits<decltype(&SamplePtr::operator bool)>;
    EXPECT_TRUE((is_same_v<OperatorBoolTraits::return_type, bool>));

    // Swap method
    using SwapTraits = function_traits<decltype(&SamplePtr::Swap)>;
    EXPECT_TRUE((is_same_v<SwapTraits::return_type, void>));
    EXPECT_TRUE((is_same_v<SwapTraits::arg<0>::type, SamplePtr&>));
    EXPECT_EQ(SwapTraits().NArgs, 1);

    // Reset method
    using ResetTraits = function_traits<decltype(&SamplePtr::Reset)>;
    EXPECT_TRUE((is_same_v<ResetTraits::return_type, void>));
    EXPECT_TRUE((is_same_v<ResetTraits::arg<0>::type, std::nullptr_t>));
    EXPECT_EQ(ResetTraits().NArgs, 1);

    // Get method
    using GetTraits = function_traits<decltype(&SamplePtr::Get)>;
    EXPECT_TRUE((is_same_v<GetTraits::return_type, SampleType*>));
    EXPECT_EQ(GetTraits().NArgs, 0);

    // GetProfileCheckStatus method
    using GetProfileCheckStatusTraits = function_traits<decltype(&SamplePtr::GetProfileCheckStatus)>;
    EXPECT_TRUE((is_same_v<GetProfileCheckStatusTraits::return_type, e2e::ProfileCheckStatus>));
    EXPECT_EQ(GetProfileCheckStatusTraits().NArgs, 0);
}

/// @addtogroup SamplePtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test the SamplePtr with empty Constructor**
///
/// **Test Steps**
///  1. Call the default SamplePtr constructor.
///  2. Call Get.
///  3. Call GetProfileCheckStatus.
///
/// **Expected Result**
///  SamplePtr is created with expected inits, Get returns nullptr
///  and GetProfileCheckStatus returns kCheckDisabled.
///
/// @endverbatim
TEST_F(SamplePtrFixture, ConstructorEmpty)
{
    SamplePtr samplePtr = SamplePtr();
    EXPECT_EQ(samplePtr.Get(), nullptr);
    EXPECT_EQ(samplePtr.GetProfileCheckStatus(), SamplePtr::ProfileCheckStatus::kCheckDisabled);
}

/// @addtogroup SamplePtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test the SamplePtr constructor with nullptr**
///
/// **Test Steps**
///  1. Call the SamplePtr constructor with nullptr.
///  2. Call Get.
///  3. Call GetProfileCheckStatus.
///
/// **Expected Result**
///  SamplePtr is created with expected inits, Get returns nullptr
///  and GetProfileCheckStatus returns kCheckDisabled.
///
/// @endverbatim
TEST_F(SamplePtrFixture, ConstructorWithNullptr)
{
    SamplePtr samplePtr = SamplePtr(nullptr);
    EXPECT_EQ(samplePtr.Get(), nullptr);
    EXPECT_EQ(samplePtr.GetProfileCheckStatus(), SamplePtr::ProfileCheckStatus::kCheckDisabled);
}

// TODO: do we need this test?
/// @addtogroup SamplePtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test the SamplePtr Constructor with params**
///
/// **Test Steps**
///  1. Call the SamplePtr constructor with params.
///
/// **Expected Result**
///  SamplePtr is created with expected values.
///
/// @endverbatim
TEST_F(SamplePtrFixture, ConstructorWithParams)
{
    SampleType sample;
    PipcLoanedSamplePtr loanedSample(&sample, pipcDeleter_);
    SamplePtr samplePtr = SamplePtr(std::move(loanedSample));
}

/// @addtogroup SamplePtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test MoveAssignment of SamplePtr**
///
/// **Test Steps**
///  1. Create an instance of SamplePtr by constructor with MoveAssignment.
///  2. Call the SamplePtr constructor again with MoveAssignment of the previously created instance.
///
/// **Expected Result**
///  Move operation releases and moves the SamplePtr to the new one.
///
/// @endverbatim
TEST_F(SamplePtrFixture, MoveOperation)
{
    SampleType sample = {0xAA};
    PipcLoanedSamplePtr loanedSample(&sample, pipcDeleter_);

    SamplePtr samplePtr = SamplePtr(std::move(loanedSample));
    SamplePtr newSamplePtr{std::move(samplePtr)};
    EXPECT_EQ((*newSamplePtr).a, 0xAA);
    EXPECT_EQ(samplePtr.Get(), nullptr);
}

/// @addtogroup SamplePtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test MoveAssignment of SamplePtr**
///
/// **Test Steps**
///  1. Create an instance of SamplePtr by constructor with MoveAssignment.
///  2. Call the SamplePtr constructor again with MoveAssignment of the previously created instance.
///  3. Move the second instance of SamplePtr to the first instance.
///
/// **Expected Result**
///  Move Assignment moves the SamplePtr to the new one and delete the moved one.
///
/// @endverbatim
TEST_F(SamplePtrFixture, MoveAssignment)
{
    SampleType sampleA = {0xAA};
    SampleType sampleB = {0xBB};
    PipcLoanedSamplePtr loanedSampleA(&sampleA, pipcDeleter_);
    PipcLoanedSamplePtr loanedSampleB(&sampleB, pipcDeleter_);

    SamplePtr samplePtr    = SamplePtr(std::move(loanedSampleA));
    SamplePtr newSamplePtr = SamplePtr(std::move(loanedSampleB));
    samplePtr              = std::move(newSamplePtr);
    EXPECT_EQ(newSamplePtr.Get(), nullptr);
    EXPECT_EQ((*samplePtr).a, 0xBB);
}

/// @addtogroup SamplePtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test MoveAssignment of SamplePtr**
///
/// **Test Steps**
///  1. Create an instance of SamplePtr by constructor with MoveAssignment.
///  2. Move the created instance of SamplePtr to the instance itself.
///
/// **Expected Result**
///  Move Assignment moves the SamplePtr to the new one and delete the moved one.
///
/// @endverbatim
TEST_F(SamplePtrFixture, MoveAssignmentOfSelf)
{
    SampleType sample = {0xAA};
    PipcLoanedSamplePtr loanedSample(&sample, pipcDeleter_);

    SamplePtr samplePtr = SamplePtr(std::move(loanedSample));
    samplePtr           = std::move(samplePtr);
    EXPECT_EQ(samplePtr->a, 0xAA);
}

/// @addtogroup SamplePtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test Assignment of nullptr**
///
/// **Test Steps**
///  1. Create an instance of SamplePtr by constructor with MoveAssignment.
///  2. Set the instance to nullptr.
///
/// **Expected Result**
///  Assignment of nullptr resets the SamplePtr.
///
/// @endverbatim
TEST_F(SamplePtrFixture, AssignmentOfNullPtr)
{
    SampleType sample = {0xAA};
    PipcLoanedSamplePtr loanedSample(&sample, pipcDeleter_);
    SamplePtr samplePtr = SamplePtr(std::move(loanedSample));

    samplePtr = nullptr;
    EXPECT_EQ(samplePtr.Get(), nullptr);
}

/// @addtogroup SamplePtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test StarOperator of SamplePtr**
///
/// **Test Steps**
///  1. Create an instance of SamplePtr by constructor with MoveAssignment.
///
/// **Expected Result**
///  StarOperator returns the stored sample.
///
/// @endverbatim
TEST_F(SamplePtrFixture, StarOperator)
{
    SampleType sample = {0xAA};
    PipcLoanedSamplePtr loanedSample(&sample, pipcDeleter_);
    SamplePtr samplePtr = SamplePtr(std::move(loanedSample));

    EXPECT_EQ((*samplePtr).a, 0xAA);
}

/// @addtogroup SamplePtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test ArrowOperator of SamplePtr**
///
/// **Test Steps**
///  1. Create an instance of SamplePtr by constructor with MoveAssignment.
///
/// **Expected Result**
///  ArrowOperator returns pointer of the stored sample.
///
/// @endverbatim
TEST_F(SamplePtrFixture, ArrowOperator)
{
    SampleType sample = {0xAA};
    PipcLoanedSamplePtr loanedSample(&sample, pipcDeleter_);
    SamplePtr samplePtr = SamplePtr(std::move(loanedSample));

    EXPECT_EQ(samplePtr->a, 0xAA);
}

/// @addtogroup SamplePtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test Reset() and bool() Operator of SamplePtr**
///
/// **Test Steps**
///  1. Create an instance of SamplePtr by constructor with MoveAssignment.
///  2. Reset the instance to nullptr.
///
/// **Expected Result**
///  Reset() calls the customDeleter() and set the stored pointer to nullpointer.
///  The bool operator returns false if the stored pointer is nullptr and true otherwise.
///
/// @endverbatim
TEST_F(SamplePtrFixture, BoolOperator)
{
    SampleType sample = {0xAA};
    PipcLoanedSamplePtr loanedSample(&sample, pipcDeleter_);

    SamplePtr samplePtr = SamplePtr(std::move(loanedSample));
    EXPECT_EQ(samplePtr->a, 0xAA);
    EXPECT_TRUE(samplePtr);
    samplePtr.Reset(nullptr);
    EXPECT_EQ(samplePtr.Get(), nullptr);
    EXPECT_FALSE(samplePtr);
}

/// @addtogroup SamplePtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test swapping Samples**
///
/// **Test Steps**
///  1. Create two instances of SamplePtr by constructor with MoveAssignment.
///  2. Call Swap() on the first instance with the second instance as argument.
///
/// **Expected Result**
///  Samples are swapped.
///
/// @endverbatim
TEST_F(SamplePtrFixture, SamplePtrSwap)
{
    SampleType sampleA = {0xAA};
    SampleType sampleB = {0xBB};
    PipcLoanedSamplePtr loanedSampleA(&sampleA, pipcDeleter_);
    PipcLoanedSamplePtr loanedSampleB(&sampleB, pipcDeleter_);

    SamplePtr samplePtrA = SamplePtr(std::move(loanedSampleA));
    SamplePtr samplePtrB = SamplePtr(std::move(loanedSampleB));

    EXPECT_EQ(samplePtrA->a, 0xAA);
    EXPECT_EQ(samplePtrB->a, 0xBB);

    // method under test
    samplePtrA.Swap(samplePtrB);

    EXPECT_EQ(samplePtrA->a, 0xBB);
    EXPECT_EQ(samplePtrB->a, 0xAA);
}

/// @addtogroup SamplePtr_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test ComDeleter**
///
/// **Test Steps**
///  1. Create an instance of SamplePtr by constructor with MoveAssignment and comDeleter.
///
/// **Expected Result**
///  Deleter is called on destruction.
///
/// @endverbatim
TEST_F(SamplePtrFixture, SamplePtrDeleter)
{
    uint8_t deleterCallCount          = 0;
    std::function<void()> comDeleter_ = [&]() { deleterCallCount++; };

    {
        SampleType sample = {0xAA};
        PipcLoanedSamplePtr loanedSample(&sample, pipcDeleter_);

        SamplePtr samplePtr = std::move(SamplePtr(std::move(loanedSample), comDeleter_));
    }

    EXPECT_EQ(deleterCallCount, 1U);
}

} // namespace testing
} // namespace com
} // namespace ara
