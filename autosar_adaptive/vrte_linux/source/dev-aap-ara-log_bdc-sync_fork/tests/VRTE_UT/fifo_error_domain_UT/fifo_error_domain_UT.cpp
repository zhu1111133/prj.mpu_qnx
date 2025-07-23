//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// © 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#include <type_traits>

#include "ipc/fifo_error_codes.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

using ::testing::Eq;
using ::testing::NotNull;
using ::testing::Ref;


TEST(FIFOErrorDomainTest, StaticTypeProperties) {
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


TEST(FIFOErrorDomainTest, Name) {
    constexpr FIFOErrorDomain fifo;

    EXPECT_STREQ(fifo.Name(), "FIFO");
}


TEST(FIFOErrorDomainTest, Message) {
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



TEST(FIFOErrorDomainTest, Throw) {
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



TEST(FIFOErrorDomainTest, FIFOErrorDomainAccessor) {
    constexpr ara::core::ErrorDomain const& fifo = GetFIFOErrorDomain();

    EXPECT_STREQ(fifo.Name(), "FIFO");
}


TEST(FIFOErrorDomainTest, MakeErrorCodeOverload) {
    ara::core::ErrorDomain const& fifo = GetFIFOErrorDomain();

    constexpr ara::core::ErrorCode ec = MakeErrorCode(fifo_errc::connect_ipc_failed, 0);

    EXPECT_THAT(ec.Domain(), Ref(fifo));
    EXPECT_THAT(ec.SupportData(), Eq(0));
    EXPECT_THAT(ec.Value(), Eq(static_cast<ara::core::ErrorDomain::CodeType>(fifo_errc::connect_ipc_failed)));
}



TEST(FIFOErrorDomainTest, ErrorDomainIdentifier) {
    ara::core::ErrorDomain const& fifo = GetFIFOErrorDomain();
    EXPECT_TRUE(sizeof(uint64_t) == sizeof(fifo.Id()));

    EXPECT_EQ(0x4000000709F1F0ED, fifo.Id());
}

TEST(FIFOErrorDomainTest, AUTOSAR_ErrorDomainRange) {
    ara::core::ErrorDomain const& fifo = GetFIFOErrorDomain();
    auto num = fifo.Id();
    auto bitIsSet = [&](const int& bit_position) -> bool {
        auto new_num = num >> (bit_position - 1);
        return (new_num & 1);
    };

    EXPECT_FALSE(bitIsSet(64));   // checks if bit #63 is unset
    EXPECT_TRUE(bitIsSet(63));  // cheks if bit #62 is set
}

TEST(FIFOErrorDomainTest, ErrorDomainTypeProperties) {
    EXPECT_TRUE((std::is_literal_type<FIFOErrorDomain>::value));
}


TEST(FIFOErrorDomainTest, FIFOErrorCodes) {
    EXPECT_TRUE((std::is_enum<fifo_errc>::value));
    EXPECT_EQ(1, static_cast<ara::core::ErrorDomain::CodeType>(fifo_errc::connect_ipc_failed));
    EXPECT_EQ(2, static_cast<ara::core::ErrorDomain::CodeType>(fifo_errc::register_context_failed));
    EXPECT_EQ(3, static_cast<ara::core::ErrorDomain::CodeType>(fifo_errc::register_app_failed));
}

TEST(FIFOErrorDomainTest, ConstructFIFOException) {
    constexpr ara::core::ErrorCode ec = MakeErrorCode(fifo_errc::register_app_failed, 0);
    FIFOException fifo_exception(ec);

    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(fifo_errc::register_app_failed),  //
              fifo_exception.Error().Value());

    EXPECT_TRUE((std::is_base_of<ara::core::Exception, FIFOException>::value));
}


TEST(FIFOErrorDomainTest, ConstructFIFOErrorDomain) {
    constexpr FIFOErrorDomain fifo_error_domain;
    EXPECT_EQ(GetFIFOErrorDomain().Id(), fifo_error_domain.Id());

    EXPECT_TRUE((std::is_base_of<ara::core::ErrorDomain, FIFOErrorDomain>::value));
}

TEST(FIFOErrorDomainTest, IdentifierComparision) {
    constexpr FIFOErrorDomain fifo1;
    constexpr FIFOErrorDomain fifo2;
    constexpr ara::core::CoreErrorDomain core;

    EXPECT_TRUE(fifo1 == fifo2);
    EXPECT_FALSE(fifo1 == core);

    EXPECT_TRUE(fifo1 != core);
    EXPECT_FALSE(fifo1 != fifo2);
}
