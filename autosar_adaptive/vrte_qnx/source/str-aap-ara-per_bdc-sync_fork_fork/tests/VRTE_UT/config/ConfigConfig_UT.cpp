/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include "config/config.h"

#include "tests/common/result_helper.h"

#include "tests/mocks/mock_logging.h"
#include "tests/mocks/config/mock_config_config_internal.h"
#include "tests/mocks/config/mock_config_file_storage.h"
#include "tests/mocks/config/mock_config_key_value_storage.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <vector>


using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

using ara::core::Optional;
using ara::core::Result;
using ara::core::Span;
using ara::core::StringView;

using config::Config;
using config::FileStorage;
using config::KeyValueStorage;


/// @brief Test suite fixture.
class ConfigConfig_UT : public ::testing::Test
{
public:
    /// @brief Run once before first test in suite.
    static void
    SetUpTestSuite()
    {
        mockConfigConfigInternalPtr = std::make_unique<MockConfigConfigInternal>();
    }

    /// @brief Run once after last test in suite.
    static void
    TearDownTestSuite()
    {
        mockConfigConfigInternalPtr.reset();
    }

protected:
    /// @brief Run once after every test in suite.
    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigConfigInternalPtr.get()));
    }
};


/// @brief centralStorageUri value is not modified.
TEST_F(ConfigConfig_UT, Uri_IsOriginal)
{
    // setup
    StringView uri { "uri" };

    // expectations
    EXPECT_CALL(*mockConfigConfigInternalPtr, centralStorageUri).WillRepeatedly(Return(uri));

    // test
    Result<Config> res { config::getConfig() };
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(res->centralStorageUri(), uri);
    EXPECT_EQ(res->centralStorageUri().data(), uri.data());
}

/// @brief fileStorages value is not modified.
TEST_F(ConfigConfig_UT, Fs_IsOriginal)
{
    // setup
    FileStorage fs { utils::mocked };
    std::vector<FileStorage> fsVec { fs, fs };
    Span<const FileStorage> fsSpan { fsVec };

    // expectations
    EXPECT_CALL(*mockConfigConfigInternalPtr, fsList).WillRepeatedly(Return(fsSpan));

    // test
    Result<Config> res { config::getConfig() };
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(res->fileStorages().size(), fsSpan.size());
    EXPECT_EQ(res->fileStorages().data(), fsSpan.data());
}

/// @brief keyValueStorages value is not modified.
TEST_F(ConfigConfig_UT, Kvs_IsOriginal)
{
    // setup
    KeyValueStorage kvs { utils::mocked };
    std::vector<KeyValueStorage> kvsVec { kvs, kvs };
    Span<const KeyValueStorage> kvsSpan { kvsVec };

    // expectations
    EXPECT_CALL(*mockConfigConfigInternalPtr, kvsList).WillRepeatedly(Return(kvsSpan));

    // test
    Result<Config> res { config::getConfig() };
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_EQ(res->keyValueStorages().size(), kvsSpan.size());
    EXPECT_EQ(res->keyValueStorages().data(), kvsSpan.data());
}

/// @brief portName does not name an existing file storage.
TEST_F(ConfigConfig_UT, FsName_Unknown)
{
    // setup
    FileStorage fs { utils::mocked };
    StringView fsNameView { "fsName" };
    InstanceSpecifier fsNameSpec { "fsName" };
    Map<StringView, std::size_t> fsMap {{ "unknownName", 0U }};

    // expectations
    EXPECT_CALL(*mockConfigConfigInternalPtr, fsIndexMap).WillRepeatedly(ReturnRef(fsMap));

    // test
    Result<Config> res { config::getConfig() };
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_FALSE(res->fileStorage(fsNameView).has_value());
    EXPECT_FALSE(res->fileStorage(fsNameSpec).has_value());
}

/// @brief portName names an existing file storage.
TEST_F(ConfigConfig_UT, FsName_Known)
{
    // setup
    FileStorage fs { utils::mocked };
    std::vector<FileStorage> fsVec { fs };
    Span<const FileStorage> fsSpan { fsVec };
    StringView fsNameView { "fsName" };
    InstanceSpecifier fsNameSpec { "fsName" };
    Map<StringView, std::size_t> fsMap {{ fsNameView, 0U }};

    // expectations
    EXPECT_CALL(*mockConfigConfigInternalPtr, fsIndexMap).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockConfigConfigInternalPtr, fsList).WillRepeatedly(Return(fsSpan));

    // test
    Result<Config> res { config::getConfig() };
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->fileStorage(fsNameView).has_value());
    EXPECT_TRUE(res->fileStorage(fsNameSpec).has_value());
}

/// @brief portName containing '/' names an existing file storage.
TEST_F(ConfigConfig_UT, FsName_Known_ContainsSlash)
{
    // setup
    FileStorage fs { utils::mocked };
    std::vector<FileStorage> fsVec { fs };
    Span<const FileStorage> fsSpan { fsVec };
    StringView fsNameView { "fsName" };
    InstanceSpecifier fsNameSpec { "prefix/fsName" };
    Map<StringView, std::size_t> fsMap {{ fsNameView, 0U }};

    // expectations
    EXPECT_CALL(*mockConfigConfigInternalPtr, fsIndexMap).WillRepeatedly(ReturnRef(fsMap));
    EXPECT_CALL(*mockConfigConfigInternalPtr, fsList).WillRepeatedly(Return(fsSpan));

    // test
    Result<Config> res { config::getConfig() };
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->fileStorage(fsNameView).has_value());
    EXPECT_TRUE(res->fileStorage(fsNameSpec).has_value());
}


/// @brief portName does not name an existing key-value storage.
TEST_F(ConfigConfig_UT, KvsName_Unknown)
{
    // setup
    KeyValueStorage kvs { utils::mocked };
    StringView kvsNameView { "kvsName" };
    InstanceSpecifier kvsNameSpec { "kvsName" };
    Map<StringView, std::size_t> kvsMap {{ "unknownName", 0U }};

    // expectations
    EXPECT_CALL(*mockConfigConfigInternalPtr, kvsIndexMap).WillRepeatedly(ReturnRef(kvsMap));

    // test
    Result<Config> res { config::getConfig() };
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_FALSE(res->keyValueStorage(kvsNameView).has_value());
    EXPECT_FALSE(res->keyValueStorage(kvsNameSpec).has_value());
}

/// @brief portName names an existing key-value storage.
TEST_F(ConfigConfig_UT, KvsName_Known)
{
    // setup
    KeyValueStorage kvs { utils::mocked };
    std::vector<KeyValueStorage> kvsVec { kvs };
    Span<const KeyValueStorage> kvsSpan { kvsVec };
    StringView kvsNameView { "kvsName" };
    InstanceSpecifier kvsNameSpec { "kvsName" };
    Map<StringView, std::size_t> kvsMap {{ kvsNameView, 0U }};

    // expectations
    EXPECT_CALL(*mockConfigConfigInternalPtr, kvsIndexMap).WillRepeatedly(ReturnRef(kvsMap));
    EXPECT_CALL(*mockConfigConfigInternalPtr, kvsList).WillRepeatedly(Return(kvsSpan));

    // test
    Result<Config> res { config::getConfig() };
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->keyValueStorage(kvsNameView).has_value());
    EXPECT_TRUE(res->keyValueStorage(kvsNameSpec).has_value());
}

/// @brief portName containing '/' names an existing key-value storage.
TEST_F(ConfigConfig_UT, KvsName_Known_ContainsSlash)
{
    // setup
    KeyValueStorage kvs { utils::mocked };
    std::vector<KeyValueStorage> kvsVec { kvs };
    Span<const KeyValueStorage> kvsSpan { kvsVec };
    StringView kvsNameView { "kvsName" };
    InstanceSpecifier kvsNameSpec { "prefix/kvsName" };
    Map<StringView, std::size_t> kvsMap {{ kvsNameView, 0U }};

    // expectations
    EXPECT_CALL(*mockConfigConfigInternalPtr, kvsIndexMap).WillRepeatedly(ReturnRef(kvsMap));
    EXPECT_CALL(*mockConfigConfigInternalPtr, kvsList).WillRepeatedly(Return(kvsSpan));

    // test
    Result<Config> res { config::getConfig() };
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_TRUE(res->keyValueStorage(kvsNameView).has_value());
    EXPECT_TRUE(res->keyValueStorage(kvsNameSpec).has_value());
}


/// @brief Generic main for tests, returns 0 if all tests run successfully
int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
