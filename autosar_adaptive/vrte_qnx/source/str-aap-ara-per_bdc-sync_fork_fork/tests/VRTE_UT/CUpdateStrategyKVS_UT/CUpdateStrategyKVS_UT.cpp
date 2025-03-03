/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "tests/mocks/ara/per/mock_ara_per_global.h"
#include "tests/mocks/ara/per/mock_keyvalue_storage.h"
#include "tests/mocks/config/mock_config_data_element.h"
#include "tests/mocks/config/mock_config_key_value_storage.h"
#include "tests/mocks/config/mock_config_redundancy.h"
#include "tests/mocks/key_value_storage/mock_kvs_impl.h"
#include "tests/mocks/resource_management/mock_size_observer.h"
#include "tests/mocks/update_and_install/mock_update_strategy_storage.h"
#include "tests/mocks/utils/mock_deserializer.h"
#include "tests/mocks/utils/mock_file_system_helper.h"
#include "tests/mocks/utils/mock_persistency_elmnt_helper.h"
#include "tests/mocks/utils/mock_work_transaction.h"

#include "ara/per/per_error_domain.h"
#include <ara/per/key_value_storage.h>

#include "tests/common/TestUtils.h"
#include "tests/common/ara_helper.h"

#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

// stub for stoi exception test
std::exception_ptr stoi_exception = nullptr;

namespace std
{
int
mock_stoi(const string& str)
{
    if (stoi_exception != nullptr)
    {
        rethrow_exception(stoi_exception);
    }
    else
    {
        return stoi(str);
    }
}

// stub for overflow test
static bool use_stub { false };
static int stub_limit_max_value { 0 };
static int stub_limit_min_value { 0 };

template <class T>
class stub_numeric_limits
{
public:
    static T
    max()
    {
        if (use_stub)
        {
            return static_cast<T>(stub_limit_max_value);
        }
        else
        {
            return std::numeric_limits<T>::max();
        }
    }

    static T
    min()
    {
        if (use_stub)
        {
            return static_cast<T>(stub_limit_min_value);
        }
        else
        {
            return std::numeric_limits<T>::min();
        }
    }
};
}  // namespace std

#define stoi mock_stoi
#define numeric_limits stub_numeric_limits
#define private public
#include "update_and_install/updatestrategy_kvs.cpp"
#undef private
#undef numeric_limits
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
    SetUpTestSuite()
    {
        GLOBAL_MEM::get().initialize(utils::_detail::GLOBAL_MEM_CAP);
        mockPerElementHelperPtr = new MockPerElementHelper();
        mockKvsImplPtr = new MockKvsImpl();
        mockKeyValueStoragePtr = new MockKeyValueStorage();
        mockFileSystemHelperPtr = new MockFileSystemHelper();
        mockDeserializerPtr = new MockDeserializer();
        mockConfigKeyValueStoragePtr = std::make_unique<MockConfigKeyValueStorage>();
        mockConfigDataElementPtr = std::make_unique<MockConfigDataElement>();
        mockConfigRedundancyHandlingPtr = std::make_unique<MockConfigRedundancyHandling>();
        mockConfigRedundancyHandlingMOutOfNPtr = std::make_unique<MockConfigRedundancyHandlingMOutOfN>();
    }

    static void
    TearDownTestSuite()
    {
        mockConfigRedundancyHandlingPtr.reset();
        mockConfigDataElementPtr.reset();
        mockConfigKeyValueStoragePtr.reset();
        mockConfigRedundancyHandlingMOutOfNPtr.reset();
        delete mockPerElementHelperPtr;
        delete mockKvsImplPtr;
        delete mockKeyValueStoragePtr;
        delete mockFileSystemHelperPtr;
        delete mockDeserializerPtr;
        GLOBAL_MEM::get().deinitialize();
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
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingMOutOfNPtr.get()));
        delete m_testUpdateStrategyKvs;
    }
};

namespace update_strategy_ut
{

/// @brief Unit Tests of the Update Strategy class implementation
///
/// @page UpdateStrategyUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: UpdateStrategy_UT
///      :id: TS_UT_UPDATE_STRATEGY
///      :status: accepted
///      :tags: test_equi_class, test_interface
///
///  **Test Goal:**
///
///  Update Strategy implementation together with its Functions are tested.
///
/// @endverbatim
/// @}

/// @brief Constructor test (no expectations since body is empty)
TEST_F(CUpdateStrategyKVS_UT, Constructor)
{
    config::KeyValueStorage kvsConfig { utils::mocked };

    auto kvs = std::make_shared<KvsImpl>(kvsConfig, std::shared_ptr<resource_management::SizeObserver>());
    ASSERT_TRUE(kvs) << "Shared object for KVS not created";

    m_testUpdateStrategyKvs = new UpdateStrategyKvs(kvsConfig, kvs);
    ASSERT_TRUE(m_testUpdateStrategyKvs);
}

/// @brief updatePersistentData function test when setup function call returns
/// false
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
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kPhysicalStorageFailure), result.Error().Value());
}

/// @brief updatePersistentData function test when GetAllKeysImpl fails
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
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeysImpl())
        .WillOnce(Return(Result<Vector<String>>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal), result.Error().Value());
}

/// @brief updatePersistentData function test when the SyncToStorageLocal at end
/// fails
TEST_F(CUpdateStrategyKVS_UT, updatePersistentData_syncToStorageLocalFails)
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
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeysImpl()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorageLocal())
        .WillOnce(Return(ara::core::Result<void>::FromError(ara::per::PerErrc::kIllegalWriteAccess)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kIllegalWriteAccess), result.Error().Value());
}

/// @brief updatePersistentData function test when
/// config_updateStrategyelem=KEEP_EXISTING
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
    EXPECT_CALL(*mockKvsImplPtr, KeyExistsImpl(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeysImpl()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorageLocal()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_TRUE(result);
}

/// @brief updatePersistentData function test when
/// config_updateStrategyelem=KEEP_EXISTING and initValue is missing
TEST_F(CUpdateStrategyKVS_UT, updatePersistentData_ekeepexisting_initValue_missing)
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
                                                             .initValue = ara::core::nullopt });
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, KeyExistsImpl(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeysImpl()).WillOnce(Return(Vector<String> { "dummyKey" }));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorageLocal()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));
    EXPECT_CALL(*mockConfigDataElementPtr, initValue()).WillOnce(Return(ara::core::nullopt));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_TRUE(result);
}

/// @brief updatePersistentData function test when
/// config_updateStrategyelem=KEEP_EXISTING with errors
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
    EXPECT_CALL(*mockKvsImplPtr, KeyExistsImpl(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeysImpl()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorageLocal()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal), result.Error().Value());
}

/// @brief updatePersistentData function test when
/// config_updateStrategyelem=DELETE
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
    EXPECT_CALL(*mockKvsImplPtr, RemoveKeyLocal(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeysImpl()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorageLocal()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_TRUE(result);
}

/// @brief updatePersistentData function test when
/// config_updateStrategyelem=DELETE with errors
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
    EXPECT_CALL(*mockKvsImplPtr, RemoveKeyLocal(_)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeysImpl()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorageLocal()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal), result.Error().Value());
}

/// @brief updatePersistentData function test when
/// config_updateStrategyelem=OVERWRITE
TEST_F(CUpdateStrategyKVS_UT, updatePersistentData_eoverwrite)
{
    // Objects
    StringView uri = "dummyUri";
    Vector<config::DataElement> dataElems { config::DataElement { utils::mocked } };

    // Expectations
    SetMockExpectations(*mockConfigKeyValueStoragePtr,
                        ExpectationFieldsConfigKeyValueStorage {
                            .updateStrategy = config::StorageUpdateStrategy::KEEP_EXISTING,
                            .rhMOutOfN = Optional<config::RedundancyHandling>(config::RedundancyHandling(utils::mocked)),
                            .rhCrc = Optional<config::RedundancyHandling>(),
                            .deploymentUris = Span<const StringView>(&uri, 1),
                            .dataElements = Span<const config::DataElement>(dataElems) });
    SetMockExpectations(*mockConfigDataElementPtr,
                        ExpectationFieldsConfigDataElement { .updateStrategy = Optional<config::ElementUpdateStrategy>(
                                                                 config::ElementUpdateStrategy::OVERWRITE),
                                                             .key = StringView("dummyKey"),
                                                             .valueType = StringView("uint32_t"),
                                                             .initValue = Optional<InitValueViewT>("123") });
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asMOutOfN())
        .WillOnce(Return(config::RedundancyHandlingMOutOfN(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, november()).WillOnce(Return(3));
    EXPECT_CALL(*mockPerElementHelperPtr, setup(_, _, _)).WillOnce(Return(true));
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueLocalU32(StringView("dummyKey"), 123))
        .WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeysImpl()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorageLocal()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_TRUE(result);
}

/// @brief updatePersistentData function test when
/// config_updateStrategyelem=OVERWRITE with no initValue, causing error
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
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueLocalU32(StringView("dummyKey"), 0))
        .WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeysImpl()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorageLocal()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal), result.Error().Value());
}

/// @brief updatePersistentData function test when
/// config_updateStrategyCol=KEEP_EXISTING and config_updateStrategyelem=nullopt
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
    EXPECT_CALL(*mockKvsImplPtr, KeyExistsImpl(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeysImpl()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorageLocal()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_TRUE(result);
}

/// @brief updatePersistentData function test when
/// config_updateStrategyCol=KEEP_EXISTING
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
    EXPECT_CALL(*mockKvsImplPtr, KeyExistsImpl(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeysImpl()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorageLocal()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal), result.Error().Value());
}

/// @brief updatePersistentData function test when
/// config_updateStrategyCol=DELETE and config_updateStrategyelem=nullopt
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
    EXPECT_CALL(*mockKvsImplPtr, RemoveKeyLocal(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeysImpl()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorageLocal()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_TRUE(result);
}

/// @brief updatePersistentData function test when
/// config_updateStrategyCol=DELETE and config_updateStrategyelem=nullopt with
/// errors due to RemoveKeyLocal()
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
    EXPECT_CALL(*mockKvsImplPtr, RemoveKeyLocal(_)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeysImpl()).WillOnce(Return(Vector<String>()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorageLocal()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal), result.Error().Value());
}

/// @brief updatePersistentData function test when key not in config (created
/// dynamically)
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
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeysImpl()).WillOnce(Return(allKeys));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorageLocal()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_TRUE(result);
}

/// @brief updatePersistentData function test when key not in config (created
/// dynamically) and config_updateStrategyCol=DELETE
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
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeysImpl()).WillOnce(Return(allKeys));
    EXPECT_CALL(*mockKvsImplPtr, RemoveKeyLocal(_)).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorageLocal()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_TRUE(result);
}

/// @brief updatePersistentData function test when key not in config (created
/// dynamically) and config_updateStrategyCol=DELETE with error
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
    EXPECT_CALL(*mockKvsImplPtr, GetAllKeysImpl()).WillOnce(Return(allKeys));
    EXPECT_CALL(*mockKvsImplPtr, RemoveKeyLocal(_)).WillOnce(Return(Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockKvsImplPtr, SyncToStorageLocal()).WillOnce(Return(Result<void>::FromValue()));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));

    // Check
    auto result = m_testUpdateStrategyKvs->updatePersistentData();
    ASSERT_FALSE(result);
    ASSERT_EQ(static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal), result.Error().Value());
}

/// @brief overWriteKvsPair function test with uint8_t
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairU8)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueLocalU8(StringView("dummyKey"), 5))
        .WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "5", "uint8_t"));
}

/// @brief overWriteKvsPair function test with uint8_t for overflow error case
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairU8OverflowError)
{
    std::use_stub = true;
    stub_limit_max_value = 0;
    auto result = m_testUpdateStrategyKvs->overWriteKvsPair("a", "5", "uint8_t");
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
    std::use_stub = false;
}

/// @brief overWriteKvsPair function test with uint16_t
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairU16)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueLocalU16(StringView("dummyKey"), 5))
        .WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "5", "uint16_t"));
}

/// @brief overWriteKvsPair function test with uint32_t
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairU32)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueLocalU32(StringView("dummyKey"), 5))
        .WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "5", "uint32_t"));
}

/// @brief overWriteKvsPair function test with uint64_t
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairU64)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueLocalU64(StringView("dummyKey"), 5))
        .WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "5", "uint64_t"));
}

/// @brief overWriteKvsPair function test with int8_t
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairI8)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueLocalI8(StringView("dummyKey"), 5))
        .WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "5", "int8_t"));
}

/// @brief overWriteKvsPair function test with int8_t for max side overflow
/// error case
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairI8MaxSideOverflowError)
{
    std::use_stub = true;
    stub_limit_max_value = 0;
    auto result = m_testUpdateStrategyKvs->overWriteKvsPair("a", "5", "int8_t");
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
    std::use_stub = false;
}

/// @brief overWriteKvsPair function test with int8_t for min side overflow
/// error case
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairI8MinSideOverflowError)
{
    std::use_stub = true;
    stub_limit_min_value = 2;
    auto result = m_testUpdateStrategyKvs->overWriteKvsPair("a", "5", "int8_t");
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
    std::use_stub = false;
}

/// @brief overWriteKvsPair function test with int16_t
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairI16)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueLocalI16(StringView("dummyKey"), 5))
        .WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "5", "int16_t"));
}

/// @brief overWriteKvsPair function test with int32_t
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairI32)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueLocalI32(StringView("dummyKey"), 5))
        .WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "5", "int32_t"));
}

/// @brief overWriteKvsPair function test with int64_t
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairI64)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueLocalI64(StringView("dummyKey"), 5))
        .WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "5", "int64_t"));
}

/// @brief overWriteKvsPair function test with bool
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairBool)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueLocalBool(StringView("dummyKey"), true))
        .WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "1", "bool"));
}

/// @brief overWriteKvsPair function test with float
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairF32)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueLocalF32(StringView("dummyKey"), 5.0f))
        .WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "5", "float"));
}

/// @brief overWriteKvsPair function test with double
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairF64)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueLocalF64(StringView("dummyKey"), 5.0))
        .WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "5", "double"));
}

/// @brief overWriteKvsPair function test with string
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairString)
{
    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueLocalString(StringView("dummyKey"), String("dummyString")))
        .WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", "dummyString", "string"));
}

/// @brief overWriteKvsPair function test with valid vector
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairVectorSuccess)
{
    Vector<StringView> arrValue { "5", "6" };
    Vector<std::uint8_t> parsedValue { 5, 6 };

    EXPECT_CALL(*mockKeyValueStoragePtr, SetValueLocalVecU8(StringView("dummyKey"), parsedValue))
        .WillOnce(Return(Result<void>::FromValue()));

    EXPECT_TRUE(m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", Span<const StringView>(arrValue), "dummyType"));
}

/// @brief overWriteKvsPair function test with valid vector for max side
/// overflow error case
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairVectorMaxSideOverflowError)
{
    Vector<StringView> arrValue { "5", "6" };
    Vector<std::uint8_t> parsedValue { 5, 6 };

    std::use_stub = true;
    stub_limit_max_value = 0;
    auto result = m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", Span<const StringView>(arrValue), "dummyType");
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
    std::use_stub = false;
}

/// @brief overWriteKvsPair function test with valid vector for min side
/// overflow error case
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairVectorMinSideOverflowError)
{
    Vector<StringView> arrValue { "5", "6" };
    Vector<std::uint8_t> parsedValue { 5, 6 };

    std::use_stub = true;
    stub_limit_min_value = 2;
    auto result = m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", Span<const StringView>(arrValue), "dummyType");
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtArithmeticOverflow);
    std::use_stub = false;
}

/// @brief overWriteKvsPair function test with exception vector
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairVectorException)
{
    Vector<StringView> arrValue { "INVALID INPUT" };

    auto result = m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", Span<const StringView>(arrValue), "dummyType");
    ASSERT_FALSE(result);
    ASSERT_EQ(static_cast<ara::per::PerErrorDomain::CodeType>(PerErrc::kExtInternal), result.Error().Value());
}

/// @brief overWriteKvsPair function test with invalid_argument vector
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairVectorInvalidArgumentException)
{
    Vector<StringView> arrValue { "5", "6" };

    stoi_exception = std::make_exception_ptr(std::invalid_argument("error"));
    auto result = m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", Span<const StringView>(arrValue), "dummyType");
    ASSERT_FALSE(result);
    stoi_exception = nullptr;
}

/// @brief overWriteKvsPair function test with out_of_range_exception vector
TEST_F(CUpdateStrategyKVS_UT, overWriteKvsPairVectorOutOfRangeException)
{
    Vector<StringView> arrValue { "5", "6" };

    stoi_exception = std::make_exception_ptr(std::out_of_range("error"));
    auto result = m_testUpdateStrategyKvs->overWriteKvsPair("dummyKey", Span<const StringView>(arrValue), "dummyType");
    ASSERT_FALSE(result);
    stoi_exception = nullptr;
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

}  //namespace update_strategy_ut

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
