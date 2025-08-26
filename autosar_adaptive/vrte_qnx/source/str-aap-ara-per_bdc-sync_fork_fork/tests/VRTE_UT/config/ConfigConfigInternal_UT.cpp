/// @copyright 2024 Robert Bosch GmbH. All rights reserved.

#include "config/_detail/config_internal.h"

#include "tests/common/result_helper.h"

#include "tests/mocks/mock_logging.h"
#include "tests/mocks/config/mock_config_config_parser.h"
#include "tests/mocks/config/mock_config_file_storage.h"
#include "tests/mocks/config/mock_config_key_value_storage.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>


using ::testing::Mock;
using ::testing::Return;

using ara::per::PerErrc;

using ara::core::Map;
using ara::core::Result;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;

using config::FileStorage;
using config::KeyValueStorage;

using config::_detail::ConfigInternal;


/// @brief Test suite fixture.
class ConfigConfigInternal_UT : public ::testing::Test
{
public:
    /// @brief Run once before first test in suite.
    static void
    SetUpTestSuite()
    {
        mockConfigConfigParserPtr = std::make_unique<MockConfigConfigParser>();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
        mockConfigKeyValueStoragePtr = std::make_unique<MockConfigKeyValueStorage>();
    }

    /// @brief Run once after last test in suite.
    static void
    TearDownTestSuite()
    {
        mockConfigKeyValueStoragePtr.reset();
        mockConfigFileStoragePtr.reset();
        mockConfigConfigParserPtr.reset();
    }

protected:
    /// @brief Run once after every test in suite.
    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigKeyValueStoragePtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigFileStoragePtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigConfigParserPtr.get()));
    }
};


/// @brief Default construction results in empty type.
TEST_F(ConfigConfigInternal_UT, Default_Empty)
{
    // test
    ConfigInternal ci {};
    EXPECT_TRUE(ci.centralStorageUri().empty());
    EXPECT_TRUE(ci.fsList().empty());
    EXPECT_TRUE(ci.kvsList().empty());
    EXPECT_TRUE(ci.fsIndexMap().empty());
    EXPECT_TRUE(ci.kvsIndexMap().empty());
}

/// @brief Loading configuration files failed.
TEST_F(ConfigConfigInternal_UT, LoadConfig_Failed)
{
    // setup
    Result<void> resOut;
    using ResT = Result<Map<String, std::shared_ptr<const void>>>;

    // expectations
    EXPECT_CALL(*mockConfigConfigParserPtr, loadConfigurationFiles())
        .WillRepeatedly(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    ConfigInternal ci { resOut };
    EXPECT_RESULT_ERRORCODE_EQ(resOut, PerErrc::kExtInternal);
}

/// @brief Parsing centralStorageUri from configuration files failed.
TEST_F(ConfigConfigInternal_UT, ParseUri_Failed)
{
    // setup
    Result<void> resOut;
    Result<Map<String, std::shared_ptr<const void>>> loadRes { Result<Map<String, std::shared_ptr<const void>>>::FromValue({}) };
    using ResT = Result<std::pair<String, StringView>>;

    // expectations
    EXPECT_CALL(*mockConfigConfigParserPtr, loadConfigurationFiles()).WillRepeatedly(Return(loadRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseCentralStorageUri)
        .WillRepeatedly(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    ConfigInternal ci { resOut };
    EXPECT_RESULT_ERRORCODE_EQ(resOut, PerErrc::kExtInternal);
}

/// @brief Parsing file storages from configuration files failed.
TEST_F(ConfigConfigInternal_UT, ParseFs_Failed)
{
    // setup
    Result<void> resOut;
    Result<Map<String, std::shared_ptr<const void>>> loadRes { Result<Map<String, std::shared_ptr<const void>>>::FromValue({}) };
    Result<std::pair<String, StringView>> parseUriRes { Result<std::pair<String, StringView>>::FromValue({}) };
    using ResT = Result<std::pair<std::set<String>, Vector<FileStorage>>>;

    // expectations
    EXPECT_CALL(*mockConfigConfigParserPtr, loadConfigurationFiles()).WillRepeatedly(Return(loadRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseCentralStorageUri).WillRepeatedly(Return(parseUriRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseFileStorageMappings)
        .WillRepeatedly(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    ConfigInternal ci { resOut };
    EXPECT_RESULT_ERRORCODE_EQ(resOut, PerErrc::kExtInternal);
}

/// @brief Parsing key-value storages from configuration files failed.
TEST_F(ConfigConfigInternal_UT, ParseKvs_Failed)
{
    // setup
    Result<void> resOut;
    Result<Map<String, std::shared_ptr<const void>>> loadRes { Result<Map<String, std::shared_ptr<const void>>>::FromValue({}) };
    Result<std::pair<String, StringView>> parseUriRes { Result<std::pair<String, StringView>>::FromValue({}) };
    Result<std::pair<std::set<String>, Vector<FileStorage>>> parseFsRes { Result<std::pair<std::set<String>, Vector<FileStorage>>>::FromValue({}) };
    using ResT = Result<std::pair<std::set<String>, Vector<KeyValueStorage>>>;

    // expectations
    EXPECT_CALL(*mockConfigConfigParserPtr, loadConfigurationFiles()).WillRepeatedly(Return(loadRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseCentralStorageUri).WillRepeatedly(Return(parseUriRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseFileStorageMappings).WillRepeatedly(Return(parseFsRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseKeyValueStorageMappings)
        .WillRepeatedly(Return(ResT::FromError(PerErrc::kExtInternal)));

    // test
    ConfigInternal ci { resOut };
    EXPECT_RESULT_ERRORCODE_EQ(resOut, PerErrc::kExtInternal);
}

/// @brief Two file storages have the same name.
TEST_F(ConfigConfigInternal_UT, DuplicateFsName)
{
    // setup
    Result<void> resOut;
    Result<Map<String, std::shared_ptr<const void>>> loadRes { Result<Map<String, std::shared_ptr<const void>>>::FromValue({}) };
    Result<std::pair<String, StringView>> parseUriRes { Result<std::pair<String, StringView>>::FromValue({}) };
    FileStorage fs { utils::mocked };
    StringView fsName { "fsName" };
    Result<std::pair<std::set<String>, Vector<FileStorage>>> parseFsRes { {
        { "fileName" }, { fs, fs }
    }};
    Result<std::pair<std::set<String>, Vector<KeyValueStorage>>> parseKvsRes { Result<std::pair<std::set<String>, Vector<KeyValueStorage>>>::FromValue({}) };

    // expectations
    EXPECT_CALL(*mockConfigConfigParserPtr, loadConfigurationFiles()).WillRepeatedly(Return(loadRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseCentralStorageUri).WillRepeatedly(Return(parseUriRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseFileStorageMappings).WillRepeatedly(Return(parseFsRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseKeyValueStorageMappings).WillRepeatedly(Return(parseKvsRes));
    EXPECT_CALL(*mockConfigFileStoragePtr, name()).WillRepeatedly(Return(fsName));

    // test
    ConfigInternal ci { resOut };
    EXPECT_RESULT_ERRORCODE_EQ(resOut, PerErrc::kExtInternal);
}

/// @brief Two key-value storages have the same name.
TEST_F(ConfigConfigInternal_UT, DuplicateKvsName)
{
    // setup
    Result<void> resOut;
    Result<Map<String, std::shared_ptr<const void>>> loadRes { Result<Map<String, std::shared_ptr<const void>>>::FromValue({}) };
    Result<std::pair<String, StringView>> parseUriRes { Result<std::pair<String, StringView>>::FromValue({}) };
    Result<std::pair<std::set<String>, Vector<FileStorage>>> parseFsRes { Result<std::pair<std::set<String>, Vector<FileStorage>>>::FromValue({}) };
    KeyValueStorage kvs { utils::mocked };
    StringView kvsName { "kvsName" };
    Result<std::pair<std::set<String>, Vector<KeyValueStorage>>> parseKvsRes {{
        { "fileName" }, { kvs, kvs }
    }};
    
    // expectations
    EXPECT_CALL(*mockConfigConfigParserPtr, loadConfigurationFiles()).WillRepeatedly(Return(loadRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseCentralStorageUri).WillRepeatedly(Return(parseUriRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseFileStorageMappings).WillRepeatedly(Return(parseFsRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseKeyValueStorageMappings).WillRepeatedly(Return(parseKvsRes));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillRepeatedly(Return(kvsName));

    // test
    ConfigInternal ci { resOut };
    EXPECT_RESULT_ERRORCODE_EQ(resOut, PerErrc::kExtInternal);
}

/// @brief Configuration file without data is "unloaded".
TEST_F(ConfigConfigInternal_UT, UnusedConfigFile_Unloaded)
{
    // setup
    Result<void> resOut;
    std::shared_ptr<const void> sp { std::make_shared<int>(5) };
    Result<Map<String, std::shared_ptr<const void>>> loadRes {{ { "fileName", sp } }};
    Result<std::pair<String, StringView>> parseUriRes { Result<std::pair<String, StringView>>::FromValue({}) };
    Result<std::pair<std::set<String>, Vector<FileStorage>>> parseFsRes { Result<std::pair<std::set<String>, Vector<FileStorage>>>::FromValue({}) };
    Result<std::pair<std::set<String>, Vector<KeyValueStorage>>> parseKvsRes { Result<std::pair<std::set<String>, Vector<KeyValueStorage>>>::FromValue({}) };
    
    // expectations
    EXPECT_CALL(*mockConfigConfigParserPtr, loadConfigurationFiles()).WillRepeatedly(Return(loadRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseCentralStorageUri).WillRepeatedly(Return(parseUriRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseFileStorageMappings).WillRepeatedly(Return(parseFsRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseKeyValueStorageMappings).WillRepeatedly(Return(parseKvsRes));

    // test
    long use_count { sp.use_count() };
    ConfigInternal ci { resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    EXPECT_EQ(sp.use_count(), use_count);
    EXPECT_TRUE(ci.centralStorageUri().empty());
    EXPECT_TRUE(ci.fsList().empty());
    EXPECT_TRUE(ci.fsIndexMap().empty());
    EXPECT_TRUE(ci.kvsList().empty());
    EXPECT_TRUE(ci.kvsIndexMap().empty());
}

/// @brief Configuration file with only centralStorageUri is stored.
TEST_F(ConfigConfigInternal_UT, ConfigFile_WithUri_Stored)
{
    // setup
    Result<void> resOut;
    std::shared_ptr<const void> sp { std::make_shared<int>(5) };
    Result<Map<String, std::shared_ptr<const void>>> loadRes {{ { "fileName", sp } }};
    Result<std::pair<String, StringView>> parseUriRes {{ "fileName", "uri" }};
    Result<std::pair<std::set<String>, Vector<FileStorage>>> parseFsRes { Result<std::pair<std::set<String>, Vector<FileStorage>>>::FromValue({}) };
    Result<std::pair<std::set<String>, Vector<KeyValueStorage>>> parseKvsRes { Result<std::pair<std::set<String>, Vector<KeyValueStorage>>>::FromValue({}) };

    // expectations
    EXPECT_CALL(*mockConfigConfigParserPtr, loadConfigurationFiles()).WillRepeatedly(Return(loadRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseCentralStorageUri).WillRepeatedly(Return(parseUriRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseFileStorageMappings).WillRepeatedly(Return(parseFsRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseKeyValueStorageMappings).WillRepeatedly(Return(parseKvsRes));

    // test
    long use_count { sp.use_count() };
    ConfigInternal ci { resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    EXPECT_GT(sp.use_count(), use_count);
    EXPECT_EQ(ci.centralStorageUri(), parseUriRes->second);
    EXPECT_TRUE(ci.fsList().empty());
    EXPECT_TRUE(ci.fsIndexMap().empty());
    EXPECT_TRUE(ci.kvsList().empty());
    EXPECT_TRUE(ci.kvsIndexMap().empty());
}

/// @brief Configuration file with only file storage is stored.
TEST_F(ConfigConfigInternal_UT, ConfigFile_WithFs_Stored)
{
    // setup
    Result<void> resOut;
    std::shared_ptr<const void> sp { std::make_shared<int>(5) };
    Result<Map<String, std::shared_ptr<const void>>> loadRes {{ { "fileName", sp }}};
    Result<std::pair<String, StringView>> parseUriRes { Result<std::pair<String, StringView>>::FromValue({}) };
    FileStorage fs { utils::mocked };
    StringView fsName { "fsName" };
    Result<std::pair<std::set<String>, Vector<FileStorage>>> parseFsRes {{ { "fileName" }, { fs } }};
    Result<std::pair<std::set<String>, Vector<KeyValueStorage>>> parseKvsRes { Result<std::pair<std::set<String>, Vector<KeyValueStorage>>>::FromValue({}) };

    // expectations
    EXPECT_CALL(*mockConfigConfigParserPtr, loadConfigurationFiles()).WillRepeatedly(Return(loadRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseCentralStorageUri).WillRepeatedly(Return(parseUriRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseFileStorageMappings).WillRepeatedly(Return(parseFsRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseKeyValueStorageMappings).WillRepeatedly(Return(parseKvsRes));
    EXPECT_CALL(*mockConfigFileStoragePtr, name()).WillRepeatedly(Return(fsName));

    // test
    long use_count { sp.use_count() };
    ConfigInternal ci { resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    EXPECT_GT(sp.use_count(), use_count);
    EXPECT_TRUE(ci.centralStorageUri().empty());
    EXPECT_EQ(ci.fsList().size(), 1U);
    ASSERT_EQ(ci.fsIndexMap().size(), 1U);
    EXPECT_EQ(ci.fsIndexMap().begin()->first, fsName);
    EXPECT_EQ(ci.fsIndexMap().begin()->second, 0U);
    EXPECT_TRUE(ci.kvsList().empty());
    EXPECT_TRUE(ci.kvsIndexMap().empty());
}

/// @brief Configuration file with only key-value storage is stored.
TEST_F(ConfigConfigInternal_UT, ConfigFile_WithKvs_Stored)
{
    // setup
    Result<void> resOut;
    std::shared_ptr<const void> sp { std::make_shared<int>(5) };
    Result<Map<String, std::shared_ptr<const void>>> loadRes {{ { "fileName", sp }}};
    Result<std::pair<String, StringView>> parseUriRes { Result<std::pair<String, StringView>>::FromValue({}) };
    Result<std::pair<std::set<String>, Vector<FileStorage>>> parseFsRes { Result<std::pair<std::set<String>, Vector<FileStorage>>>::FromValue({}) };
    KeyValueStorage kvs { utils::mocked };
    StringView kvsName { "kvsName" };
    Result<std::pair<std::set<String>, Vector<KeyValueStorage>>> parseKvsRes {{ { "fileName" }, { kvs } }};

    // expectations
    EXPECT_CALL(*mockConfigConfigParserPtr, loadConfigurationFiles()).WillRepeatedly(Return(loadRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseCentralStorageUri).WillRepeatedly(Return(parseUriRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseFileStorageMappings).WillRepeatedly(Return(parseFsRes));
    EXPECT_CALL(*mockConfigConfigParserPtr, parseKeyValueStorageMappings).WillRepeatedly(Return(parseKvsRes));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillRepeatedly(Return(kvsName));

    // test
    long use_count { sp.use_count() };
    ConfigInternal ci { resOut };
    ASSERT_RESULT_SUCCESS(resOut);
    EXPECT_GT(sp.use_count(), use_count);
    EXPECT_TRUE(ci.centralStorageUri().empty());
    EXPECT_TRUE(ci.fsList().empty());
    EXPECT_TRUE(ci.fsIndexMap().empty());
    EXPECT_EQ(ci.kvsList().size(), 1U);
    ASSERT_EQ(ci.kvsIndexMap().size(), 1U);
    EXPECT_EQ(ci.kvsIndexMap().begin()->first, kvsName);
    EXPECT_EQ(ci.kvsIndexMap().begin()->second, 0U);
}


/// @brief Generic main for tests, returns 0 if all tests run successfully
int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
