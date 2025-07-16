//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================
#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <type_traits>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <ara/core/core_error_domain.h>
EXCLUDE_COVERAGE_END

#include "ipc/fifo_error_codes.h"

using ::testing::Eq;
using ::testing::NotNull;
using ::testing::Ref;

/// @brief FIFOErrorDomain class Unit-Tests
///
/// @page FIFOErrorDomainUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: FIFOErrorDomainTest
///    :id: TS_UT_FIFOERRORDOMAIN
///    :status: accepted
///    :tests: SC_LOG_CORE
///    :satisfied_by: UT_TESTFILE_FIFO_ERROR_DOMAIN
///    :tags: test_interface, test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:class:`bosch::vrte::log::FIFOErrorDomain` serves as a mechanism for handling errors related to the First-In-First-Out (FIFO) buffer used for logging messages.
///    - The :cpp:class:`bosch::vrte::log::FIFOErrorDomain` API provided by the ara-log library is tested from the back-end perspective.
///    - A error domain object with the user-supplied error is created using this method. The errorCode object is then logged with error code type and error code message.
///    - The generated logs are then captured and validated for correctness according to the expected message string
///
///    .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///       :project: dev-aap-ara-log
///
///    Justification for unused test strategies
///    """"""""""""""""""""""""""""""""""""""""
///
///    1. There is no different group of inputs and all threads execute the same logic, so there is no need for equivalence class test strategy.
///    2. The requirements-based tests are performed on SWE.6 i.e Binary test level, and hence excluded from this unit-test.
///
///@endverbatim

class FIFOErrorDomainTest : public ::testing::Test {
   public:
};

namespace fifo_errordomain_ut {

TEST_F(FIFOErrorDomainTest, StaticTypeProperties) {
    static_assert(std::is_enum<FIFOErrorDomain::Errc>::value, "Nested type Errc is not an enum");

    static_assert(std::is_same<FIFOErrorDomain::Errc, fifo_errc>::value,
                  "Nested type Errc is not the expected enum");

    static_assert(std::is_same<FIFOErrorDomain::Exception, FIFOException>::value,
                  "FIFOErrorDomain::Exception should be type alias of FIFOException");
    static_assert(std::is_class<FIFOErrorDomain::Exception>::value,
                  "Nested type Exception is not a class type");

    static_assert(std::is_base_of<ara::core::Exception, FIFOErrorDomain::Exception>::value,
                  "Nested type Exception is not derived from ara::core::Exception");

    static_assert(std::is_final<FIFOErrorDomain>::value, "ErrorDomain subclass is not final");

    SUCCEED();
}


TEST_F(FIFOErrorDomainTest, Name) {
    constexpr FIFOErrorDomain fifo;

    EXPECT_STREQ(fifo.Name(), "FIFO");
}


TEST_F(FIFOErrorDomainTest, Message) {
    constexpr FIFOErrorDomain fifo;

    fifo_errc err = fifo_errc::connect_ipc_failed;
    ara::core::ErrorDomain::CodeType num = static_cast<ara::core::ErrorDomain::CodeType>(err);
    EXPECT_STREQ(fifo.Message(num), "Connection to FIFO failed");

    err = fifo_errc::register_context_failed;
    num = static_cast<ara::core::ErrorDomain::CodeType>(err);
    EXPECT_STREQ(fifo.Message(num), "Registering context with backend failed");

    err = fifo_errc::register_app_failed;
    num = static_cast<ara::core::ErrorDomain::CodeType>(err);
    EXPECT_STREQ(fifo.Message(num), "Registering application with backend failed");


    ara::core::ErrorDomain::CodeType invalidNum = 0x12345678;
    EXPECT_THAT(fifo.Message(invalidNum), NotNull());
}



TEST_F(FIFOErrorDomainTest, Throw) {
    constexpr FIFOErrorDomain fifo;
    ara::core::ErrorCode const error_code(fifo_errc::connect_ipc_failed);
    std::string fifo_exception_msg = "some random message";

    try {
        error_code.ThrowAsException();
    } catch (const FIFOException& ce) {
        fifo_exception_msg = ce.what();
    } catch (...) {
        FAIL();
    }

    EXPECT_EQ(std::string("Connection to FIFO failed"), fifo_exception_msg);
}



TEST_F(FIFOErrorDomainTest, FIFOErrorDomainAccessor) {
    constexpr ara::core::ErrorDomain const& fifo = GetFIFOErrorDomain();

    EXPECT_STREQ(fifo.Name(), "FIFO");
}


TEST_F(FIFOErrorDomainTest, MakeErrorCodeOverload) {
    ara::core::ErrorDomain const& fifo = GetFIFOErrorDomain();

    constexpr ara::core::ErrorCode ec = MakeErrorCode(fifo_errc::connect_ipc_failed, 0);

    EXPECT_THAT(ec.Domain(), Ref(fifo));
    EXPECT_THAT(ec.SupportData(), Eq(0));
    EXPECT_THAT(ec.Value(), Eq(static_cast<ara::core::ErrorDomain::CodeType>(fifo_errc::connect_ipc_failed)));
}



TEST_F(FIFOErrorDomainTest, ErrorDomainIdentifier) {
    ara::core::ErrorDomain const& fifo = GetFIFOErrorDomain();
    EXPECT_TRUE(sizeof(uint64_t) == sizeof(fifo.Id()));

    EXPECT_EQ(0x4000000709F1F0ED, fifo.Id());
}

TEST_F(FIFOErrorDomainTest, AUTOSAR_ErrorDomainRange) {
    ara::core::ErrorDomain const& fifo = GetFIFOErrorDomain();
    auto num = fifo.Id();
    auto bitIsSet = [&](const int& bit_position) -> bool {
        auto new_num = num >> (bit_position - 1);
        return (new_num & 1);
    };

    EXPECT_FALSE(bitIsSet(64));   // checks if bit #63 is unset
    EXPECT_TRUE(bitIsSet(63));  // cheks if bit #62 is set
}

TEST_F(FIFOErrorDomainTest, ErrorDomainTypeProperties) {
    EXPECT_TRUE((std::is_literal_type<FIFOErrorDomain>::value));
}


TEST_F(FIFOErrorDomainTest, FIFOErrorCodes) {
    EXPECT_TRUE((std::is_enum<fifo_errc>::value));
    EXPECT_EQ(1, static_cast<ara::core::ErrorDomain::CodeType>(fifo_errc::connect_ipc_failed));
    EXPECT_EQ(2, static_cast<ara::core::ErrorDomain::CodeType>(fifo_errc::register_context_failed));
    EXPECT_EQ(3, static_cast<ara::core::ErrorDomain::CodeType>(fifo_errc::register_app_failed));
}

TEST_F(FIFOErrorDomainTest, ConstructFIFOException) {
    constexpr ara::core::ErrorCode ec = MakeErrorCode(fifo_errc::register_app_failed, 0);
    FIFOException fifo_exception(ec);

    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(fifo_errc::register_app_failed),  //
              fifo_exception.Error().Value());

    EXPECT_TRUE((std::is_base_of<ara::core::Exception, FIFOException>::value));
}


TEST_F(FIFOErrorDomainTest, ConstructFIFOErrorDomain) {
    constexpr FIFOErrorDomain fifo_error_domain;
    EXPECT_EQ(GetFIFOErrorDomain().Id(), fifo_error_domain.Id());

    EXPECT_TRUE((std::is_base_of<ara::core::ErrorDomain, FIFOErrorDomain>::value));
}

TEST_F(FIFOErrorDomainTest, IdentifierComparision) {
    constexpr FIFOErrorDomain fifo1;
    constexpr FIFOErrorDomain fifo2;
    constexpr ara::core::CoreErrorDomain core;

    EXPECT_TRUE(fifo1 == fifo2);
    EXPECT_FALSE(fifo1 == core);

    EXPECT_TRUE(fifo1 != core);
    EXPECT_FALSE(fifo1 != fifo2);
}

} // namespace fifo_errordomain_ut
