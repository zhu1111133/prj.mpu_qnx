/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "config/_detail/key_value_storage_parser.h"
#include "tests/mocks/config/mock_config_config_factory.h"
#include "tests/mocks/config/mock_config_validation.h"
#include "tests/mocks/utils/mock_environment.h"

#include "tests/common/result_helper.h"

#include "tests/mocks/mock_logging.h"

#include <gtest/gtest.h>

#include <array>

using ::testing::_;
using ::testing::An;
using ::testing::Contains;
using ::testing::InSequence;
using ::testing::Mock;
using ::testing::Return;

using KeyValueStorageParser = config::_detail::KeyValueStorageParser;
using KeyValueStorageSizes = config::_detail::KeyValueStorageSizes;

using KvsMappingT = STRFlatBuffer::PersistencyPortPrototypeToKeyValueStorageMapping;
using KvsPortT = STRFlatBuffer::PersistencyPortPrototype;
using KvsInterfaceT = STRFlatBuffer::PersistencyKeyValueStorageInterface;
using KvsDeploymentT = STRFlatBuffer::PersistencyKeyValueStorage;

using DataRequiredComSpecT = STRFlatBuffer::PersistencyDataRequiredComSpec;
using DataInterfaceT = STRFlatBuffer::PersistencyDataElement;
using DataDeploymentT = STRFlatBuffer::PersistencyKeyValuePair;

using ara::per::PerErrc;

using config::RedundancyGranularity;
using config::StorageUpdateStrategy;
using config::_detail::Permissions;

/// @brief Test suite fixture.
class ConfigKeyValueStorageParser_UT : public ::testing::Test
{
public:
    /// @brief Run once before first test in suite.
    static void
    SetUpTestSuite()
    {
        mockConfigConfigFactoryPtr = std::make_unique<MockConfigConfigFactory>();
        mockConfigValidationPtr = std::make_unique<MockConfigValidation>();
        mockEnvironmentPtr = std::make_unique<MockEnvironment>();
    }

    /// @brief Run once after last test in suite.
    static void
    TearDownTestSuite()
    {
        mockConfigConfigFactoryPtr.reset();
        mockConfigValidationPtr.reset();
        mockEnvironmentPtr.reset();
    }

protected:
    /// @brief Run once after every test in suite.
    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigConfigFactoryPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigValidationPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockEnvironmentPtr.get()));
    }
};

/// @brief Iref in mapping is null.
TEST_F(ConfigKeyValueStorageParser_UT, ParsePermsIface_IrefNull)
{
    // setup
    KvsMappingT map;

    // expectations
    EXPECT_CALL(map, iref()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parsePermissionsAndInterface(map, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Iref in mapping is non-null, but no interface available.
TEST_F(ConfigKeyValueStorageParser_UT, ParsePermsIface_AllIfaceNull)
{
    // setup
    KvsMappingT map;
    STRFlatBuffer::IREF4KeyValueStoragePortPrototype iref;

    // expectations
    EXPECT_CALL(map, iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, providedRequiredInterface()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(iref, requiredInterface()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(iref, providedInterface()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parsePermissionsAndInterface(map, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Iref in mapping is non-null, only PR interface available, interpreted as read-write.
TEST_F(ConfigKeyValueStorageParser_UT, ParsePermsIface_PrIface)
{
    // setup
    KvsMappingT map;
    STRFlatBuffer::IREF4KeyValueStoragePortPrototype iref;
    KvsInterfaceT iface;

    // expectations
    EXPECT_CALL(map, iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, providedRequiredInterface()).WillRepeatedly(Return(&iface));
    EXPECT_CALL(iref, requiredInterface()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(iref, providedInterface()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parsePermissionsAndInterface(map, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(Permissions::READ_WRITE, res.Value().first);
    EXPECT_EQ(&iface, res.Value().second);
}

/// @brief Iref in mapping is non-null, only R interface available, interpreted as read-only.
TEST_F(ConfigKeyValueStorageParser_UT, ParsePermsIface_RIface)
{
    // setup
    KvsMappingT map;
    STRFlatBuffer::IREF4KeyValueStoragePortPrototype iref;
    KvsInterfaceT iface;

    // expectations
    EXPECT_CALL(map, iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, providedRequiredInterface()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(iref, requiredInterface()).WillRepeatedly(Return(&iface));
    EXPECT_CALL(iref, providedInterface()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parsePermissionsAndInterface(map, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(Permissions::READ, res.Value().first);
    EXPECT_EQ(&iface, res.Value().second);
}

/// @brief Iref in mapping is non-null, only P interface available, interpreted as write-only.
TEST_F(ConfigKeyValueStorageParser_UT, ParsePermsIface_PIface)
{
    // setup
    KvsMappingT map;
    STRFlatBuffer::IREF4KeyValueStoragePortPrototype iref;
    KvsInterfaceT iface;

    // expectations
    EXPECT_CALL(map, iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, providedRequiredInterface()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(iref, requiredInterface()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(iref, providedInterface()).WillRepeatedly(Return(&iface));

    // test
    auto res = KeyValueStorageParser::parsePermissionsAndInterface(map, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(Permissions::WRITE, res.Value().first);
    EXPECT_EQ(&iface, res.Value().second);
}

/// @brief Iref in mapping is non-null, multiple interfaces available (unspecified which is returned).
TEST_F(ConfigKeyValueStorageParser_UT, ParsePermsIface_MultipleIfaces)
{
    // setup
    KvsMappingT map;
    STRFlatBuffer::IREF4KeyValueStoragePortPrototype iref;
    KvsInterfaceT ifaceP, ifaceR, ifacePR;

    // expectations
    EXPECT_CALL(map, iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, providedRequiredInterface()).WillRepeatedly(Return(&ifacePR));
    EXPECT_CALL(iref, requiredInterface()).WillRepeatedly(Return(&ifaceR));
    EXPECT_CALL(iref, providedInterface()).WillRepeatedly(Return(&ifaceP));

    // test
    auto res = KeyValueStorageParser::parsePermissionsAndInterface(map, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_THAT((std::array<KvsInterfaceT*, 3> { &ifaceP, &ifaceR, &ifacePR }), Contains(res.Value().second));

    if (res.Value().second == &ifacePR)
    {
        EXPECT_EQ(Permissions::READ_WRITE, res.Value().first);
    }
    else if (res.Value().second == &ifaceR)
    {
        EXPECT_EQ(Permissions::READ, res.Value().first);
    }
    else if (res.Value().second == &ifaceP)
    {
        EXPECT_EQ(Permissions::WRITE, res.Value().first);
    }
    else
    {
        // if we reach this point, we should have already failed at EXPECT_THAT too.
        FAIL();
    }
}

/// @brief Deployment update strategy, but enum value is invalid.
TEST_F(ConfigKeyValueStorageParser_UT, ParseUpdateStrategy_DepInvalidValue)
{
    // setup
    KvsDeploymentT dep;
    volatile int vValue = 55;  // if not volatile, compiler will complain conversion is unspecified (which it is)
    auto invalidValue = static_cast<STRFlatBuffer::PersistencyCollectionLevelUpdateStrategyEnum>(vValue);

    // expectations
    EXPECT_CALL(dep, updateStrategy()).WillRepeatedly(Return(invalidValue));

    // test
    auto res = KeyValueStorageParser::parseUpdateStrategy(dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigParsingFailed);
}

/// @brief Deployment update strategy, success with all valid enum values.
TEST_F(ConfigKeyValueStorageParser_UT, ParseUpdateStrategy_DepSuccess)
{
    using InOutValuePairT = struct
    {
        STRFlatBuffer::PersistencyCollectionLevelUpdateStrategyEnum in;
        StorageUpdateStrategy out;
    };

    // setup
    KvsDeploymentT dep;
    std::array<InOutValuePairT, 2> inOutValues {
        { { STRFlatBuffer::PersistencyCollectionLevelUpdateStrategyEnum::KeepExisting,
            StorageUpdateStrategy::KEEP_EXISTING },
         { STRFlatBuffer::PersistencyCollectionLevelUpdateStrategyEnum::Delete, StorageUpdateStrategy::DELETE } }
    };

    // expectations
    InSequence seq;  // enforce sequence to ensure each 'in' is checked against the correct 'out'
    for (auto&& val : inOutValues)
    {
        EXPECT_CALL(dep, updateStrategy()).WillOnce(Return(val.in));
    }

    // test
    for (auto&& val : inOutValues)
    {
        auto res = KeyValueStorageParser::parseUpdateStrategy(dep, "");
        ASSERT_RESULT_SUCCESS(res);
        EXPECT_EQ(res.Value(), val.out);
    }
}

/// @brief Interface redundancy granularity, but enum value is invalid.
TEST_F(ConfigKeyValueStorageParser_UT, ParseRedundancyGranularity_IfaceInvalidValue)
{
    // setup
    KvsInterfaceT iface;
    volatile int vValue = 55;  // if not volatile, compiler will complain conversion is unspecified (which it is)
    auto invalidValue = static_cast<STRFlatBuffer::PersistencyRedundancyEnum>(vValue);

    // expectations
    EXPECT_CALL(iface, redundancy()).WillRepeatedly(Return(invalidValue));

    // test
    auto res = KeyValueStorageParser::parseRedundancyGranularity(iface, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigParsingFailed);
}

/// @brief Interface redundancy granularity, success with all valid enum values.
TEST_F(ConfigKeyValueStorageParser_UT, ParseRedundancyGranularity_IfaceSuccess)
{
    using InOutValuePairT = struct
    {
        STRFlatBuffer::PersistencyRedundancyEnum in;
        RedundancyGranularity out;
    };

    // setup
    KvsInterfaceT iface;
    std::array<InOutValuePairT, 3> inOutValues {
        { { STRFlatBuffer::PersistencyRedundancyEnum::None, RedundancyGranularity::NONE },
         { STRFlatBuffer::PersistencyRedundancyEnum::Redundant, RedundancyGranularity::STORAGE_LEVEL },
         { STRFlatBuffer::PersistencyRedundancyEnum::RedundantPerElement, RedundancyGranularity::ELEMENT_LEVEL } }
    };

    // expectations
    InSequence seq;  // enforce sequence to ensure each 'in' is checked against the correct 'out'
    for (auto&& val : inOutValues)
    {
        EXPECT_CALL(iface, redundancy()).WillOnce(Return(val.in));
    }

    // test
    for (auto&& val : inOutValues)
    {
        auto res = KeyValueStorageParser::parseRedundancyGranularity(iface, "");
        ASSERT_RESULT_SUCCESS(res);
        EXPECT_EQ(res.Value(), val.out);
    }
}

/// @brief Deployment sizes are zero.
TEST_F(ConfigKeyValueStorageParser_UT, ParseSizes_AllZero)
{
    // setup
    KvsDeploymentT dep;

    // expectations
    EXPECT_CALL(dep, maximumAllowedSize()).WillRepeatedly(Return(0U));
    EXPECT_CALL(dep, minimumSustainedSize()).WillRepeatedly(Return(0U));

    // test
    auto res = KeyValueStorageParser::parseSizes(dep, "");
    EXPECT_EQ(UINT64_MAX, res.maximumAllowedSize);
    EXPECT_EQ(0U, res.minimumSustainedSize);
}

/// @brief Interface and deployment sizes are non-zero.
TEST_F(ConfigKeyValueStorageParser_UT, ParseSizes_AllNonZero)
{
    // setup
    KvsDeploymentT dep;
    KeyValueStorageSizes sizes { .minimumSustainedSize = 100U, .maximumAllowedSize = UINT64_MAX };

    // expectations
    EXPECT_CALL(dep, maximumAllowedSize()).WillRepeatedly(Return(sizes.maximumAllowedSize));
    EXPECT_CALL(dep, minimumSustainedSize()).WillRepeatedly(Return(sizes.minimumSustainedSize));

    // test
    auto res = KeyValueStorageParser::parseSizes(dep, "");
    EXPECT_EQ(sizes.maximumAllowedSize, res.maximumAllowedSize);
    EXPECT_EQ(sizes.minimumSustainedSize, res.minimumSustainedSize);
}

/// @brief Iref in mapping is null.
TEST_F(ConfigKeyValueStorageParser_UT, ParseName_IrefNull)
{
    // setup
    KvsMappingT map;

    // expectations
    EXPECT_CALL(map, iref()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parseName(map);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Port name in mapping is null.
TEST_F(ConfigKeyValueStorageParser_UT, ParseName_NameNull)
{
    // setup
    KvsMappingT map;
    STRFlatBuffer::IREF4KeyValueStoragePortPrototype iref;

    // expectations
    EXPECT_CALL(map, iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, port_shortName()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parseName(map);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Port name in mapping is empty.
TEST_F(ConfigKeyValueStorageParser_UT, ParseName_NameEmpty)
{
    // setup
    KvsMappingT map;
    STRFlatBuffer::IREF4KeyValueStoragePortPrototype iref;
    std::string emptyName;

    // expectations
    EXPECT_CALL(map, iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, port_shortName()).WillRepeatedly(Return(&emptyName));

    // test
    auto res = KeyValueStorageParser::parseName(map);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Port name contains '/' character.
TEST_F(ConfigKeyValueStorageParser_UT, ParseName_NameInvalid)
{
    // setup
    KvsMappingT map;
    STRFlatBuffer::IREF4KeyValueStoragePortPrototype iref;
    std::string invalidName = "name/with/slash";

    // expectations
    EXPECT_CALL(map, iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, port_shortName()).WillRepeatedly(Return(&invalidName));

    // test
    auto res = KeyValueStorageParser::parseName(map);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigConstraintFailed);
}

/// @brief Port name is valid.
TEST_F(ConfigKeyValueStorageParser_UT, ParseName_Success)
{
    // setup
    KvsMappingT map;
    STRFlatBuffer::IREF4KeyValueStoragePortPrototype iref;
    std::string goodName = "success";

    // expectations
    EXPECT_CALL(map, iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, port_shortName()).WillRepeatedly(Return(&goodName));

    // test
    auto res = KeyValueStorageParser::parseName(map);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(goodName, res.Value());
}

/// @brief Specifier creation failed.
TEST_F(ConfigKeyValueStorageParser_UT, ParseSpecifier_CreationFailed)
{
    // setup
    StringView procName = "processIdentifier";
    StringView kvsName = "Bad@Specifier$Value";

    // expectations
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procName));

    // test
    auto res = KeyValueStorageParser::parseSpecifier(kvsName);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigParsingFailed);
}

/// @brief Specifier is valid.
TEST_F(ConfigKeyValueStorageParser_UT, ParseSpecifier_Success)
{
    // setup
    StringView procName = "processIdentifier";
    StringView kvsName = "kvsName";
    InstanceSpecifier specifier { "processIdentifier"
                                  "/"
                                  "kvsName" };

    // expectations
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procName));

    // test
    auto res = KeyValueStorageParser::parseSpecifier(kvsName);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(specifier, res.Value());
}

/// @brief Deployment redundancy handling list is null.
TEST_F(ConfigKeyValueStorageParser_UT, ParseRedundancyHandlings_ListNull)
{
    // setup
    KvsDeploymentT dep;

    // expectations
    EXPECT_CALL(dep, redundancyHandling()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parseRedundancyHandlings(dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res.Value().empty());
}

/// @brief Deployment redundancy handling list is empty.
TEST_F(ConfigKeyValueStorageParser_UT, ParseRedundancyHandlings_ListEmpty)
{
    // setup
    KvsDeploymentT dep;
    flatbuffers::OffsetVector<RhT> emptyVec;

    // expectations
    EXPECT_CALL(dep, redundancyHandling()).WillRepeatedly(Return(&emptyVec));

    // test
    auto res = KeyValueStorageParser::parseRedundancyHandlings(dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res.Value().empty());
}

/// @brief Deployment redundancy handling list element is null.
TEST_F(ConfigKeyValueStorageParser_UT, ParseRedundancyHandlings_ElementNull)
{
    // setup
    KvsDeploymentT dep;
    flatbuffers::OffsetVector<RhT> vec;
    vec.emplace_back(nullptr);

    // expectations
    EXPECT_CALL(dep, redundancyHandling()).WillRepeatedly(Return(&vec));

    // test
    auto res = KeyValueStorageParser::parseRedundancyHandlings(dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Deployment redundancy handling list element construction fails.
TEST_F(ConfigKeyValueStorageParser_UT, ParseRedundancyHandlings_ElementConstructionFails)
{
    // setup
    KvsDeploymentT dep;
    flatbuffers::OffsetVector<RhT> vec;
    vec.emplace_back(std::make_unique<RhT>());

    // expectations
    EXPECT_CALL(dep, redundancyHandling()).WillRepeatedly(Return(&vec));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateRedundancyHandling(An<const RhT&>(), _))
        .WillOnce(Return(Result<config::RedundancyHandling>::FromError(PerErrc::kExtInternal)));

    // test
    auto res = KeyValueStorageParser::parseRedundancyHandlings(dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief Deployment redundancy handling list element success.
TEST_F(ConfigKeyValueStorageParser_UT, ParseRedundancyHandlings_ElementSuccess)
{
    // setup
    KvsDeploymentT dep;
    std::string rhKind = "kind value doesn't matter";
    flatbuffers::OffsetVector<RhT> vec;
    vec.emplace_back(std::make_unique<RhT>());

    // expectations
    EXPECT_CALL(dep, redundancyHandling()).WillRepeatedly(Return(&vec));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateRedundancyHandling(An<const RhT&>(), _))
        .WillOnce(Return(config::RedundancyHandling { utils::mocked }));
    EXPECT_CALL(*vec.back(), kind()).WillRepeatedly(Return(&rhKind));

    // test
    auto res = KeyValueStorageParser::parseRedundancyHandlings(dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(1U, res.Value().size());
}

/// @brief Deployment redundancy handling list element success, even with null kind.
TEST_F(ConfigKeyValueStorageParser_UT, ParseRedundancyHandlings_ElementSuccess_NullKind)
{
    // setup
    KvsDeploymentT dep;
    flatbuffers::OffsetVector<RhT> vec;
    vec.emplace_back(std::make_unique<RhT>());

    // expectations
    EXPECT_CALL(dep, redundancyHandling()).WillRepeatedly(Return(&vec));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateRedundancyHandling(An<const RhT&>(), _))
        .WillOnce(Return(config::RedundancyHandling { utils::mocked }));
    EXPECT_CALL(*vec.back(), kind()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parseRedundancyHandlings(dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(1U, res.Value().size());
}

/// @brief Interface, deployment, and port data lists are null.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_ListNull)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res.Value().empty());
}

/// @brief Interface, deployment, and port data lists are empty.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_ListEmpty)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataInterfaceT> iEmptyDatas;
    flatbuffers::OffsetVector<DataDeploymentT> dEmptyDatas;
    flatbuffers::OffsetVector<DataRequiredComSpecT> rcsEmptyDatas;

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(&iEmptyDatas));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(&dEmptyDatas));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(&rcsEmptyDatas));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res.Value().empty());
}

/// @brief Only interface data list is non-null, list is empty.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_IfaceListEmpty)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataInterfaceT> emptyDatas;

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(&emptyDatas));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res.Value().empty());
}

/// @breif Only interface data list is non-null, data element is null.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_IfaceElementNull)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataInterfaceT> datas;
    datas.emplace_back(nullptr);

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(&datas));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only interface data list is non-null, data element name is null.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_IfaceElementNameNull)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataInterfaceT> datas;
    datas.emplace_back(std::make_unique<DataInterfaceT>());

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(&datas));
    EXPECT_CALL(*datas.back(), shortName()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only interface data list is non-null, data element name is empty.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_IfaceElementNameEmpty)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataInterfaceT> datas;
    datas.emplace_back(std::make_unique<DataInterfaceT>());
    std::string emptyName;

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(&datas));
    EXPECT_CALL(*datas.back(), shortName()).WillRepeatedly(Return(&emptyName));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only interface data list is non-null, two data elements have the same name.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_IfaceDuplicateElement)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataInterfaceT> datas;
    std::string duplicateName = "duplicate";

    // expectations
    for (int i = 0; i < 2; ++i)
    {
        datas.emplace_back(std::make_unique<DataInterfaceT>());
        EXPECT_CALL(*datas.back(), shortName()).WillRepeatedly(Return(&duplicateName));
    }
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(&datas));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigAmbiguous);
}

/// @brief Only interface data list is non-null, DataElement creation failure.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_IfaceElementConstructionFails)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataInterfaceT> datas;
    datas.emplace_back(std::make_unique<DataInterfaceT>());
    std::string goodName = "goodName";

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(&datas));
    EXPECT_CALL(*datas.back(), shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateDataElement(_, _, _, _))
        .WillOnce(Return(Result<config::DataElement>::FromError(PerErrc::kExtInternal)));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief Only interface data list is non-null, DataElement creation success.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_IfaceElementSuccess)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataInterfaceT> datas;
    datas.emplace_back(std::make_unique<DataInterfaceT>());
    std::string goodName = "success";

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(&datas));
    EXPECT_CALL(*datas.back(), shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateDataElement(_, _, _, _))
        .WillOnce(Return(config::DataElement { utils::mocked }));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(1U, res.Value().size());
}

/// @brief Only deployment data list is non-null, list is empty.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_DepListEmpty)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataDeploymentT> emptyDatas;

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(&emptyDatas));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res.Value().empty());
}

/// @brief Only deployment data list is non-null, data element is null.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_DepElementNull)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataDeploymentT> datas;
    datas.emplace_back(nullptr);

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(&datas));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only deployment data list is non-null, data element name is null.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_DepElementNameNull)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataDeploymentT> datas;
    datas.emplace_back(std::make_unique<DataDeploymentT>());

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(&datas));
    EXPECT_CALL(*datas.back(), shortName()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only deployment data list is non-null, data element name is empty.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_DepElementNameEmpty)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataDeploymentT> datas;
    datas.emplace_back(std::make_unique<DataDeploymentT>());
    std::string emptyName;

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(&datas));
    EXPECT_CALL(*datas.back(), shortName()).WillRepeatedly(Return(&emptyName));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only deployment data list is non-null, two data elements have the same name.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_DepDuplicateElement)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataDeploymentT> datas;
    std::string duplicateName = "duplicate";

    // expectations
    for (int i = 0; i < 2; ++i)
    {
        datas.emplace_back(std::make_unique<DataDeploymentT>());
        EXPECT_CALL(*datas.back(), shortName()).WillRepeatedly(Return(&duplicateName));
    }
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(&datas));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigAmbiguous);
}

/// @brief Only deployment data list is non-null, DataElement creation failure.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_DepElementConstructionFails)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataDeploymentT> datas;
    datas.emplace_back(std::make_unique<DataDeploymentT>());
    std::string goodName = "goodName";

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(&datas));
    EXPECT_CALL(*datas.back(), shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateDataElement(_, _, _, _))
        .WillOnce(Return(Result<config::DataElement>::FromError(PerErrc::kExtInternal)));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief Only deployment data list is non-null, DataElement creation success.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_DepElementSuccess)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataDeploymentT> datas;
    datas.emplace_back(std::make_unique<DataDeploymentT>());
    std::string goodName = "success";

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(&datas));
    EXPECT_CALL(*datas.back(), shortName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateDataElement(_, _, _, _))
        .WillOnce(Return(config::DataElement { utils::mocked }));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(1U, res.Value().size());
}

/// @brief Only port data list is non-null, list is empty.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_PortListEmpty)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataRequiredComSpecT> emptyDatas;

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(&emptyDatas));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res.Value().empty());
}

/// @brief Only port data list is non-null, required com spec is null.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_PortRcsNull)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataRequiredComSpecT> specs;
    specs.emplace_back(nullptr);

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(&specs));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only port data list is non-null, required com spec data element is null.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_PortRcsElementNull)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataRequiredComSpecT> specs;
    specs.emplace_back(std::make_unique<DataRequiredComSpecT>());

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(&specs));
    EXPECT_CALL(*specs.back(), dataElement()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only port data list is non-null, required com spec data element name is null.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_PortRcsElementNameNull)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataRequiredComSpecT> specs;
    specs.emplace_back(std::make_unique<DataRequiredComSpecT>());
    DataInterfaceT data;

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(&specs));
    EXPECT_CALL(*specs.back(), dataElement()).WillRepeatedly(Return(&data));
    EXPECT_CALL(data, shortName()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only port data list is non-null, required com spec data element name is empty.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_PortRcsElementNameEmpty)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataRequiredComSpecT> specs;
    specs.emplace_back(std::make_unique<DataRequiredComSpecT>());
    DataInterfaceT data;
    std::string emptyName;

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(&specs));
    EXPECT_CALL(*specs.back(), dataElement()).WillRepeatedly(Return(&data));
    EXPECT_CALL(data, shortName()).WillRepeatedly(Return(&emptyName));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only port data list is non-null, two required com spec data elements have the same name.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_PortRcsDuplicateDataElement)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataRequiredComSpecT> specs;
    DataInterfaceT duplicateData;
    std::string duplicateName = "duplicate";

    // expectations
    for (int i = 0; i < 2; ++i)
    {
        specs.emplace_back(std::make_unique<DataRequiredComSpecT>());
        EXPECT_CALL(*specs.back(), dataElement()).WillRepeatedly(Return(&duplicateData));
        EXPECT_CALL(duplicateData, shortName()).WillRepeatedly(Return(&duplicateName));
    }
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(&specs));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigAmbiguous);
}

/// @brief Only port data list is non-null, good required com spec but no matching interface.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_PortRcsNoInterface)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataRequiredComSpecT> specs;
    specs.emplace_back(std::make_unique<DataRequiredComSpecT>());
    DataInterfaceT data;
    std::string goodName = "goodName";

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(&specs));
    EXPECT_CALL(*specs.back(), dataElement()).WillRepeatedly(Return(&data));
    EXPECT_CALL(data, shortName()).WillRepeatedly(Return(&goodName));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigInconsistent);
}

/// @brief Only interface and deployment data lists contain data element with same name, DataElement creation success.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_IfaceDepCombinedSuccess)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataInterfaceT> iDatas;
    flatbuffers::OffsetVector<DataDeploymentT> dDatas;
    iDatas.emplace_back(std::make_unique<DataInterfaceT>());
    dDatas.emplace_back(std::make_unique<DataDeploymentT>());
    std::string sameName = "success";

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(&iDatas));
    EXPECT_CALL(*iDatas.back(), shortName()).WillRepeatedly(Return(&sameName));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(&dDatas));
    EXPECT_CALL(*dDatas.back(), shortName()).WillRepeatedly(Return(&sameName));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateDataElement(_, _, _, _))
        .WillOnce(Return(config::DataElement { utils::mocked }));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(1U, res.Value().size());
}

/// @brief Only interface and port lists contain data element with same name, DataElement creation success.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_IfacePortCombinedSuccess)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataInterfaceT> datas;
    flatbuffers::OffsetVector<DataRequiredComSpecT> specs;
    datas.emplace_back(std::make_unique<DataInterfaceT>());
    specs.emplace_back(std::make_unique<DataRequiredComSpecT>());
    std::string sameName = "success";

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(&datas));
    EXPECT_CALL(*datas.back(), shortName()).WillRepeatedly(Return(&sameName));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(&specs));
    EXPECT_CALL(*specs.back(), dataElement()).WillRepeatedly(Return(&*datas.back()));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateDataElement(_, _, _, _))
        .WillOnce(Return(config::DataElement { utils::mocked }));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(1U, res.Value().size());
}

/// @brief Interface, deployment, and port data lists contain data element with same name, DataElement creation success.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_AllCombinedSuccess)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataInterfaceT> iDatas;
    flatbuffers::OffsetVector<DataDeploymentT> dDatas;
    flatbuffers::OffsetVector<DataRequiredComSpecT> specs;
    iDatas.emplace_back(std::make_unique<DataInterfaceT>());
    dDatas.emplace_back(std::make_unique<DataDeploymentT>());
    specs.emplace_back(std::make_unique<DataRequiredComSpecT>());
    std::string sameName = "success";

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(&iDatas));
    EXPECT_CALL(*iDatas.back(), shortName()).WillRepeatedly(Return(&sameName));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(&dDatas));
    EXPECT_CALL(*dDatas.back(), shortName()).WillRepeatedly(Return(&sameName));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(&specs));
    EXPECT_CALL(*specs.back(), dataElement()).WillRepeatedly(Return(&*iDatas.back()));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateDataElement(_, _, _, _))
        .WillOnce(Return(config::DataElement { utils::mocked }));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(1U, res.Value().size());
}

/// @brief Only interface and deployment data lists contain data element with different name, DataElement creation success.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_IfaceDepSeparateSuccess)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataInterfaceT> iDatas;
    flatbuffers::OffsetVector<DataDeploymentT> dDatas;
    iDatas.emplace_back(std::make_unique<DataInterfaceT>());
    dDatas.emplace_back(std::make_unique<DataDeploymentT>());
    std::string iName = "iface";
    std::string dName = "dep";

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(&iDatas));
    EXPECT_CALL(*iDatas.back(), shortName()).WillRepeatedly(Return(&iName));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(&dDatas));
    EXPECT_CALL(*dDatas.back(), shortName()).WillRepeatedly(Return(&dName));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateDataElement(_, _, _, _))
        .Times(2)
        .WillRepeatedly(Return(config::DataElement { utils::mocked }));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(2U, res.Value().size());
}

/// @brief Only interface and port data lists contain data with different name, DataElement creation failure.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_IfacePortSeparateFails)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataInterfaceT> datas;
    flatbuffers::OffsetVector<DataRequiredComSpecT> specs;
    datas.emplace_back(std::make_unique<DataInterfaceT>());
    specs.emplace_back(std::make_unique<DataRequiredComSpecT>());
    DataInterfaceT rcsDataElem;
    std::string iName = "iface";
    std::string rcsName = "rcs";

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(&datas));
    EXPECT_CALL(*datas.back(), shortName()).WillRepeatedly(Return(&iName));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(&specs));
    EXPECT_CALL(*specs.back(), dataElement()).WillRepeatedly(Return(&rcsDataElem));
    EXPECT_CALL(rcsDataElem, shortName()).WillRepeatedly(Return(&rcsName));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigInconsistent);
}

/// @brief Interface and port data lists contain data element with same name, deployment is separate, DataElement creation success.
TEST_F(ConfigKeyValueStorageParser_UT, ParseDataElements_IfacePortCombinedDepSeparateSuccess)
{
    // setup
    KvsInterfaceT iface;
    KvsDeploymentT dep;
    KvsPortT port;
    flatbuffers::OffsetVector<DataInterfaceT> iDatas;
    flatbuffers::OffsetVector<DataDeploymentT> dDatas;
    flatbuffers::OffsetVector<DataRequiredComSpecT> specs;
    iDatas.emplace_back(std::make_unique<DataInterfaceT>());
    dDatas.emplace_back(std::make_unique<DataDeploymentT>());
    specs.emplace_back(std::make_unique<DataRequiredComSpecT>());
    std::string iName = "iface";
    std::string dName = "dep";

    // expectations
    EXPECT_CALL(iface, dataElement()).WillRepeatedly(Return(&iDatas));
    EXPECT_CALL(*iDatas.back(), shortName()).WillRepeatedly(Return(&iName));
    EXPECT_CALL(dep, keyValuePair()).WillRepeatedly(Return(&dDatas));
    EXPECT_CALL(*dDatas.back(), shortName()).WillRepeatedly(Return(&dName));
    EXPECT_CALL(port, requiredComSpec()).WillRepeatedly(Return(&specs));
    EXPECT_CALL(*specs.back(), dataElement()).WillRepeatedly(Return(&*iDatas.back()));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateDataElement(_, _, _, _))
        .Times(2)
        .WillRepeatedly(Return(config::DataElement { utils::mocked }));

    // test
    auto res = KeyValueStorageParser::parseDataElements(port, iface, dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(2U, res.Value().size());
}

/// @brief Deployment uri is null.
TEST_F(ConfigKeyValueStorageParser_UT, ParseUri_DepUriNull)
{
    // setup
    KvsDeploymentT dep;

    // expectations
    EXPECT_CALL(dep, uri()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parseDeploymentUris(dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Deployment uri is empty.
TEST_F(ConfigKeyValueStorageParser_UT, ParseUri_DepUriEmpty)
{
    // setup
    KvsDeploymentT dep;
    std::string emptyUri;

    // expectations
    EXPECT_CALL(dep, uri()).WillRepeatedly(Return(&emptyUri));

    // test
    auto res = KeyValueStorageParser::parseDeploymentUris(dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Deployment uri success, uri is invalid.
TEST_F(ConfigKeyValueStorageParser_UT, ParseUri_DepSuccessUriInvalid)
{
    // setup
    KvsDeploymentT dep;
    std::string badUriScheme = "file://";
    std::string badUriPath = "badUri";
    std::string badUri = badUriScheme + badUriPath;

    // expectations
    EXPECT_CALL(dep, uri()).WillRepeatedly(Return(&badUri));
    EXPECT_CALL(*mockConfigValidationPtr, isUriStringValid(ara::core::StringView(badUri))).WillOnce(Return(false));

    // test
    auto res = KeyValueStorageParser::parseDeploymentUris(dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(badUriPath, res.Value());
}

/// @brief Deployment uri success, uri is valid.
TEST_F(ConfigKeyValueStorageParser_UT, ParseUri_DepSuccessUriValid)
{
    // setup
    KvsDeploymentT dep;
    std::string goodUri = "/success";

    // expectations
    EXPECT_CALL(dep, uri()).WillRepeatedly(Return(&goodUri));
    EXPECT_CALL(*mockConfigValidationPtr, isUriStringValid(ara::core::StringView(goodUri))).WillOnce(Return(true));

    // test
    auto res = KeyValueStorageParser::parseDeploymentUris(dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(goodUri, res.Value());
}

/// @brief Deployment version is null.
TEST_F(ConfigKeyValueStorageParser_UT, ParseVersion_DepVersionNull)
{
    // setup
    KvsDeploymentT dep;
    std::string defaultVersion = "1.0.0-0";

    // expectations
    EXPECT_CALL(dep, version()).WillRepeatedly(Return(nullptr));

    // test
    auto res = KeyValueStorageParser::parseVersion(dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(defaultVersion, res.Value());
}

/// @brief Deployment version is empty.
TEST_F(ConfigKeyValueStorageParser_UT, ParseVersion_DepVersionEmpty)
{
    // setup
    KvsDeploymentT dep;
    std::string emptyVersion;
    std::string defaultVersion = "1.0.0-0";

    // expectations
    EXPECT_CALL(dep, version()).WillRepeatedly(Return(&emptyVersion));

    // test
    auto res = KeyValueStorageParser::parseVersion(dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(defaultVersion, res.Value());
}

/// @brief Deployment version is not a valid version.
TEST_F(ConfigKeyValueStorageParser_UT, ParseVersion_DepVersionInvalid)
{
    // setup
    KvsDeploymentT dep;
    std::string invalidVersion = "bad";

    // expectations
    EXPECT_CALL(dep, version()).WillRepeatedly(Return(&invalidVersion));

    // test
    auto res = KeyValueStorageParser::parseVersion(dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigParsingFailed);
}

/// @brief Deployment version is valid.
TEST_F(ConfigKeyValueStorageParser_UT, ParseVersion_DepSuccess)
{
    // setup
    KvsDeploymentT dep;
    std::string goodVersion = "12.34.56-rc.78+build.90";

    // expectations
    EXPECT_CALL(dep, version()).WillRepeatedly(Return(&goodVersion));

    // test
    auto res = KeyValueStorageParser::parseVersion(dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(goodVersion, res.Value());
}

/// @brief Generic main for tests, returns 0 if all tests run successfully
int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
