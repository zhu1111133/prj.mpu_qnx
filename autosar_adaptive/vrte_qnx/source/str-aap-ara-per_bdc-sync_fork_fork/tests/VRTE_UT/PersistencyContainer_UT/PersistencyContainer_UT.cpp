/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

// SUT
#include "persistency/persistency_container.h"

// Mocks
#include "tests/mocks/ara/per/mock_ara_per_global.h"
#include "tests/mocks/config/mock_config_config.h"
#include "tests/mocks/config/mock_config_file_storage.h"
#include "tests/mocks/config/mock_config_key_value_storage.h"
#include "tests/mocks/key_value_storage/mock_kvs_impl.h"
#include "tests/mocks/persistency/mock_persistency_file_storage.h"
#include "tests/mocks/persistency/mock_persistency_keyvalue_storage.h"
#include "tests/mocks/resource_management/mock_size_observer.h"

#include "tests/mocks/mock_logging.h"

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
    SetUpTestSuite()
    {
        mockKvsImplPtr = new MockKvsImpl();
        mockPersistencyKvsStoragePtr = new MockPersistencyKvsStorage();
        mockPersistencyFileStoragePtr = new MockPersistencyFileStorage();
        mockConfigConfigPtr = std::make_unique<MockConfigConfig>();
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
        mockConfigKeyValueStoragePtr = std::make_unique<MockConfigKeyValueStorage>();
    }

    static void
    TearDownTestSuite()
    {
        mockConfigKeyValueStoragePtr.reset();
        mockConfigFileStoragePtr.reset();
        mockConfigConfigPtr.reset();
        delete mockKvsImplPtr;
        delete mockPersistencyKvsStoragePtr;
        delete mockPersistencyFileStoragePtr;
    }

    void
    SetUp() override
    { }

    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockKvsImplPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyKvsStoragePtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyFileStoragePtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigConfigPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigFileStoragePtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigKeyValueStoragePtr.get()));
    }
};

namespace pers_cont_ut
{

/// @brief Unit Tests of the Persistency Container class implementation
///
/// @page PersistencyContUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PersCont_UT
///      :id: TS_UT_PERSCONT
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  Persistency Container Framework implementation together with its Functions are tested.
///
/// @endverbatim
/// @}

/// @brief Check that setting and getting works with FS, or returns nullopt if
/// missing and that clearing works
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
    ASSERT_TRUE(PersistencyContainer::setFs(fsConfig, perFs).HasValue());
    ASSERT_EQ(iPerFs, PersistencyContainer::getFs(fsConfig));
    ASSERT_EQ(iPerFs, PersistencyContainer::getFs(name));
    ASSERT_EQ(iPerFs, PersistencyContainer::getFs(specifier));
    ASSERT_EQ((PersistencyContainer::FsMapT {
                  { name, iPerFs }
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
    auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
    auto kvsImpl = std::make_shared<key_value_storage::KvsImpl>(kvsConfig, sizeObserver);
    auto perKvs = std::make_shared<PersistencyKvsStorage>(kvsConfig);
    auto iPerKvs = std::shared_ptr<IPersistencyKvsStorage>(perKvs);

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr, ExpectationFieldsConfigKeyValueStorage { .name = name, .specifier = specifier });
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(specifier)).WillRepeatedly(Return(kvsConfig));
    EXPECT_CALL(*mockPersistencyKvsStoragePtr, getKvsImpl()).WillRepeatedly(Return(kvsImpl));

    // Pre-check
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getKvs(kvsConfig));
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getKvs(name));
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getKvs(specifier));
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getKvs(kvsImpl));
    ASSERT_TRUE(PersistencyContainer::getKvsMap().empty());

    // Check
    ASSERT_TRUE(PersistencyContainer::setKvs(kvsConfig, perKvs).HasValue());
    ASSERT_EQ(iPerKvs, PersistencyContainer::getKvs(kvsConfig));
    ASSERT_EQ(iPerKvs, PersistencyContainer::getKvs(name));
    ASSERT_EQ(iPerKvs, PersistencyContainer::getKvs(specifier));
    ASSERT_EQ(iPerKvs, PersistencyContainer::getKvs(kvsImpl));
    ASSERT_EQ((PersistencyContainer::KvsMapT {
                  { name, iPerKvs }
    }),
              PersistencyContainer::getKvsMap());

    // Cleanup
    PersistencyContainer::clear();

    // Second check
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getKvs(kvsConfig));
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getKvs(name));
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getKvs(specifier));
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getKvs(kvsImpl));
    ASSERT_TRUE(PersistencyContainer::getKvsMap().empty());
}

/// @brief Specifier is not in config FS calling getFs
TEST_F(PersistencyContainer_UT, fs_specifier_not_in_config_getFs)
{
    // Expectations
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(An<const InstanceSpecifier&>())).WillRepeatedly(Return(ara::core::nullopt));

    // Check
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getFs(InstanceSpecifier("dummy/specifier")));
}

/// @brief Specifier is not in config KVS calling getKvs
TEST_F(PersistencyContainer_UT, kvs_specifier_not_in_config_getKvs)
{
    // Expectations
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(An<const InstanceSpecifier&>()))
        .WillRepeatedly(Return(ara::core::nullopt));

    // Check
    ASSERT_EQ(ara::core::nullopt, PersistencyContainer::getKvs(InstanceSpecifier("dummy/specifier")));
}

/// @brief Specifier is not in config FS calling containsFs
TEST_F(PersistencyContainer_UT, fs_specifier_not_in_config_containsFs)
{
    // Expectations
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(An<const InstanceSpecifier&>())).WillRepeatedly(Return(ara::core::nullopt));

    // Check
    ASSERT_EQ(false, PersistencyContainer::containsFs(InstanceSpecifier("dummy/specifier")));
}

/// @brief Specifier is in config, not in map FS calling containsFs
TEST_F(PersistencyContainer_UT, fs_specifier_in_config_not_in_map_containsFs)
{
    // Objects
    InstanceSpecifier specifier { "dummy/specifier" };
    config::FileStorage fsConfig { utils::mocked };

    // Expectations
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(An<const InstanceSpecifier&>())).WillRepeatedly(Return(fsConfig));

    // Prepare
    ASSERT_TRUE(PersistencyContainer::getFsMap().empty());

    // Check
    ASSERT_EQ(false, PersistencyContainer::containsFs(specifier));
}

/// @brief Specifier is in config, in map FS calling containsFs
TEST_F(PersistencyContainer_UT, fs_specifier_in_config_in_map_containsFs)
{
    // Objects
    InstanceSpecifier specifier { "dummy/specifier" };
    config::FileStorage fsConfig { utils::mocked };
    auto perFs = std::make_shared<PersistencyFileStorage>(fsConfig);

    // Expectations
    EXPECT_CALL(*mockConfigConfigPtr, fileStorage(An<const InstanceSpecifier&>())).WillRepeatedly(Return(fsConfig));

    // Prepare
    ASSERT_TRUE(PersistencyContainer::getFsMap().empty());
    ASSERT_TRUE(PersistencyContainer::setFs(fsConfig, perFs).HasValue());

    // Check
    ASSERT_EQ(true, PersistencyContainer::containsFs(specifier));

    // Cleanup
    PersistencyContainer::clear();
    ASSERT_TRUE(PersistencyContainer::getFsMap().empty());
}

/// @brief Specifier is not in config KVS calling containsKvs
TEST_F(PersistencyContainer_UT, kvs_specifier_not_in_config_containsKvs)
{
    // Expectations
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(An<const InstanceSpecifier&>()))
        .WillRepeatedly(Return(ara::core::nullopt));

    // Check
    ASSERT_EQ(false, PersistencyContainer::containsKvs(InstanceSpecifier("dummy/specifier")));
}

/// @brief Specifier is in config, not in map KVS calling containsKvs
TEST_F(PersistencyContainer_UT, kvs_specifier_in_config_not_in_map_containsKvs)
{
    // Objects
    InstanceSpecifier specifier { "dummy/specifier" };
    config::KeyValueStorage kvsConfig { utils::mocked };

    // Expectations
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(An<const InstanceSpecifier&>())).WillRepeatedly(Return(kvsConfig));

    // Prepare
    ASSERT_TRUE(PersistencyContainer::getKvsMap().empty());

    // Check
    ASSERT_EQ(false, PersistencyContainer::containsKvs(specifier));
}

/// @brief Specifier is in config, in map KVS calling containsKvs
TEST_F(PersistencyContainer_UT, kvs_specifier_in_config_in_map_containsKvs)
{
    // Objects
    InstanceSpecifier specifier { "dummy/specifier" };
    config::KeyValueStorage kvsConfig { utils::mocked };
    auto perKvs = std::make_shared<PersistencyKvsStorage>(kvsConfig);

    // Expectations
    EXPECT_CALL(*mockConfigConfigPtr, keyValueStorage(An<const InstanceSpecifier&>())).WillRepeatedly(Return(kvsConfig));

    // Prepare
    ASSERT_TRUE(PersistencyContainer::getKvsMap().empty());
    ASSERT_TRUE(PersistencyContainer::setKvs(kvsConfig, perKvs).HasValue());

    // Check
    ASSERT_EQ(true, PersistencyContainer::containsKvs(specifier));

    // Cleanup
    PersistencyContainer::clear();
    ASSERT_TRUE(PersistencyContainer::getKvsMap().empty());
}

}  // namespace pers_cont_ut

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
