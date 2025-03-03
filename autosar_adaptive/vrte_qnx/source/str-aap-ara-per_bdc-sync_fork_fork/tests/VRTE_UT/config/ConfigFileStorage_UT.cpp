/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "config/file_storage.h"
#include "tests/mocks/config/mock_config_file_element.h"
#include "tests/mocks/config/mock_config_file_storage_parser.h"
#include "tests/mocks/config/mock_config_redundancy.h"

#include "tests/common/result_helper.h"

#include "tests/mocks/mock_logging.h"

#include <gtest/gtest.h>

#include <type_traits>

using ::testing::Mock;
using ::testing::Return;

using ara::core::Result;
using ara::core::StringView;

using ara::per::PerErrc;

using FsMappingT = STRFlatBuffer::PersistencyPortPrototypeToFileStorageMapping;
using FsInterfaceT = STRFlatBuffer::PersistencyFileStorageInterface;
using FsDeploymentT = STRFlatBuffer::PersistencyFileStorage;

using config::FileElement;
using config::FileStorage;
using config::RedundancyGranularity;
using config::RedundancyHandling;
using config::StorageUpdateStrategy;
using config::_detail::FileStorageSizes;
using config::_detail::Permissions;

/// @brief Test suite fixture.
class ConfigFileStorage_UT : public ::testing::Test
{
public:
    /// @brief Run once before first test in suite.
    static void
    SetUpTestSuite()
    {
        mockConfigFileStorageParserPtr = std::make_unique<MockConfigFileStorageParser>();
        mockConfigFileElementPtr = std::make_unique<MockConfigFileElement>();
        mockConfigRedundancyHandlingPtr = std::make_unique<MockConfigRedundancyHandling>();
    }

    /// @brief Run once after last test in suite.
    static void
    TearDownTestSuite()
    {
        mockConfigRedundancyHandlingPtr.reset();
        mockConfigFileElementPtr.reset();
        mockConfigFileStorageParserPtr.reset();
    }

protected:
    /// @brief Run once after every test in suite.
    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigFileElementPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigFileStorageParserPtr.get()));
    }
};

/// @brief FileStorage constructor fails from parseName returning an error.
TEST_F(ConfigFileStorage_UT, ConstructorFail_ParseNameError)
{
    // setup
    FsMappingT mFs;
    using ResT = Result<StringView>;

    // expectations
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseName).WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;

    FileStorage fs { utils::mocked, mFs, res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief FileStorage constructor fails because mapping has no deployment information.
TEST_F(ConfigFileStorage_UT, ConstructorFail_NoDeployment)
{
    // setup
    FsMappingT mFs;
    StringView name = "name";

    // expectations
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mFs, fileStorage()).WillRepeatedly(Return(nullptr));

    // test
    Result<void> res;
    FileStorage fs { utils::mocked, mFs, res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief FileStorage constructor fails from parsePermissionsAndInterface returning an error.
TEST_F(ConfigFileStorage_UT, ConstructorFail_ParsePermissionsAndInterfaceError)
{
    // setup
    FsMappingT mFs;
    StringView name = "name";
    FsDeploymentT dFs;
    using ResT = Result<std::pair<Permissions, const FsInterfaceT*>>;

    // expectations
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mFs, fileStorage()).WillRepeatedly(Return(&dFs));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parsePermissionsAndInterface)
        .WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    FileStorage fs { utils::mocked, mFs, res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief FileStorage constructor fails from parseUpdateStrategy returning an error.
TEST_F(ConfigFileStorage_UT, ConstructorFail_ParseUpdateStrategyError)
{
    // setup
    FsMappingT mFs;
    StringView name = "name";
    FsDeploymentT dFs;
    FsInterfaceT iFs;
    std::pair<Permissions, const FsInterfaceT*> permsIfacePair { Permissions::READ_WRITE, &iFs };
    using ResT = Result<StorageUpdateStrategy>;

    // expectations
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mFs, fileStorage()).WillRepeatedly(Return(&dFs));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseUpdateStrategy)
        .WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    FileStorage fs { utils::mocked, mFs, res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief FileStorage constructor fails from parseRedundancyGranularity returning an error.
TEST_F(ConfigFileStorage_UT, ConstructorFail_ParseRedundancyGranularityError)
{
    // setup
    FsMappingT mFs;
    StringView name = "name";
    FsDeploymentT dFs;
    FsInterfaceT iFs;
    std::pair<Permissions, const FsInterfaceT*> permsIfacePair { Permissions::READ_WRITE, &iFs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    using ResT = Result<RedundancyGranularity>;

    // expectations
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mFs, fileStorage()).WillRepeatedly(Return(&dFs));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseRedundancyGranularity)
        .WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    FileStorage fs { utils::mocked, mFs, res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief FileStorage constructor fails from parseSpecifier returning an error.
TEST_F(ConfigFileStorage_UT, ConstructorFail_ParseSpecifierError)
{
    // setup
    FsMappingT mFs;
    StringView name = "name";
    FsDeploymentT dFs;
    FsInterfaceT iFs;
    std::pair<Permissions, const FsInterfaceT*> permsIfacePair { Permissions::READ_WRITE, &iFs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    FileStorageSizes sizes {};
    using ResT = Result<InstanceSpecifier>;

    // expectations
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mFs, fileStorage()).WillRepeatedly(Return(&dFs));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSpecifier).WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    FileStorage fs { utils::mocked, mFs, res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief FileStorage constructor fails from parseVersion returning an error.
TEST_F(ConfigFileStorage_UT, ConstructorFail_ParseVersionError)
{
    // setup
    FsMappingT mFs;
    StringView name = "name";
    FsDeploymentT dFs;
    FsInterfaceT iFs;
    std::pair<Permissions, const FsInterfaceT*> permsIfacePair { Permissions::READ_WRITE, &iFs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    FileStorageSizes sizes {};
    InstanceSpecifier specifier { "instance/specifier" };
    using ResT = Result<StringView>;

    // expectations
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mFs, fileStorage()).WillRepeatedly(Return(&dFs));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSpecifier).WillOnce(Return(specifier));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseVersion).WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    FileStorage fs { utils::mocked, mFs, res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief FileStorage constructor fails from parseDeploymentUris returning an error.
TEST_F(ConfigFileStorage_UT, ConstructorFail_ParseDeploymentUrisError)
{
    // setup
    FsMappingT mFs;
    StringView name = "name";
    FsDeploymentT dFs;
    FsInterfaceT iFs;
    std::pair<Permissions, const FsInterfaceT*> permsIfacePair { Permissions::READ_WRITE, &iFs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    FileStorageSizes sizes {};
    InstanceSpecifier specifier { "instance/specifier" };
    StringView version = "1.2.3";
    using ResT = Result<StringView>;

    // expectations
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mFs, fileStorage()).WillRepeatedly(Return(&dFs));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSpecifier).WillOnce(Return(specifier));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseVersion).WillOnce(Return(version));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseDeploymentUris)
        .WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    FileStorage fs { utils::mocked, mFs, res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief FileStorage constructor fails from parseRedundancyHandlings returning an error.
TEST_F(ConfigFileStorage_UT, ConstructorFail_ParseRedundancyHandlingsError)
{
    // setup
    FsMappingT mFs;
    StringView name = "name";
    FsDeploymentT dFs;
    FsInterfaceT iFs;
    std::pair<Permissions, const FsInterfaceT*> permsIfacePair { Permissions::READ_WRITE, &iFs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    FileStorageSizes sizes {};
    InstanceSpecifier specifier { "instance/specifier" };
    StringView version = "1.2.3";
    StringView deploymentUri = "uri";
    using ResT = Result<Vector<RedundancyHandling>>;

    // expectations
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mFs, fileStorage()).WillRepeatedly(Return(&dFs));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSpecifier).WillOnce(Return(specifier));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseVersion).WillOnce(Return(version));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseDeploymentUris).WillOnce(Return(deploymentUri));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseRedundancyHandlings)
        .WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    FileStorage fs { utils::mocked, mFs, res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief FileStorage constructor fails from parseFileElements returning an error.
TEST_F(ConfigFileStorage_UT, ConstructorFail_ParseFileElementsError)
{
    // setup
    FsMappingT mFs;
    StringView name = "name";
    FsDeploymentT dFs;
    FsInterfaceT iFs;
    std::pair<Permissions, const FsInterfaceT*> permsIfacePair { Permissions::READ_WRITE, &iFs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    FileStorageSizes sizes {};
    InstanceSpecifier specifier { "instance/specifier" };
    StringView version = "1.2.3";
    StringView deploymentUri = "uri";
    Vector<RedundancyHandling> handlings;
    using ResT = Result<Vector<FileElement>>;

    // expectations
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mFs, fileStorage()).WillRepeatedly(Return(&dFs));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSpecifier).WillOnce(Return(specifier));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseVersion).WillOnce(Return(version));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseDeploymentUris).WillOnce(Return(deploymentUri));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseRedundancyHandlings).WillOnce(Return(handlings));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseFileElements).WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    FileStorage fs { utils::mocked, mFs, res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief FileStorage constructor success.
TEST_F(ConfigFileStorage_UT, ConstructorSuccess)
{
    // setup
    FsMappingT mFs;
    StringView name = "name";
    FsDeploymentT dFs;
    FsInterfaceT iFs;
    std::pair<Permissions, const FsInterfaceT*> permsIfacePair { Permissions::WRITE, &iFs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    FileStorageSizes sizes { .minimumSustainedSize = 5U, .maximumAllowedSize = 7U, .maxNumberOfFiles = 3U };
    InstanceSpecifier specifier { "instance/specifier" };
    StringView version = "1.2.3";
    StringView deploymentUri = "uri";
    Vector<RedundancyHandling> handlings;
    Vector<FileElement> files;

    // expectations
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mFs, fileStorage()).WillRepeatedly(Return(&dFs));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSpecifier).WillOnce(Return(specifier));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseVersion).WillOnce(Return(version));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseDeploymentUris).WillOnce(Return(deploymentUri));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseRedundancyHandlings).WillOnce(Return(handlings));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseFileElements).WillOnce(Return(files));

    // test
    Result<void> res;
    FileStorage fs { utils::mocked, mFs, res };
    ASSERT_RESULT_SUCCESS(res);

    // values
    EXPECT_EQ(fs.name(), name);
    EXPECT_FALSE(fs.readable());
    EXPECT_TRUE(fs.writable());
    EXPECT_EQ(fs.updateStrategy(), updateStrategy);
    EXPECT_EQ(fs.redundancy(), redundancyGranularity);
    EXPECT_EQ(fs.maximumAllowedSize(), sizes.maximumAllowedSize);
    EXPECT_EQ(fs.minimumSustainedSize(), sizes.minimumSustainedSize);
    EXPECT_EQ(fs.maxNumberOfFiles(), sizes.maxNumberOfFiles);
    EXPECT_EQ(fs.specifier(), specifier);
    EXPECT_EQ(fs.version(), version);
    ASSERT_EQ(fs.deploymentUris().size(), 1U);
    EXPECT_EQ(fs.deploymentUris().front(), deploymentUri);
    EXPECT_TRUE(fs.redundancyHandlings().empty());
    EXPECT_TRUE(fs.fileElements().empty());
}

/// @brief Member functions don't create copies of non-trivial types.
TEST_F(ConfigFileStorage_UT, MembersDontCopy)
{
    // setup
    FsMappingT mFs;
    StringView name = "name";
    FsDeploymentT dFs;
    FsInterfaceT iFs;
    std::pair<Permissions, const FsInterfaceT*> permsIfacePair { Permissions::READ_WRITE, &iFs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    FileStorageSizes sizes {};
    InstanceSpecifier specifier { "instance/specifier" };
    StringView version = "1.2.3";
    StringView deploymentUri = "uri";
    Vector<RedundancyHandling> handlings;
    Vector<FileElement> files;

    // expectations
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mFs, fileStorage()).WillRepeatedly(Return(&dFs));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSpecifier).WillOnce(Return(specifier));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseVersion).WillOnce(Return(version));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseDeploymentUris).WillOnce(Return(deploymentUri));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseRedundancyHandlings).WillOnce(Return(handlings));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseFileElements).WillOnce(Return(files));

    // test
    Result<void> res;
    FileStorage fs { utils::mocked, mFs, res };
    ASSERT_RESULT_SUCCESS(res);

    // check no copies were made
    // don't need to check RedundancyHandlings or FileElements since these are super cheap to copy
    EXPECT_EQ(fs.name().data(), name.data());
    EXPECT_TRUE(std::is_lvalue_reference<decltype(fs.specifier())>::value);
    EXPECT_TRUE(std::is_const<std::remove_reference<decltype(fs.specifier())>::type>::value);
    EXPECT_EQ(&fs.specifier(), &fs.specifier());
    EXPECT_EQ(fs.version().data(), version.data());
    ASSERT_EQ(fs.deploymentUris().size(), 1U);
    EXPECT_EQ(fs.deploymentUris().front().data(), deploymentUri.data());
}

/// @brief RedundancyHandling not held by FileStorage.
TEST_F(ConfigFileStorage_UT, RedundancyHandling_None)
{
    // base setup
    FsMappingT mFs;
    StringView name = "name";
    FsDeploymentT dFs;
    FsInterfaceT iFs;
    std::pair<Permissions, const FsInterfaceT*> permsIfacePair { Permissions::WRITE, &iFs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    FileStorageSizes sizes { .minimumSustainedSize = 5U, .maximumAllowedSize = 7U, .maxNumberOfFiles = 3U };
    InstanceSpecifier specifier { "instance/specifier" };
    StringView version = "1.2.3";
    StringView deploymentUri = "uri";
    Vector<RedundancyHandling> handlings;
    Vector<FileElement> files;

    // expectations
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mFs, fileStorage()).WillRepeatedly(Return(&dFs));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSpecifier).WillOnce(Return(specifier));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseVersion).WillOnce(Return(version));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseDeploymentUris).WillOnce(Return(deploymentUri));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseRedundancyHandlings).WillOnce(Return(handlings));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseFileElements).WillOnce(Return(files));

    // test
    Result<void> res;
    FileStorage fs { utils::mocked, mFs, res };
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_FALSE(fs.redundancyHandling(RedundancyHandling::Kind::M_OUT_OF_N).has_value());
    EXPECT_FALSE(fs.redundancyHandling(RedundancyHandling::Kind::CHECKSUM_CRC).has_value());
    EXPECT_FALSE(fs.redundancyHandling(RedundancyHandling::Kind::CHECKSUM_HASH).has_value());
}

/// @brief RedundancyHandling held exactly once by FileStorage.
TEST_F(ConfigFileStorage_UT, RedundancyHandling_Single)
{
    // base setup
    FsMappingT mFs;
    StringView name = "name";
    FsDeploymentT dFs;
    FsInterfaceT iFs;
    std::pair<Permissions, const FsInterfaceT*> permsIfacePair { Permissions::WRITE, &iFs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    FileStorageSizes sizes { .minimumSustainedSize = 5U, .maximumAllowedSize = 7U, .maxNumberOfFiles = 3U };
    InstanceSpecifier specifier { "instance/specifier" };
    StringView version = "1.2.3";
    StringView deploymentUri = "uri";
    Vector<RedundancyHandling> handlings { RedundancyHandling(utils::mocked) };
    Vector<FileElement> files;

    // expectations
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mFs, fileStorage()).WillRepeatedly(Return(&dFs));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSpecifier).WillOnce(Return(specifier));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseVersion).WillOnce(Return(version));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseDeploymentUris).WillOnce(Return(deploymentUri));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseRedundancyHandlings).WillOnce(Return(handlings));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseFileElements).WillOnce(Return(files));

    // test
    Result<void> res;
    FileStorage fs { utils::mocked, mFs, res };
    ASSERT_RESULT_SUCCESS(res);

    // loop
    for (auto&& kind : { RedundancyHandling::Kind::M_OUT_OF_N,
                         RedundancyHandling::Kind::CHECKSUM_CRC,
                         RedundancyHandling::Kind::CHECKSUM_HASH })
    {
        // expectations
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingPtr.get()));
        EXPECT_CALL(*mockConfigRedundancyHandlingPtr, kind).WillRepeatedly(Return(kind));

        // test
        EXPECT_TRUE(fs.redundancyHandling(kind).has_value());
    }
}

/// @brief RedundancyHandling held more than once by FileStorage.
TEST_F(ConfigFileStorage_UT, RedundancyHandling_Multi)
{
    // base setup
    FsMappingT mFs;
    StringView name = "name";
    FsDeploymentT dFs;
    FsInterfaceT iFs;
    std::pair<Permissions, const FsInterfaceT*> permsIfacePair { Permissions::WRITE, &iFs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    FileStorageSizes sizes { .minimumSustainedSize = 5U, .maximumAllowedSize = 7U, .maxNumberOfFiles = 3U };
    InstanceSpecifier specifier { "instance/specifier" };
    StringView version = "1.2.3";
    StringView deploymentUri = "uri";
    Vector<RedundancyHandling> handlings { 2U, RedundancyHandling(utils::mocked) };
    Vector<FileElement> files;

    // expectations
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mFs, fileStorage()).WillRepeatedly(Return(&dFs));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSpecifier).WillOnce(Return(specifier));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseVersion).WillOnce(Return(version));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseDeploymentUris).WillOnce(Return(deploymentUri));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseRedundancyHandlings).WillOnce(Return(handlings));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseFileElements).WillOnce(Return(files));

    // test
    Result<void> res;
    FileStorage fs { utils::mocked, mFs, res };
    ASSERT_RESULT_SUCCESS(res);

    // loop
    for (auto&& kind : { RedundancyHandling::Kind::M_OUT_OF_N,
                         RedundancyHandling::Kind::CHECKSUM_CRC,
                         RedundancyHandling::Kind::CHECKSUM_HASH })
    {
        // expectations
        EXPECT_TRUE(Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingPtr.get()));
        EXPECT_CALL(*mockConfigRedundancyHandlingPtr, kind).WillRepeatedly(Return(kind));

        // test
        EXPECT_FALSE(fs.redundancyHandling(kind).has_value());
    }
}

/// @brief FileElement not held by FileStorage.
TEST_F(ConfigFileStorage_UT, FileElement_NotExists)
{
    // base setup
    FsMappingT mFs;
    StringView name = "name";
    FsDeploymentT dFs;
    FsInterfaceT iFs;
    std::pair<Permissions, const FsInterfaceT*> permsIfacePair { Permissions::WRITE, &iFs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    FileStorageSizes sizes { .minimumSustainedSize = 5U, .maximumAllowedSize = 7U, .maxNumberOfFiles = 3U };
    InstanceSpecifier specifier { "instance/specifier" };
    StringView version = "1.2.3";
    StringView deploymentUri = "uri";
    Vector<RedundancyHandling> handlings;
    Vector<FileElement> files { FileElement(utils::mocked) };

    // expectations
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mFs, fileStorage()).WillRepeatedly(Return(&dFs));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSpecifier).WillOnce(Return(specifier));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseVersion).WillOnce(Return(version));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseDeploymentUris).WillOnce(Return(deploymentUri));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseRedundancyHandlings).WillOnce(Return(handlings));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseFileElements).WillOnce(Return(files));
    EXPECT_CALL(*mockConfigFileElementPtr, name).WillRepeatedly(Return(name));

    // test
    Result<void> res;
    FileStorage fs { utils::mocked, mFs, res };
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_FALSE(fs.fileElement("unknown").has_value());
}

/// @brief FileElement held by FileStorage.
TEST_F(ConfigFileStorage_UT, FileElement_Exists)
{
    // base setup
    FsMappingT mFs;
    StringView name = "name";
    FsDeploymentT dFs;
    FsInterfaceT iFs;
    std::pair<Permissions, const FsInterfaceT*> permsIfacePair { Permissions::WRITE, &iFs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    FileStorageSizes sizes { .minimumSustainedSize = 5U, .maximumAllowedSize = 7U, .maxNumberOfFiles = 3U };
    InstanceSpecifier specifier { "instance/specifier" };
    StringView version = "1.2.3";
    StringView deploymentUri = "uri";
    Vector<RedundancyHandling> handlings;
    Vector<FileElement> files { FileElement(utils::mocked) };

    // expectations
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mFs, fileStorage()).WillRepeatedly(Return(&dFs));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseSpecifier).WillOnce(Return(specifier));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseVersion).WillOnce(Return(version));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseDeploymentUris).WillOnce(Return(deploymentUri));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseRedundancyHandlings).WillOnce(Return(handlings));
    EXPECT_CALL(*mockConfigFileStorageParserPtr, parseFileElements).WillOnce(Return(files));
    EXPECT_CALL(*mockConfigFileElementPtr, name).WillRepeatedly(Return(name));

    // test
    Result<void> res;
    FileStorage fs { utils::mocked, mFs, res };
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(fs.fileElement(name).has_value());
}

/// @brief Generic main for tests, returns 0 if all tests run successfully
int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
