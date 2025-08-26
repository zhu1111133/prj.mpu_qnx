/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/per_error_domain.h"

#include "ara/core/string.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <utility>

using namespace std;

using ::testing::_;
using ::testing::AtLeast;
using ::testing::Invoke;
using ::testing::Return;

class PerErrorDomainTest
    : public ::testing::Test
    , public ::testing::WithParamInterface<std::pair<ara::per::PerErrc, ara::core::String>>
{
public:
    std::unique_ptr<ara::per::PerErrorDomain> Pid_obj;
    int32_t errcode;
    ara::core::String test_string, get_string;

protected:
    void
    SetUp() override
    {
        Pid_obj = make_unique<ara::per::PerErrorDomain>();
        test_string = "Initial test string";
        get_string = "initial get string";
        errcode = 0;
    }
};

namespace per_error_domain_ut
{

/// @brief Unit tests for per error domain
///
/// @page PerErrorDomainUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Per Error Domain
///      :id: TS_UT_PER_ERROR_DOMAIN
///      :status: accepted
///      :tags: test_boundary, test_interface, test_equi_class
///
///  **Test Goal:**
///
///  All persistency exceptions are tested.
///
///  **Test Overview:**
///  Checks the domain name of the per errors, and goes through each error
///  type to check the message is as expected.
///  Also checks that throwing the error works as expected.
///
/// @endverbatim
/// @}

TEST_F(PerErrorDomainTest, GetName)
{
    test_string = "Per";
    get_string = ara::per::GetPerDomain().Name();
    ASSERT_EQ(get_string, test_string);
}

TEST_F(PerErrorDomainTest, MessageUnknownError)
{
    test_string = "Unknown error";
    get_string = ara::per::GetPerDomain().Message(static_cast<ara::core::ErrorDomain::CodeType>(-1));
    ASSERT_EQ(get_string, test_string);
}

TEST_P(PerErrorDomainTest, paramMsgLoop)
{
    auto perIntErrParam = GetParam();
    test_string = ara::per::GetPerDomain().Message(static_cast<ara::core::ErrorDomain::CodeType>(perIntErrParam.first));
    EXPECT_EQ(test_string, perIntErrParam.second)
        << "expected msg string \"" << perIntErrParam.second << "\" but received \"" << test_string << "\"";
}

#ifndef DOXYGEN_SHOULD_SKIP_THIS
ara::core::String strStorageNotFound = "The requested Key-Value Storage or File Storage is not configured";
ara::core::String strKeyNotFound = "The provided key cannot be not found in the Key-Value Storage";
ara::core::String strIllegalWriteAccess = "Opening a file for writing or changing, or synchronizing a key failed, "
                                          "because the storage is configured "
                                          "read-only";
ara::core::String strPhysicalStorageFailure = "An error occurred when accessing the physical storage";
ara::core::String strIntegrityCorrupted = "The structural integrity of the storage could not be established";
ara::core::String strValidationFailed = "The validation of redundancy measures failed";
ara::core::String strEncryptionFailed = "The encryption or decryption failed";
ara::core::String strDataTypeMismatch = "The provided data type does not match the stored data type";
ara::core::String strInitValueNotAvailable = "The operation could not be performed because no initial value is "
                                             "available";
ara::core::String strResourceBusy = "The operation could not be performed because the resource is currently busy";
ara::core::String strOutOfStorageSpace = "The allocated storage quota was exceeded";
ara::core::String strFileNotFound = "The requested file cannot be not found in the File Storage";
ara::core::String strInvalidPosition = "SetPosition tried to move to a position that is not reachable";
ara::core::String strIsEof = "The application tried to read from the end of the file or from an empty file";
ara::core::String strInvalidOpenMode = "Opening a file failed because the requested combination of OpenModes is "
                                       "invalid";
ara::core::String strInvalidSize = "SetFileSize tried to set a new size that is bigger than the current file size";
ara::core::String strExtGeneric = "Generic internal error";
ara::core::String strExtParameter = "Parameter error";
ara::core::String strExtInternal = "Internal error";
ara::core::String strExtNotImplemented = "Not Implemented";
ara::core::String strExtRecoveryFailed = "Failed to perform recovery";
ara::core::String strExtPartialRecovery = "Recovery was partially successful, reset is required for some files";

ara::core::String strExtConfigUnavailable = "No appropriate configuration available to load";
ara::core::String strExtConfigParsingFailed = "Configuration field cannot be parsed as the expected type";
ara::core::String strExtConfigConstraintFailed = "TPS manifest constraint or similar internal constraint not met";
ara::core::String strExtConfigAmbiguous = "Configuration fields or mappings which should be unique are not";
ara::core::String strExtConfigInconsistent = "Multiple configuration fields representing the same information with "
                                             "different values exist";
ara::core::String strExtConfigFieldNotSet = "Configuration field expected to be set is null or empty";
ara::core::String strExtArithmeticOverflowFailed = "An over flow error occurred in the error check of the arithmetic "
                                                   "operation";
#endif

INSTANTIATE_TEST_CASE_P(
    PerErrorDomainEnumTesting,
    PerErrorDomainTest,
    ::testing::Values(std::make_pair(ara::per::PerErrc::kStorageNotFound, strStorageNotFound),
                      std::make_pair(ara::per::PerErrc::kKeyNotFound, strKeyNotFound),
                      std::make_pair(ara::per::PerErrc::kIllegalWriteAccess, strIllegalWriteAccess),
                      std::make_pair(ara::per::PerErrc::kPhysicalStorageFailure, strPhysicalStorageFailure),
                      std::make_pair(ara::per::PerErrc::kIntegrityCorrupted, strIntegrityCorrupted),
                      std::make_pair(ara::per::PerErrc::kValidationFailed, strValidationFailed),
                      std::make_pair(ara::per::PerErrc::kEncryptionFailed, strEncryptionFailed),
                      std::make_pair(ara::per::PerErrc::kDataTypeMismatch, strDataTypeMismatch),
                      std::make_pair(ara::per::PerErrc::kInitValueNotAvailable, strInitValueNotAvailable),
                      std::make_pair(ara::per::PerErrc::kResourceBusy, strResourceBusy),
                      std::make_pair(ara::per::PerErrc::kOutOfStorageSpace, strOutOfStorageSpace),
                      std::make_pair(ara::per::PerErrc::kFileNotFound, strFileNotFound),
                      std::make_pair(ara::per::PerErrc::kInvalidPosition, strInvalidPosition),
                      std::make_pair(ara::per::PerErrc::kIsEof, strIsEof),
                      std::make_pair(ara::per::PerErrc::kInvalidOpenMode, strInvalidOpenMode),
                      std::make_pair(ara::per::PerErrc::kInvalidSize, strInvalidSize),
                      std::make_pair(ara::per::PerErrc::kExtGeneric, strExtGeneric),
                      std::make_pair(ara::per::PerErrc::kExtParameter, strExtParameter),
                      std::make_pair(ara::per::PerErrc::kExtInternal, strExtInternal),
                      std::make_pair(ara::per::PerErrc::kExtNotImplemented, strExtNotImplemented),
                      std::make_pair(ara::per::PerErrc::kExtRecoveryFailed, strExtRecoveryFailed),
                      std::make_pair(ara::per::PerErrc::kExtPartialRecovery, strExtPartialRecovery),
                      std::make_pair(ara::per::PerErrc::kExtConfigUnavailable, strExtConfigUnavailable),
                      std::make_pair(ara::per::PerErrc::kExtConfigParsingFailed, strExtConfigParsingFailed),
                      std::make_pair(ara::per::PerErrc::kExtConfigConstraintFailed, strExtConfigConstraintFailed),
                      std::make_pair(ara::per::PerErrc::kExtConfigAmbiguous, strExtConfigAmbiguous),
                      std::make_pair(ara::per::PerErrc::kExtConfigInconsistent, strExtConfigInconsistent),
                      std::make_pair(ara::per::PerErrc::kExtConfigFieldNotSet, strExtConfigFieldNotSet),
                      std::make_pair(ara::per::PerErrc::kExtArithmeticOverflow, strExtArithmeticOverflowFailed)));

TEST_F(PerErrorDomainTest, ThrowError)
{
    EXPECT_THROW(Pid_obj->ThrowAsException(ara::per::PerErrc::kOutOfStorageSpace), ara::core::Exception);
}

}  // namespace per_error_domain_ut

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
