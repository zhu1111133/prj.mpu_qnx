/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

// SUT
#include "persistency/persistency_container.h"

// Mocks
#include "tests/mocks/mock_config_config.h"
#include "tests/mocks/mock_config_file_storage.h"
#include "tests/mocks/mock_config_key_value_storage.h"
#include "tests/mocks/mock_logging.h"
#include "tests/mocks/mock_persistency_file_storage.h"
#include "tests/mocks/mock_persistency_keyvalue_storage.h"

using ara::core::InstanceSpecifier;
using ara::per::PerErrc;

using persistency::IPersistencyFileStorage;
using persistency::IPersistencyKvsStorage;
using persistency::make_FileStorage;
using persistency::make_KvsStorage;
using persistency::PersistencyContainer;

using ::testing::_;
using ::testing::An;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

class PersistencyContainer_UT : public ::testing::Test
{
public:

protected:
    static void
    SetUpTestCase()
    {
        mockPersistencyKvsStoragePtr = new MockPersistencyKvsStorage();
        mockPersistencyFileStoragePtr = new MockPersistencyFileStorage();
        mockConfigConfigPtr = std::make_unique<MockConfigConfig>();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
        mockConfigKeyValueStoragePtr = std::make_unique<MockConfigKeyValueStorage>();
    }

    static void
    TearDownTestCase()
    {
        mockConfigKeyValueStoragePtr.reset();
        mockConfigFileStoragePtr.reset();
        mockConfigConfigPtr.reset();
        delete mockPersistencyKvsStoragePtr;
        delete mockPersistencyFileStoragePtr;
    }

    void
    SetUp() override
    { }

    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyKvsStoragePtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyFileStoragePtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigConfigPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigFileStoragePtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigKeyValueStoragePtr.get()));
    }
};

/// @brief Check that setting and getting works with FS, or returns nullopt if missing
///  and that clearing works
TEST_F(PersistencyContainer_UT, fs_set_get_clear)
{
    // Objects
    StringView name { "dummyName" };
    InstanceSpecifier specifier { "dummy/specifier" };
    config::FileStorage fsConfig { utils::mocked };
    auto perFs = std::make_shared<PersistencyFileStorage>(fsConfig);
    auto iPerFs = std::shared_ptr<IPersistencyFileStorage>(perFs);

    // Expectations
    SetMockExpectations(
        *mockConfigFileStoragePtr, ExpectationFieldsConfigFileStorage { .name = name, .specifier = specifier });
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(specifier)).WillRepeatedly(Return(fsConfig));

    // Pre-check
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getFs(fsConfig));
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getFs(name));
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getFs(specifier));
    ASSERT_TRUE(PersistencyContainer::getFsMap().empty());

    // Check
    PersistencyContainer::setFs(fsConfig, perFs);
    ASSERT_EQ(iPerFs, PersistencyContainer::getFs(fsConfig));
    ASSERT_EQ(iPerFs, PersistencyContainer::getFs(name));
    ASSERT_EQ(iPerFs, PersistencyContainer::getFs(specifier));
    ASSERT_EQ((PersistencyContainer::FsMapT {
                  {name, iPerFs}
    }),
              PersistencyContainer::getFsMap());

    // Cleanup
    PersistencyContainer::clear();

    // Second check
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getFs(fsConfig));
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getFs(name));
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getFs(specifier));
    ASSERT_TRUE(PersistencyContainer::getFsMap().empty());
}

/// @brief Check that setting and getting works with KVS, or returns nullopt if missing
///  and that clearing works
TEST_F(PersistencyContainer_UT, kvs_set_get)
{
    // Objects
    StringView name { "dummyName" };
    InstanceSpecifier specifier { "dummy/specifier" };
    config::KeyValueStorage kvsConfig { utils::mocked };
    auto perKvs = std::make_shared<PersistencyKvsStorage>(kvsConfig);
    auto iPerKvs = std::shared_ptr<IPersistencyKvsStorage>(perKvs);

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr, ExpectationFieldsConfigKeyValueStorage { .name = name, .specifier = specifier });
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(specifier)).WillRepeatedly(Return(kvsConfig));

    // Pre-check
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getKvs(kvsConfig));
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getKvs(name));
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getKvs(specifier));
    ASSERT_TRUE(PersistencyContainer::getKvsMap().empty());

    // Check
    PersistencyContainer::setKvs(kvsConfig, perKvs);
    ASSERT_EQ(iPerKvs, PersistencyContainer::getKvs(kvsConfig));
    ASSERT_EQ(iPerKvs, PersistencyContainer::getKvs(name));
    ASSERT_EQ(iPerKvs, PersistencyContainer::getKvs(specifier));
    ASSERT_EQ((PersistencyContainer::KvsMapT {
                  {name, iPerKvs}
    }),
              PersistencyContainer::getKvsMap());

    // Cleanup
    PersistencyContainer::clear();

    // Second check
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getKvs(kvsConfig));
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getKvs(name));
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getKvs(specifier));
    ASSERT_TRUE(PersistencyContainer::getKvsMap().empty());
}

/// @brief Specifier is not in config FS
TEST_F(PersistencyContainer_UT, fs_specifier_not_in_config)
{
    // Expectations
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(An<const InstanceSpecifier&>())).WillRepeatedly(Return(ara::core::nullopt));

    // Check
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getFs(InstanceSpecifier("dummy/specifier")));
}

/// @brief Specifier is not in config KVS
TEST_F(PersistencyContainer_UT, kvs_specifier_not_in_config)
{
    // Expectations
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(An<const InstanceSpecifier&>()))
        .WillRepeatedly(Return(ara::core::nullopt));

    // Check
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getKvs(InstanceSpecifier("dummy/specifier")));
}

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
