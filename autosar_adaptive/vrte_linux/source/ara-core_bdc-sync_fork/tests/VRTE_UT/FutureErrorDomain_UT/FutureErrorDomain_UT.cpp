/*
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021-2022. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 * its contents to others without explicit authorization is prohibited. Offenders will be held liable
 * for the payment of damages. All rights reserved in the event of the grant of a patent, utility
 * model or design.
 *
 **********************************************************************************************************************
 */

#include "ara/core/internal/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <typeinfo>

#include "ara/core/core_error_domain.h"
#include "ara/core/error_code.h"
#include "ara/core/exception.h"
#include "ara/core/result.h"
EXCLUDE_COVERAGE_END

#include "ara/core/future_error_domain.h"

using namespace ::testing;
using namespace ara::core;
using ::testing::Eq;
using ::testing::Lt;
using ::testing::Ne;
using ::testing::Not;

/// @brief Unit Test of class FutureErrorDomain
///
/// @defgroup FutureErrorDomain_Unit_Test FutureErrorDomain Unit Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: AFutureErrorDomain
///     :id: TS_UNIT_FUTUREERRORDOMAIN
///     :status: accepted
///     :satisfied_by: UT_TESTFILE_FUTUREERRORDOMAIN
///     :tests: SWS_CORE_00400, SWS_CORE_00013, SWS_CORE_00152, SWS_CORE_00442, SWS_CORE_00153, SWS_CORE_00443, SWS_CORE_00154, SWS_CORE_00444, SWS_CORE_00480, SWS_CORE_00490,
///             SWS_CORE_00010, SWS_CORE_00151, SWS_CORE_00011, SWS_CORE_10400, SWS_CORE_00431, SWS_CORE_00432, SWS_CORE_00421, SWS_CORE_00441, SWS_CORE_00411, SWS_CORE_00412,
///             SWS_CORE_00137, SWS_CORE_00138, SC_ARA_CORE_FutureErrorDomain
///
///     **Test Scope**
///
///     | Verify the behaviour of FutureErrorDomain. This tests all elements and methods of the class.
///
///     **Test Design**
///
///     | Googletest Framework is used.
///
///     **Test Result Overview**
///
///     | All test-cases must pass successfully, without reporting any errors.
///
///     .. doxygengroup:: FutureErrorDomain_UT_Test_Cases
///         :project: ara-core
/// @endverbatim

class AFutureErrorDomain : public Test {
   public:
    FutureErrorDomain FutureErrorDomain_instance;
    static const char* future_name;
    static const char* broken_promise_message;
    static const char* no_state_message;
    static const char* future_already_retrieved_message;
    static const char* promise_already_satisfied_message;
    static const char* unknown_error_message;
};

const char* AFutureErrorDomain::future_name = "Future";
const char* AFutureErrorDomain::broken_promise_message = "broken promise";
const char* AFutureErrorDomain::no_state_message = "no state associated with this future";
const char* AFutureErrorDomain::future_already_retrieved_message = "future already retrieved";
const char* AFutureErrorDomain::promise_already_satisfied_message = "promise already satisfied";
const char* AFutureErrorDomain::unknown_error_message = "unknown future error";

/// @addtogroup FutureErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the FutureErrorCode enum class values.
///
/// @endverbatim

TEST_F(AFutureErrorDomain, Ctor) {
    ASSERT_EQ(static_cast<int>(future_errc::broken_promise), 101);
    ASSERT_EQ(static_cast<int>(future_errc::future_already_retrieved), 102);
    ASSERT_EQ(static_cast<int>(future_errc::promise_already_satisfied), 103);
    ASSERT_EQ(static_cast<int>(future_errc::no_state), 104);
}

/// @addtogroup FutureErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that Name() API retrieves the shortname of associated ErrorDomain.
///
/// @endverbatim

TEST_F(AFutureErrorDomain, Name_kId) {
    ASSERT_STREQ(future_name, FutureErrorDomain_instance.Name());
}

/// @addtogroup FutureErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify equality of future_errc and the associated string message.
///
/// @endverbatim

TEST_F(AFutureErrorDomain, Message_test) {
    ASSERT_STREQ(broken_promise_message,
                 FutureErrorDomain_instance.Message(static_cast<int>(future_errc::broken_promise)));
    ASSERT_STREQ(future_already_retrieved_message,
                 FutureErrorDomain_instance.Message(static_cast<int>(future_errc::future_already_retrieved)));
    ASSERT_STREQ(promise_already_satisfied_message,
                 FutureErrorDomain_instance.Message(static_cast<int>(future_errc::promise_already_satisfied)));
    ASSERT_STREQ(no_state_message, FutureErrorDomain_instance.Message(static_cast<int>(future_errc::no_state)));
    ASSERT_STREQ(unknown_error_message,
                 FutureErrorDomain_instance.Message(10054));  // just random data to trigger unknown future error
}

/// @addtogroup FutureErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that relevant Future exception is thrown when ThrowAsException() API is invoked.
///
/// @endverbatim

TEST_F(AFutureErrorDomain, FutureError_exception_test) {
    ErrorCode const error_code(ara::core::future_errc::future_already_retrieved);
    std::string fut_exception_msg = "some random message";

    try {
        error_code.ThrowAsException();
    } catch (const FutureException& fe) {
        fut_exception_msg = fe.what();
    } catch (...) {
        FAIL();
    }

    EXPECT_EQ(future_already_retrieved_message, fut_exception_msg);
}

/// @addtogroup FutureErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that the correct FutureErrorDomain name is returned via the Name() API.
///
/// @endverbatim

TEST_F(AFutureErrorDomain, GetFutureErrorDomain_test) {
    ASSERT_STREQ(future_name, GetFutureErrorDomain().Name());
}

/// @addtogroup FutureErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify all associated parameters of a created ErrorCode instance.
///
/// @endverbatim

TEST_F(AFutureErrorDomain, MakeErrorCode_test) {
    const std::int32_t random_data_test = 452;
    EXPECT_NO_THROW(MakeErrorCode(future_errc::broken_promise, 245));  // random data for testing

    ErrorCode constexpr m_err =
        MakeErrorCode(future_errc::broken_promise, random_data_test);  // random data for testing
    ASSERT_EQ(m_err.Value(), 101);
    ASSERT_STREQ(m_err.Domain().Name(), future_name);
    ASSERT_EQ(m_err.SupportData(), random_data_test);
    ASSERT_EQ(m_err.Message(), broken_promise_message);

    ErrorCode constexpr m_err2 = MakeErrorCode(future_errc::no_state, 854);  // random data to test
    ASSERT_EQ(m_err2.Value(), 104);
    ASSERT_EQ(m_err2.Message(), no_state_message);
}

/// @addtogroup FutureErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that FutureErrorDomain identifier is of 64-bit unsigned integer type.
///
/// @endverbatim

TEST_F(AFutureErrorDomain, ErrorDomainIdentifier_test) {
    ara::core::ErrorDomain const& future = ara::core::GetFutureErrorDomain();
    EXPECT_TRUE(sizeof(uint64_t) == sizeof(future.Id()));

    EXPECT_EQ(0x8000000000000013, future.Id());
    EXPECT_TRUE(future.Id() != ara::core::GetCoreErrorDomain().Id());
}

/// @addtogroup FutureErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that FutureErrorDomain identifier is of 64-bit unsigned integer type.
///
/// @endverbatim

TEST_F(AFutureErrorDomain, AUTOSAR_ErrorDomainRange_test) {
    ara::core::ErrorDomain const& future = ara::core::GetFutureErrorDomain();
    auto num = future.Id();
    auto bitIsSet = [&](const int& bit_position) -> bool {
        auto new_num = num >> (bit_position - 1);
        return (new_num & 1);
    };

    EXPECT_TRUE(bitIsSet(64));   // checks if bit #63 is set
    EXPECT_FALSE(bitIsSet(63));  // cheks if bit #62 is unset
}

/// @addtogroup FutureErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify that FutureErrorDomain class is of literal type
///
/// @endverbatim

TEST_F(AFutureErrorDomain, ErrorDomainTypeProperties_test) {
    EXPECT_TRUE((std::is_literal_type<ara::core::FutureErrorDomain>::value));
}

/// @addtogroup FutureErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify the static type-traits/properties of the FutureErrorDomain class.
///
/// @endverbatim

TEST_F(AFutureErrorDomain, StaticTypeProperties_test) {
    EXPECT_TRUE((std::is_same<ara::core::FutureErrorDomain::Errc, ara::core::future_errc>::value));

    EXPECT_TRUE((std::is_same<ara::core::FutureErrorDomain::Exception, ara::core::FutureException>::value));
}

/// @addtogroup FutureErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify construction of FutureErrorDomain instance.
///
/// @endverbatim

TEST_F(AFutureErrorDomain, ConstructFutureErrorDomain_test) {
    constexpr ara::core::FutureErrorDomain future_error_domain;
    EXPECT_EQ(ara::core::GetFutureErrorDomain().Id(), future_error_domain.Id());

    EXPECT_TRUE((std::is_base_of<ara::core::ErrorDomain, ara::core::FutureErrorDomain>::value));
}

/// @addtogroup FutureErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify construction of FutureException instance.
///
/// @endverbatim

TEST_F(AFutureErrorDomain, ConstructFutureException_test) {
    EXPECT_TRUE((std::is_base_of<ara::core::Exception, ara::core::FutureException>::value));

    constexpr ara::core::ErrorCode ec = MakeErrorCode(ara::core::future_errc::broken_promise, 0);
    ara::core::FutureException future_exception(ec);

    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(ara::core::future_errc::broken_promise),  //
              future_exception.Error().Value());
}

/// @addtogroup FutureErrorDomain_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
///      **Expected Result:**
///
///      | Verify behavior of equality and inequality comparison operators of FutureErrorDomain class.
///
/// @endverbatim

TEST_F(AFutureErrorDomain, IdentifierComparision_test) {
    constexpr ara::core::CoreErrorDomain core;
    constexpr ara::core::FutureErrorDomain future1;
    constexpr ara::core::FutureErrorDomain future2;

    EXPECT_TRUE(future1 == future2);
    EXPECT_FALSE(future1 == core);

    EXPECT_TRUE(future1 != core);
    EXPECT_FALSE(future1 != future2);
}

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
