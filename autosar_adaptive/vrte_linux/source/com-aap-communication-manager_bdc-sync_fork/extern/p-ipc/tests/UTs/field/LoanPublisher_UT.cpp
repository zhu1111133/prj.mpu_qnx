/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "pipc/pub_sub/LoanPublisher.hpp"

// Mockins

// Mocks

// Unit Under Test
#define private public
#define protected public
#include "pipc/field/LoanPublisher.hpp"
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
class LoanPublisher_UT : public ::testing::Test
{
};

/** @test Check that LoanPublisher is base of FieldLoanPublisher. */
TEST_F(LoanPublisher_UT, checkType)
{
    // The standalone runtime will lead to a state notification in the app layer
    using FieldLoanPublisher = field::LoanPublisher<uint8_t, 1, 1>;
    using LoanPublisher      = pub_sub::LoanPublisher<uint8_t, 1, 1, field::LoanPublisherPtmpLayer<1>>;
    ASSERT_TRUE((std::is_base_of<LoanPublisher, FieldLoanPublisher>::value));
}

} // namespace field_ut
} // namespace test
