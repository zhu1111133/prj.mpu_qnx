/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <ara/per/key_value_storage.h>

#include "tests/common/TestUtils.h"
#include "tests/common/ara_helper.h"

#include "tests/mocks/mock_ara_per_global.h"
#include "tests/mocks/mock_config_data_element.h"
#include "tests/mocks/mock_config_key_value_storage.h"
#include "tests/mocks/mock_config_redundancy.h"
#include "tests/mocks/mock_deserializer.h"
#include "tests/mocks/mock_file_system_helper.h"
#include "tests/mocks/mock_keyvalue_storage.h"
#include "tests/mocks/mock_kvs_impl.h"
#include "tests/mocks/mock_logging.h"
#include "tests/mocks/mock_persistency_elmnt_helper.h"
#include "tests/mocks/mock_size_observer.h"
#include "tests/mocks/mock_update_strategy_storage.h"
#include "tests/mocks/mock_work_transaction.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace std
{
int
mock_stoi(const string& f_str)
{
    if (f_str == "exception")
    {
        throw std::out_of_range("Out of range");
    }
    else
    {
        return std::stoi(f_str);
    }
}
}  // namespace std

#define stoi mock_stoi
#define private public
#include "update_and_install/updatestrategy_kvs.cpp"
#undef private
#undef stoi

using namespace std;

using key_value_storage::KvsImpl;
using update_and_install::UpdateStrategyKvs;

using ::testing::_;
using ::testing::AtLeast;
using ::testing::Invoke;
using ::testing::InvokeWithoutArgs;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

class CUpdateStrategyKVS_UT : public ::testing::Test
{
public:
    UpdateStrategyKvs* m_testUpdateStrategyKvs;

protected:
    static void
    SetUpTestCase()
    {
        mockPerElementHelperPtr = new MockPerElementHelper();
        mockKvsImplPtr = new MockKvsImpl();
        mockKeyValueStoragePtr = new MockKeyValueStorage();
        mockFileSystemHelperPtr = new MockFileSystemHelper();
        mockDeserializerPtr = new MockDeserializer();
        mockConfigKeyValueStoragePtr = std::make_unique<MockConfigKeyValueStorage>();
        mockConfigDataElementPtr = std::make_unique<MockConfigDataElement>();
        mockConfigRedundancyHandlingPtr = std::make_unique<MockConfigRedundancyHandling>();
    }

    static void
    TearDownTestCase()
    {
        mockConfigRedundancyHandlingPtr.reset();
        mockConfigDataElementPtr.reset();
        mockConfigKeyValueStoragePtr.reset();
        delete mockPerElementHelperPtr;
        delete mockKvsImplPtr;
        delete mockKeyValueStoragePtr;
        delete mockFileSystemHelperPtr;
        delete mockDeserializerPtr;
    }

    void
    SetUp() override
    {
        config::KeyValueStorage kvsConfig { utils::mocked };
        auto kvs = std::make_shared<KvsImpl>(kvsConfig, std::shared_ptr<resource_management::SizeObserver>());
        ASSERT_TRUE(kvs);

        m_testUpdateStrategyKvs = new UpdateStrategyKvs(kvsConfig, kvs);
        ASSERT_TRUE(m_testUpdateStrategyKvs);
    }

    void
    TearDown() override
    {
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPerElementHelperPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockKvsImplPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockKeyValueStoragePtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockDeserializerPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigKeyValueStoragePtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigDataElementPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingPtr.get()));

        delete m_testUpdateStrategyKvs;
    }
};

/// @brief Constructor test (no expectations since body is empty)
TEST_F(CUpdateStrategyKVS_UT, Constructor)
{
    config::KeyValueStorage kvsConfig { utils::mocked };

    auto kvs = std::make_shared<KvsImpl>(kvsConfig, std::shared_ptr<resource_management::SizeObserver>());
    ASSERT_TRUE(kvs) << "Shared object for KVS not created";

    m_testUpdateStrategyKvs = new UpdateStrategyKvs(kvsConfig, kvs);
    ASSERT_TRUE(m_testUpdateStrategyKvs);
}

/// @brief updatePersistentData function test when setup function call returns false
TEST_F(CUpdateStrategyKVS_UT, UpdatePersistentData_setupfalse)
{
    // Objects
    StringView uri = "dummyUri";

    // Expectations
    SetMockExpectations(*mockConfigKeyValueStoragePtr,
                        ExpectationFieldsConfigKeyValueStorage {
                            .rhMOutOfN = Optional<config::RedundancyHandling>(),
                            .rhCrc = Optional<config::RedundancyHandling>(),
                            .deploymentUris = Span<const StringView>({ &uri, 1 }),
                        });
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(false));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kPhysicalStorageFailure), result.Error().Value());
}

/// @brief updatePersistentData function test when GetAllKeys fails
TEST_F(CUpdateStrategyKVS_UT, updatePersistentData_getallkeys_error)
{
    // Objects
    StringView uri = "dummyUri";

    // Expectations
    SetMockExpectations(*mockConfigKeyValueStoragePtr,
                        ExpectationFieldsConfigKeyValueStorage {
                            .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                            .rhMOutOfN = Optional<config::RedundancyHandling>(),
                            .rhCrc = Optional<config::RedundancyHandling>(),
                            .deploymentUris = Span<const StringView>(&uri, 1),
                            .dataElements = Span<const config::DataElement>(),
                        });
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeys()).WillOnce(Return(Result<Vector<String>>::FromError(PerErrc::kExtInternal)));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal), result.Error().Value());
}

/// @brief updatePersistentData function test when the SyncToStorage at end fails
TEST_F(CUpdateStrategyKVS_UT, updatePersistentData_syncToStorageFails)
{
    // Objects
    StringView uri = "dummyUri";

    // Expectations
    SetMockExpectations(*mockConfigKeyValueStoragePtr,
                        ExpectationFieldsConfigKeyValueStorage {
                            .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                            .rhMOutOfN = Optional<config::RedundancyHandling>(),
                            .rhCrc = Optional<config::RedundancyHandling>(),
                            .deploymentUris = Span<const StringView>(&uri, 1),
                            .dataElements = Span<const config::DataElement>(),
                        });
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillRepeatedly(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeys()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorage())
        .WillOnce(Return(ara::core::Result<void>::FromError(ara::per::PerErrc::kIllegalWriteAccess)));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kIllegalWriteAccess), result.Error().Value());
}

/// @brief updatePersistentData function test when config_updateStrategyelem=KEEP_EXISTING
TEST_F(CUpdateStrategyKVS_UT, updatePersistentData_ekeepexisting)
{
    // Objects
    StringView uri = "dummyUri";
    Vector<config::DataElement> dataElems { config::DataElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                                 .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&uri, 1),
                                                 .dataElements = Span<const config::DataElement>(dataElems) });
    SetMockExpectations(*mockConfigDataElementPtr,
                        ExpectationFieldsConfigDataElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::KEEP_EXISTING),
                                                             .key = StringView("dummyKey"),
                                                             .valueType = StringView("dummyValueType"),
                                                             .initValue = Optional<InitValueViewT>() });
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, KeyExists(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeys()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorage()).WillOnce(Return(Result<void>::FromValue()));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_TRUE(result);
}

/// @brief updatePersistentData function test when config_updateStrategyelem=KEEP_EXISTING with errors
TEST_F(CUpdateStrategyKVS_UT, updatePersistentData_ekeepexisting_false)
{
    // Objects
    StringView uri = "dummyUri";
    Vector<config::DataElement> dataElems { config::DataElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                                 .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&uri, 1),
                                                 .dataElements = Span<const config::DataElement>(dataElems) });
    SetMockExpectations(*mockConfigDataElementPtr,
                        ExpectationFieldsConfigDataElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::KEEP_EXISTING),
                                                             .key = StringView("dummyKey"),
                                                             .valueType = StringView("INVALID VALUE TYPE"),
                                                             .initValue = Optional<InitValueViewT>("dummyInitValue") });
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, KeyExists(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeys()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorage()).WillOnce(Return(Result<void>::FromValue()));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal), result.Error().Value());
}

/// @brief updatePersistentData function test when config_updateStrategyelem=DELETE
TEST_F(CUpdateStrategyKVS_UT, updatePersistentData_edelete)
{
    // Objects
    StringView uri = "dummyUri";
    Vector<config::DataElement> dataElems { config::DataElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                                 .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&uri, 1),
                                                 .dataElements = Span<const config::DataElement>(dataElems) });
    SetMockExpectations(*mockConfigDataElementPtr,
                        ExpectationFieldsConfigDataElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::DELETE),
                                                             .key = StringView("dummyKey") });
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, RemoveKey(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeys()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorage()).WillOnce(Return(Result<void>::FromValue()));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_TRUE(result);
}

/// @brief updatePersistentData function test when config_updateStrategyelem=DELETE with errors
TEST_F(CUpdateStrategyKVS_UT, updatePersistentData_edelete_false)
{
    // Objects
    StringView uri = "dummyUri";
    Vector<config::DataElement> dataElems { config::DataElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                                 .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&uri, 1),
                                                 .dataElements = Span<const config::DataElement>(dataElems) });
    SetMockExpectations(
        *mockConfigDataElementPtr,
        ExpectationFieldsConfigDataElement {
            .updateStrategy = Optional<config::ElementUpdateStrategy>(config::ElementUpdateStrategy::DELETE),
            .key = StringView("dummyKey"),
        });
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, RemoveKey(_)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeys()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorage()).WillOnce(Return(Result<void>::FromValue()));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal), result.Error().Value());
}

/// @brief updatePersistentData function test when config_updateStrategyelem=OVERWRITE
TEST_F(CUpdateStrategyKVS_UT, updatePersistentData_eoverwrite)
{
    // Objects
    StringView uri = "dummyUri";
    Vector<config::DataElement> dataElems { config::DataElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                                 .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&uri, 1),
                                                 .dataElements = Span<const config::DataElement>(dataElems) });
    SetMockExpectations(*mockConfigDataElementPtr,
                        ExpectationFieldsConfigDataElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::OVERWRITE),
                                                             .key = StringView("dummyKey"),
                                                             .valueType = StringView("uint32_t"),
                                                             .initValue = Optional<InitValueViewT>("123") });
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueU32(StringView("dummyKey"), 123))
        .WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeys()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorage()).WillOnce(Return(Result<void>::FromValue()));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_TRUE(result);
}

/// @brief updatePersistentData function test when config_updateStrategyelem=OVERWRITE with no initValue, causing error
TEST_F(CUpdateStrategyKVS_UT, updatePersistentData_eoverwrite_noinitvalue_false)
{
    // Objects
    StringView uri = "dummyUri";
    Vector<config::DataElement> dataElems { config::DataElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                                 .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&uri, 1),
                                                 .dataElements = Span<const config::DataElement>(dataElems) });
    SetMockExpectations(*mockConfigDataElementPtr,
                        ExpectationFieldsConfigDataElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::OVERWRITE),
                                                             .key = StringView("dummyKey"),
                                                             .valueType = StringView("uint32_t"),
                                                             .initValue = Optional<InitValueViewT>() });
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueU32(StringView("dummyKey"), 0))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeys()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorage()).WillOnce(Return(Result<void>::FromValue()));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal), result.Error().Value());
}

/// @brief updatePersistentData function test when config_updateStrategyCol=KEEP_EXISTING
///  and config_updateStrategyelem=nullopt
TEST_F(CUpdateStrategyKVS_UT, updatePersistentData_enullopt_ckeepexist)
{
    // Objects
    StringView uri = "dummyUri";
    Vector<config::DataElement> dataElems { config::DataElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                                 .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&uri, 1),
                                                 .dataElements = Span<const config::DataElement>(dataElems) });
    SetMockExpectations(*mockConfigDataElementPtr,
                        ExpectationFieldsConfigDataElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(),
                                                             .key = StringView("dummyKey"),
                                                             .valueType = StringView("dummyValueType"),
                                                             .initValue = Optional<InitValueViewT>() });
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, KeyExists(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeys()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorage()).WillOnce(Return(Result<void>::FromValue()));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_TRUE(result);
}

/// @brief updatePersistentData function test when config_updateStrategyCol=KEEP_EXISTING
///  and config_updateStrategyelem=nullopt with errors
TEST_F(CUpdateStrategyKVS_UT, updatePersistentData_enullopt_ckeepexist_error)
{
    // Objects
    StringView uri = "dummyUri";
    Vector<config::DataElement> dataElems { config::DataElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                                 .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&uri, 1),
                                                 .dataElements = Span<const config::DataElement>(dataElems) });
    SetMockExpectations(*mockConfigDataElementPtr,
                        ExpectationFieldsConfigDataElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(),
                                                             .key = StringView("dummyKey"),
                                                             .valueType = StringView("INVALID VALUE TYPE"),
                                                             .initValue = Optional<InitValueViewT>("dummyInitValue") });
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, KeyExists(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeys()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorage()).WillOnce(Return(Result<void>::FromValue()));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal), result.Error().Value());
}

/// @brief updatePersistentData function test when config_updateStrategyCol=DELETE
///  and config_updateStrategyelem=nullopt
TEST_F(CUpdateStrategyKVS_UT, updatePersistentData_enullopt_cdelete)
{
    // Objects
    StringView uri = "dummyUri";
    Vector<config::DataElement> dataElems { config::DataElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .updateStrategy = config::StorageUpdateStrategy::DELETE,
                                                 .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&uri, 1),
                                                 .dataElements = Span<const config::DataElement>(dataElems) });
    SetMockExpectations(*mockConfigDataElementPtr,
                        ExpectationFieldsConfigDataElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(),
                                                             .key = StringView("dummyKey") });
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, RemoveKey(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeys()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorage()).WillOnce(Return(Result<void>::FromValue()));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_TRUE(result);
}

/// @brief updatePersistentData function test when config_updateStrategyCol=DELETE
///  and config_updateStrategyelem=nullopt with errors due to RemoveKey()
TEST_F(CUpdateStrategyKVS_UT, updatePersistentData_enullopt_cdelete_error)
{
    // Objects
    StringView uri = "dummyUri";
    Vector<config::DataElement> dataElems { config::DataElement { utils::mocked } };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .updateStrategy = config::StorageUpdateStrategy::DELETE,
                                                 .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&uri, 1),
                                                 .dataElements = Span<const config::DataElement>(dataElems) });
    SetMockExpectations(*mockConfigDataElementPtr,
                        ExpectationFieldsConfigDataElement {
                            .updateStrategy = Optional<config::ElementUpdateStrategy>(),
                            .key = StringView("dummyKey"),
                        });
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, RemoveKey(_)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeys()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorage()).WillOnce(Return(Result<void>::FromValue()));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal), result.Error().Value());
}

/// @brief updatePersistentData function test when key not in config (created dynamically)
///  and config_updateStrategyCol=KEEP_EXISTING
TEST_F(CUpdateStrategyKVS_UT, updatePersistentData_dynamickey_ckeepexist)
{
    // Objects
    StringView uri = "dummyUri";
    Vector<String> allKeys { "dummyKey" };

    // Expectations
    SetMockExpectations(
        *mockConfigKeyValueStoragePtr,
        ExpectationFieldsConfigKeyValueStorage { .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                                                 .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                 .deploymentUris = Span<const StringView>(&uri, 1),
                                                 .dataElements = Span<const config::DataElement>() });
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeys()).WillOnce(Return(allKeys));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorage()).WillOnce(Return(Result<void>::FromValue()));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_TRUE(result);
}

/// @brief updatePersistentData function test when key not in config (created dynamically)
///  and config_updateStrategyCol=DELETE
TEST_F(CUpdateStrategyKVS_UT, udpatePersistentData_dynamickey_cdelete)
{
    // Objects
    StringView uri = "dummyUri";
    Vector<String> allKeys { "dummyKey" };

    // Expectations
    SetMockExpectations(*mockConfigKeyValueStoragePtr,
                        ExpectationFieldsConfigKeyValueStorage { .updateStrategy = config::StorageUpdateStrategy::DELETE,
                                                                 .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                                 .deploymentUris = Span<const StringView>(&uri, 1),
                                                                 .dataElements = Span<const config::DataElement>() });
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeys()).WillOnce(Return(allKeys));
    EXPECT_CALL(*mockKvsImplPtr, RemoveKey(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorage()).WillOnce(Return(Result<void>::FromValue()));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_TRUE(result);
}

/// @brief updatePersistentData function test when key not in config (created dynamically)
///  and config_updateStrategyCol=DELETE with error
TEST_F(CUpdateStrategyKVS_UT, udpatePersistentData_dynamickey_cdelete_error)
{
    // Objects
    StringView uri = "dummyUri";
    Vector<String> allKeys { "dummyKey" };

    // Expectations
    SetMockExpectations(*mockConfigKeyValueStoragePtr,
                        ExpectationFieldsConfigKeyValueStorage { .updateStrategy = config::StorageUpdateStrategy::DELETE,
                                                                 .rhMOutOfN = Optional<config::RedundancyHandling>(),
                                                                 .rhCrc = Optional<config::RedundancyHandling>(),
                                                                 .deploymentUris = Span<const StringView>(&uri, 1),
                                                                 .dataElements = Span<const config::DataElement>() });
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeys()).WillOnce(Return(allKeys));
    EXPECT_CALL(*mockKvsImplPtr, RemoveKey(_)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorage()).WillOnce(Return(Result<void>::FromValue()));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal), result.Error().Value());
}

/// @brief overWriteKvsPair function test with uint8_t
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairU8)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueU8(StringView("dummyKey"), 5)).WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "5", "uint8_t"));
}

/// @brief overWriteKvsPair function test with uint16_t
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairU16)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueU16(StringView("dummyKey"), 5)).WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "5", "uint16_t"));
}

/// @brief overWriteKvsPair function test with uint32_t
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairU32)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueU32(StringView("dummyKey"), 5)).WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "5", "uint32_t"));
}

/// @brief overWriteKvsPair function test with uint64_t
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairU64)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueU64(StringView("dummyKey"), 5)).WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "5", "uint64_t"));
}

/// @brief overWriteKvsPair function test with int8_t
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairI8)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueI8(StringView("dummyKey"), 5)).WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "5", "int8_t"));
}

/// @brief overWriteKvsPair function test with int16_t
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairI16)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueI16(StringView("dummyKey"), 5)).WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "5", "int16_t"));
}

/// @brief overWriteKvsPair function test with int32_t
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairI32)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueI32(StringView("dummyKey"), 5)).WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "5", "int32_t"));
}

/// @brief overWriteKvsPair function test with int64_t
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairI64)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueI64(StringView("dummyKey"), 5)).WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "5", "int64_t"));
}

/// @brief overWriteKvsPair function test with bool
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairBool)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueBool(StringView("dummyKey"), true))
        .WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "1", "bool"));
}

/// @brief overWriteKvsPair function test with float
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairF32)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueF32(StringView("dummyKey"), 5.0f))
        .WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "5", "float"));
}

/// @brief overWriteKvsPair function test with double
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairF64)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueF64(StringView("dummyKey"), 5.0))
        .WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "5", "double"));
}

/// @brief overWriteKvsPair function test with string
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairString)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueString(StringView("dummyKey"), String("dummyString")))
        .WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "dummyString", "string"));
}

/// @brief overWriteKvsPair function test with valid vector
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairVectorSuccess)
{
    Vector<StringView> arrValue { "5", "6" };
    Vector<std::uint8_t> parsedValue { 5, 6 };

    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueVecU8(StringView("dummyKey"), parsedValue))
        .WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", Span<const StringView>(arrValue), "dummyType"));
}

/// @brief overWriteKvsPair function test with exception vector
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairVectorException)
{
    Vector<StringView> arrValue { "INVALID INPUT" };

    auto result = m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", Span<const StringView>(arrValue), "dummyType");
    ASSERT_FALSE(result);
    ASSERT_EQ(static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal), result.Error().Value());
}

/// @brief keepExistingKvsPair function test with noType (default) datatype
TEST_F(CUpdateStrategyKVS_UT, makeShared)
{
    config::KeyValueStorage kvsConfig { utils::mocked };
    auto kvs = std::make_shared<KvsImpl>(kvsConfig, std::shared_ptr<resource_management::SizeObserver>());
    ASSERT_TRUE(kvs);

    auto testUpdateStrategyKvs = update_and_install::makeUpdateStrategy(kvsConfig, kvs);
    ASSERT_TRUE(testUpdateStrategyKvs);
}

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
