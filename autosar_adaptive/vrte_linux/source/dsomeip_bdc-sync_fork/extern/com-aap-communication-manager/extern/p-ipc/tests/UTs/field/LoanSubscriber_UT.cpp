/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "pipc/pub_sub/LoanSubscriber.hpp"

// Mockins

// Mocks

// Unit Under Test
#define private public
#define protected public
#include "pipc/field/LoanSubscriber.hpp"
#undef private
#undef protected

#include "gtest/gtest.h"

using namespace pipc;
using namespace ::testing;

namespace test
{
namespace field_ut
{
/**
 * @brief Basic function tests for a LoanPublisher.
 */
class LoanSubscriber_UT : public ::testing::Test
{
};

/** @test Check that LoanSubscriber is base of FieldLoanSubscriber. */
TEST_F(LoanSubscriber_UT, checkType)
{
    // The standalone runtime will lead to a state notification in the app layer
    using FieldLoanSubscriber = field::LoanSubscriber<uint8_t>;
    using LoanSubscriber      = pub_sub::LoanSubscriber<uint8_t>;
    ASSERT_TRUE((std::is_base_of<LoanSubscriber, FieldLoanSubscriber>::value));
}

} // namespace field_ut
} // namespace test
