/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "config/key_value_storage.h"
#include "tests/mocks/config/mock_config_data_element.h"
#include "tests/mocks/config/mock_config_key_value_storage_parser.h"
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

using KvsIrefT = STRFlatBuffer::IREF4KeyValueStoragePortPrototype;
using KvsMappingT = STRFlatBuffer::PersistencyPortPrototypeToKeyValueStorageMapping;
using KvsPortT = STRFlatBuffer::PersistencyPortPrototype;
using KvsInterfaceT = STRFlatBuffer::PersistencyKeyValueStorageInterface;
using KvsDeploymentT = STRFlatBuffer::PersistencyKeyValueStorage;

using config::DataElement;
using config::KeyValueStorage;
using config::RedundancyGranularity;
using config::RedundancyHandling;
using config::StorageUpdateStrategy;
using config::_detail::KeyValueStorageSizes;
using config::_detail::Permissions;

/// @brief Test suite fixture.
class ConfigKeyValueStorage_UT : public ::testing::Test
{
public:
    /// @brief Run once before first test in suite.
    static void
    SetUpTestSuite()
    {
        mockConfigKeyValueStorageParserPtr = std::make_unique<MockConfigKeyValueStorageParser>();
        mockConfigDataElementPtr = std::make_unique<MockConfigDataElement>();
        mockConfigRedundancyHandlingPtr = std::make_unique<MockConfigRedundancyHandling>();
    }

    /// @brief Run once after last test in suite.
    static void
    TearDownTestSuite()
    {
        mockConfigRedundancyHandlingPtr.reset();
        mockConfigDataElementPtr.reset();
        mockConfigKeyValueStorageParserPtr.reset();
    }

protected:
    /// @brief Run once after every test in suite.
    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigDataElementPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigKeyValueStorageParserPtr.get()));
    }
};

/// @brief KeyValueStorage constructor fails from parseName returning an error.
TEST_F(ConfigKeyValueStorage_UT, ConstructorFail_ParseNameError)
{
    // setup
    KvsMappingT mKvs;
    using ResT = Result<StringView>;

    // expectations
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseName).WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    KeyValueStorage kvs { utils::mocked, mKvs, res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief KeyValueStorage constructor fails because mapping has no deployment information.
TEST_F(ConfigKeyValueStorage_UT, ConstructorFail_NoDeployment)
{
    // setup
    KvsMappingT mKvs;
    StringView name = "name";

    // expectations
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mKvs, keyValueStorage()).WillRepeatedly(Return(nullptr));

    // test
    Result<void> res;
    KeyValueStorage kvs { utils::mocked, mKvs, res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief KeyValueStorage constructor fails because iref is null.
TEST_F(ConfigKeyValueStorage_UT, ConstructorFail_NoIref)
{
    // setup
    KvsMappingT mKvs;
    StringView name = "name";
    KvsDeploymentT dKvs;

    // expectations
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mKvs, keyValueStorage()).WillRepeatedly(Return(&dKvs));
    EXPECT_CALL(mKvs, iref()).WillRepeatedly(Return(nullptr));

    // test
    Result<void> res;
    KeyValueStorage kvs { utils::mocked, mKvs, res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief KeyValueStorage constructor fails because iref port is null.
TEST_F(ConfigKeyValueStorage_UT, ConstructorFail_NoIrefPort)
{
    // setup
    KvsMappingT mKvs;
    StringView name = "name";
    KvsDeploymentT dKvs;
    KvsIrefT rKvs;

    // expectations
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mKvs, keyValueStorage()).WillRepeatedly(Return(&dKvs));
    EXPECT_CALL(mKvs, iref()).WillRepeatedly(Return(&rKvs));
    EXPECT_CALL(rKvs, port()).WillRepeatedly(Return(nullptr));

    // test
    Result<void> res;
    KeyValueStorage kvs { utils::mocked, mKvs, res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief KeyValueStorage constructor fails from parsePermissionsAndInterface returning an error.
TEST_F(ConfigKeyValueStorage_UT, ConstructorFail_ParsePermissionsAndInterfaceError)
{
    // setup
    KvsMappingT mKvs;
    StringView name = "name";
    KvsDeploymentT dKvs;
    KvsIrefT rKvs;
    KvsPortT pKvs;
    using ResT = Result<std::pair<Permissions, const KvsInterfaceT*>>;

    // expectations
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mKvs, keyValueStorage()).WillRepeatedly(Return(&dKvs));
    EXPECT_CALL(mKvs, iref()).WillRepeatedly(Return(&rKvs));
    EXPECT_CALL(rKvs, port()).WillRepeatedly(Return(&pKvs));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parsePermissionsAndInterface)
        .WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    KeyValueStorage kvs { utils::mocked, mKvs, res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief KeyValueStorage constructor fails from parseUpdateStrategy returning an error.
TEST_F(ConfigKeyValueStorage_UT, ConstructorFail_ParseUpdateStrategyError)
{
    // setup
    KvsMappingT mKvs;
    StringView name = "name";
    KvsDeploymentT dKvs;
    KvsIrefT rKvs;
    KvsPortT pKvs;
    KvsInterfaceT iKvs;
    std::pair<Permissions, const KvsInterfaceT*> permsIfacePair { Permissions::READ_WRITE, &iKvs };
    using ResT = Result<StorageUpdateStrategy>;

    // expectations
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mKvs, keyValueStorage()).WillRepeatedly(Return(&dKvs));
    EXPECT_CALL(mKvs, iref()).WillRepeatedly(Return(&rKvs));
    EXPECT_CALL(rKvs, port()).WillRepeatedly(Return(&pKvs));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseUpdateStrategy)
        .WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    KeyValueStorage kvs { utils::mocked, mKvs, res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief KeyValueStorage constructor fails from parseRedundancyGranularity returning an error.
TEST_F(ConfigKeyValueStorage_UT, ConstructorFail_ParseRedundancyGranularityError)
{
    // setup
    KvsMappingT mKvs;
    StringView name = "name";
    KvsDeploymentT dKvs;
    KvsIrefT rKvs;
    KvsPortT pKvs;
    KvsInterfaceT iKvs;
    std::pair<Permissions, const KvsInterfaceT*> permsIfacePair { Permissions::READ_WRITE, &iKvs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    using ResT = Result<RedundancyGranularity>;

    // expectations
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mKvs, keyValueStorage()).WillRepeatedly(Return(&dKvs));
    EXPECT_CALL(mKvs, iref()).WillRepeatedly(Return(&rKvs));
    EXPECT_CALL(rKvs, port()).WillRepeatedly(Return(&pKvs));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseRedundancyGranularity)
        .WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    KeyValueStorage kvs { utils::mocked, mKvs, res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief KeyValueStorage constructor fails from parseSpecifier returning an error.
TEST_F(ConfigKeyValueStorage_UT, ConstructorFail_ParseSpecifierError)
{
    // setup
    KvsMappingT mKvs;
    StringView name = "name";
    KvsDeploymentT dKvs;
    KvsIrefT rKvs;
    KvsPortT pKvs;
    KvsInterfaceT iKvs;
    std::pair<Permissions, const KvsInterfaceT*> permsIfacePair { Permissions::READ_WRITE, &iKvs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    KeyValueStorageSizes sizes {};
    using ResT = Result<InstanceSpecifier>;

    // expectations
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mKvs, keyValueStorage()).WillRepeatedly(Return(&dKvs));
    EXPECT_CALL(mKvs, iref()).WillRepeatedly(Return(&rKvs));
    EXPECT_CALL(rKvs, port()).WillRepeatedly(Return(&pKvs));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSpecifier)
        .WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    KeyValueStorage kvs { utils::mocked, mKvs, res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief KeyValueStorage constructor fails from parseVersion returning an error.
TEST_F(ConfigKeyValueStorage_UT, ConstructorFail_ParseVersionError)
{
    // setup
    KvsMappingT mKvs;
    StringView name = "name";
    KvsDeploymentT dKvs;
    KvsIrefT rKvs;
    KvsPortT pKvs;
    KvsInterfaceT iKvs;
    std::pair<Permissions, const KvsInterfaceT*> permsIfacePair { Permissions::READ_WRITE, &iKvs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    KeyValueStorageSizes sizes {};
    InstanceSpecifier specifier { "instance/specifier" };
    using ResT = Result<StringView>;

    // expectations
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mKvs, keyValueStorage()).WillRepeatedly(Return(&dKvs));
    EXPECT_CALL(mKvs, iref()).WillRepeatedly(Return(&rKvs));
    EXPECT_CALL(rKvs, port()).WillRepeatedly(Return(&pKvs));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSpecifier).WillOnce(Return(specifier));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseVersion).WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    KeyValueStorage kvs { utils::mocked, mKvs, res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief KeyValueStorage constructor fails from parseDeploymentUris returning an error.
TEST_F(ConfigKeyValueStorage_UT, ConstructorFail_ParseDeploymentUrisError)
{
    // setup
    KvsMappingT mKvs;
    StringView name = "name";
    KvsDeploymentT dKvs;
    KvsIrefT rKvs;
    KvsPortT pKvs;
    KvsInterfaceT iKvs;
    std::pair<Permissions, const KvsInterfaceT*> permsIfacePair { Permissions::READ_WRITE, &iKvs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    KeyValueStorageSizes sizes {};
    InstanceSpecifier specifier { "instance/specifier" };
    StringView version = "1.2.3";
    using ResT = Result<StringView>;

    // expectations
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mKvs, keyValueStorage()).WillRepeatedly(Return(&dKvs));
    EXPECT_CALL(mKvs, iref()).WillRepeatedly(Return(&rKvs));
    EXPECT_CALL(rKvs, port()).WillRepeatedly(Return(&pKvs));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSpecifier).WillOnce(Return(specifier));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseVersion).WillOnce(Return(version));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseDeploymentUris)
        .WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    KeyValueStorage kvs { utils::mocked, mKvs, res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief KeyValueStorage constructor fails from parseRedundancyHandlings returning an error.
TEST_F(ConfigKeyValueStorage_UT, ConstructorFail_ParseRedundancyHandlingsError)
{
    // setup
    KvsMappingT mKvs;
    StringView name = "name";
    KvsDeploymentT dKvs;
    KvsIrefT rKvs;
    KvsPortT pKvs;
    KvsInterfaceT iKvs;
    std::pair<Permissions, const KvsInterfaceT*> permsIfacePair { Permissions::READ_WRITE, &iKvs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    KeyValueStorageSizes sizes {};
    InstanceSpecifier specifier { "instance/specifier" };
    StringView version = "1.2.3";
    StringView deploymentUri = "uri";
    using ResT = Result<Vector<RedundancyHandling>>;

    // expectations
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mKvs, keyValueStorage()).WillRepeatedly(Return(&dKvs));
    EXPECT_CALL(mKvs, iref()).WillRepeatedly(Return(&rKvs));
    EXPECT_CALL(rKvs, port()).WillRepeatedly(Return(&pKvs));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSpecifier).WillOnce(Return(specifier));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseVersion).WillOnce(Return(version));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseDeploymentUris).WillOnce(Return(deploymentUri));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseRedundancyHandlings)
        .WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    KeyValueStorage kvs { utils::mocked, mKvs, res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief KeyValueStorage constructor fails from parseDataElements returning an error.
TEST_F(ConfigKeyValueStorage_UT, ConstructorFail_ParseDataElementsError)
{
    // setup
    KvsMappingT mKvs;
    StringView name = "name";
    KvsDeploymentT dKvs;
    KvsIrefT rKvs;
    KvsPortT pKvs;
    KvsInterfaceT iKvs;
    std::pair<Permissions, const KvsInterfaceT*> permsIfacePair { Permissions::READ_WRITE, &iKvs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    KeyValueStorageSizes sizes {};
    InstanceSpecifier specifier { "instance/specifier" };
    StringView version = "1.2.3";
    StringView deploymentUri = "uri";
    Vector<RedundancyHandling> handlings;
    using ResT = Result<Vector<DataElement>>;

    // expectations
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mKvs, keyValueStorage()).WillRepeatedly(Return(&dKvs));
    EXPECT_CALL(mKvs, iref()).WillRepeatedly(Return(&rKvs));
    EXPECT_CALL(rKvs, port()).WillRepeatedly(Return(&pKvs));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSpecifier).WillOnce(Return(specifier));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseVersion).WillOnce(Return(version));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseDeploymentUris).WillOnce(Return(deploymentUri));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseRedundancyHandlings).WillOnce(Return(handlings));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseDataElements)
        .WillOnce(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    Result<void> res;
    KeyValueStorage kvs { utils::mocked, mKvs, res };
    EXPECT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief KeyValueStorage constructor success.
TEST_F(ConfigKeyValueStorage_UT, ConstructorSuccess)
{
    // setup
    KvsMappingT mKvs;
    StringView name = "name";
    KvsDeploymentT dKvs;
    KvsIrefT rKvs;
    KvsPortT pKvs;
    KvsInterfaceT iKvs;
    std::pair<Permissions, const KvsInterfaceT*> permsIfacePair { Permissions::READ, &iKvs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    KeyValueStorageSizes sizes { .minimumSustainedSize = 5U, .maximumAllowedSize = 7U };
    InstanceSpecifier specifier { "instance/specifier" };
    StringView version = "1.2.3";
    StringView deploymentUri = "uri";
    Vector<RedundancyHandling> handlings;
    Vector<DataElement> datas;

    // expectations
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mKvs, keyValueStorage()).WillRepeatedly(Return(&dKvs));
    EXPECT_CALL(mKvs, iref()).WillRepeatedly(Return(&rKvs));
    EXPECT_CALL(rKvs, port()).WillRepeatedly(Return(&pKvs));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSpecifier).WillOnce(Return(specifier));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseVersion).WillOnce(Return(version));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseDeploymentUris).WillOnce(Return(deploymentUri));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseRedundancyHandlings).WillOnce(Return(handlings));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseDataElements).WillOnce(Return(datas));

    // test
    Result<void> res;
    KeyValueStorage kvs { utils::mocked, mKvs, res };
    ASSERT_RESULT_SUCCESS(res);

    // values
    EXPECT_EQ(kvs.name(), name);
    EXPECT_TRUE(kvs.readable());
    EXPECT_FALSE(kvs.writable());
    EXPECT_EQ(kvs.updateStrategy(), updateStrategy);
    EXPECT_EQ(kvs.redundancy(), redundancyGranularity);
    EXPECT_EQ(kvs.maximumAllowedSize(), sizes.maximumAllowedSize);
    EXPECT_EQ(kvs.minimumSustainedSize(), sizes.minimumSustainedSize);
    EXPECT_EQ(kvs.specifier(), specifier);
    EXPECT_EQ(kvs.version(), version);
    ASSERT_EQ(kvs.deploymentUris().size(), 1U);
    EXPECT_EQ(kvs.deploymentUris().front(), deploymentUri);
    EXPECT_TRUE(kvs.redundancyHandlings().empty());
    EXPECT_TRUE(kvs.dataElements().empty());
}

/// @brief Member functions don't create copies of non-trivial types.
TEST_F(ConfigKeyValueStorage_UT, MembersDontCopy)
{
    // setup
    KvsMappingT mKvs;
    StringView name = "name";
    KvsDeploymentT dKvs;
    KvsIrefT rKvs;
    KvsPortT pKvs;
    KvsInterfaceT iKvs;
    std::pair<Permissions, const KvsInterfaceT*> permsIfacePair { Permissions::READ_WRITE, &iKvs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    KeyValueStorageSizes sizes {};
    InstanceSpecifier specifier { "instance/specifier" };
    StringView version = "1.2.3";
    StringView deploymentUri = "uri";
    Vector<RedundancyHandling> handlings;
    Vector<DataElement> datas;

    // expectations
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mKvs, keyValueStorage()).WillRepeatedly(Return(&dKvs));
    EXPECT_CALL(mKvs, iref()).WillRepeatedly(Return(&rKvs));
    EXPECT_CALL(rKvs, port()).WillRepeatedly(Return(&pKvs));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSpecifier).WillOnce(Return(specifier));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseVersion).WillOnce(Return(version));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseDeploymentUris).WillOnce(Return(deploymentUri));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseRedundancyHandlings).WillOnce(Return(handlings));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseDataElements).WillOnce(Return(datas));

    // test
    Result<void> res;
    KeyValueStorage kvs { utils::mocked, mKvs, res };
    ASSERT_RESULT_SUCCESS(res);

    // check no copies were made
    // don't need to check RedundancyHandlings or DataElements since these are super cheap to copy
    EXPECT_EQ(kvs.name().data(), name.data());
    EXPECT_TRUE(std::is_lvalue_reference<decltype(kvs.specifier())>::value);
    EXPECT_TRUE(std::is_const<std::remove_reference<decltype(kvs.specifier())>::type>::value);
    EXPECT_EQ(&kvs.specifier(), &kvs.specifier());
    EXPECT_EQ(kvs.version().data(), version.data());
    ASSERT_EQ(kvs.deploymentUris().size(), 1U);
    EXPECT_EQ(kvs.deploymentUris().front().data(), deploymentUri.data());
}

/// @brief RedundancyHandling not held by KeyValueStorage.
TEST_F(ConfigKeyValueStorage_UT, RedundancyHandling_None)
{
    // setup
    KvsMappingT mKvs;
    StringView name = "name";
    KvsDeploymentT dKvs;
    KvsIrefT rKvs;
    KvsPortT pKvs;
    KvsInterfaceT iKvs;
    std::pair<Permissions, const KvsInterfaceT*> permsIfacePair { Permissions::READ, &iKvs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    KeyValueStorageSizes sizes { .minimumSustainedSize = 5U, .maximumAllowedSize = 7U };
    InstanceSpecifier specifier { "instance/specifier" };
    StringView version = "1.2.3";
    StringView deploymentUri = "uri";
    Vector<RedundancyHandling> handlings;
    Vector<DataElement> datas;

    // expectations
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mKvs, keyValueStorage()).WillRepeatedly(Return(&dKvs));
    EXPECT_CALL(mKvs, iref()).WillRepeatedly(Return(&rKvs));
    EXPECT_CALL(rKvs, port()).WillRepeatedly(Return(&pKvs));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSpecifier).WillOnce(Return(specifier));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseVersion).WillOnce(Return(version));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseDeploymentUris).WillOnce(Return(deploymentUri));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseRedundancyHandlings).WillOnce(Return(handlings));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseDataElements).WillOnce(Return(datas));

    // test
    Result<void> res;
    KeyValueStorage kvs { utils::mocked, mKvs, res };
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_FALSE(kvs.redundancyHandling(RedundancyHandling::Kind::M_OUT_OF_N).has_value());
    EXPECT_FALSE(kvs.redundancyHandling(RedundancyHandling::Kind::CHECKSUM_CRC).has_value());
    EXPECT_FALSE(kvs.redundancyHandling(RedundancyHandling::Kind::CHECKSUM_HASH).has_value());
}

/// @brief RedundancyHandling held exactly once by KeyValueStorage.
TEST_F(ConfigKeyValueStorage_UT, RedundancyHandling_Single)
{
    // setup
    KvsMappingT mKvs;
    StringView name = "name";
    KvsDeploymentT dKvs;
    KvsIrefT rKvs;
    KvsPortT pKvs;
    KvsInterfaceT iKvs;
    std::pair<Permissions, const KvsInterfaceT*> permsIfacePair { Permissions::READ, &iKvs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    KeyValueStorageSizes sizes { .minimumSustainedSize = 5U, .maximumAllowedSize = 7U };
    InstanceSpecifier specifier { "instance/specifier" };
    StringView version = "1.2.3";
    StringView deploymentUri = "uri";
    Vector<RedundancyHandling> handlings { RedundancyHandling(utils::mocked) };
    Vector<DataElement> datas;

    // expectations
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mKvs, keyValueStorage()).WillRepeatedly(Return(&dKvs));
    EXPECT_CALL(mKvs, iref()).WillRepeatedly(Return(&rKvs));
    EXPECT_CALL(rKvs, port()).WillRepeatedly(Return(&pKvs));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSpecifier).WillOnce(Return(specifier));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseVersion).WillOnce(Return(version));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseDeploymentUris).WillOnce(Return(deploymentUri));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseRedundancyHandlings).WillOnce(Return(handlings));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseDataElements).WillOnce(Return(datas));

    // test
    Result<void> res;
    KeyValueStorage kvs { utils::mocked, mKvs, res };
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
        EXPECT_TRUE(kvs.redundancyHandling(kind).has_value());
    }
}

/// @brief RedundancyHandling held more than once by KeyValueStorage.
TEST_F(ConfigKeyValueStorage_UT, RedundancyHandling_Multi)
{
    // setup
    KvsMappingT mKvs;
    StringView name = "name";
    KvsDeploymentT dKvs;
    KvsIrefT rKvs;
    KvsPortT pKvs;
    KvsInterfaceT iKvs;
    std::pair<Permissions, const KvsInterfaceT*> permsIfacePair { Permissions::READ, &iKvs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    KeyValueStorageSizes sizes { .minimumSustainedSize = 5U, .maximumAllowedSize = 7U };
    InstanceSpecifier specifier { "instance/specifier" };
    StringView version = "1.2.3";
    StringView deploymentUri = "uri";
    Vector<RedundancyHandling> handlings { 2U, RedundancyHandling(utils::mocked) };
    Vector<DataElement> datas;

    // expectations
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mKvs, keyValueStorage()).WillRepeatedly(Return(&dKvs));
    EXPECT_CALL(mKvs, iref()).WillRepeatedly(Return(&rKvs));
    EXPECT_CALL(rKvs, port()).WillRepeatedly(Return(&pKvs));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSpecifier).WillOnce(Return(specifier));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseVersion).WillOnce(Return(version));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseDeploymentUris).WillOnce(Return(deploymentUri));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseRedundancyHandlings).WillOnce(Return(handlings));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseDataElements).WillOnce(Return(datas));

    // test
    Result<void> res;
    KeyValueStorage kvs { utils::mocked, mKvs, res };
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
        EXPECT_FALSE(kvs.redundancyHandling(kind).has_value());
    }
}

/// @brief DataElement not held by KeyValueStorage.
TEST_F(ConfigKeyValueStorage_UT, DataElement_NotExists)
{
    // setup
    KvsMappingT mKvs;
    StringView name = "name";
    KvsDeploymentT dKvs;
    KvsIrefT rKvs;
    KvsPortT pKvs;
    KvsInterfaceT iKvs;
    std::pair<Permissions, const KvsInterfaceT*> permsIfacePair { Permissions::READ, &iKvs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    KeyValueStorageSizes sizes { .minimumSustainedSize = 5U, .maximumAllowedSize = 7U };
    InstanceSpecifier specifier { "instance/specifier" };
    StringView version = "1.2.3";
    StringView deploymentUri = "uri";
    Vector<RedundancyHandling> handlings { 2U, RedundancyHandling(utils::mocked) };
    Vector<DataElement> datas { DataElement(utils::mocked) };

    // expectations
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mKvs, keyValueStorage()).WillRepeatedly(Return(&dKvs));
    EXPECT_CALL(mKvs, iref()).WillRepeatedly(Return(&rKvs));
    EXPECT_CALL(rKvs, port()).WillRepeatedly(Return(&pKvs));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSpecifier).WillOnce(Return(specifier));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseVersion).WillOnce(Return(version));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseDeploymentUris).WillOnce(Return(deploymentUri));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseRedundancyHandlings).WillOnce(Return(handlings));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseDataElements).WillOnce(Return(datas));
    EXPECT_CALL(*mockConfigDataElementPtr, key).WillRepeatedly(Return(name));

    // test
    Result<void> res;
    KeyValueStorage kvs { utils::mocked, mKvs, res };
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_FALSE(kvs.dataElement("unknown").has_value());
}

/// @brief DataElement held by KeyValueStorage.
TEST_F(ConfigKeyValueStorage_UT, DataElement_Exists)
{
    // setup
    KvsMappingT mKvs;
    StringView name = "name";
    KvsDeploymentT dKvs;
    KvsIrefT rKvs;
    KvsPortT pKvs;
    KvsInterfaceT iKvs;
    std::pair<Permissions, const KvsInterfaceT*> permsIfacePair { Permissions::READ, &iKvs };
    auto updateStrategy = StorageUpdateStrategy::KEEP_EXISTING;
    auto redundancyGranularity = RedundancyGranularity::ELEMENT_LEVEL;
    KeyValueStorageSizes sizes { .minimumSustainedSize = 5U, .maximumAllowedSize = 7U };
    InstanceSpecifier specifier { "instance/specifier" };
    StringView version = "1.2.3";
    StringView deploymentUri = "uri";
    Vector<RedundancyHandling> handlings { 2U, RedundancyHandling(utils::mocked) };
    Vector<DataElement> datas { DataElement(utils::mocked) };

    // expectations
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseName).WillOnce(Return(name));
    EXPECT_CALL(mKvs, keyValueStorage()).WillRepeatedly(Return(&dKvs));
    EXPECT_CALL(mKvs, iref()).WillRepeatedly(Return(&rKvs));
    EXPECT_CALL(rKvs, port()).WillRepeatedly(Return(&pKvs));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parsePermissionsAndInterface).WillOnce(Return(permsIfacePair));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseUpdateStrategy).WillOnce(Return(updateStrategy));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseRedundancyGranularity).WillOnce(Return(redundancyGranularity));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSizes).WillOnce(Return(sizes));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseSpecifier).WillOnce(Return(specifier));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseVersion).WillOnce(Return(version));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseDeploymentUris).WillOnce(Return(deploymentUri));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseRedundancyHandlings).WillOnce(Return(handlings));
    EXPECT_CALL(*mockConfigKeyValueStorageParserPtr, parseDataElements).WillOnce(Return(datas));
    EXPECT_CALL(*mockConfigDataElementPtr, key).WillRepeatedly(Return(name));

    // test
    Result<void> res;
    KeyValueStorage kvs { utils::mocked, mKvs, res };
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(kvs.dataElement(name).has_value());
}

/// @brief Generic main for tests, returns 0 if all tests run successfully
int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
