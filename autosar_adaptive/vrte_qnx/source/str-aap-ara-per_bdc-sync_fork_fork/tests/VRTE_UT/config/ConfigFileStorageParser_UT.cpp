/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "utils/global_constants.h"
#include "config/_detail/file_storage_parser.h"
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

using FileStorageParser = config::_detail::FileStorageParser;
using FileStorageSizes = config::_detail::FileStorageSizes;

using FsMappingT = STRFlatBuffer::PersistencyPortPrototypeToFileStorageMapping;
using FsInterfaceT = STRFlatBuffer::PersistencyFileStorageInterface;
using FsDeploymentT = STRFlatBuffer::PersistencyFileStorage;

using FileInterfaceT = STRFlatBuffer::PersistencyFileElement;
using FileDeploymentT = STRFlatBuffer::PersistencyFile;

using ara::per::PerErrc;

using config::RedundancyGranularity;
using config::StorageUpdateStrategy;
using config::_detail::Permissions;

/// @brief Test suite fixture.
class ConfigFileStorageParser_UT : public ::testing::Test
{
public:
    /// @brief Run once before first test in suite.
    static void
    SetUpTestSuite()
    {
        GLOBAL_MEM::get().initialize(utils::_detail::GLOBAL_MEM_CAP);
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
        GLOBAL_MEM::get().deinitialize();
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
TEST_F(ConfigFileStorageParser_UT, ParsePermsIface_IrefNull)
{
    // setup
    FsMappingT map;

    // expectations
    EXPECT_CALL(map, iref()).WillRepeatedly(Return(nullptr));

    // test
    auto res = FileStorageParser::parsePermissionsAndInterface(map, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Iref in mapping is non-null, but no interface available.
TEST_F(ConfigFileStorageParser_UT, ParsePermsIface_AllIfaceNull)
{
    // setup
    FsMappingT map;
    STRFlatBuffer::IREF4FileStoragePortPrototype iref;

    // expectations
    EXPECT_CALL(map, iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, providedRequiredInterface()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(iref, requiredInterface()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(iref, providedInterface()).WillRepeatedly(Return(nullptr));

    // test
    auto res = FileStorageParser::parsePermissionsAndInterface(map, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Iref in mapping is non-null, only PR interface available, interpreted as read-write.
TEST_F(ConfigFileStorageParser_UT, ParsePermsIface_PrIface)
{
    // setup
    FsMappingT map;
    STRFlatBuffer::IREF4FileStoragePortPrototype iref;
    FsInterfaceT iface;

    // expectations
    EXPECT_CALL(map, iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, providedRequiredInterface()).WillRepeatedly(Return(&iface));
    EXPECT_CALL(iref, requiredInterface()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(iref, providedInterface()).WillRepeatedly(Return(nullptr));

    // test
    auto res = FileStorageParser::parsePermissionsAndInterface(map, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(Permissions::READ_WRITE, res.Value().first);
    EXPECT_EQ(&iface, res.Value().second);
}

/// @brief Iref in mapping is non-null, only R interface available, interpreted as read-only.
TEST_F(ConfigFileStorageParser_UT, ParsePermsIface_RIface)
{
    // setup
    FsMappingT map;
    STRFlatBuffer::IREF4FileStoragePortPrototype iref;
    FsInterfaceT iface;

    // expectations
    EXPECT_CALL(map, iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, providedRequiredInterface()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(iref, requiredInterface()).WillRepeatedly(Return(&iface));
    EXPECT_CALL(iref, providedInterface()).WillRepeatedly(Return(nullptr));

    // test
    auto res = FileStorageParser::parsePermissionsAndInterface(map, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(Permissions::READ, res.Value().first);
    EXPECT_EQ(&iface, res.Value().second);
}

/// @brief Iref in mapping is non-null, only P interface available, interpreted as write-only.
TEST_F(ConfigFileStorageParser_UT, ParsePermsIface_PIface)
{
    // setup
    FsMappingT map;
    STRFlatBuffer::IREF4FileStoragePortPrototype iref;
    FsInterfaceT iface;

    // expectations
    EXPECT_CALL(map, iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, providedRequiredInterface()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(iref, requiredInterface()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(iref, providedInterface()).WillRepeatedly(Return(&iface));

    // test
    auto res = FileStorageParser::parsePermissionsAndInterface(map, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(Permissions::WRITE, res.Value().first);
    EXPECT_EQ(&iface, res.Value().second);
}

/// @brief Iref in mapping is non-null, multiple interfaces available (unspecified which is returned).
TEST_F(ConfigFileStorageParser_UT, ParsePermsIface_MultipleIfaces)
{
    // setup
    FsMappingT map;
    STRFlatBuffer::IREF4FileStoragePortPrototype iref;
    FsInterfaceT ifaceP, ifaceR, ifacePR;

    // expectations
    EXPECT_CALL(map, iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, providedRequiredInterface()).WillRepeatedly(Return(&ifacePR));
    EXPECT_CALL(iref, requiredInterface()).WillRepeatedly(Return(&ifaceR));
    EXPECT_CALL(iref, providedInterface()).WillRepeatedly(Return(&ifaceP));

    // test
    auto res = FileStorageParser::parsePermissionsAndInterface(map, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_THAT((std::array<FsInterfaceT*, 3> { &ifaceP, &ifaceR, &ifacePR }), Contains(res.Value().second));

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
TEST_F(ConfigFileStorageParser_UT, ParseUpdateStrategy_DepInvalidValue)
{
    // setup
    FsDeploymentT dep;
    volatile int vValue = 55;  // if not volatile, compiler will complain conversion is unspecified (which it is)
    auto invalidValue = static_cast<STRFlatBuffer::PersistencyCollectionLevelUpdateStrategyEnum>(vValue);

    // expectations
    EXPECT_CALL(dep, updateStrategy()).WillRepeatedly(Return(invalidValue));

    // test
    auto res = FileStorageParser::parseUpdateStrategy(dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigParsingFailed);
}

/// @brief Deployment update strategy, success with all valid enum values.
TEST_F(ConfigFileStorageParser_UT, ParseUpdateStrategy_DepSuccess)
{
    using InOutValuePairT = struct
    {
        STRFlatBuffer::PersistencyCollectionLevelUpdateStrategyEnum in;
        StorageUpdateStrategy out;
    };

    // setup
    FsDeploymentT dep;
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
        auto res = FileStorageParser::parseUpdateStrategy(dep, "");
        ASSERT_RESULT_SUCCESS(res);
        EXPECT_EQ(res.Value(), val.out);
    }
}

/// @brief Interface redundancy granularity, but enum value is invalid.
TEST_F(ConfigFileStorageParser_UT, ParseRedundancyGranularity_IfaceInvalidValue)
{
    // setup
    FsInterfaceT iface;
    volatile int vValue = 55;  // if not volatile, compiler will complain conversion is unspecified (which it is)
    auto invalidValue = static_cast<STRFlatBuffer::PersistencyRedundancyEnum>(vValue);

    // expectations
    EXPECT_CALL(iface, redundancy()).WillRepeatedly(Return(invalidValue));

    // test
    auto res = FileStorageParser::parseRedundancyGranularity(iface, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigParsingFailed);
}

/// @brief Interface redundancy granularity, success with all valid enum values.
TEST_F(ConfigFileStorageParser_UT, ParseRedundancyGranularity_IfaceSuccess)
{
    using InOutValuePairT = struct
    {
        STRFlatBuffer::PersistencyRedundancyEnum in;
        RedundancyGranularity out;
    };

    // setup
    FsInterfaceT iface;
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
        auto res = FileStorageParser::parseRedundancyGranularity(iface, "");
        ASSERT_RESULT_SUCCESS(res);
        EXPECT_EQ(res.Value(), val.out);
    }
}

/// @brief Interface and deployment sizes are zero.
TEST_F(ConfigFileStorageParser_UT, ParseSizes_AllZero)
{
    // setup
    FsInterfaceT iface;
    FsDeploymentT dep;

    // expectations
    EXPECT_CALL(iface, maxNumberOfFiles()).WillRepeatedly(Return(0U));
    EXPECT_CALL(dep, maximumAllowedSize()).WillRepeatedly(Return(0U));
    EXPECT_CALL(dep, minimumSustainedSize()).WillRepeatedly(Return(0U));

    // test
    auto res = FileStorageParser::parseSizes(iface, dep, "");
    EXPECT_EQ(UINT32_MAX, res.maxNumberOfFiles);
    EXPECT_EQ(UINT64_MAX, res.maximumAllowedSize);
    EXPECT_EQ(0U, res.minimumSustainedSize);
}

/// @brief Interface and deployment sizes are non-zero.
TEST_F(ConfigFileStorageParser_UT, ParseSizes_AllNonZero)
{
    // setup
    FsInterfaceT iface;
    FsDeploymentT dep;
    FileStorageSizes sizes { .minimumSustainedSize = 100U,
                             .maximumAllowedSize = UINT64_MAX,
                             .maxNumberOfFiles = UINT32_MAX };

    // expectations
    EXPECT_CALL(iface, maxNumberOfFiles()).WillRepeatedly(Return(sizes.maxNumberOfFiles));
    EXPECT_CALL(dep, maximumAllowedSize()).WillRepeatedly(Return(sizes.maximumAllowedSize));
    EXPECT_CALL(dep, minimumSustainedSize()).WillRepeatedly(Return(sizes.minimumSustainedSize));

    // test
    auto res = FileStorageParser::parseSizes(iface, dep, "");
    EXPECT_EQ(sizes.maxNumberOfFiles, res.maxNumberOfFiles);
    EXPECT_EQ(sizes.maximumAllowedSize, res.maximumAllowedSize);
    EXPECT_EQ(sizes.minimumSustainedSize, res.minimumSustainedSize);
}

/// @brief Iref in mapping is null.
TEST_F(ConfigFileStorageParser_UT, ParseName_IrefNull)
{
    // setup
    FsMappingT map;

    // expectations
    EXPECT_CALL(map, iref()).WillRepeatedly(Return(nullptr));

    // test
    auto res = FileStorageParser::parseName(map);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Port name in mapping is null.
TEST_F(ConfigFileStorageParser_UT, ParseName_NameNull)
{
    // setup
    FsMappingT map;
    STRFlatBuffer::IREF4FileStoragePortPrototype iref;

    // expectations
    EXPECT_CALL(map, iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, port_shortName()).WillRepeatedly(Return(nullptr));

    // test
    auto res = FileStorageParser::parseName(map);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Port name in mapping is empty.
TEST_F(ConfigFileStorageParser_UT, ParseName_NameEmpty)
{
    // setup
    FsMappingT map;
    STRFlatBuffer::IREF4FileStoragePortPrototype iref;
    std::string emptyName;

    // expectations
    EXPECT_CALL(map, iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, port_shortName()).WillRepeatedly(Return(&emptyName));

    // test
    auto res = FileStorageParser::parseName(map);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Port name contains '/' character.
TEST_F(ConfigFileStorageParser_UT, ParseName_NameInvalid)
{
    // setup
    FsMappingT map;
    STRFlatBuffer::IREF4FileStoragePortPrototype iref;
    std::string invalidName = "name/with/slash";

    // expectations
    EXPECT_CALL(map, iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, port_shortName()).WillRepeatedly(Return(&invalidName));

    // test
    auto res = FileStorageParser::parseName(map);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigConstraintFailed);
}

/// @brief Port name is valid.
TEST_F(ConfigFileStorageParser_UT, ParseName_Success)
{
    // setup
    FsMappingT map;
    STRFlatBuffer::IREF4FileStoragePortPrototype iref;
    std::string goodName = "success";

    // expectations
    EXPECT_CALL(map, iref()).WillRepeatedly(Return(&iref));
    EXPECT_CALL(iref, port_shortName()).WillRepeatedly(Return(&goodName));

    // test
    auto res = FileStorageParser::parseName(map);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(goodName, res.Value());
}

/// @brief Specifier creation failed.
TEST_F(ConfigFileStorageParser_UT, ParseSpecifier_CreationFailed)
{
    // setup
    StringView procName = "processIdentifier";
    StringView fsName = "Bad@Specifier$Value";

    // expectations
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procName));

    // test
    auto res = FileStorageParser::parseSpecifier(fsName);
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigParsingFailed);
}

/// @brief Specifier is valid.
TEST_F(ConfigFileStorageParser_UT, ParseSpecifier_Success)
{
    // setup
    StringView procName = "processIdentifier";
    StringView fsName = "fsName";
    InstanceSpecifier specifier { "processIdentifier"
                                  "/"
                                  "fsName" };

    // expectations
    EXPECT_CALL(*mockEnvironmentPtr, processIdentifier()).WillRepeatedly(Return(procName));

    // test
    auto res = FileStorageParser::parseSpecifier(fsName);
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(specifier, res.Value());
}

/// @brief Deployment redundancy handling list is null.
TEST_F(ConfigFileStorageParser_UT, ParseRedundancyHandlings_ListNull)
{
    // setup
    FsDeploymentT dep;

    // expectations
    EXPECT_CALL(dep, redundancyHandling()).WillRepeatedly(Return(nullptr));

    // test
    auto res = FileStorageParser::parseRedundancyHandlings(dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res.Value().empty());
}

/// @brief Deployment redundancy handling list is empty.
TEST_F(ConfigFileStorageParser_UT, ParseRedundancyHandlings_ListEmpty)
{
    // setup
    FsDeploymentT dep;
    flatbuffers::OffsetVector<RhT> emptyVec;

    // expectations
    EXPECT_CALL(dep, redundancyHandling()).WillRepeatedly(Return(&emptyVec));

    // test
    auto res = FileStorageParser::parseRedundancyHandlings(dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res.Value().empty());
}

/// @brief Deployment redundancy handling list element is null.
TEST_F(ConfigFileStorageParser_UT, ParseRedundancyHandlings_ElementNull)
{
    // setup
    FsDeploymentT dep;
    flatbuffers::OffsetVector<RhT> vec;
    vec.emplace_back(nullptr);

    // expectations
    EXPECT_CALL(dep, redundancyHandling()).WillRepeatedly(Return(&vec));

    // test
    auto res = FileStorageParser::parseRedundancyHandlings(dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Deployment redundancy handling list element construction fails.
TEST_F(ConfigFileStorageParser_UT, ParseRedundancyHandlings_ElementConstructionFails)
{
    // setup
    FsDeploymentT dep;
    flatbuffers::OffsetVector<RhT> vec;
    vec.emplace_back(std::make_unique<RhT>());

    // expectations
    EXPECT_CALL(dep, redundancyHandling()).WillRepeatedly(Return(&vec));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateRedundancyHandling(An<const RhT&>(), _))
        .WillOnce(Return(Result<config::RedundancyHandling>::FromError(PerErrc::kExtInternal)));

    // test
    auto res = FileStorageParser::parseRedundancyHandlings(dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief Deployment redundancy handling list element success.
TEST_F(ConfigFileStorageParser_UT, ParseRedundancyHandlings_ElementSuccess)
{
    // setup
    FsDeploymentT dep;
    std::string rhKind = "kind value doesn't matter";
    flatbuffers::OffsetVector<RhT> vec;
    vec.emplace_back(std::make_unique<RhT>());

    // expectations
    EXPECT_CALL(dep, redundancyHandling()).WillRepeatedly(Return(&vec));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateRedundancyHandling(An<const RhT&>(), _))
        .WillOnce(Return(config::RedundancyHandling { utils::mocked }));
    EXPECT_CALL(*vec.back(), kind()).WillRepeatedly(Return(&rhKind));

    // test
    auto res = FileStorageParser::parseRedundancyHandlings(dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(1U, res.Value().size());
}

/// @brief Deployment redundancy handling list element success, even with null kind.
TEST_F(ConfigFileStorageParser_UT, ParseRedundancyHandlings_ElementSuccess_NullKind)
{
    // setup
    FsDeploymentT dep;
    flatbuffers::OffsetVector<RhT> vec;
    vec.emplace_back(std::make_unique<RhT>());

    // expectations
    EXPECT_CALL(dep, redundancyHandling()).WillRepeatedly(Return(&vec));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateRedundancyHandling(An<const RhT&>(), _))
        .WillOnce(Return(config::RedundancyHandling { utils::mocked }));
    EXPECT_CALL(*vec.back(), kind()).WillRepeatedly(Return(nullptr));

    // test
    auto res = FileStorageParser::parseRedundancyHandlings(dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(1U, res.Value().size());
}

/// @brief Both interface and deployment file list is null.
TEST_F(ConfigFileStorageParser_UT, ParseFileElements_ListNull)
{
    // setup
    FsInterfaceT iface;
    FsDeploymentT dep;

    // expectations
    EXPECT_CALL(iface, fileElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, file()).WillRepeatedly(Return(nullptr));

    // test
    auto res = FileStorageParser::parseFileElements(iface, dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res.Value().empty());
}

/// @brief Both interface and deployment file list is empty.
TEST_F(ConfigFileStorageParser_UT, ParseFileElements_ListEmpty)
{
    // setup
    FsInterfaceT iface;
    FsDeploymentT dep;
    flatbuffers::OffsetVector<FileInterfaceT> iEmptyFiles;
    flatbuffers::OffsetVector<FileDeploymentT> dEmptyFiles;

    // expectations
    EXPECT_CALL(iface, fileElement()).WillRepeatedly(Return(&iEmptyFiles));
    EXPECT_CALL(dep, file()).WillRepeatedly(Return(&dEmptyFiles));

    // test
    auto res = FileStorageParser::parseFileElements(iface, dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res.Value().empty());
}

/// @brief Only interface file list is non-null, list is empty.
TEST_F(ConfigFileStorageParser_UT, ParseFileElements_IfaceListEmpty)
{
    // setup
    FsInterfaceT iface;
    FsDeploymentT dep;
    flatbuffers::OffsetVector<FileInterfaceT> emptyFiles;

    // expectations
    EXPECT_CALL(iface, fileElement()).WillRepeatedly(Return(&emptyFiles));
    EXPECT_CALL(dep, file()).WillRepeatedly(Return(nullptr));

    // test
    auto res = FileStorageParser::parseFileElements(iface, dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res.Value().empty());
}

/// @breif Only interface file list is non-null, file element is null.
TEST_F(ConfigFileStorageParser_UT, ParseFileElements_IfaceElementNull)
{
    // setup
    FsInterfaceT iface;
    FsDeploymentT dep;
    flatbuffers::OffsetVector<FileInterfaceT> files;
    files.emplace_back(nullptr);

    // expectations
    EXPECT_CALL(iface, fileElement()).WillRepeatedly(Return(&files));
    EXPECT_CALL(dep, file()).WillRepeatedly(Return(nullptr));

    // test
    auto res = FileStorageParser::parseFileElements(iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only interface file list is non-null, file element name is null.
TEST_F(ConfigFileStorageParser_UT, ParseFileElements_IfaceElementNameNull)
{
    // setup
    FsInterfaceT iface;
    FsDeploymentT dep;
    flatbuffers::OffsetVector<FileInterfaceT> files;
    files.emplace_back(std::make_unique<FileInterfaceT>());

    // expectations
    EXPECT_CALL(iface, fileElement()).WillRepeatedly(Return(&files));
    EXPECT_CALL(*files.back(), fileName()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, file()).WillRepeatedly(Return(nullptr));

    // test
    auto res = FileStorageParser::parseFileElements(iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only interface file list is non-null, file element name is empty.
TEST_F(ConfigFileStorageParser_UT, ParseFileElements_IfaceElementNameEmpty)
{
    // setup
    FsInterfaceT iface;
    FsDeploymentT dep;
    flatbuffers::OffsetVector<FileInterfaceT> files;
    files.emplace_back(std::make_unique<FileInterfaceT>());
    std::string emptyName;

    // expectations
    EXPECT_CALL(iface, fileElement()).WillRepeatedly(Return(&files));
    EXPECT_CALL(*files.back(), fileName()).WillRepeatedly(Return(&emptyName));
    EXPECT_CALL(dep, file()).WillRepeatedly(Return(nullptr));

    // test
    auto res = FileStorageParser::parseFileElements(iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only interface file list is non-null, two file elements have the same name.
TEST_F(ConfigFileStorageParser_UT, ParseFileElements_IfaceDuplicateElement)
{
    // setup
    FsInterfaceT iface;
    FsDeploymentT dep;
    flatbuffers::OffsetVector<FileInterfaceT> files;
    std::string duplicateName = "duplicate";

    // expectations
    for (int i = 0; i < 2; ++i)
    {
        files.emplace_back(std::make_unique<FileInterfaceT>());
        EXPECT_CALL(*files.back(), fileName()).WillRepeatedly(Return(&duplicateName));
    }
    EXPECT_CALL(iface, fileElement()).WillRepeatedly(Return(&files));
    EXPECT_CALL(dep, file()).WillRepeatedly(Return(nullptr));

    // test
    auto res = FileStorageParser::parseFileElements(iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigAmbiguous);
}

/// @brief Only interface file list is non-null, FileElement creation failure.
TEST_F(ConfigFileStorageParser_UT, ParseFileElements_IfaceElementConstructionFails)
{
    // setup
    FsInterfaceT iface;
    FsDeploymentT dep;
    flatbuffers::OffsetVector<FileInterfaceT> files;
    files.emplace_back(std::make_unique<FileInterfaceT>());
    std::string goodName = "goodName";

    // expectations
    EXPECT_CALL(iface, fileElement()).WillRepeatedly(Return(&files));
    EXPECT_CALL(*files.back(), fileName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(dep, file()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateFileElement(_, _, _))
        .WillOnce(Return(Result<config::FileElement>::FromError(PerErrc::kExtInternal)));

    // test
    auto res = FileStorageParser::parseFileElements(iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief Only interface file list is non-null, FileElement creation success.
TEST_F(ConfigFileStorageParser_UT, ParseFileElements_IfaceElementSuccess)
{
    // setup
    FsInterfaceT iface;
    FsDeploymentT dep;
    flatbuffers::OffsetVector<FileInterfaceT> files;
    files.emplace_back(std::make_unique<FileInterfaceT>());
    std::string goodName = "success";

    // expectations
    EXPECT_CALL(iface, fileElement()).WillRepeatedly(Return(&files));
    EXPECT_CALL(*files.back(), fileName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(dep, file()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateFileElement(_, _, _))
        .WillOnce(Return(config::FileElement { utils::mocked }));

    // test
    auto res = FileStorageParser::parseFileElements(iface, dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(1U, res.Value().size());
}

/// @brief Only deployment file list is non-null, list is empty.
TEST_F(ConfigFileStorageParser_UT, ParseFileElements_DepListEmpty)
{
    // setup
    FsInterfaceT iface;
    FsDeploymentT dep;
    flatbuffers::OffsetVector<FileDeploymentT> emptyFiles;

    // expectations
    EXPECT_CALL(iface, fileElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, file()).WillRepeatedly(Return(&emptyFiles));

    // test
    auto res = FileStorageParser::parseFileElements(iface, dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res.Value().empty());
}

/// @brief Only deployment file list is non-null, file element is null.
TEST_F(ConfigFileStorageParser_UT, ParseFileElements_DepElementNull)
{
    // setup
    FsInterfaceT iface;
    FsDeploymentT dep;
    flatbuffers::OffsetVector<FileDeploymentT> files;
    files.emplace_back(nullptr);

    // expectations
    EXPECT_CALL(iface, fileElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, file()).WillRepeatedly(Return(&files));

    // test
    auto res = FileStorageParser::parseFileElements(iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only deployment file list is non-null, file element name is null.
TEST_F(ConfigFileStorageParser_UT, ParseFileElements_DepElementNameNull)
{
    // setup
    FsInterfaceT iface;
    FsDeploymentT dep;
    flatbuffers::OffsetVector<FileDeploymentT> files;
    files.emplace_back(std::make_unique<FileDeploymentT>());

    // expectations
    EXPECT_CALL(iface, fileElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, file()).WillRepeatedly(Return(&files));
    EXPECT_CALL(*files.back(), fileName()).WillRepeatedly(Return(nullptr));

    // test
    auto res = FileStorageParser::parseFileElements(iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only deployment file list is non-null, file element name is empty.
TEST_F(ConfigFileStorageParser_UT, ParseFileElements_DepElementNameEmpty)
{
    // setup
    FsInterfaceT iface;
    FsDeploymentT dep;
    flatbuffers::OffsetVector<FileDeploymentT> files;
    files.emplace_back(std::make_unique<FileDeploymentT>());
    std::string emptyName;

    // expectations
    EXPECT_CALL(iface, fileElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, file()).WillRepeatedly(Return(&files));
    EXPECT_CALL(*files.back(), fileName()).WillRepeatedly(Return(&emptyName));

    // test
    auto res = FileStorageParser::parseFileElements(iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Only deployment file list is non-null, two file elements have the same name.
TEST_F(ConfigFileStorageParser_UT, ParseFileElements_DepDuplicateElement)
{
    // setup
    FsInterfaceT iface;
    FsDeploymentT dep;
    flatbuffers::OffsetVector<FileDeploymentT> files;
    std::string duplicateName = "duplicate";

    // expectations
    for (int i = 0; i < 2; ++i)
    {
        files.emplace_back(std::make_unique<FileDeploymentT>());
        EXPECT_CALL(*files.back(), fileName()).WillRepeatedly(Return(&duplicateName));
    }
    EXPECT_CALL(iface, fileElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, file()).WillRepeatedly(Return(&files));

    // test
    auto res = FileStorageParser::parseFileElements(iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigAmbiguous);
}

/// @brief Only deployment file list is non-null, FileElement creation failure.
TEST_F(ConfigFileStorageParser_UT, ParseFileElements_DepElementConstructionFails)
{
    // setup
    FsInterfaceT iface;
    FsDeploymentT dep;
    flatbuffers::OffsetVector<FileDeploymentT> files;
    files.emplace_back(std::make_unique<FileDeploymentT>());
    std::string goodName = "goodName";

    // expectations
    EXPECT_CALL(iface, fileElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, file()).WillRepeatedly(Return(&files));
    EXPECT_CALL(*files.back(), fileName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateFileElement(_, _, _))
        .WillOnce(Return(Result<config::FileElement>::FromError(PerErrc::kExtInternal)));

    // test
    auto res = FileStorageParser::parseFileElements(iface, dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtInternal);
}

/// @brief Only deployment file list is non-null, FileElement creation success.
TEST_F(ConfigFileStorageParser_UT, ParseFileElements_DepElementSuccess)
{
    // setup
    FsInterfaceT iface;
    FsDeploymentT dep;
    flatbuffers::OffsetVector<FileDeploymentT> files;
    files.emplace_back(std::make_unique<FileDeploymentT>());
    std::string goodName = "success";

    // expectations
    EXPECT_CALL(iface, fileElement()).WillRepeatedly(Return(nullptr));
    EXPECT_CALL(dep, file()).WillRepeatedly(Return(&files));
    EXPECT_CALL(*files.back(), fileName()).WillRepeatedly(Return(&goodName));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateFileElement(_, _, _))
        .WillOnce(Return(config::FileElement { utils::mocked }));

    // test
    auto res = FileStorageParser::parseFileElements(iface, dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(1U, res.Value().size());
}

/// @brief Both interface and deployment file list contain file element with same name, FileElement creation success.
TEST_F(ConfigFileStorageParser_UT, ParseFileElements_CombinedSuccess)
{
    // setup
    FsInterfaceT iface;
    FsDeploymentT dep;
    flatbuffers::OffsetVector<FileInterfaceT> iFiles;
    flatbuffers::OffsetVector<FileDeploymentT> dFiles;
    iFiles.emplace_back(std::make_unique<FileInterfaceT>());
    dFiles.emplace_back(std::make_unique<FileDeploymentT>());
    std::string combinedName = "combined";

    // expectations
    EXPECT_CALL(iface, fileElement()).WillRepeatedly(Return(&iFiles));
    EXPECT_CALL(*iFiles.back(), fileName()).WillRepeatedly(Return(&combinedName));
    EXPECT_CALL(dep, file()).WillRepeatedly(Return(&dFiles));
    EXPECT_CALL(*dFiles.back(), fileName()).WillRepeatedly(Return(&combinedName));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateFileElement(_, _, _))
        .WillOnce(Return(config::FileElement { utils::mocked }));

    // test
    auto res = FileStorageParser::parseFileElements(iface, dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(1U, res.Value().size());
}

/// @brief Both interface and deployment file list contain file element with different name, FileElement creation success.
TEST_F(ConfigFileStorageParser_UT, ParseFileElements_SeparateSuccess)
{
    // setup
    FsInterfaceT iface;
    FsDeploymentT dep;
    flatbuffers::OffsetVector<FileInterfaceT> iFiles;
    flatbuffers::OffsetVector<FileDeploymentT> dFiles;
    iFiles.emplace_back(std::make_unique<FileInterfaceT>());
    dFiles.emplace_back(std::make_unique<FileDeploymentT>());
    std::string iName = "iface";
    std::string dName = "dep";

    // expectations
    EXPECT_CALL(iface, fileElement()).WillRepeatedly(Return(&iFiles));
    EXPECT_CALL(*iFiles.back(), fileName()).WillRepeatedly(Return(&iName));
    EXPECT_CALL(dep, file()).WillRepeatedly(Return(&dFiles));
    EXPECT_CALL(*dFiles.back(), fileName()).WillRepeatedly(Return(&dName));
    EXPECT_CALL(*mockConfigConfigFactoryPtr, CreateFileElement(_, _, _))
        .Times(2)
        .WillRepeatedly(Return(config::FileElement { utils::mocked }));

    // test
    auto res = FileStorageParser::parseFileElements(iface, dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(2U, res.Value().size());
}

/// @brief Deployment uri is null.
TEST_F(ConfigFileStorageParser_UT, ParseUri_DepUriNull)
{
    // setup
    FsDeploymentT dep;

    // expectations
    EXPECT_CALL(dep, uri()).WillRepeatedly(Return(nullptr));

    // test
    auto res = FileStorageParser::parseDeploymentUris(dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Deployment uri is empty.
TEST_F(ConfigFileStorageParser_UT, ParseUri_DepUriEmpty)
{
    // setup
    FsDeploymentT dep;
    std::string emptyUri;

    // expectations
    EXPECT_CALL(dep, uri()).WillRepeatedly(Return(&emptyUri));

    // test
    auto res = FileStorageParser::parseDeploymentUris(dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigFieldNotSet);
}

/// @brief Deployment uri success, uri is invalid.
TEST_F(ConfigFileStorageParser_UT, ParseUri_DepSuccessUriInvalid)
{
    // setup
    FsDeploymentT dep;
    std::string badUriScheme = "file://";
    std::string badUriPath = "badUri";
    std::string badUri = badUriScheme + badUriPath;

    // expectations
    EXPECT_CALL(dep, uri()).WillRepeatedly(Return(&badUri));
    EXPECT_CALL(*mockConfigValidationPtr, isUriStringValid(ara::core::StringView(badUri))).WillOnce(Return(false));

    // test
    auto res = FileStorageParser::parseDeploymentUris(dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(badUriPath, res.Value());
}

/// @brief Deployment uri success, uri is valid.
TEST_F(ConfigFileStorageParser_UT, ParseUri_DepSuccessUriValid)
{
    // setup
    FsDeploymentT dep;
    std::string goodUri = "/success";

    // expectations
    EXPECT_CALL(dep, uri()).WillRepeatedly(Return(&goodUri));
    EXPECT_CALL(*mockConfigValidationPtr, isUriStringValid(ara::core::StringView(goodUri))).WillOnce(Return(true));

    // test
    auto res = FileStorageParser::parseDeploymentUris(dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(goodUri, res.Value());
}

/// @brief Deployment version is null.
TEST_F(ConfigFileStorageParser_UT, ParseVersion_DepVersionNull)
{
    // setup
    FsDeploymentT dep;
    std::string defaultVersion = "1.0.0-0";

    // expectations
    EXPECT_CALL(dep, version()).WillRepeatedly(Return(nullptr));

    // test
    auto res = FileStorageParser::parseVersion(dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(defaultVersion, res.Value());
}

/// @brief Deployment version is empty.
TEST_F(ConfigFileStorageParser_UT, ParseVersion_DepVersionEmpty)
{
    // setup
    FsDeploymentT dep;
    std::string emptyVersion;
    std::string defaultVersion = "1.0.0-0";

    // expectations
    EXPECT_CALL(dep, version()).WillRepeatedly(Return(&emptyVersion));

    // test
    auto res = FileStorageParser::parseVersion(dep, "");
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(defaultVersion, res.Value());
}

/// @brief Deployment version is not a valid version.
TEST_F(ConfigFileStorageParser_UT, ParseVersion_DepVersionInvalid)
{
    // setup
    FsDeploymentT dep;
    std::string invalidVersion = "bad";

    // expectations
    EXPECT_CALL(dep, version()).WillRepeatedly(Return(&invalidVersion));

    // test
    auto res = FileStorageParser::parseVersion(dep, "");
    ASSERT_RESULT_ERRORCODE_EQ(res, PerErrc::kExtConfigParsingFailed);
}

/// @brief Deployment version is valid.
TEST_F(ConfigFileStorageParser_UT, ParseVersion_DepSuccess)
{
    // setup
    FsDeploymentT dep;
    std::string goodVersion = "12.34.56-rc.78+build.90";

    // expectations
    EXPECT_CALL(dep, version()).WillRepeatedly(Return(&goodVersion));

    // test
    auto res = FileStorageParser::parseVersion(dep, "");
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
