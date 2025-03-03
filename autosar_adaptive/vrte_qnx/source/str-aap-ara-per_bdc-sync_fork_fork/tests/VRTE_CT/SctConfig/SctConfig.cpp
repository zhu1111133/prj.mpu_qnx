/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "config/_detail/file_storage_parser.h"
#include "config/_detail/key_value_storage_parser.h"
#include "config/_detail/validation.h"
#include "config/config.h"
#include "tests/mocks/utils/mock_environment.h"

#include <ara/core/result.h>

#include "tests/common/result_helper.h"

#include "tests/mocks/mock_flatcfg.h"
#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <type_traits>

using ::testing::Return;

/// @brief Always evaluates to false, but dependent type prevents static_assert unless instantiated.
template <class T>
constexpr bool always_false = false;

/// @brief A type implicitly convertible to any const T&.
/// @note  Must not be ODR used.
class ImplicitlyConvertibleToAnything
{
public:
    /// @brief Intentionally not defined; not usable at runtime.
    template <class T>
    typename std::add_rvalue_reference<T>::type
    as() const noexcept;

    /// @brief Intentionally not defined; not usable at runtime.
    template <class T>
    operator const T&() const noexcept;
};

/// @brief Test suite fixture.
class SctConfig : public ::testing::Test
{ };

TEST_F(SctConfig, S1_ConfigLayoutMirrorsAutosar)
{
    using namespace ara::core;
    using namespace config;
    ImplicitlyConvertibleToAnything obj;

    // asserts that the function being called has the signature: ret type::fn(params)
#define ASSERT_IS_SIGNATURE(ret, type, fn, params) \
    ASSERT_TRUE((std::is_same<ret, decltype(std::declval<type>().fn params)>::value))

    // both storage types are obtainable from Config
    ASSERT_IS_SIGNATURE(Optional<FileStorage>, Config, fileStorage, (obj.as<StringView>()));
    ASSERT_IS_SIGNATURE(Optional<KeyValueStorage>, Config, keyValueStorage, (obj.as<StringView>()));

    // both element types are obtainable from their storage
    ASSERT_IS_SIGNATURE(Optional<FileElement>, FileStorage, fileElement, (obj.as<StringView>()));
    ASSERT_IS_SIGNATURE(Optional<DataElement>, KeyValueStorage, dataElement, (obj.as<StringView>()));

    // both storage types share an abstract base class
    ASSERT_TRUE(std::is_abstract<Storage>::value);
    ASSERT_TRUE((std::is_base_of<Storage, FileStorage>::value));
    ASSERT_TRUE((std::is_base_of<Storage, KeyValueStorage>::value));
}

/// @brief Check all public member functions are const.
TEST_F(SctConfig, S2_ConfigReadOnly)
{
    using namespace ara::core;
    using namespace config;
    ImplicitlyConvertibleToAnything obj;

    // asserts that the function call type{}.fn(params) is const qualified
#define ASSERT_IS_CONST(type, fn, params) ASSERT_FALSE((always_false<decltype(std::declval<const type>().fn params)>))

    // config
    ASSERT_IS_CONST(Config, centralStorageUri, ());
    ASSERT_IS_CONST(Config, fileStorages, ());
    ASSERT_IS_CONST(Config, keyValueStorages, ());
    ASSERT_IS_CONST(Config, fileStorage, (obj.as<StringView>()));
    ASSERT_IS_CONST(Config, keyValueStorage, (obj.as<StringView>()));
    ASSERT_IS_CONST(Config, fileStorage, (obj.as<const InstanceSpecifier&>()));
    ASSERT_IS_CONST(Config, keyValueStorage, (obj.as<const InstanceSpecifier&>()));

    // storage
    ASSERT_IS_CONST(Storage, readable, ());
    ASSERT_IS_CONST(Storage, writable, ());
    ASSERT_IS_CONST(Storage, updateStrategy, ());
    ASSERT_IS_CONST(Storage, redundancy, ());
    ASSERT_IS_CONST(Storage, maximumAllowedSize, ());
    ASSERT_IS_CONST(Storage, minimumSustainedSize, ());
    ASSERT_IS_CONST(Storage, name, ());
    ASSERT_IS_CONST(Storage, specifier, ());
    ASSERT_IS_CONST(Storage, redundancyHandlings, ());
    ASSERT_IS_CONST(Storage, redundancyHandling, (obj.as<RedundancyHandling::Kind>()));
    ASSERT_IS_CONST(Storage, deploymentUris, ());
    ASSERT_IS_CONST(Storage, mainDeploymentUri, ());
    ASSERT_IS_CONST(Storage, version, ());

    // file storage
    ASSERT_IS_CONST(FileStorage, maxNumberOfFiles, ());
    ASSERT_IS_CONST(FileStorage, fileElements, ());
    ASSERT_IS_CONST(FileStorage, fileElement, (obj.as<StringView>()));

    // key value storage
    ASSERT_IS_CONST(KeyValueStorage, dataElements, ());
    ASSERT_IS_CONST(KeyValueStorage, dataElement, (obj.as<StringView>()));

    // file element
    ASSERT_IS_CONST(FileElement, updateStrategy, ());
    ASSERT_IS_CONST(FileElement, name, ());
    ASSERT_IS_CONST(FileElement, contentUri, ());

    // data element
    ASSERT_IS_CONST(DataElement, updateStrategy, ());
    ASSERT_IS_CONST(DataElement, key, ());
    ASSERT_IS_CONST(DataElement, valueType, ());
    ASSERT_IS_CONST(DataElement, initValue, ());

    // redundancy base
    ASSERT_IS_CONST(RedundancyHandling, kind, ());
    ASSERT_IS_CONST(RedundancyHandling, scope, ());
    ASSERT_IS_CONST(RedundancyHandling, asMOutOfN, ());
    ASSERT_IS_CONST(RedundancyHandling, asCrc, ());
    ASSERT_IS_CONST(RedundancyHandling, asHash, ());

    // redundancy child
    ASSERT_IS_CONST(RedundancyHandlingMOutOfN, m, ());
    ASSERT_IS_CONST(RedundancyHandlingMOutOfN, n, ());
    ASSERT_IS_CONST(RedundancyHandlingMOutOfN, mike, ());
    ASSERT_IS_CONST(RedundancyHandlingMOutOfN, november, ());
    ASSERT_IS_CONST(RedundancyHandlingChecksum, algorithmFamily, ());
    ASSERT_IS_CONST(RedundancyHandlingChecksum, length, ());
    // no checks necessary for RedundancyHandlingCrc because full API is inherited from RedundancyHandlingChecksum
    ASSERT_IS_CONST(RedundancyHandlingHash, initializationVectorLength, ());
}

/*
TEST_F(SctConfig, S3_ConfigCacheOnLoad);

TEST_F(SctConfig, S4_ConfigMethodsNoResultT)
{
    using T = ImplicitlyConvertibleToAnythingButResult;

#define NOT_RESULT(type, fn, params) ASSERT_FALSE(IsResult<decltype(std::declval<type>().fn params)>)

    // config
    NOT_RESULT(config::Config, centralStorageUri, ());
}

TEST_F(SctConfig, S5_ConfigNoPublicCtor);

TEST_F(SctConfig, S6_ConfigNoAllocAfterLoad);

TEST_F(SctConfig, S7_ConfigMethodsNoCopies);

TEST_F(SctConfig, S8_ConfigStringsNullTerminated);

TEST_F(SctConfig, S9_ConfigDirPathsEndWithSeparator);
*/

/// @brief Check that URI strings without scheme are treated as if they had the scheme file:// - file storages
TEST_F(SctConfig, S10a_ConfigUriSchemeDefaultsToFileFS)
{
    // test URI string without scheme
    std::string uriString = "/opt/vrte/share/demo/str-aap-ara-per/dbfiles/test.csv";
    STRFlatBuffer::PersistencyFileStorage dep;

    // expectations
    EXPECT_CALL(dep, uri()).WillRepeatedly(Return(&uriString));

    // test
    auto res = config::_detail::FileStorageParser::parseDeploymentUris(dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(uriString, res.Value());
}

/// @brief Check that URI strings without scheme are treated as if they had the scheme file:// - key/value storages
TEST_F(SctConfig, S10b_ConfigUriSchemeDefaultsToFileKVS)
{
    // test URI string without scheme
    std::string uriString = "/opt/vrte/share/demo/str-aap-ara-per/dbfiles/test.csv";
    STRFlatBuffer::PersistencyKeyValueStorage dep;

    // expectations
    EXPECT_CALL(dep, uri()).WillRepeatedly(Return(&uriString));

    // test
    auto res = config::_detail::KeyValueStorageParser::parseDeploymentUris(dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(uriString, res.Value());
}

/// @brief Check that URI strings with a scheme are considered valid only if they have the scheme file:// - file storages
TEST_F(SctConfig, S11a_ConfigUriSchemeOnlyFileValidFS)
{
    STRFlatBuffer::PersistencyFileStorage dep;

    // test bad scheme
    std::string uriStringSchemeNOK = "testscheme://";
    std::string uriStringPathNOK = "/opt/vrte/share/demo/str-aap-ara-per/dbfiles/test.csv";
    std::string uriStringNOK = uriStringSchemeNOK + uriStringPathNOK;

    // expectations
    EXPECT_CALL(dep, uri()).WillRepeatedly(Return(&uriStringNOK));

    // test
    auto res1 = config::_detail::FileStorageParser::parseDeploymentUris(dep, "");
    //  instead of testing for success, EXPECT_RESULT_ERRORCODE_EQ(res1, ara::per::PerErrc::kExtConfigParsingFailed);
    //  should be used in the next major release
    ASSERT_RESULT_SUCCESS(res1);
    EXPECT_EQ(uriStringPathNOK, res1.Value());

    // test good scheme
    std::string uriStringSchemeOK = "file://";
    std::string uriStringPathOK = "/opt/vrte/share/demo/str-aap-ara-per/dbfiles/test.csv";
    std::string uriStringOK = uriStringSchemeOK + uriStringPathOK;

    // expectations
    EXPECT_CALL(dep, uri()).WillRepeatedly(Return(&uriStringOK));

    // test
    auto res2 = config::_detail::FileStorageParser::parseDeploymentUris(dep, "");
    ASSERT_RESULT_SUCCESS(res2);
    EXPECT_EQ(uriStringPathOK, res2.Value());
}

/// @brief Check that URI strings with a scheme are considered valid only if they have the scheme file:// - key/value storages
TEST_F(SctConfig, S11b_ConfigUriSchemeOnlyFileValidKVS)
{
    STRFlatBuffer::PersistencyKeyValueStorage dep;

    // test bad scheme
    std::string uriStringSchemeNOK = "testscheme://";
    std::string uriStringPathNOK = "/opt/vrte/share/demo/str-aap-ara-per/dbfiles/test.csv";
    std::string uriStringNOK = uriStringSchemeNOK + uriStringPathNOK;

    // expectations
    EXPECT_CALL(dep, uri()).WillRepeatedly(Return(&uriStringNOK));

    // test
    auto res1 = config::_detail::KeyValueStorageParser::parseDeploymentUris(dep, "");
    //  instead of testing for success, EXPECT_RESULT_ERRORCODE_EQ(res1, ara::per::PerErrc::kExtConfigParsingFailed);
    //  should be used in the next major release
    ASSERT_RESULT_SUCCESS(res1);
    EXPECT_EQ(uriStringPathNOK, res1.Value());

    // test good scheme
    std::string uriStringSchemeOK = "file://";
    std::string uriStringPathOK = "/opt/vrte/share/demo/str-aap-ara-per/dbfiles/test.csv";
    std::string uriStringOK = uriStringSchemeOK + uriStringPathOK;

    // expectations
    EXPECT_CALL(dep, uri()).WillRepeatedly(Return(&uriStringOK));

    // test
    auto res2 = config::_detail::KeyValueStorageParser::parseDeploymentUris(dep, "");
    ASSERT_RESULT_SUCCESS(res2);
    EXPECT_EQ(uriStringPathOK, res2.Value());
}

/// @brief Check that URI strings are considered valid only if they are not containing invalid substrings - file storages
TEST_F(SctConfig, S12a_ConfigUriPathRejectedSubstringsFS)
{
    std::string uriStringScheme = "file://";
    ara::core::Array<std::string, 7> uriStringPaths = { "/opt/vrte/share/demo/str,-aap-ara-per/dbfiles/test.csv",
                                                        "/opt/vrte/share/demo/str;-aap-ara-per/dbfiles/test.csv",
                                                        "/opt/vrte/share/demo/str\0-aap-ara-per/dbfiles/test.csv",
                                                        "/opt/vrte/share/demo./str-aap-ara-per/dbfiles/test.csv",
                                                        "/opt/vrte/share/demo../str-aap-ara-per/dbfiles/test.csv",
                                                        "/opt/vrte/share/demo/.str-aap-ara-per/dbfiles/test.csv",
                                                        "/opt/vrte/share/demo/..str-aap-ara-per/dbfiles/test.csv" };

    STRFlatBuffer::PersistencyFileStorage dep;

    for (auto&& uriStringPath : uriStringPaths)
    {
        std::string uriString = uriStringScheme + uriStringPath;
        SCOPED_TRACE("UriString : " + uriString);

        // expectations
        EXPECT_CALL(dep, uri()).WillRepeatedly(Return(&uriString));

        // test
        auto res = config::_detail::FileStorageParser::parseDeploymentUris(dep, "");
        //  instead of testing for success, EXPECT_RESULT_ERRORCODE_EQ(res, ara::per::PerErrc::kExtConfigParsingFailed);
        //  should be used in the next major release
        ASSERT_RESULT_SUCCESS(res);
        EXPECT_EQ(uriStringPath, res.Value());
    }
}

/// @brief Check that URI strings are considered valid only if they are not containing invalid substrings - key/value storages
TEST_F(SctConfig, S12b_ConfigUriPathRejectedSubstringsKVS)
{
    std::string uriStringScheme = "file://";
    ara::core::Array<std::string, 7> uriStringPaths = { "/opt/vrte/share/demo/str,-aap-ara-per/dbfiles/test.csv",
                                                        "/opt/vrte/share/demo/str;-aap-ara-per/dbfiles/test.csv",
                                                        "/opt/vrte/share/demo/str\0-aap-ara-per/dbfiles/test.csv",
                                                        "/opt/vrte/share/demo./str-aap-ara-per/dbfiles/test.csv",
                                                        "/opt/vrte/share/demo../str-aap-ara-per/dbfiles/test.csv",
                                                        "/opt/vrte/share/demo/.str-aap-ara-per/dbfiles/test.csv",
                                                        "/opt/vrte/share/demo/..str-aap-ara-per/dbfiles/test.csv" };

    STRFlatBuffer::PersistencyKeyValueStorage dep;

    for (auto&& uriStringPath : uriStringPaths)
    {
        std::string uriString = uriStringScheme + uriStringPath;
        SCOPED_TRACE("UriString : " + uriString);

        // expectations
        EXPECT_CALL(dep, uri()).WillRepeatedly(Return(&uriString));

        // test
        auto res = config::_detail::KeyValueStorageParser::parseDeploymentUris(dep, "");
        //  instead of testing for success, EXPECT_RESULT_ERRORCODE_EQ(res, ara::per::PerErrc::kExtConfigParsingFailed);
        //  should be used in the next major release
        ASSERT_RESULT_SUCCESS(res);
        EXPECT_EQ(uriStringPath, res.Value());
    }
}

/// @brief Check that URI strings are considered valid only if the path starts with the '/' character - file storages
TEST_F(SctConfig, S13a_ConfigUriPathLeadingSlashFS)
{
    STRFlatBuffer::PersistencyFileStorage dep;

    // test path without starting '/'
    std::string uriStringSchemeNOK = "file://";
    std::string uriStringPathNOK = "opt/vrte/share/demo/str-aap-ara-per/dbfiles/test.csv";
    std::string uriStringNOK = uriStringSchemeNOK + uriStringPathNOK;

    // expectations
    EXPECT_CALL(dep, uri()).WillRepeatedly(Return(&uriStringNOK));

    // test
    auto res1 = config::_detail::FileStorageParser::parseDeploymentUris(dep, "");
    //  instead of testing for success, EXPECT_RESULT_ERRORCODE_EQ(res1, ara::per::PerErrc::kExtConfigParsingFailed);
    //  should be used in the next major release
    ASSERT_RESULT_SUCCESS(res1);
    EXPECT_EQ(uriStringPathNOK, res1.Value());

    // test path with starting '/'
    std::string uriStringSchemeOK = "file://";
    std::string uriStringPathOK = "/opt/vrte/share/demo/str-aap-ara-per/dbfiles/test.csv";
    std::string uriStringOK = uriStringSchemeOK + uriStringPathOK;

    // expectations
    EXPECT_CALL(dep, uri()).WillRepeatedly(Return(&uriStringOK));

    // test
    auto res2 = config::_detail::FileStorageParser::parseDeploymentUris(dep, "");
    ASSERT_RESULT_SUCCESS(res2);
    EXPECT_EQ(uriStringPathOK, res2.Value());
}

/// @brief Check that URI strings are considered valid only if the path starts with the '/' character - key/value storages
TEST_F(SctConfig, S13b_ConfigUriPathLeadingSlashKVS)
{
    STRFlatBuffer::PersistencyKeyValueStorage dep;

    // test path without starting '/'
    std::string uriStringSchemeNOK = "file://";
    std::string uriStringPathNOK = "opt/vrte/share/demo/str-aap-ara-per/dbfiles/test.csv";
    std::string uriStringNOK = uriStringSchemeNOK + uriStringPathNOK;

    // expectations
    EXPECT_CALL(dep, uri()).WillRepeatedly(Return(&uriStringNOK));

    // test
    auto res1 = config::_detail::KeyValueStorageParser::parseDeploymentUris(dep, "");
    //  instead of testing for success, EXPECT_RESULT_ERRORCODE_EQ(res1, ara::per::PerErrc::kExtConfigParsingFailed);
    //  should be used in the next major release
    ASSERT_RESULT_SUCCESS(res1);
    EXPECT_EQ(uriStringPathNOK, res1.Value());

    // test path with starting '/'
    std::string uriStringSchemeOK = "file://";
    std::string uriStringPathOK = "/opt/vrte/share/demo/str-aap-ara-per/dbfiles/test.csv";
    std::string uriStringOK = uriStringSchemeOK + uriStringPathOK;

    // expectations
    EXPECT_CALL(dep, uri()).WillRepeatedly(Return(&uriStringOK));

    // test
    auto res2 = config::_detail::KeyValueStorageParser::parseDeploymentUris(dep, "");
    ASSERT_RESULT_SUCCESS(res2);
    EXPECT_EQ(uriStringPathOK, res2.Value());
}

/*
TEST_F(SctConfig, S14_ConfigGetStorageWithShortnameAndSpecifier);
*/

/// @brief Generic main for tests, returns 0 if all tests run successfully
int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}