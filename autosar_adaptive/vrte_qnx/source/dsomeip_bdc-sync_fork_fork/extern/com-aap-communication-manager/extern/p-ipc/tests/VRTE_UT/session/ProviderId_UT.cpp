//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#define private public
#include "pipc/session/ProviderId.hpp"
#undef private

#include <gtest/gtest.h>

using namespace pipc;
using namespace session;
using namespace ::testing;

/// @defgroup Session_ProviderId_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Session_ProviderId_UT
///     :id: TS_UT_Session_ProviderId
///     :status: accepted
///     :tests: SC_PIPC_SESSION
///     :tags: test_interface, test_equi_class
///
///     **Test Design**
///         The main scope of this test is to check the Session ProviderId class public methods
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable for equality and inequality operators.
///         - **boundary testing** is not applicable, no superior nor inferior limits are involved.
///         - **requirement based testing** is not applicable, requirements are not present, but they are tested in COM.
///         - **interface testing** is applicable, all public functions of session ProviderId class are tested.
///
///     **Extended test techniques rationale**
///
///         - uint8_t pipc::session::ProviderId::getContext()
///             - equivalence classes testing: not applicable, function does not have parameters
///             - interface testing: applicable, this is a public function of the ProviderId class and it is tested
///
///         - utils::FixedString<36U> pipc::session::ProviderId::toString()
///             - equivalence classes testing: not applicable, function does not have parameters
///             - interface testing: applicable, this is a public function of the ProviderId class and it is tested
///
///         - utils::FixedString<46U> pipc::session::ProviderId::toString(uint16_t suffix0, uint16_t suffix1)
///             - equivalence classes testing: not applicable, only valid values used for the suffixes
///             - interface testing: applicable, this is a public function of the ProviderId class and it is tested
///
///         - bool pipc::session::ProviderId::operator==(const ProviderId& other)
///             - equivalence classes testing: applicable, identical and different values used and tested
///             - interface testing: applicable, this is a public function of the ProviderId class and it is tested
///
///         - bool pipc::session::ProviderId::operator!=(const ProviderId& other)
///             - equivalence classes testing: applicable, identical and different values used and tested
///             - interface testing: applicable, this is a public function of the ProviderId class and it is tested
///
///     .. doxygengroup:: Session_ProviderId_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class Session_ProviderId_UT : public ::testing::Test
{
public:
    Session_ProviderId_UT()
    {
    }

    /** @brief Unit Under Test. */
    ProviderId providerId{0xDEAD, 0xC0DE, 0x12};
};

/// @addtogroup Session_ProviderId_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Correct ProviderId identity**
///
/// **Test Steps**
///     #. providerId variable is initialized in constructor of the test with values 0xDEAD, 0xC0DE, 0x12.
///     #. Check that the data was stored correctly.
///     #. Check that the context is the expected one by comparing directly.
///     #. Check that the context is the expected one by calling providerId.getContext() and comparing the returned
///        value with initial value.
///
/// **Expected Result**
///     #. providerId was initialized correctly.
///
/// @endverbatim
TEST_F(Session_ProviderId_UT, Identity)
{
    ASSERT_EQ(providerId.data_[0], 0xDEAD);
    ASSERT_EQ(providerId.data_[1], 0xC0DE);
    ASSERT_EQ(providerId.context_, 0x12);
    ASSERT_EQ(providerId.context_, providerId.getContext());
}

/// @addtogroup Session_ProviderId_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: String conversion**
///
/// **Test Steps**
///     #. Convert providerId to string by calling toString() and compare the return with the expected result.
///     #. Convert providerId to string and add 2 suffixes by calling toString(0x42, 0x43) and compare the return with the expected result.
///
/// **Expected Result**
///     #. Conversion to string works as expected.
///
/// @endverbatim
TEST_F(Session_ProviderId_UT, StringConversion)
{
    ASSERT_EQ(providerId.toString(), "000000000000dead_000000000000c0de_12");
    ASSERT_EQ(providerId.toString(0x42, 0x43), "000000000000dead_000000000000c0de_12_0042_0043");
}

/// @addtogroup Session_ProviderId_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Equality operator**
///
/// **Test Steps**
///     #. Define and initialize ProviderId sameProvider{0xDEAD, 0xC0DE, 0x12} (which is the same with providerId) and differentProvider{0xDEAD, 0xC0DF, 0x12}.
///     #. Expect that sameProvider is equal to providerId by comparing them using the \=\= operator and asserting that the return is true.
///     #. Expect that differentProvider is not equal to providerId by comparing them using the \=\= operator and asserting that the return is false.
///
/// **Expected Result**
///     #. Equality operator works as intended.
///
/// @endverbatim
TEST_F(Session_ProviderId_UT, EqualOperator)
{
    ProviderId sameProvider{0xDEAD, 0xC0DE, 0x12};
    ProviderId differentProvider{0xDEAD, 0xC0DF, 0x12};

    EXPECT_TRUE(providerId == sameProvider);
    EXPECT_FALSE(providerId == differentProvider);
}

/// @addtogroup Session_ProviderId_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Inequality operator**
///
/// **Test Steps**
///     #. Define and initialize ProviderId sameProvider{0xDEAD, 0xC0DE, 0x12} (which is the same with providerId) and differentProvider{0xDEAD, 0xC0DE, 0x13}.
///     #. Expect that sameProvider is equal to providerId by comparing them using the \!\= operator and asserting that the return is false.
///     #. Expect that differentProvider is not equal to providerId by comparing them using the \!\= operator and asserting that the return is true.
///
/// **Expected Result**
///     #. Equality operator works as intended.
///
/// @endverbatim
TEST_F(Session_ProviderId_UT, NotEqualOperator)
{
    ProviderId sameProvider{0xDEAD, 0xC0DE, 0x12};
    ProviderId differentProvider{0xDEAD, 0xC0DE, 0x13};

    EXPECT_FALSE(providerId != sameProvider);
    EXPECT_TRUE(providerId != differentProvider);
}
