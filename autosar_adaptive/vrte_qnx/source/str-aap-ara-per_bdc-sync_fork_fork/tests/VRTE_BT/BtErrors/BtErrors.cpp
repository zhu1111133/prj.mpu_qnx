/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/per_error_domain.h"

#include "tests/common/defined_helper.h"

#include <gtest/gtest.h>

#include <iostream>

using namespace ara::per;
using namespace ara::core;

class BtErrors : public ::testing::Test
{ };

/// @brief PerErrorDomain class is defined
TEST_F(BtErrors, S1_PerErrorDomainDefined)
{
    // Check that PerErrorDomain is implemented
    EXPECT_TRUE(tests::common::is_defined<PerErrorDomain>::value);
}

/// @brief PerErrorDomain::Errc is derived from PerErrc
TEST_F(BtErrors, S2_ErrcDerivedFromPerErrc)
{
    // Check that PerErrorDomain::Errc and PerErrc are the same type
    EXPECT_TRUE((std::is_same<PerErrorDomain::Errc, PerErrc>()));
}

/// @brief PerErrorDomain::Exception is derived from PerException
TEST_F(BtErrors, S3_ExceptionDerivedFromPerException)
{
    // Check that PerErrorDomain::Exception and PerException are the same type
    EXPECT_TRUE((std::is_same<PerErrorDomain::Exception, PerException>()));
}

/// @brief PerErrorDomain is default constructible
TEST_F(BtErrors, S4_PerErrorDomainDefaultConstructible)
{
    // Check that PerErrorDomain is constructible
    EXPECT_TRUE(std::is_default_constructible<PerErrorDomain>());
}

/// @brief PerErrorDomain::Name() returns the correct name
TEST_F(BtErrors, S5_NameReturnsTheCorrectName)
{
    // Call PerErrorDomain::Name()
    EXPECT_EQ(GetPerDomain().Name(), "Per");
}

/// @brief PerErrorDomain::Message() returns the error message for each error
TEST_F(BtErrors, S6_MessageReturnsErrorMessage)
{
    // Lambda to check that the given error code's message has some non-empty content
    auto checkMessageIsNotZeroLength { [](const PerErrc& errCode) {
        const std::string msg = GetPerDomain().Message(ErrorDomain::CodeType(errCode));
        EXPECT_TRUE(msg.size() > 0);
    } };

    // Call PerErrorDomain::Message() with all PerErrc error codes
    checkMessageIsNotZeroLength(PerErrc::kStorageNotFound);
    checkMessageIsNotZeroLength(PerErrc::kKeyNotFound);
    checkMessageIsNotZeroLength(PerErrc::kIllegalWriteAccess);
    checkMessageIsNotZeroLength(PerErrc::kPhysicalStorageFailure);
    checkMessageIsNotZeroLength(PerErrc::kIntegrityCorrupted);
    checkMessageIsNotZeroLength(PerErrc::kValidationFailed);
    checkMessageIsNotZeroLength(PerErrc::kEncryptionFailed);
    checkMessageIsNotZeroLength(PerErrc::kDataTypeMismatch);
    checkMessageIsNotZeroLength(PerErrc::kInitValueNotAvailable);
    checkMessageIsNotZeroLength(PerErrc::kResourceBusy);
    checkMessageIsNotZeroLength(PerErrc::kOutOfStorageSpace);
    checkMessageIsNotZeroLength(PerErrc::kFileNotFound);
    checkMessageIsNotZeroLength(PerErrc::kInvalidPosition);
    checkMessageIsNotZeroLength(PerErrc::kIsEof);
    checkMessageIsNotZeroLength(PerErrc::kInvalidOpenMode);
    checkMessageIsNotZeroLength(PerErrc::kInvalidSize);
}

/// @brief PerErrorDomain::ThrowAsException() throws an error when called
TEST_F(BtErrors, S7_ThrowAsExceptionThrowsErrorWhenCalled)
{
    // Call ThrowAsException()
    EXPECT_THROW(GetPerDomain().ThrowAsException(PerErrc::kOutOfStorageSpace), PerErrorDomain::Exception);
}

/// @brief GetPerDomain() returns a valid reference to ara::core::ErrorDomain
TEST_F(BtErrors, S8_GetPerDomainReturnsValidReferenceToErrorDomain)
{
    // Call GetPerDomain()
    const ara::core::ErrorDomain& res { GetPerDomain() };

    // Check that the returned result is of type const ErrorDomain&
    EXPECT_TRUE((std::is_same<decltype(res), const ara::core::ErrorDomain&>()));
}

/// @brief MakeErrorCode returns a valid ara::core::ErrorCode object
TEST_F(BtErrors, S9_MakeErrorCodeReturnsValidErrorCodeObject)
{
    // Call MakeErrorCode()
    ara::core::ErrorCode errorCode { MakeErrorCode(static_cast<PerErrc>(256), ErrorDomain::SupportDataType(15)) };

    // Check that the returned ErrorCode object has the correct domain
    EXPECT_EQ(errorCode.Domain(), GetPerDomain());

    // Check that the returned ErrorCode object contains the expected value
    EXPECT_EQ(errorCode.Value(), 256);

    // Check that the returned ErrorCode object contains the expected support data
    EXPECT_EQ(errorCode.SupportData(), 15);
}

/// @brief PerException class is defined
TEST_F(BtErrors, S10_PerExceptionDefined)
{
    // Check that PerException is implemented
    EXPECT_TRUE(tests::common::is_defined<PerException>::value);
}

/// @brief PerException is constructible
TEST_F(BtErrors, S11_PerExceptionConstructible)
{
    // Check that PerException is constructible
    ASSERT_TRUE((std::is_constructible<PerException, ErrorCode>()));
}

/// @brief GetPerDomain() returns a valid reference to ara::per::PerErrorDomain
TEST_F(BtErrors, S12_GetPerDomainReturnsGlobalObjectPerErrorDomain)
{
    // Check that the returned result is of type ara::per::PerErrorDomain
    EXPECT_EQ(ara::per::GetPerDomain(), ara::per::PerErrorDomain());
}

/// @brief PerErrorDomain.ThrowsAsException() throws an ara::per::PerException
TEST_F(BtErrors, S13_PerErrorDomainThrowAsException)
{
    // Call ThrowAsException()
    EXPECT_THROW(ara::per::PerErrorDomain().ThrowAsException(PerErrc::kOutOfStorageSpace), ara::per::PerException);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
