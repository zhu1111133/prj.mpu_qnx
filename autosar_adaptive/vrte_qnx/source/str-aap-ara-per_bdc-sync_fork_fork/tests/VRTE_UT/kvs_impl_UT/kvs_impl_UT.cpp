/// @copyright 2021 Robert Bosch GmbH. All rights reserved.
///
/// @brief kvs_impl unit test
///

#include "persistency/persistency.h"
#include "pipeline/blockdriver.h"

#include "ara/per/per_error_domain.h"

#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "ara/core/vector.h"

// get access to private members
#define protected public
#define private public
#include "key_value_storage/kvs_impl.h"
#include "key_value_storage/kvs_type.h"
#undef protected
#undef private

#include "tests/mocks/ara/per/mock_persistency_callback.h"
#include "tests/mocks/config/mock_config_data_element.h"
#include "tests/mocks/config/mock_config_key_value_storage.h"
#include "tests/mocks/persistency/mock_persistency.h"
#include "tests/mocks/persistency/mock_persistency_helper.h"
#include "tests/mocks/pipeline/mock_pipe.h"
#include "tests/mocks/resource_management/mock_size_observer.h"
#include "tests/mocks/utils/mock_crc.h"
#include "tests/mocks/utils/mock_crcfactory.h"
#include "tests/mocks/utils/mock_deserializer.h"
#include "tests/mocks/utils/mock_file_system_helper.h"
#include "tests/mocks/utils/mock_persistency_elmnt_helper.h"
#include "tests/mocks/utils/mock_serializer.h"
#include "utils/ccrc_factory.h"

#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <algorithm>
#include <iostream>

using ::testing::_;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

using utils::FileSystemHelper;

MockCrcFactory* mockCrcFactoryPtr = nullptr;

MockCrc* mockCrcPtr = nullptr;

namespace utils
{

ara::core::Result<std::shared_ptr<CICrc>>
utils::CCrcFactory::create(std::size_t length, CrcAlgo algorithm)
{
    return mockCrcFactoryPtr->create(length, algorithm);
}
}  // namespace utils

class StubCrc : public utils::CICrc
{
public:
    StubCrc() = default;

    ara::core::Result<uint64_t>
    calc(const uint8_t* data, uint32_t length, uint64_t init, bool first) override
    {
        return mockCrcPtr->calc(data, length, init, first);
    }

    ara::core::Result<uint64_t>
    calc(const utils::pmr::String& data, uint64_t init, bool first) override
    {
        ara::core::Vector<uint8_t> buffer(data.length());
        static_cast<void>(memcpy(buffer.data(), data.c_str(), data.length()));

        return mockCrcPtr->calc(buffer.data(), static_cast<uint32_t>(data.length()), init, first);
    }
};

constexpr const uint32_t CRC_DEFAULT = 0U;
constexpr const uint32_t CRC_BAD = 1U;

using namespace std;

using ara::per::PerErrc;

using ::testing::_;
using ::testing::Assign;
using ::testing::AtLeast;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;
using ::testing::SetArgPointee;
using ::testing::SetArgReferee;
using ::testing::SetArrayArgument;

using ara::core::Result;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;

using key_value_storage::KvsImpl;
using pipeline::CIPipe;
using pipeline::PipeIoctl;

///
/// @brief test class
///
class KvsImplTest : public ::testing::Test
{
public:
    std::unique_ptr<KvsImpl> kvs;
    std::unique_ptr<CIPipe> mockPipe;
    MockCIPipe* mpipe;
    StringView uri;

protected:
    ///
    /// @brief Test case init.
    ///
    /// This method is called before start of the tests. It allocates all needed
    /// mocks.
    ///
    static void
    SetUpTestSuite()
    {
        mockCrcFactoryPtr = new MockCrcFactory();
        mockCrcPtr = new MockCrc();
        mockPerElementHelperPtr = new MockPerElementHelper();
        mockPersistencyPtr = new MockPersistency();
        mockPersistencyHelper = new MockPersistencyHelper();
        mockDeserializerPtr = new MockDeserializer();
        mockSerializerPtr = new MockSerializer();
        mockPersistencyCallbackPtr = new MockPersistencyCallback();
        mockSizeObserverPtr = new MockSizeObserver();
        mockFileSystemHelperPtr = new MockFileSystemHelper();
        mockConfigKeyValueStoragePtr = std::make_unique<MockConfigKeyValueStorage>();
        mockConfigDataElementPtr = std::make_unique<MockConfigDataElement>();
        mockConfigRedundancyHandlingPtr = std::make_unique<MockConfigRedundancyHandling>();
        mockConfigRedundancyHandlingMOutOfNPtr = std::make_unique<MockConfigRedundancyHandlingMOutOfN>();
    }

    ///
    /// @brief Test case exit.
    ///
    /// This method is called after all tests. It deallocates all mocks.
    ///
    static void
    TearDownTestSuite()
    {
        mockConfigDataElementPtr.reset();
        mockConfigKeyValueStoragePtr.reset();
        mockConfigRedundancyHandlingPtr.reset();
        mockConfigRedundancyHandlingMOutOfNPtr.reset();
        delete mockPersistencyHelper;
        delete mockPersistencyPtr;
        delete mockCrcFactoryPtr;
        delete mockCrcPtr;
        delete mockPerElementHelperPtr;
        delete mockDeserializerPtr;
        delete mockSerializerPtr;
        delete mockPersistencyCallbackPtr;
        delete mockSizeObserverPtr;
        delete mockFileSystemHelperPtr;
    }

    ///
    /// @brief Test function setup.
    ///
    /// This method is called before each test function.
    ///
    virtual void
    SetUp() override
    {
        crcOkCounter = 0U;

        metaDataToFill.magic = key_value_storage::KVP_SYNC;
        metaDataToFill.valueLength = VALUE_LEN;
        metaDataToFill.keyLength = KEY_LEN;
        metaDataToFill.type = key_value_storage::KVS_DATA_TYPE_INT;
    }

    ///
    /// @brief Test function finish method.
    ///
    /// This method is called after each test function.
    ///  It checks if all Mock expectations are triggered.
    ///
    virtual void
    TearDown() override
    {
        resetTestObject();

        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockCrcFactoryPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockCrcPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPerElementHelperPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockDeserializerPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockSerializerPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyCallbackPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockSizeObserverPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockFileSystemHelperPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyHelper));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPersistencyPtr));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigKeyValueStoragePtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigDataElementPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingMOutOfNPtr.get()));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mpipe));
        ASSERT_TRUE(Mock::VerifyAndClearExpectations(mockPipe.get()));
    }

    static const uint32_t KEY_LEN = 1U;
    static const uint32_t VALUE_LEN = 1U;

    ///
    /// @brief Reset the test object, exiting the destructor early
    ///
    void
    resetTestObject()
    {
        if (kvs)
        {
            // Connect a nullptr pipe so we can skip function calls in destructor
            kvs->m_pipe = nullptr;
            kvs.reset();
        }
    }

    ///
    /// @brief setup kvs with default crc behavoiur
    ///
    /// This method setup a kvs with a any time working crc calculation
    ///
    void
    setUpDefault()
    {
        EXPECT_CALL(*mockCrcFactoryPtr, create(_, _))
            .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(std::make_shared<StubCrc>())));
        EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _))
            .WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
        auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
        kvs = make_unique<KvsImpl>(config::KeyValueStorage(utils::mocked), sizeObserver);
        mockPipe = make_unique<MockCIPipe>();

        mpipe = dynamic_cast<MockCIPipe*>(mockPipe.get());
        kvs->connectPipe(std::move(mockPipe));
    }

    ara::core::Vector<String>
    PrepareKvsMap()
    {
        static String valueHelloWorld = "HalloWelt";
        static String valueJohnDoe = "JohnDoe";
        static String valueMickey = "MickeyMouse";
        static String valueMini = "MiniMouse";

        ara::core::Vector<String> keys;
        KvsImpl::KvsValue kv;
        ara::core::String s;

        kv.type = key_value_storage::KVS_DATA_TYPE_VECTOR;

        // Hello World
        kv.value.assign(valueHelloWorld.begin(), valueHelloWorld.end());
        kvs->m_kvsRamDb[valueHelloWorld] = kv;
        keys.push_back(valueHelloWorld);

        // JohnDoe
        kv.value.assign(valueJohnDoe.begin(), valueJohnDoe.end());
        kvs->m_kvsRamDb[valueJohnDoe] = kv;
        keys.push_back(valueJohnDoe);

        // Mini Mouse
        kv.value.assign(valueMini.begin(), valueMini.end());
        kvs->m_kvsRamDb[valueMini] = kv;
        keys.push_back(valueMini);

        // Mickey Mouse
        kv.value.assign(valueMickey.begin(), valueMickey.end());
        kvs->m_kvsRamDb[valueMickey] = kv;
        keys.push_back(valueMickey);

        return keys;
    }

    void
    SetKvsValue()
    {
        String value = "test";
        KvsImpl::KvsValue kv;
        kv.type = key_value_storage::KVS_DATA_TYPE_VECTOR;
        kv.value.assign(value.begin(), value.end());
        kvs->SetValueToRamtable(value, kv.value, kv.type);
    }

    static int crcOkCounter;

    static Result<uint64_t>
    CrcResult(const uint8_t*, uint32_t, uint64_t, bool)
    {
        if (crcOkCounter-- != 0)
        {
            return ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT);
        }
        else
        {
            return ara::core::Result<uint64_t>::FromError(PerErrc::kValidationFailed);
        }
    }

    static Result<uint64_t>
    CrcGoodResult(const uint8_t*, uint32_t, uint64_t, bool)
    {
        if (crcOkCounter-- != 0)
        {
            return ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT);
        }
        else
        {
            return ara::core::Result<uint64_t>::FromValue(CRC_BAD);
        }
    }

    int
    serializeCrcFails(int callsSuccess)
    {
        crcOkCounter = callsSuccess;
        setUpDefault();

        SetKvsValue();
        EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Invoke(CrcResult));
        EXPECT_CALL(*mpipe, write(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint32_t>::FromValue(0U)));
        EXPECT_CALL(*mpipe, read(_, 0, _)).WillRepeatedly(Return(ara::core::Result<uint32_t>::FromValue()));
        auto result = kvs->serialize();
        EXPECT_FALSE(result);

        resetTestObject();
        return 0;
    }

    static void
    fillFileHeader(uint8_t* block, uint32_t blockcount)
    {
        KvsImpl::FileHeader* fh = reinterpret_cast<KvsImpl::FileHeader*>(block);
        strncpy(fh->id, "ara-per binary:", sizeof(fh->id));
        strncpy(fh->version, "1.1.0", sizeof(fh->version));
        fh->blockCount = blockcount;
    }

    static KvsImpl::KvsMetaData metaDataToFill;

    static void
    fillMetaData(uint8_t* block)
    {
        KvsImpl::KvsMetaData* md = reinterpret_cast<KvsImpl::KvsMetaData*>(block);
        memcpy(md, &metaDataToFill, sizeof(metaDataToFill));
    }

    static ara::core::Result<uint32_t>
    fileHeaderRead(uint8_t* block, const uint32_t)
    {
        fillFileHeader(block, 1u);
        return ara::core::Result<uint32_t>::FromValue(128U);
    }

    static ara::core::Result<uint32_t>
    fileHeaderKvsMetaDataRead(uint8_t* block, const uint32_t, CheckValidity)
    {
        fillFileHeader(block, 1u);
        fillMetaData(block + sizeof(KvsImpl::FileHeader));
        return ara::core::Result<uint32_t>::FromValue(128U);
    }

    static ara::core::Result<uint32_t>
    fileHeaderKvsMetaDataReadTwoBlocks(uint8_t* block, const uint32_t, CheckValidity)
    {
        fillFileHeader(block, 2u);
        fillMetaData(block + sizeof(KvsImpl::FileHeader));
        return ara::core::Result<uint32_t>::FromValue(128U);
    }

    static ara::core::Result<uint32_t>
    fileHeaderKvsMetaDataRecover(uint8_t* block, const uint32_t)
    {
        fillFileHeader(block, 1u);
        fillMetaData(block + sizeof(KvsImpl::FileHeader));
        return ara::core::Result<uint32_t>::FromValue(128U);
    }

    static ara::core::Result<uint32_t>
    fileHeaderKvsMetaDataRecoverTwoBlocks(uint8_t* block, const uint32_t)
    {
        fillFileHeader(block, 2u);
        fillMetaData(block + sizeof(KvsImpl::FileHeader));
        return ara::core::Result<uint32_t>::FromValue(128U);
    }

    static ara::core::Result<uint32_t>
    fileHeaderKvsInvalidMetaDataRead(uint8_t* block, const uint32_t)
    {
        fillFileHeader(block, 0u);
        fillMetaData(block + sizeof(KvsImpl::FileHeader));
        return ara::core::Result<uint32_t>::FromValue(128U);
    }

    static void
    convertData(const ara::core::String& dataStr, ara::core::Vector<uint8_t>& byteArray)
    {
        byteArray.insert(byteArray.end(), dataStr.begin(), dataStr.end());
    }

    int
    deserializeCrcReadFails(int callsSuccess)
    {
        crcOkCounter = callsSuccess;
        setUpDefault();

        SetKvsValue();
        EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
        EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Invoke(CrcResult));
        EXPECT_CALL(*mpipe, write(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint32_t>::FromValue(0U)));
        EXPECT_CALL(*mpipe, read(_, 0, _)).WillRepeatedly(Invoke(fileHeaderKvsMetaDataRead));
        EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
        auto result = kvs->deserialize();
        EXPECT_FALSE(result);

        resetTestObject();
        return 0;
    }

    int
    deserializeCrcRecoverFails(int callsSuccess)
    {
        crcOkCounter = callsSuccess;
        setUpDefault();

        SetKvsValue();
        EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Invoke(CrcResult));
        EXPECT_CALL(*mpipe, write(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint32_t>::FromValue(0U)));
        EXPECT_CALL(*mpipe, recover(_, 0)).WillRepeatedly(Invoke(fileHeaderKvsMetaDataRecover));
        auto result = kvs->deserialize_recover();
        EXPECT_FALSE(result);

        resetTestObject();
        return 0;
    }

    int
    deserializeBadCrc(int callsSuccess)
    {
        crcOkCounter = callsSuccess;
        setUpDefault();

        SetKvsValue();
        EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
        EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Invoke(CrcGoodResult));
        EXPECT_CALL(*mpipe, write(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint32_t>::FromValue(0U)));
        EXPECT_CALL(*mpipe, read(_, 0, _)).WillRepeatedly(Invoke(fileHeaderKvsMetaDataRead));
        EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());

        auto result = kvs->deserialize();
        EXPECT_FALSE(result);

        resetTestObject();
        return 0;
    }

    int
    deserializeRecoverBadCrc(int callsSuccess)
    {
        crcOkCounter = callsSuccess;
        setUpDefault();

        SetKvsValue();
        EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Invoke(CrcGoodResult));
        EXPECT_CALL(*mpipe, write(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint32_t>::FromValue(0U)));
        EXPECT_CALL(*mpipe, recover(_, 0)).WillRepeatedly(Invoke(fileHeaderKvsMetaDataRecover));
        auto result = kvs->deserialize_recover();
        EXPECT_FALSE(result);

        resetTestObject();
        return 0;
    }

    ara::core::Result<void>
    deserializeReadMagic(bool rflag = false, bool flag = false, bool eflag = false)
    {
        setUpDefault();

        SetKvsValue();
        EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _))
            .WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
        EXPECT_CALL(*mpipe, read(_, _, _)).WillOnce(Invoke(fileHeaderKvsMetaDataRead));
        if (rflag)
        {
            EXPECT_CALL(*mpipe, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(flag)));
            if (flag)
            {
                if (eflag)
                {
                    EXPECT_CALL(*mpipe, clearRecoveredFlag())
                        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));
                }
                else
                {
                    EXPECT_CALL(*mpipe, clearRecoveredFlag()).WillOnce(Return(ara::core::Result<void>::FromValue()));
                }
            }
        }
        return kvs->deserialize();
    }

    ara::core::Result<void>
    deserializeRecoverMagic()
    {
        setUpDefault();

        SetKvsValue();
        EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _))
            .WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
        EXPECT_CALL(*mpipe, recover(_, _)).WillOnce(Invoke(fileHeaderKvsMetaDataRecover));
        return kvs->deserialize_recover();
    }

    void
    setUpNoPipe()
    {
        EXPECT_CALL(*mockCrcFactoryPtr, create(_, _))
            .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(std::make_shared<StubCrc>())));
        EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _))
            .WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
        auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
        kvs = make_unique<KvsImpl>(config::KeyValueStorage(utils::mocked), sizeObserver);
    }
};

int KvsImplTest::crcOkCounter = 0;
KvsImpl::KvsMetaData KvsImplTest::metaDataToFill;

namespace kvs_impl_ut
{

/// @brief Unit tests for kvs impl
///
/// @page kvsimplUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: kvsimpl
///      :id: TS_UT_KVS_IMPL
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  KvsImpl implementation together with its functions are tested.
///
/// @endverbatim
/// @}

/// @brief test constructor, error in CCrcFactory::create

TEST_F(KvsImplTest, ctorErrorInCCrcFactorycreate)
{
    // arrange
    EXPECT_CALL(*mockCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromError(PerErrc::kExtGeneric)));
    // act
    auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
    kvs = make_unique<KvsImpl>(config::KeyValueStorage(utils::mocked), sizeObserver);
    ASSERT_FALSE(kvs->valid());
    ASSERT_EQ(PerErrc::kExtGeneric, kvs->valid().Error());
}

/// @brief test KvsMetaData calcCrc, nullptr for calculator

TEST_F(KvsImplTest, kvsMetaDataCalcCrcNullptrCalculator)
{
    utils::CCrcFactory crcFactory;
    EXPECT_CALL(*mockCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(nullptr)));
    auto result = crcFactory.create(32U, utils::CrcAlgo::CRC_ETHERNET);
    ASSERT_TRUE(result);
    KvsImpl::KvsMetaData metadata;
    auto res = metadata.calcCrc(result.Value().get());
    ASSERT_FALSE(res);
    EXPECT_EQ(PerErrc::kExtInternal, res.Error());
}

/// @brief test KvsMetaData calcCrc, call for magic fails

TEST_F(KvsImplTest, kvsMetaDataCalcCrcMagicFails)
{
    utils::CCrcFactory crcFactory;
    EXPECT_CALL(*mockCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(std::make_shared<StubCrc>())));
    auto result = crcFactory.create(32U, utils::CrcAlgo::CRC_ETHERNET);
    ASSERT_TRUE(result);
    KvsImpl::KvsMetaData metadata;
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, true))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kValidationFailed)));
    auto res = metadata.calcCrc(result.Value().get());
    ASSERT_FALSE(res);
    EXPECT_EQ(PerErrc::kValidationFailed, res.Error());
}

/// @brief test KvsMetaData calcCrc, call for valueLength fails

TEST_F(KvsImplTest, kvsMetaDataCalcCrcValueLengthFails)
{
    utils::CCrcFactory crcFactory;
    EXPECT_CALL(*mockCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(std::make_shared<StubCrc>())));
    auto result = crcFactory.create(32U, utils::CrcAlgo::CRC_ETHERNET);
    ASSERT_TRUE(result);
    KvsImpl::KvsMetaData metadata;
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, true)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, false))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kValidationFailed)));
    auto res = metadata.calcCrc(result.Value().get());
    ASSERT_FALSE(res);
    EXPECT_EQ(PerErrc::kValidationFailed, res.Error());
}

/// @brief test KvsMetaData calcCrc, call for keyLength fails

TEST_F(KvsImplTest, kvsMetaDataCalcCrcKeyLengthFails)
{
    utils::CCrcFactory crcFactory;
    EXPECT_CALL(*mockCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(std::make_shared<StubCrc>())));
    auto result = crcFactory.create(32U, utils::CrcAlgo::CRC_ETHERNET);
    ASSERT_TRUE(result);
    KvsImpl::KvsMetaData metadata;
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, true)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, false))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kValidationFailed)));
    auto res = metadata.calcCrc(result.Value().get());
    ASSERT_FALSE(res);
    EXPECT_EQ(PerErrc::kValidationFailed, res.Error());
}

/// @brief test KvsMetaData calcCrc, call for type fails

TEST_F(KvsImplTest, kvsMetaDataCalcCrcTypeFails)
{
    utils::CCrcFactory crcFactory;
    EXPECT_CALL(*mockCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(std::make_shared<StubCrc>())));
    auto result = crcFactory.create(32U, utils::CrcAlgo::CRC_ETHERNET);
    ASSERT_TRUE(result);
    KvsImpl::KvsMetaData metadata;
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, true)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, false))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kValidationFailed)));
    auto res = metadata.calcCrc(result.Value().get());
    ASSERT_FALSE(res);
    EXPECT_EQ(PerErrc::kValidationFailed, res.Error());
}

/// @brief test KvsMetaData calcCrc, call for crc over flow fails

TEST_F(KvsImplTest, kvsMetaDataCalcCrcOverflowFails)
{
    utils::CCrcFactory crcFactory;
    EXPECT_CALL(*mockCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(std::make_shared<StubCrc>())));
    auto result = crcFactory.create(32U, utils::CrcAlgo::CRC_ETHERNET);
    ASSERT_TRUE(result);
    KvsImpl::KvsMetaData metadata;
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, true)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, false))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)))
        .WillOnce(Return(
            ara::core::Result<uint64_t>::FromValue(static_cast<uint64_t>(std::numeric_limits<uint32_t>::max()) + 1U)));
    auto res = metadata.calcCrc(result.Value().get());
    ASSERT_FALSE(res);
    EXPECT_EQ(PerErrc::kExtArithmeticOverflow, res.Error());
}

/// @brief test FileHeader calcCrc, nullptr for calculator

TEST_F(KvsImplTest, fileHeaderCalcCrcNullptrCalculator)
{
    utils::CCrcFactory crcFactory;
    EXPECT_CALL(*mockCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(nullptr)));
    auto result = crcFactory.create(32U, utils::CrcAlgo::CRC_ETHERNET);
    ASSERT_TRUE(result);
    KvsImpl::FileHeader fileheader;
    auto res = KvsImpl::calcCrc(fileheader, result.Value().get());
    ASSERT_FALSE(res);
    EXPECT_EQ(PerErrc::kExtInternal, res.Error());
}

/// @brief test FileHeader calcCrc, call for id fails

TEST_F(KvsImplTest, fileHeaderCalcCrcIdFails)
{
    utils::CCrcFactory crcFactory;
    EXPECT_CALL(*mockCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(std::make_shared<StubCrc>())));
    auto result = crcFactory.create(32U, utils::CrcAlgo::CRC_ETHERNET);
    ASSERT_TRUE(result);
    KvsImpl::FileHeader fileheader;
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, true))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kValidationFailed)));
    auto res = KvsImpl::calcCrc(fileheader, result.Value().get());
    ASSERT_FALSE(res);
    EXPECT_EQ(PerErrc::kValidationFailed, res.Error());
}

/// @brief test FileHeader calcCrc, call for version fails

TEST_F(KvsImplTest, fileHeaderCalcCrcVersionFails)
{
    utils::CCrcFactory crcFactory;
    EXPECT_CALL(*mockCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(std::make_shared<StubCrc>())));
    auto result = crcFactory.create(32U, utils::CrcAlgo::CRC_ETHERNET);
    ASSERT_TRUE(result);
    KvsImpl::FileHeader fileheader;
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, true)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, false))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kValidationFailed)));
    auto res = KvsImpl::calcCrc(fileheader, result.Value().get());
    ASSERT_FALSE(res);
    EXPECT_EQ(PerErrc::kValidationFailed, res.Error());
}

/// @brief test FileHeader calcCrc, call for block count fails

TEST_F(KvsImplTest, fileHeaderCalcCrcBlockCountFails)
{
    utils::CCrcFactory crcFactory;
    EXPECT_CALL(*mockCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(std::make_shared<StubCrc>())));
    auto result = crcFactory.create(32U, utils::CrcAlgo::CRC_ETHERNET);
    ASSERT_TRUE(result);
    KvsImpl::FileHeader fileheader;
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, true)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, false))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kValidationFailed)));
    auto res = KvsImpl::calcCrc(fileheader, result.Value().get());
    ASSERT_FALSE(res);
    EXPECT_EQ(PerErrc::kValidationFailed, res.Error());
}

/// @brief test FileHeader calcCrc, call for crc over flow fails

TEST_F(KvsImplTest, fileHeaderCalcCrcOverflowFails)
{
    utils::CCrcFactory crcFactory;
    EXPECT_CALL(*mockCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(std::make_shared<StubCrc>())));
    auto result = crcFactory.create(32U, utils::CrcAlgo::CRC_ETHERNET);
    ASSERT_TRUE(result);
    KvsImpl::FileHeader fileheader;
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, true)).WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, false))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)))
        .WillOnce(Return(
            ara::core::Result<uint64_t>::FromValue(static_cast<uint64_t>(std::numeric_limits<uint32_t>::max()) + 1U)));
    auto res = KvsImpl::calcCrc(fileheader, result.Value().get());
    ASSERT_FALSE(res);
    EXPECT_EQ(PerErrc::kExtArithmeticOverflow, res.Error());
}

/// @brief Destructor with valid pipe calls   DiscardPendingChangesLocal() and SyncToStorageLocal()
TEST_F(KvsImplTest, destructorWithValidPipe)
{
    // initialise the test object with a valid pipe
    setUpDefault();

    // set expectation to exit early from DiscardPendingChangesLocal()
    EXPECT_CALL(*mpipe, ioctl(_, _)).WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));

    // set expectations to exit early from SyncToStorageLocal()
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal)));

    // reset the test object to invoke the destructor
    kvs.reset();
}

/// @brief test init, success

TEST_F(KvsImplTest, initSuccessWithEnable)
{
    setUpDefault();
    // arrange
    uint8_t block[utils::GlobalConstants::DRIVER_BLOCK_SIZE] = { 0 };

    // prepare file header
    KvsImpl::FileHeader fh;
    strncpy(fh.id, key_value_storage::ID_STRING.data(), sizeof(KvsImpl::fileHeader.id));
    strncpy(fh.version, key_value_storage::VERSION.data(), sizeof(KvsImpl::fileHeader.version));
    fh.blockCount = 0;
    fh.crc = CRC_DEFAULT;

    std::memcpy(block, &fh, KvsImpl::headerSize);

    StringView uri { "/dummyUri" };
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris()).WillRepeatedly(Return(Span<const StringView>(&uri, 1)));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, writable()).WillOnce(Return(false));
    EXPECT_CALL(*mpipe, read(_, 0, _))
        .WillOnce(DoAll(SetArrayArgument<0>(block, block + 128),
                        Return(ara::core::Result<uint32_t>::FromValue(utils::GlobalConstants::DRIVER_BLOCK_SIZE))));
    EXPECT_CALL(*mpipe, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));

    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(1000u)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    auto writable = kvs->IsWritable();
    EXPECT_EQ(writable, false);
    // act
    auto result = kvs->init(CheckValidity::ENABLE);
    ASSERT_TRUE(result);
}

/// @brief test init, success with CheckValidity::SKIP

TEST_F(KvsImplTest, initSuccessWithSkip)
{
    setUpDefault();
    // arrange
    uint8_t block[utils::GlobalConstants::DRIVER_BLOCK_SIZE] = { 0 };

    // prepare file header
    KvsImpl::FileHeader fh;
    strncpy(fh.id, key_value_storage::ID_STRING.data(), sizeof(KvsImpl::fileHeader.id));
    strncpy(fh.version, key_value_storage::VERSION.data(), sizeof(KvsImpl::fileHeader.version));
    fh.blockCount = 0;
    fh.crc = CRC_DEFAULT;

    std::memcpy(block, &fh, KvsImpl::headerSize);

    StringView uri { "/dummyUri" };
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris()).WillRepeatedly(Return(Span<const StringView>(&uri, 1)));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, writable()).WillOnce(Return(false));

    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(1000u)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));

    auto writable = kvs->IsWritable();
    EXPECT_EQ(writable, false);

    // act
    ASSERT_TRUE(kvs->init(CheckValidity::SKIP));
}

/// @brief test init, success with getRecoveredFlag fails

TEST_F(KvsImplTest, initSuccessWithGetRecoveredFlagFails)
{
    setUpDefault();
    // arrange
    uint8_t block[utils::GlobalConstants::DRIVER_BLOCK_SIZE] = { 0 };

    // prepare file header
    KvsImpl::FileHeader fh;
    strncpy(fh.id, key_value_storage::ID_STRING.data(), sizeof(KvsImpl::fileHeader.id));
    strncpy(fh.version, key_value_storage::VERSION.data(), sizeof(KvsImpl::fileHeader.version));
    fh.blockCount = 0;
    fh.crc = CRC_DEFAULT;

    std::memcpy(block, &fh, KvsImpl::headerSize);

    StringView uri { "/dummyUri" };
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris()).WillRepeatedly(Return(Span<const StringView>(&uri, 1)));
    EXPECT_CALL(*mpipe, read(_, 0, _))
        .WillOnce(DoAll(SetArrayArgument<0>(block, block + 128),
                        Return(ara::core::Result<uint32_t>::FromValue(utils::GlobalConstants::DRIVER_BLOCK_SIZE))));
    EXPECT_CALL(*mpipe, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromError(PerErrc::kExtInternal)));

    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(1000u)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_)).WillOnce(Return(ara::core::Result<uint64_t>(0U)));
    // act
    auto result = kvs->init(CheckValidity::ENABLE);
    ASSERT_TRUE(result);
}

/// @brief test init, missing pipe failure

TEST_F(KvsImplTest, initNoPipeFailure)
{
    setUpNoPipe();

    // act
    auto result = kvs->init(CheckValidity::ENABLE);

    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test init, Error in initFileGroupSize

TEST_F(KvsImplTest, initErrorIninitFileGroupSizeWithEnable)
{
    setUpDefault();
    // arrange
    StringView uri { "/dummyUri" };
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris()).WillRepeatedly(Return(Span<const StringView>(&uri, 1)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kFileNotFound)));

    // act
    auto result = kvs->init(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kFileNotFound, result.Error());
}

/// @brief test init, Error in initFileGroupSize with CheckValidity::SKIP

TEST_F(KvsImplTest, initErrorIninitFileGroupSizeWithSkip)
{
    setUpDefault();
    // arrange
    StringView uri { "/dummyUri" };
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris()).WillRepeatedly(Return(Span<const StringView>(&uri, 1)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kFileNotFound)));

    // act
    ASSERT_TRUE(kvs->init(CheckValidity::SKIP));
}

/// @brief test init, fails because no CRC calculator

TEST_F(KvsImplTest, initFailsNoCrcCalculator)
{
    EXPECT_CALL(*mockCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromError(PerErrc::kValidationFailed)));
    auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
    kvs = make_unique<KvsImpl>(config::KeyValueStorage(utils::mocked), sizeObserver);

    auto result = kvs->valid();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kValidationFailed, result.Error());
}

/// @brief test GetAllKeys

TEST_F(KvsImplTest, GetAllKeys)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();

    // act
    auto result = kvs->GetAllKeys();

    ASSERT_TRUE(result);

    auto v = result.Value();
    EXPECT_TRUE(std::find(v.begin(), v.end(), keys[0]) != v.end());
    EXPECT_TRUE(std::find(v.begin(), v.end(), keys[1]) != v.end());
    EXPECT_TRUE(std::find(v.begin(), v.end(), keys[2]) != v.end());
    EXPECT_TRUE(std::find(v.begin(), v.end(), keys[3]) != v.end());

    kvs->m_kvsRamDb.clear();
}

/// @brief test KeyExists, key does exist

TEST_F(KvsImplTest, KeyExistsTrue)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();
    StringView s = "MickeyMouse";
    // act
    auto result = kvs->KeyExists(s);

    ASSERT_TRUE(result);
    ASSERT_TRUE(result.Value());

    kvs->m_kvsRamDb.clear();
}

/// @brief test KeyExists, key does not exist

TEST_F(KvsImplTest, KeyExistsFalse)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();

    // act
    auto result = kvs->KeyExists("ClintOsterholz");

    ASSERT_TRUE(result);
    ASSERT_FALSE(result.Value());

    kvs->m_kvsRamDb.clear();
}

/// @brief test RemoveKeys, key found

TEST_F(KvsImplTest, RemoveKeyTrue)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, writable()).WillOnce(Return(true));
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();

    // act
    auto result = kvs->RemoveKey(keys[2]);

    ASSERT_TRUE(result);

    EXPECT_TRUE(kvs->m_kvsRamDb.find(keys[0]) != kvs->m_kvsRamDb.end());
    EXPECT_TRUE(kvs->m_kvsRamDb.find(keys[1]) != kvs->m_kvsRamDb.end());
    EXPECT_TRUE(kvs->m_kvsRamDb.find(keys[2]) == kvs->m_kvsRamDb.end());
    EXPECT_TRUE(kvs->m_kvsRamDb.find(keys[3]) != kvs->m_kvsRamDb.end());

    kvs->m_kvsRamDb.clear();
}

TEST_F(KvsImplTest, RemoveKeyStorageNotWritable)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, writable()).WillOnce(Return(false));
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();

    // act
    auto result = kvs->RemoveKey(keys[2]);

    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kIllegalWriteAccess);

    EXPECT_TRUE(kvs->m_kvsRamDb.find(keys[0]) != kvs->m_kvsRamDb.end());
    EXPECT_TRUE(kvs->m_kvsRamDb.find(keys[1]) != kvs->m_kvsRamDb.end());
    EXPECT_TRUE(kvs->m_kvsRamDb.find(keys[2]) != kvs->m_kvsRamDb.end());
    EXPECT_TRUE(kvs->m_kvsRamDb.find(keys[3]) != kvs->m_kvsRamDb.end());

    kvs->m_kvsRamDb.clear();
}

/// @brief test RemoveKeys, key not found

TEST_F(KvsImplTest, RemoveKeyNotFound)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, writable()).WillOnce(Return(true));
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();

    // act
    auto result = kvs->RemoveKey("ClintOsterholz");

    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kKeyNotFound);

    kvs->m_kvsRamDb.clear();
}

/// @brief test RemoveAllKeys

TEST_F(KvsImplTest, RemoveAllKeys)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, writable()).WillOnce(Return(true));
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();

    // act
    auto result = kvs->RemoveAllKeys();

    ASSERT_TRUE(result);

    EXPECT_TRUE(kvs->m_kvsRamDb.find(keys[0]) == kvs->m_kvsRamDb.end());
    EXPECT_TRUE(kvs->m_kvsRamDb.find(keys[1]) == kvs->m_kvsRamDb.end());
    EXPECT_TRUE(kvs->m_kvsRamDb.find(keys[2]) == kvs->m_kvsRamDb.end());
    EXPECT_TRUE(kvs->m_kvsRamDb.find(keys[3]) == kvs->m_kvsRamDb.end());
}

TEST_F(KvsImplTest, RemoveAllKeysStorageNotWritable)
{
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, writable()).WillOnce(Return(false));
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();

    // act
    auto result = kvs->RemoveAllKeys();

    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kIllegalWriteAccess);

    EXPECT_TRUE(kvs->m_kvsRamDb.find(keys[0]) != kvs->m_kvsRamDb.end());
    EXPECT_TRUE(kvs->m_kvsRamDb.find(keys[1]) != kvs->m_kvsRamDb.end());
    EXPECT_TRUE(kvs->m_kvsRamDb.find(keys[2]) != kvs->m_kvsRamDb.end());
    EXPECT_TRUE(kvs->m_kvsRamDb.find(keys[3]) != kvs->m_kvsRamDb.end());

    kvs->m_kvsRamDb.clear();
}

TEST_F(KvsImplTest, SyncToStorageStorageNotWritable)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, writable()).WillOnce(Return(false));
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();

    // act
    auto result = kvs->SyncToStorage();

    // assert
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kIllegalWriteAccess);

    kvs->m_kvsRamDb.clear();
}

TEST_F(KvsImplTest, SyncToStorageReopenFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, writable()).WillOnce(Return(true));
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();

    EXPECT_CALL(*mpipe, ioctl(pipeline::PipeIoctl::REOPEN, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asMOutOfN())
        .WillOnce(Return(config::RedundancyHandlingMOutOfN(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, november()).WillOnce(Return(0));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));
    RsvIdT rsvid = 0;
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue(rsvid)));
    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(_));

    // act
    auto result = kvs->SyncToStorage();

    // assert
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);

    kvs->m_kvsRamDb.clear();
}

TEST_F(KvsImplTest, SyncToStorageSerializeFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, writable()).WillOnce(Return(true));
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();

    EXPECT_CALL(*mpipe, ioctl(pipeline::PipeIoctl::REOPEN, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(*mpipe, write(_, _, _, _))
        .WillRepeatedly(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asMOutOfN())
        .WillOnce(Return(config::RedundancyHandlingMOutOfN(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, november()).WillOnce(Return(0));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));
    RsvIdT rsvid = 0;
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue(rsvid)));
    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(_));

    // act
    auto result = kvs->SyncToStorage();

    // assert
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);

    kvs->m_kvsRamDb.clear();
}

TEST_F(KvsImplTest, SyncToStorageSyncFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, writable()).WillOnce(Return(true));
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();

    EXPECT_CALL(*mpipe, ioctl(pipeline::PipeIoctl::REOPEN, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(*mpipe, write(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint32_t>::FromValue()));

    EXPECT_CALL(*mpipe, read(_, 0, _)).Times(1).WillOnce(Return(ara::core::Result<uint32_t>::FromValue()));

    EXPECT_CALL(*mpipe, ioctl(pipeline::PipeIoctl::SYNC, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asMOutOfN())
        .WillOnce(Return(config::RedundancyHandlingMOutOfN(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, november()).WillOnce(Return(0));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));
    RsvIdT rsvid = 0;
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue(rsvid)));
    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(_));

    // act
    auto result = kvs->SyncToStorage();

    // assert
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);

    kvs->m_kvsRamDb.clear();
}

/// @brief test SyncToStorage with error in confirmReservedStorage

TEST_F(KvsImplTest, SyncToStorageErrorInConfirmReservedStorage)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, writable()).WillOnce(Return(true));
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();

    EXPECT_CALL(*mpipe, ioctl(pipeline::PipeIoctl::REOPEN, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mpipe, write(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint32_t>::FromValue()));
    EXPECT_CALL(*mpipe, read(_, 0, _)).Times(1).WillOnce(Return(ara::core::Result<uint32_t>::FromValue()));
    EXPECT_CALL(*mpipe, ioctl(pipeline::PipeIoctl::SYNC, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asMOutOfN())
        .WillOnce(Return(config::RedundancyHandlingMOutOfN(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, november()).WillOnce(Return(0));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));
    RsvIdT rsvid = 0;
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue(rsvid)));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_))
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromError(PerErrc::kExtInternal)));

    // act
    auto result = kvs->SyncToStorage();
    ASSERT_FALSE(result);

    kvs->m_kvsRamDb.clear();
}

TEST_F(KvsImplTest, SyncToStorageclearRecoverFlagFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, writable()).WillOnce(Return(true));
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();

    EXPECT_CALL(*mpipe, ioctl(pipeline::PipeIoctl::REOPEN, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(*mpipe, write(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint32_t>::FromValue()));

    EXPECT_CALL(*mpipe, read(_, 0, _)).Times(1).WillOnce(Return(ara::core::Result<uint32_t>::FromValue()));

    EXPECT_CALL(*mpipe, ioctl(pipeline::PipeIoctl::SYNC, _)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asMOutOfN())
        .WillOnce(Return(config::RedundancyHandlingMOutOfN(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, november()).WillOnce(Return(0));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));
    RsvIdT rsvid = 10;
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue(rsvid)));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue(0)));
    EXPECT_CALL(*mpipe, clearRecoveredFlag())
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));

    // act
    auto result = kvs->SyncToStorage();

    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);

    kvs->m_kvsRamDb.clear();
}

TEST_F(KvsImplTest, SyncToStorageAllSucceeds)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, writable()).WillOnce(Return(true));
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();

    EXPECT_CALL(*mpipe, ioctl(pipeline::PipeIoctl::REOPEN, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromValue()));

    EXPECT_CALL(*mpipe, write(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint32_t>::FromValue()));

    EXPECT_CALL(*mpipe, read(_, 0, _)).Times(1).WillOnce(Return(ara::core::Result<uint32_t>::FromValue()));

    EXPECT_CALL(*mpipe, ioctl(pipeline::PipeIoctl::SYNC, _)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mpipe, clearRecoveredFlag()).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asMOutOfN())
        .WillOnce(Return(config::RedundancyHandlingMOutOfN(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, november()).WillOnce(Return(0));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));
    RsvIdT rsvid = 10;
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue(rsvid)));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue(0)));

    // act
    auto result = kvs->SyncToStorage();
    ASSERT_TRUE(result);

    kvs->m_kvsRamDb.clear();
}

/// @brief test SyncToStorage with no pipe set

TEST_F(KvsImplTest, SyncToStorageNoPipeFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, writable()).WillOnce(Return(true));
    setUpNoPipe();
    // arrange
    auto keys = PrepareKvsMap();

    // act
    auto result = kvs->SyncToStorage();
    ASSERT_FALSE(result);
}

/// @brief test SyncToStorage with error in reserveStorage

TEST_F(KvsImplTest, SyncToStorageErrorInReserveStorage)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, writable()).WillOnce(Return(true));
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asMOutOfN())
        .WillOnce(Return(config::RedundancyHandlingMOutOfN(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, november()).WillOnce(Return(0));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromError(PerErrc::kOutOfStorageSpace)));

    // act
    auto result = kvs->SyncToStorage();
    ASSERT_FALSE(result);
}

/// @brief test DiscardPendingChanges with ioctl failing

TEST_F(KvsImplTest, DiscardPendingChangesIoctlFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();

    EXPECT_CALL(*mpipe, ioctl(PipeIoctl::RESET, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));

    // act
    auto result = kvs->DiscardPendingChanges();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);

    kvs->m_kvsRamDb.clear();
}

/// @brief test DiscardPendingChanges with deserialize failing

TEST_F(KvsImplTest, DiscardPendingChangesDeserializeFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
    EXPECT_CALL(*mpipe, ioctl(PipeIoctl::RESET, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_CALL(*mpipe, read(_, _, _)).WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    // act
    auto result = kvs->DiscardPendingChanges();
    ASSERT_FALSE(result);
    ASSERT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief test DiscardPendingChanges with deserialize succeeding

TEST_F(KvsImplTest, DiscardPendingChangesDeserializeSuccess)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();

    EXPECT_CALL(*mpipe, ioctl(PipeIoctl::RESET, _)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // simulate no element
    metaDataToFill.magic = key_value_storage::KVS_END;
    metaDataToFill.valueLength = 0U;
    metaDataToFill.keyLength = 0U;
    metaDataToFill.type = 0U;

    EXPECT_CALL(*mpipe, read(_, _, _)).WillOnce(Invoke(fileHeaderKvsMetaDataRead));
    EXPECT_CALL(*mpipe, getRecoveredFlag()).WillOnce(Return(ara::core::Result<bool>::FromValue(false)));

    // act
    auto result = kvs->DiscardPendingChanges();
    ASSERT_TRUE(result);
}

/// @brief test ioctl with success

TEST_F(KvsImplTest, ioctl)
{
    setUpDefault();
    // arrange
    EXPECT_CALL(*mpipe, ioctl(PipeIoctl::RESET, _)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // act
    auto result = kvs->ioctl(PipeIoctl::RESET);
    ASSERT_TRUE(result);
}

/// @brief test ioctl, no pipe set

TEST_F(KvsImplTest, ioctlNoPipeFails)
{
    setUpNoPipe();

    // act
    auto result = kvs->ioctl(PipeIoctl::RESET);

    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test FetchValueFromRamtable

TEST_F(KvsImplTest, FetchValueFromRamtable)
{
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();

    uint16_t type = 0U;
    // act
    auto result = kvs->FetchValueFromRamtable(keys[0], type);

    ASSERT_TRUE(result);
    EXPECT_EQ(type, key_value_storage::KVS_DATA_TYPE_VECTOR);

    auto v = result.Value();
    // this holds only true because the key and value of the pair are identical
    EXPECT_TRUE(0 == std::memcmp(v.data(), keys[0].c_str(), keys[0].length()));

    // key not found
    auto keyNotFound = kvs->FetchValueFromRamtable("Clint Osterholz", type);
    ASSERT_FALSE(keyNotFound);
    EXPECT_EQ(keyNotFound.Error(), PerErrc::kKeyNotFound);
}

/// @brief test SetValueToRamtable

TEST_F(KvsImplTest, SetValueToRamtable)
{
    setUpDefault();
    // arrange

    String value = "Clint Osterholz";

    KvsImpl::KvsValue kv;
    kv.type = key_value_storage::KVS_DATA_TYPE_VECTOR;
    kv.value.assign(value.begin(), value.end());

    // act
    kvs->SetValueToRamtable(value, kv.value, kv.type);

    auto db = kvs->m_kvsRamDb;
    ASSERT_TRUE(db.find(value) != db.end());

    auto v = db[value];
    EXPECT_TRUE(0 == std::memcmp(v.value.data(), value.c_str(), value.length()));
}

/// @brief test serialize, no CRC calculator available

TEST_F(KvsImplTest, serializeNullptrForCalculatorFails)
{
    EXPECT_CALL(*mockCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(nullptr)));
    auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
    kvs = make_unique<KvsImpl>(config::KeyValueStorage(utils::mocked), sizeObserver);
    auto result = kvs->serialize();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test serialize, no data
TEST_F(KvsImplTest, serializeNodata)
{
    setUpDefault();
    kvs->m_kvsRamDb.clear();
    auto result = kvs->serialize();
    EXPECT_TRUE(result);
}

/// @brief test serialize, writing with very small buffer, dirty sync

TEST_F(KvsImplTest, serializeSmallBufferDirtySyncSuccess)
{
    setUpDefault();
    String value = "test";
    KvsImpl::KvsValue kv;
    kv.type = key_value_storage::KVS_DATA_TYPE_VECTOR;
    kv.value.assign(value.begin(), value.end());
    kvs->SetValueToRamtable(value, kv.value, kv.type);

    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mpipe, write(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint32_t>::FromValue(0U)));
    EXPECT_CALL(*mpipe, read(_, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint32_t>::FromValue()));
    auto result = kvs->serialize();
    EXPECT_TRUE(result);
}

/// @brief test serialize, key crc overflow

TEST_F(KvsImplTest, serializeKeyCrcOverflow)
{
    setUpDefault();
    String value = "test";
    KvsImpl::KvsValue kv;
    kv.type = key_value_storage::KVS_DATA_TYPE_VECTOR;
    kv.value.assign(value.begin(), value.end());
    kvs->SetValueToRamtable(value, kv.value, kv.type);

    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)))
        .WillOnce(Return(
            ara::core::Result<uint64_t>::FromValue(static_cast<uint64_t>(std::numeric_limits<uint32_t>::max()) + 1U)));
    EXPECT_CALL(*mpipe, write(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint32_t>::FromValue(0U)));
    auto result = kvs->serialize();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtArithmeticOverflow, result.Error());
}

/// @brief test serialize, value crc overflow

TEST_F(KvsImplTest, serializeValueCrcOverflow)
{
    setUpDefault();
    String value = "test";
    KvsImpl::KvsValue kv;
    kv.type = key_value_storage::KVS_DATA_TYPE_VECTOR;
    kv.value.assign(value.begin(), value.end());
    kvs->SetValueToRamtable(value, kv.value, kv.type);

    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)))
        .WillOnce(Return(
            ara::core::Result<uint64_t>::FromValue(static_cast<uint64_t>(std::numeric_limits<uint32_t>::max()) + 1U)));
    EXPECT_CALL(*mpipe, write(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint32_t>::FromValue(0U)));
    auto result = kvs->serialize();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtArithmeticOverflow, result.Error());
}

/// @brief test serialize, writing metadata fails

TEST_F(KvsImplTest, serializeWriteDataFails)
{
    setUpDefault();

    String value = "test";
    KvsImpl::KvsValue kv;
    kv.type = key_value_storage::KVS_DATA_TYPE_VECTOR;
    kv.value.assign(value.begin(), value.end());
    kvs->SetValueToRamtable(value, kv.value, kv.type);
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mpipe, write(_, _, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));
    auto result = kvs->serialize();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test serialize, key write fails
TEST_F(KvsImplTest, serializeKeyWriteFail)
{
    setUpDefault();

    // Set a key with a length of 4096B, which will guarantee a 2nd block write during the key write
    String key = String(4096U, 'a');
    ara::core::Vector<uint8_t> value = ara::core::Vector<uint8_t> { 1U };
    uint16_t type = key_value_storage::KVS_DATA_TYPE_VECTOR;
    kvs->SetValueToRamtable(key, value, type);

    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mpipe, write(_, _, _, _)).WillOnce(Return(Result<uint32_t>::FromError(PerErrc::kExtInternal)));
    auto result = kvs->serialize();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test serialize, key crc write fails
TEST_F(KvsImplTest, serializeKeyCrcWriteFail)
{
    setUpDefault();

    // 144B have been written prior to reaching the key crc value, so we need to set a key with a length of 4096-144=3952B,
    // which will guarantee a 2nd block write during the key crc write
    String key = String(3952U, 'a');
    ara::core::Vector<uint8_t> value = ara::core::Vector<uint8_t> { 1U };
    uint16_t type = key_value_storage::KVS_DATA_TYPE_VECTOR;
    kvs->SetValueToRamtable(key, value, type);

    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mpipe, write(_, _, _, _)).WillOnce(Return(Result<uint32_t>::FromError(PerErrc::kExtInternal)));
    auto result = kvs->serialize();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test serialize, value write fails
TEST_F(KvsImplTest, serializeValueWriteFail)
{

    metaDataToFill.magic = key_value_storage::KVP_SYNC;
    metaDataToFill.keyLength = 1U;
    metaDataToFill.valueLength = 4096U;  // 4096B value length will guarantee a 2nd block write during the value write
    metaDataToFill.type = 1U;

    setUpDefault();

    String key = String("a");
    // Set a value with a length of 4096B, which will guarantee a 2nd block write during the value write
    ara::core::Vector<uint8_t> value = ara::core::Vector<uint8_t>(4096U, 1U);
    uint16_t type = key_value_storage::KVS_DATA_TYPE_VECTOR;
    kvs->SetValueToRamtable(key, value, type);

    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mpipe, write(_, _, _, _)).WillOnce(Return(Result<uint32_t>::FromError(PerErrc::kExtInternal)));
    auto result = kvs->serialize();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test serialize, value crc write fails
TEST_F(KvsImplTest, serializeValueCrcWriteFail)
{
    setUpDefault();

    // 149B have been written prior to reaching the value's crc value, so we need to set a key with a length of 4096-149=3947,
    // which will guarantee a 2nd block write during the value's crc write
    String key = String(3947U, 'a');
    ara::core::Vector<uint8_t> value = ara::core::Vector<uint8_t> { 1U };
    uint16_t type = key_value_storage::KVS_DATA_TYPE_VECTOR;
    kvs->SetValueToRamtable(key, value, type);

    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mpipe, write(_, _, _, _)).WillOnce(Return(Result<uint32_t>::FromError(PerErrc::kExtInternal)));
    auto result = kvs->serialize();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test serialize, KVS_END write fails
TEST_F(KvsImplTest, serializeEndWriteFail)
{
    setUpDefault();

    // 165B have been written prior to reaching the KVS_END write, so we need to set a key with a length of 4096-165=3931,
    // which will guarantee a 2nd block write during the KVS_END write
    String key = String(3931U, 'a');
    ara::core::Vector<uint8_t> value = ara::core::Vector<uint8_t> { 1U };
    uint16_t type = key_value_storage::KVS_DATA_TYPE_VECTOR;
    kvs->SetValueToRamtable(key, value, type);

    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mpipe, write(_, _, _, _)).WillOnce(Return(Result<uint32_t>::FromError(PerErrc::kExtInternal)));
    auto result = kvs->serialize();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test serialize, calculation of any crc fails

TEST_F(KvsImplTest, serializeAnyCrcFails)
{
    for (int i = 0; i < 13; ++i)
    {
        EXPECT_EQ(0, serializeCrcFails(i));
        Mock::VerifyAndClearExpectations(mockCrcFactoryPtr);
        Mock::VerifyAndClearExpectations(mockCrcPtr);
    }
}

/// @brief test deserialize, no CRC calculator available

TEST_F(KvsImplTest, deserializeNullptrForCalculatorFails)
{
    EXPECT_CALL(*mockCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(nullptr)));
    auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
    kvs = make_unique<KvsImpl>(config::KeyValueStorage(utils::mocked), sizeObserver);
    auto result = kvs->deserialize();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test deserialize, head read fails

TEST_F(KvsImplTest, deserializeReadFileHeaderFails)
{
    setUpDefault();
    // arrange
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
    EXPECT_CALL(*mpipe, read(_, 0, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());

    // act
    auto result = kvs->deserialize();
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief test deserialize, key read fails
TEST_F(KvsImplTest, deserializeKeyReadFail)
{

    metaDataToFill.magic = key_value_storage::KVP_SYNC;
    metaDataToFill.keyLength = 4096U;  // 4096B key length will guarantee a 2nd block read during the key read
    metaDataToFill.valueLength = 1U;
    metaDataToFill.type = 1U;

    setUpDefault();

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mpipe, read(_, _, _))
        .WillOnce(Invoke(fileHeaderKvsMetaDataReadTwoBlocks))
        .WillOnce(Return(Result<uint32_t>::FromError(PerErrc::kExtInternal)));
    auto result = kvs->deserialize();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test deserialize, key crc read fails
TEST_F(KvsImplTest, deserializeKeyCrcReadFail)
{

    metaDataToFill.magic = key_value_storage::KVP_SYNC;
    // 144B have been read prior to reaching the key crc value, so 4096-144=3952 ensures that when the key crc value is read, the next block is read
    metaDataToFill.keyLength = 3952U;
    metaDataToFill.valueLength = 1U;
    metaDataToFill.type = 1U;

    setUpDefault();

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mpipe, read(_, _, _))
        .WillOnce(Invoke(fileHeaderKvsMetaDataReadTwoBlocks))
        .WillOnce(Return(Result<uint32_t>::FromError(PerErrc::kExtInternal)));
    auto result = kvs->deserialize();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test deserialize, value read fails
TEST_F(KvsImplTest, deserializeValueReadFail)
{

    metaDataToFill.magic = key_value_storage::KVP_SYNC;
    metaDataToFill.keyLength = 1U;
    metaDataToFill.valueLength = 4096U;  // 4096B value length will guarantee a 2nd block read during the value read
    metaDataToFill.type = 1U;

    setUpDefault();

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mpipe, read(_, _, _))
        .WillOnce(Invoke(fileHeaderKvsMetaDataReadTwoBlocks))
        .WillOnce(Return(Result<uint32_t>::FromError(PerErrc::kExtInternal)));
    auto result = kvs->deserialize();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test deserialize, value crc read fails
TEST_F(KvsImplTest, deserializeValueCrcReadFail)
{

    metaDataToFill.magic = key_value_storage::KVP_SYNC;
    // 144B have been read prior to reaching the value's crc value, so 4096-149=3947 ensures that when the value's crc value is read, the next block is read
    metaDataToFill.keyLength = 1U;
    metaDataToFill.valueLength = 3947U;
    metaDataToFill.type = 1U;

    setUpDefault();

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mpipe, read(_, _, _))
        .WillOnce(Invoke(fileHeaderKvsMetaDataReadTwoBlocks))
        .WillOnce(Return(Result<uint32_t>::FromError(PerErrc::kExtInternal)));
    auto result = kvs->deserialize();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test deserialize test all CRC read fails possible to read one key and data

TEST_F(KvsImplTest, deserializeAnyCrcReadFails)
{
    for (int i = 0; i < 13; ++i)
    {
        EXPECT_EQ(0, deserializeCrcReadFails(i));
        Mock::VerifyAndClearExpectations(mockCrcFactoryPtr);
        Mock::VerifyAndClearExpectations(mockCrcPtr);
    }
}

/// @brief test deserialize test all bad CRC possible to read one key and data

TEST_F(KvsImplTest, deserializeAnyBadCrcFails)
{
    for (int i = 0; i < 13; ++i)
    {
        EXPECT_EQ(0, deserializeBadCrc(i));
        Mock::VerifyAndClearExpectations(mockCrcFactoryPtr);
        Mock::VerifyAndClearExpectations(mockCrcPtr);
    }
}

/// @brief test deserialize, end magic but valueLength not ok

TEST_F(KvsImplTest, deserializeReadEndMagicWrongValueLengthFails)
{
    metaDataToFill.magic = key_value_storage::KVS_END;
    metaDataToFill.keyLength = 0U;
    metaDataToFill.type = 0U;
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    auto result = deserializeReadMagic();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kValidationFailed, result.Error());
}

/// @brief test deserialize, end magic but keyLength not ok

TEST_F(KvsImplTest, deserializeReadEndMagicEndWrongkeyLengthFails)
{
    metaDataToFill.magic = key_value_storage::KVS_END;
    metaDataToFill.valueLength = 0U;
    metaDataToFill.type = 0U;
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    auto result = deserializeReadMagic();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kValidationFailed, result.Error());
}

/// @brief test deserialize, end magic but type not ok

TEST_F(KvsImplTest, deserializeReadEndMagicEndWrongTypeFails)
{
    metaDataToFill.magic = key_value_storage::KVS_END;
    metaDataToFill.valueLength = 0U;
    metaDataToFill.keyLength = 0U;
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    auto result = deserializeReadMagic();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kValidationFailed, result.Error());
}

/// @brief test deserialize, end magic and all other values ok

TEST_F(KvsImplTest, deserializeReadEndMagicSuccess)
{
    metaDataToFill.magic = key_value_storage::KVS_END;
    metaDataToFill.valueLength = 0U;
    metaDataToFill.keyLength = 0U;
    metaDataToFill.type = 0U;
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).Times(0);
    auto result = deserializeReadMagic(true, false);
    EXPECT_TRUE(result);
}

TEST_F(KvsImplTest, deserializeSuccessDoCallback)
{
    metaDataToFill.magic = key_value_storage::KVS_END;
    metaDataToFill.valueLength = 0U;
    metaDataToFill.keyLength = 0U;
    metaDataToFill.type = 0U;
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    auto result = deserializeReadMagic(true, true);
    EXPECT_TRUE(result);
}

TEST_F(KvsImplTest, deserializeSuccessDoCallbackwithclearRecoveredFlagfailed)
{
    metaDataToFill.magic = key_value_storage::KVS_END;
    metaDataToFill.valueLength = 0U;
    metaDataToFill.keyLength = 0U;
    metaDataToFill.type = 0U;
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    auto result = deserializeReadMagic(true, true, true);
    EXPECT_TRUE(result);
}

/// @brief test deserialize, normal magic but valueLength is bad

TEST_F(KvsImplTest, deserializeReadNormalMagicValueLengthFailed)
{
    metaDataToFill.valueLength = 0U;
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    auto result = deserializeReadMagic();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kValidationFailed, result.Error());
}

/// @brief test deserialize, normal magic but keyLength is bad

TEST_F(KvsImplTest, deserializeReadNormalMagicKeyLengthFailed)
{
    metaDataToFill.keyLength = 0U;
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    auto result = deserializeReadMagic();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kValidationFailed, result.Error());
}

/// @brief test deserialize, normal magic but type is bad

TEST_F(KvsImplTest, deserializeReadNormalMagicTypeFailed)
{
    metaDataToFill.type = 0U;
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
    EXPECT_CALL(*mockPersistencyCallbackPtr, CallRecoveryReportCallback(_, _, _, _)).WillOnce(Return());
    auto result = deserializeReadMagic();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kValidationFailed, result.Error());
}

/// @brief test writeData, simple write

TEST_F(KvsImplTest, simpleWrite)
{
    const uint32_t blockSize = 64;
    const uint32_t dataSize = 32;

    uint8_t data[dataSize] = "aaaabaaacaaadaaaeaaafaaagaaahaa";
    uint8_t block[blockSize];

    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };

    setUpDefault();
    auto result = kvs->writeData(buffer, data, dataSize);

    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), dataSize);
    EXPECT_EQ(buffer.index, 0U);
    EXPECT_EQ(buffer.cursor, dataSize % blockSize);
    EXPECT_STREQ((const char*)buffer.memory, (const char*)data);
}

/// @brief test writeData, write error

TEST_F(KvsImplTest, writeDataPipeError)
{
    const int32_t blockSize = 64;
    const int32_t dataSize = 96;

    setUpDefault();
    // 96 byte test string
    uint32_t testIndex = 0;

    uint8_t block[blockSize];

    uint8_t data[dataSize + 1] = "aaaabaaacaaadaaaeaaafaaagaaahaaaiaaajaaakaaalaaamaaanaaaoaaapaaa";

    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };

    EXPECT_CALL(*mpipe, write(block, testIndex, blockSize, _))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));

    auto result = kvs->writeData(buffer, data, dataSize);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief test writeData, exact write

TEST_F(KvsImplTest, exactWrite)
{
    const uint32_t blockSize = 64;
    const uint32_t dataSize = 64;

    setUpDefault();
    uint8_t data[dataSize] = "aaaabaaacaaadaaaeaaafaaagaaahaaaiaaajaaakaaalaaamaaanaaaoaaapaa";
    uint8_t block[blockSize];

    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };

    auto result = kvs->writeData(buffer, data, blockSize);

    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), dataSize);
    EXPECT_EQ(buffer.index, 0U);
    EXPECT_EQ(buffer.cursor, dataSize);
    EXPECT_STREQ((const char*)buffer.memory, (const char*)data);
}

/// @brief test writeData, spill over write

TEST_F(KvsImplTest, spillOverWrite)
{
    const uint32_t blockSize = 64;
    const uint32_t dataSize = 96;

    setUpDefault();
    // 64 byte test string
    uint8_t test[blockSize + 1] = "qaaaraaasaaataaauaaavaaawaaaxaaayaaazaabbaabcaabdaabeaabfaabgaab";
    uint32_t testIndex = 0;

    uint8_t data[dataSize + 1] = "aaaabaaacaaadaaaeaaafaaagaaahaaaiaaajaaakaaalaaamaaanaaaoaaapaaaqaaaraaasaaataaauaaav"
                                 "aaawaaaxaaa";

    uint8_t block[blockSize];

    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };

    EXPECT_CALL(*mpipe, write(block, testIndex, blockSize, _)).WillOnce(Return(ara::core::Result<uint32_t>::FromValue()));

    auto result = kvs->writeData(buffer, data, dataSize);

    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), dataSize);
    // blockIndex is incremented after the pipe-> call
    EXPECT_EQ(buffer.index, ++testIndex);
    EXPECT_EQ(buffer.cursor, dataSize % blockSize);
    EXPECT_EQ(0, std::memcmp(test, block, dataSize % blockSize));
}

/// @brief test readData, simple read test

TEST_F(KvsImplTest, simpleRead)
{
    const uint32_t blockSize = 64;
    const uint32_t dataSize = 32;

    setUpDefault();
    uint8_t block[blockSize] = "aaaabaaacaaadaaaeaaafaaagaaahaa";
    uint8_t data[dataSize];

    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };

    auto result = kvs->readData(buffer, data, dataSize);

    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), dataSize);

    EXPECT_EQ(buffer.index, 0U);
    EXPECT_EQ(buffer.cursor, dataSize % blockSize);
    EXPECT_STREQ((const char*)buffer.memory, (const char*)data);
}

/// @brief test readData, nullptr for buffer memory

TEST_F(KvsImplTest, readDataNoBufferMemory)
{
    const uint32_t dataSize = 32;

    setUpDefault();
    uint8_t data[dataSize];

    KvsImpl::Buffer buffer = { nullptr, 0, 0, 0 };

    auto result = kvs->readData(buffer, data, dataSize);

    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test readData, nullptr for buffer memory

TEST_F(KvsImplTest, readDataNoDataMemory)
{
    const uint32_t blockSize = 64;
    const uint32_t dataSize = 32;

    setUpDefault();

    uint8_t block[blockSize] = "aaaabaaacaaadaaaeaaafaaagaaahaa";
    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };

    auto result = kvs->readData(buffer, nullptr, dataSize);

    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test writeData, nullptr for buffer memory

TEST_F(KvsImplTest, writeDataNoBufferMemory)
{
    const uint32_t dataSize = 32;

    setUpDefault();
    uint8_t data[dataSize];

    KvsImpl::Buffer buffer = { nullptr, 0, 0, 0 };

    auto result = kvs->writeData(buffer, data, dataSize);

    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test writeData, nullptr for buffer memory

TEST_F(KvsImplTest, writeDataNoDataMemory)
{
    const uint32_t blockSize = 64;
    const uint32_t dataSize = 32;

    setUpDefault();

    uint8_t block[blockSize] = "aaaabaaacaaadaaaeaaafaaagaaahaa";
    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };

    auto result = kvs->writeData(buffer, nullptr, dataSize);

    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test readData, read error

TEST_F(KvsImplTest, readDataPipeError)
{
    const uint32_t blockSize = 64;
    const uint32_t dataSize = 96;

    setUpDefault();
    // 96 byte test string
    uint32_t testIndex = 1;

    uint8_t block[blockSize + 1] = "aaaabaaacaaadaaaeaaafaaagaaahaaaiaaajaaakaaalaaamaaanaaaoaaapaaa";

    uint8_t data[dataSize];

    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };

    EXPECT_CALL(*mpipe, read(block, testIndex, _))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));

    auto result = kvs->readData(buffer, data, dataSize);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief test readData, exact read

TEST_F(KvsImplTest, exactRead)
{
    const uint32_t blockSize = 64;
    const uint32_t dataSize = 64;

    setUpDefault();
    uint8_t block[blockSize] = "aaaabaaacaaadaaaeaaafaaagaaahaaaiaaajaaakaaalaaamaaanaaaoaaapaa";
    uint8_t data[dataSize];

    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };

    auto result = kvs->readData(buffer, data, dataSize);

    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), dataSize);

    EXPECT_EQ(buffer.index, 0U);
    EXPECT_EQ(buffer.cursor, dataSize);
    EXPECT_STREQ((const char*)buffer.memory, (const char*)data);
}

/// @brief test readData, spill over read

TEST_F(KvsImplTest, spillOverRead)
{
    const uint32_t blockSize = 64;
    const uint32_t dataSize = 96;

    setUpDefault();
    // 96 byte test string
    char test[] = "aaaabaaacaaadaaaeaaafaaagaaahaaaiaaajaaakaaalaaamaaanaaaoaaapaaaqaaaraaasaaataaauaaavaaawaaaxaaa";
    uint32_t testIndex = 1;

    uint8_t block[blockSize + 1] = "aaaabaaacaaadaaaeaaafaaagaaahaaaiaaajaaakaaalaaamaaanaaaoaaapaaa";
    uint8_t next[blockSize + 1] = "qaaaraaasaaataaauaaavaaawaaaxaaayaaazaabbaabcaabdaabeaabfaabgaab";

    uint8_t data[dataSize];

    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };

    EXPECT_CALL(*mpipe, read(block, testIndex, _))
        .WillOnce(DoAll(Assign(&buffer.memory, next), Return(ara::core::Result<uint32_t>::FromValue())));

    auto result = kvs->readData(buffer, data, dataSize);

    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), dataSize);

    EXPECT_EQ(buffer.index, testIndex);
    EXPECT_EQ(buffer.cursor, dataSize % blockSize);
    EXPECT_EQ(0, std::memcmp(test, data, dataSize));
}

/// @brief test readData, double spill over read

TEST_F(KvsImplTest, offsetDoubleSpillOverRead)
{
    const int32_t blockSize = 64;
    const uint32_t dataSize = 96;
    const int32_t offset = 42;

    setUpDefault();
    // 96 byte test string
    char test[] = "aalaaamaaanaaaoaaapaaaqaaaraaasaaataaauaaavaaawaaaxaaayaaazaabbaabcaabdaabeaabfaabgaabhaabiaabja";
    uint32_t testIndex = 1;

    uint8_t block[blockSize + 1] = "aaaabaaacaaadaaaeaaafaaagaaahaaaiaaajaaakaaalaaamaaanaaaoaaapaaa";
    uint8_t next[blockSize + 1] = "qaaaraaasaaataaauaaavaaawaaaxaaayaaazaabbaabcaabdaabeaabfaabgaab";
    uint8_t next2[blockSize + 1] = "haabiaabjaabkaablaabmaabnaaboaabpaabqaabraabsaabtaabuaabvaabwaab";

    uint8_t data[dataSize];

    KvsImpl::Buffer buffer = { block, blockSize, offset, 0 };

    EXPECT_CALL(*mpipe, read(block, testIndex++, _))
        .WillOnce(DoAll(Assign(&buffer.memory, next), Return(ara::core::Result<uint32_t>::FromValue())));

    EXPECT_CALL(*mpipe, read(next, testIndex, _))
        .WillOnce(DoAll(Assign(&buffer.memory, next2), Return(ara::core::Result<uint32_t>::FromValue())));

    auto result = kvs->readData(buffer, data, dataSize);

    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), dataSize);

    EXPECT_EQ(buffer.index, testIndex);
    EXPECT_EQ(buffer.cursor, (offset + dataSize) % blockSize);
    EXPECT_EQ(0, std::memcmp(test, data, dataSize));
}

/// @brief test readFileHeader, read fails

TEST_F(KvsImplTest, readFileHeaderReadFails)
{
    // arrange
    const uint32_t blockSize = 256;
    uint8_t block[blockSize];

    setUpDefault();
    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };
    KvsImpl::FileHeader fh;

    EXPECT_CALL(*mpipe, read(block, 0, _)).WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));

    // act
    auto result = kvs->readFileHeader(buffer, fh);

    EXPECT_FALSE(result);
}

/// @brief test readFileHeader, read too short

TEST_F(KvsImplTest, readFileHeaderReadTooShortSuccess)
{
    // arrange
    const uint32_t blockSize = 256;
    uint8_t block[blockSize];

    setUpDefault();
    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };
    KvsImpl::FileHeader fh;

    EXPECT_CALL(*mpipe, read(block, 0, _)).WillOnce(Return(ara::core::Result<uint32_t>::FromValue(0U)));

    // act
    auto result = kvs->readFileHeader(buffer, fh);

    EXPECT_TRUE(result);
}

/// @brief test readFileHeader, read bad data

TEST_F(KvsImplTest, readFileHeaderReadCompareFails)
{
    // arrange
    const uint32_t blockSize = 256;
    uint8_t block[blockSize] = { 0 };

    setUpDefault();
    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };
    KvsImpl::FileHeader fh;

    // return blockSize
    EXPECT_CALL(*mpipe, read(block, 0, _)).WillOnce(Return(ara::core::Result<uint32_t>::FromValue(blockSize)));

    // act
    auto result = kvs->readFileHeader(buffer, fh);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kValidationFailed);
}

/// @brief test readFileHeader, read good data

TEST_F(KvsImplTest, readFileHeaderReadCopyContent)
{
    // arrange
    const uint32_t blockSize = 256;
    uint8_t block[blockSize] = { 0 };

    setUpDefault();
    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };
    KvsImpl::FileHeader fh;
    std::memcpy(buffer.memory, &kvs->fileHeader, KvsImpl::headerSize);

    // return blockSize
    EXPECT_CALL(*mpipe, read(block, 0, _)).WillOnce(Return(ara::core::Result<uint32_t>::FromValue(blockSize)));

    // act
    auto result = kvs->readFileHeader(buffer, fh);

    EXPECT_TRUE(result);
}

/// @brief test writeFileHeader, read fails

TEST_F(KvsImplTest, writeFileHeaderReadFails)
{
    // arrange
    const int32_t blockSize = 256;
    uint8_t block[blockSize];

    setUpDefault();
    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };
    KvsImpl::FileHeader fh;

    EXPECT_CALL(*mpipe, read(block, 0, _)).WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));

    // act
    auto result = kvs->writeFileHeader(buffer, fh);

    EXPECT_FALSE(result);
}

/// @brief test writeFileHeader, block count overflow

TEST_F(KvsImplTest, writeFileHeaderBlockCountOverflowFails)
{
    // arrange
    const int32_t blockSize = 256;
    uint8_t block[blockSize];

    setUpDefault();
    KvsImpl::Buffer buffer = { block, blockSize, 0, std::numeric_limits<uint32_t>::max() };
    KvsImpl::FileHeader fh;

    EXPECT_CALL(*mpipe, read(block, 0, _)).WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));

    // act
    auto result = kvs->writeFileHeader(buffer, fh);

    EXPECT_FALSE(result);
}

/// @brief test writeFileHeader, write fails

TEST_F(KvsImplTest, writeFileHeaderWriteFails)
{
    // arrange
    const int32_t blockSize = 256;
    uint8_t block[blockSize];

    setUpDefault();
    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };
    KvsImpl::FileHeader fh;

    EXPECT_CALL(*mpipe, read(block, 0, _)).WillOnce(Return(ara::core::Result<uint32_t>::FromValue()));

    EXPECT_CALL(*mpipe, write(block, 0, blockSize, _))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));

    // act
    auto result = kvs->writeFileHeader(buffer, fh);

    EXPECT_FALSE(result);
}

/// @brief test reading data and writing back the same data

TEST_F(KvsImplTest, writeFileHeaderCopyContent)
{
    // arrange
    uint8_t testId[16 + 1] = "aaaabaaacaaadaaa";
    uint8_t testVersion[16 + 1] = "eaaafaaagaaahaaa";

    setUpDefault();
    const int32_t blockSize = 256;
    uint8_t block[blockSize];

    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };
    KvsImpl::FileHeader fh;

    std::memcpy(fh.id, testId, sizeof(KvsImpl::fileHeader.id));
    std::memcpy(fh.version, testVersion, sizeof(KvsImpl::fileHeader.version));
    fh.blockCount = 0;

    EXPECT_CALL(*mpipe, read(block, 0, _)).WillOnce(Return(ara::core::Result<uint32_t>::FromValue()));

    EXPECT_CALL(*mpipe, write(block, 0, blockSize, _)).Times(1).WillOnce(Return(ara::core::Result<uint32_t>::FromValue()));

    // act
    auto result = kvs->writeFileHeader(buffer, fh);

    ASSERT_TRUE(result);
    EXPECT_EQ(0, std::memcmp(buffer.memory, testId, 16));
    EXPECT_EQ(0, std::memcmp(&buffer.memory[16], testVersion, 16));
}

/// @brief RemoveKeyValueStorage ioctl fails
TEST_F(KvsImplTest, RemoveKeyValueStorage_ioctl_fails)
{
    // arrange
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    setUpDefault();
    static_cast<void>(PrepareKvsMap());
    EXPECT_FALSE(kvs->m_kvsRamDb.empty());

    EXPECT_CALL(*mpipe, ioctl(pipeline::PipeIoctl::CLOSE, _))
        .WillOnce(Return(ara::core::Result<void>::FromError(PerErrc::kExtInternal)));

    // act
    auto result = kvs->RemoveKeyValueStorage();
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief ClearKvsRamDb success
TEST_F(KvsImplTest, ClearKvsRamDb_success)
{
    // arrange
    EXPECT_CALL(*mockPersistencyPtr, isInitialized()).WillOnce(::testing::Return(true));
    setUpDefault();
    static_cast<void>(PrepareKvsMap());

    // act
    kvs->ClearKvsRamDb();
    EXPECT_TRUE(kvs->m_kvsRamDb.empty());
}

/// @brief RemoveKeyValueStorage success
TEST_F(KvsImplTest, RemoveKeyValueStorage_success)
{
    // arrange
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    setUpDefault();
    static_cast<void>(PrepareKvsMap());
    EXPECT_FALSE(kvs->m_kvsRamDb.empty());

    EXPECT_CALL(*mpipe, ioctl(pipeline::PipeIoctl::CLOSE, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // act
    auto result = kvs->RemoveKeyValueStorage();
    EXPECT_TRUE(result);
    EXPECT_TRUE(kvs->m_kvsRamDb.empty());
}

/// @brief dummy test for "RecoverKeyValueStorage"
TEST_F(KvsImplTest, RecoverKeyValueStorageSuccess)
{
    metaDataToFill.magic = key_value_storage::KVS_END;
    metaDataToFill.valueLength = 0U;
    metaDataToFill.keyLength = 0U;
    metaDataToFill.type = 0U;
    // deserializeRecoverMagic();
    setUpDefault();
    SetKvsValue();
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mpipe, recover(_, _)).WillOnce(Invoke(fileHeaderKvsMetaDataRecover));
    auto result = kvs->RecoverKeyValueStorage();
    EXPECT_TRUE(result);
}

/// @brief dummy test for "RestoreKeyValueStorage"
TEST_F(KvsImplTest, RestoreKeyValueStorageSuccess)
{
    metaDataToFill.magic = key_value_storage::KVS_END;
    metaDataToFill.valueLength = 0U;
    metaDataToFill.keyLength = 0U;
    metaDataToFill.type = 0U;
    // deserializeRecoverMagic();
    setUpDefault();
    SetKvsValue();
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mpipe, recover(_, _)).WillOnce(Invoke(fileHeaderKvsMetaDataRecover));
    auto result = kvs->RestoreKeyValueStorage();
    EXPECT_TRUE(result);
}

/// @brief test for "GetCurrentKeyValueStorageSize"
TEST_F(KvsImplTest, GetCurrentKeyValueStorageSize)
{
    setUpDefault();
    ara::core::InstanceSpecifier kvs_specifyer("key");
    EXPECT_CALL(*mockSizeObserverPtr, getStorageSize()).WillOnce(Return(4711U));
    auto result = kvs->GetCurrentKeyValueStorageSize();

    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), 4711U);
}

TEST_F(KvsImplTest, ResetKeySuccess)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, writable()).WillOnce(Return(true));
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();
    StringView testkey = "key1";
    StringView testvalue = "value";

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, dataElement(testkey))
        .WillRepeatedly(Return(config::DataElement(utils::mocked)));
    SetMockExpectations(*mockConfigDataElementPtr,
                        ExpectationFieldsConfigDataElement { .key = StringView(testkey),
                                                             .valueType = StringView("string"),
                                                             .initValue = Optional<InitValueViewT>(testvalue) });

    EXPECT_TRUE(kvs->m_kvsRamDb.find(testkey.data()) == kvs->m_kvsRamDb.end());
    EXPECT_CALL(*mockSerializerPtr, convertDataStringToByteArray(_, _)).Times(1).WillOnce(Invoke(convertData));

    // act
    auto result = kvs->ResetKey(testkey);

    ASSERT_TRUE(result);
    EXPECT_TRUE(kvs->m_kvsRamDb.find(testkey.data()) != kvs->m_kvsRamDb.end());

    uint16_t type = 0U;
    // act
    auto value_result = kvs->FetchValueFromRamtable(testkey, type);

    ASSERT_TRUE(value_result);
    EXPECT_EQ(type, key_value_storage::KVS_DATA_TYPE_STRING);

    auto v = value_result.Value();
    // this holds only true because the key and value of the pair are identical
    EXPECT_TRUE(0 == std::memcmp(v.data(), testvalue.data(), testvalue.length()));

    kvs->m_kvsRamDb.clear();
}

TEST_F(KvsImplTest, ResetKeySuccessArrayData)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, writable()).WillOnce(Return(true));
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();
    StringView testkey = "key1";
    StringView testValue = "123";
    auto testValueSpan = Span<const StringView>(&testValue, 1);

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, dataElement(testkey))
        .WillRepeatedly(Return(config::DataElement(utils::mocked)));
    SetMockExpectations(*mockConfigDataElementPtr,
                        ExpectationFieldsConfigDataElement { .key = StringView(testkey),
                                                             .valueType = StringView("uint8_t"),
                                                             .initValue = Optional<InitValueViewT>(testValueSpan) });

    // act
    auto result = kvs->ResetKey(testkey);
    ASSERT_TRUE(result);
    EXPECT_NE(kvs->m_kvsRamDb.find(testkey.data()), kvs->m_kvsRamDb.end());
}

TEST_F(KvsImplTest, ResetKeyIncorrectTypeConversionFails)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, writable()).WillOnce(Return(true));
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();
    StringView testkey = "key1";
    StringView testvalue = "value";

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, dataElement(testkey))
        .WillRepeatedly(Return(config::DataElement(utils::mocked)));
    SetMockExpectations(*mockConfigDataElementPtr,
                        ExpectationFieldsConfigDataElement { .key = StringView(testkey),
                                                             .valueType = StringView("incorrect-type"),
                                                             .initValue = Optional<InitValueViewT>(testvalue) });

    // act
    auto result = kvs->ResetKey(testkey);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
    EXPECT_EQ(kvs->m_kvsRamDb.find(testkey.data()), kvs->m_kvsRamDb.end());
    kvs->m_kvsRamDb.clear();
}

/// @brief test ResetKey, no initial content

TEST_F(KvsImplTest, ResetKeyStorageNotWritable)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, writable()).WillOnce(Return(false));
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();
    StringView testkey = "key1";

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, dataElement(testkey))
        .WillRepeatedly(Return(config::DataElement(utils::mocked)));
    SetMockExpectations(
        *mockConfigDataElementPtr,
        ExpectationFieldsConfigDataElement { .key = StringView(testkey), .initValue = Optional<InitValueViewT>() });

    EXPECT_TRUE(kvs->m_kvsRamDb.find(testkey.data()) == kvs->m_kvsRamDb.end());

    // act
    auto result = kvs->ResetKey(testkey);

    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kIllegalWriteAccess, result.Error());
    kvs->m_kvsRamDb.clear();
}

TEST_F(KvsImplTest, ResetKeyNoInitialContent)
{
    EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized());
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, writable()).WillOnce(Return(true));
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();
    StringView testkey = "key1";

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, dataElement(testkey))
        .WillRepeatedly(Return(config::DataElement(utils::mocked)));
    SetMockExpectations(
        *mockConfigDataElementPtr,
        ExpectationFieldsConfigDataElement { .key = StringView(testkey), .initValue = Optional<InitValueViewT>() });

    EXPECT_TRUE(kvs->m_kvsRamDb.find(testkey.data()) == kvs->m_kvsRamDb.end());

    // act
    auto result = kvs->ResetKey(testkey);

    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kInitValueNotAvailable, result.Error());
    kvs->m_kvsRamDb.clear();
}

/// @brief test RecoverKey, not implemented

TEST_F(KvsImplTest, RecoverKeyNotImplemented)
{
    StringView testkey = "failkey";

    // act
    auto result = kvs->RecoverKey(testkey);

    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtNotImplemented, result.Error());
}

////////

/// @brief test recoverFileHeader, read fails

TEST_F(KvsImplTest, recoverFileHeaderReadFails)
{
    // arrange
    const uint32_t blockSize = 256;
    uint8_t block[blockSize];

    setUpDefault();
    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };
    KvsImpl::FileHeader fh;

    EXPECT_CALL(*mpipe, recover(block, 0)).WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));

    // act
    auto result = kvs->recoverFileHeader(buffer, fh);

    EXPECT_FALSE(result);
}

/// @brief test recoverFileHeader, read too short

TEST_F(KvsImplTest, recoverFileHeaderReadTooShortSuccess)
{
    // arrange
    const uint32_t blockSize = 256;
    uint8_t block[blockSize];

    setUpDefault();
    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };
    KvsImpl::FileHeader fh;

    EXPECT_CALL(*mpipe, recover(block, 0)).Times(1).WillOnce(Return(ara::core::Result<uint32_t>::FromValue(0U)));

    // act
    auto result = kvs->recoverFileHeader(buffer, fh);

    EXPECT_TRUE(result);
}

/// @brief test recoverFileHeader, read bad data

TEST_F(KvsImplTest, recoverFileHeaderReadCompareFails)
{
    // arrange
    const uint32_t blockSize = 256;
    uint8_t block[blockSize] = { 0 };

    setUpDefault();
    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };
    KvsImpl::FileHeader fh;

    // return blockSize
    EXPECT_CALL(*mpipe, recover(block, 0)).Times(1).WillOnce(Return(ara::core::Result<uint32_t>::FromValue(blockSize)));

    // act
    auto result = kvs->recoverFileHeader(buffer, fh);

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kValidationFailed);
}

/// @brief test recoverFileHeader, read good data

TEST_F(KvsImplTest, recoverFileHeaderReadCopyContent)
{
    // arrange
    const uint32_t blockSize = 256;
    uint8_t block[blockSize] = { 0 };

    setUpDefault();
    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };
    KvsImpl::FileHeader fh;
    std::memcpy(buffer.memory, &kvs->fileHeader, KvsImpl::headerSize);

    // return blockSize
    EXPECT_CALL(*mpipe, recover(block, 0)).Times(1).WillOnce(Return(ara::core::Result<uint32_t>::FromValue(blockSize)));

    // act
    auto result = kvs->recoverFileHeader(buffer, fh);

    EXPECT_TRUE(result);
}

/////////

/// @brief test recoverData, simple Recover test

TEST_F(KvsImplTest, simpleRecover)
{
    const uint32_t blockSize = 64;
    const uint32_t dataSize = 32;

    setUpDefault();
    uint8_t block[blockSize] = "aaaabaaacaaadaaaeaaafaaagaaahaa";
    uint8_t data[dataSize];

    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };

    auto result = kvs->recoverData(buffer, data, dataSize);

    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), dataSize);

    EXPECT_EQ(buffer.index, 0U);
    EXPECT_EQ(buffer.cursor, dataSize % blockSize);
    EXPECT_STREQ((const char*)buffer.memory, (const char*)data);
}

/// @brief test recoverData, nullptr for buffer memory

TEST_F(KvsImplTest, recoverDataNoBufferMemory)
{
    const uint32_t dataSize = 32;

    setUpDefault();
    uint8_t data[dataSize];

    KvsImpl::Buffer buffer = { nullptr, 0, 0, 0 };

    auto result = kvs->recoverData(buffer, data, dataSize);

    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test recoverData, nullptr for buffer memory

TEST_F(KvsImplTest, recoverDataNoDataMemory)
{
    const uint32_t blockSize = 64;
    const uint32_t dataSize = 32;

    setUpDefault();

    uint8_t block[blockSize] = "aaaabaaacaaadaaaeaaafaaagaaahaa";
    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };

    auto result = kvs->recoverData(buffer, nullptr, dataSize);

    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test recoverData, Recover error

TEST_F(KvsImplTest, recoverDataPipeError)
{
    const uint32_t blockSize = 64;
    const uint32_t dataSize = 96;

    setUpDefault();
    // 96 byte test string
    uint32_t testIndex = 1;

    uint8_t block[blockSize + 1] = "aaaabaaacaaadaaaeaaafaaagaaahaaaiaaajaaakaaalaaamaaanaaaoaaapaaa";

    uint8_t data[dataSize];

    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };

    EXPECT_CALL(*mpipe, recover(block, testIndex))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));

    auto result = kvs->recoverData(buffer, data, dataSize);
    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief test recoverData, exact Recover

TEST_F(KvsImplTest, exactRecover)
{
    const uint32_t blockSize = 64;
    const uint32_t dataSize = 64;

    setUpDefault();
    uint8_t block[blockSize] = "aaaabaaacaaadaaaeaaafaaagaaahaaaiaaajaaakaaalaaamaaanaaaoaaapaa";
    uint8_t data[dataSize];

    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };

    auto result = kvs->recoverData(buffer, data, dataSize);

    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), dataSize);

    EXPECT_EQ(buffer.index, 0U);
    EXPECT_EQ(buffer.cursor, dataSize);
    EXPECT_STREQ((const char*)buffer.memory, (const char*)data);
}

/// @brief test recoverData, spill over Recover

TEST_F(KvsImplTest, spillOverRecover)
{
    const uint32_t blockSize = 64;
    const uint32_t dataSize = 96;

    setUpDefault();
    // 96 byte test string
    char test[] = "aaaabaaacaaadaaaeaaafaaagaaahaaaiaaajaaakaaalaaamaaanaaaoaaapaaaqaaaraaasaaataaauaaavaaawaaaxaaa";
    uint32_t testIndex = 1;

    uint8_t block[blockSize + 1] = "aaaabaaacaaadaaaeaaafaaagaaahaaaiaaajaaakaaalaaamaaanaaaoaaapaaa";
    uint8_t next[blockSize + 1] = "qaaaraaasaaataaauaaavaaawaaaxaaayaaazaabbaabcaabdaabeaabfaabgaab";

    uint8_t data[dataSize];

    KvsImpl::Buffer buffer = { block, blockSize, 0, 0 };

    EXPECT_CALL(*mpipe, recover(block, testIndex))
        .WillOnce(DoAll(Assign(&buffer.memory, next), Return(ara::core::Result<uint32_t>::FromValue())));

    auto result = kvs->recoverData(buffer, data, dataSize);

    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), dataSize);

    EXPECT_EQ(buffer.index, testIndex);
    EXPECT_EQ(buffer.cursor, dataSize % blockSize);
    EXPECT_EQ(0, std::memcmp(test, data, dataSize));
}

/// @brief test recoverData, double spill over Recover

TEST_F(KvsImplTest, offsetDoubleSpillOverRecover)
{
    const int32_t blockSize = 64;
    const uint32_t dataSize = 96;
    const int32_t offset = 42;

    setUpDefault();
    // 96 byte test string
    char test[] = "aalaaamaaanaaaoaaapaaaqaaaraaasaaataaauaaavaaawaaaxaaayaaazaabbaabcaabdaabeaabfaabgaabhaabiaabja";
    uint32_t testIndex = 1;

    uint8_t block[blockSize + 1] = "aaaabaaacaaadaaaeaaafaaagaaahaaaiaaajaaakaaalaaamaaanaaaoaaapaaa";
    uint8_t next[blockSize + 1] = "qaaaraaasaaataaauaaavaaawaaaxaaayaaazaabbaabcaabdaabeaabfaabgaab";
    uint8_t next2[blockSize + 1] = "haabiaabjaabkaablaabmaabnaaboaabpaabqaabraabsaabtaabuaabvaabwaab";

    uint8_t data[dataSize];

    KvsImpl::Buffer buffer = { block, blockSize, offset, 0 };

    EXPECT_CALL(*mpipe, recover(block, testIndex++))
        .WillOnce(DoAll(Assign(&buffer.memory, next), Return(ara::core::Result<uint32_t>::FromValue())));

    EXPECT_CALL(*mpipe, recover(next, testIndex))
        .WillOnce(DoAll(Assign(&buffer.memory, next2), Return(ara::core::Result<uint32_t>::FromValue())));

    auto result = kvs->recoverData(buffer, data, dataSize);

    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), dataSize);

    EXPECT_EQ(buffer.index, testIndex);
    EXPECT_EQ(buffer.cursor, (offset + dataSize) % blockSize);
    EXPECT_EQ(0, std::memcmp(test, data, dataSize));
}

////

/// @brief test deserialize_recover, no CRC calculator available

TEST_F(KvsImplTest, deserializeRecoverNullptrForCalculatorFails)
{
    EXPECT_CALL(*mockCrcFactoryPtr, create(_, _))
        .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(nullptr)));
    auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
    kvs = make_unique<KvsImpl>(config::KeyValueStorage(utils::mocked), sizeObserver);
    auto result = kvs->deserialize_recover();
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test deserialize_recover, head recover fails

TEST_F(KvsImplTest, deserializeRecoverFileHeaderFails)
{
    setUpDefault();
    // arrange
    EXPECT_CALL(*mpipe, recover(_, 0)).WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));

    // act
    auto result = kvs->deserialize_recover();

    ASSERT_FALSE(result);
    EXPECT_EQ(result.Error(), PerErrc::kExtInternal);
}

/// @brief test deserialize_recover, Invalid header information

TEST_F(KvsImplTest, deserializeRecoverInvalidFileHeader)
{
    // deserializeRecoverMagic();
    setUpDefault();
    //  SetKvsValue();
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mpipe, recover(_, _)).WillOnce(Invoke(fileHeaderKvsInvalidMetaDataRead));
    auto result = kvs->deserialize_recover();
    EXPECT_TRUE(result);
    EXPECT_TRUE(kvs->m_kvsRamDb.empty());
}

/// @brief test deserialize_recover, key recovery fails
TEST_F(KvsImplTest, deserializeRecoverKeyRecoveryFail)
{

    metaDataToFill.magic = key_value_storage::KVP_SYNC;
    metaDataToFill.keyLength = 4096U;  // 4096B key length will guarantee a 2nd block read during the key recovery
    metaDataToFill.valueLength = 1U;
    metaDataToFill.type = 1U;

    // deserializeRecoverMagic();
    setUpDefault();

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mpipe, recover(_, _))
        .WillOnce(Invoke(fileHeaderKvsMetaDataRecoverTwoBlocks))
        .WillOnce(Return(Result<uint32_t>::FromError(PerErrc::kExtInternal)));
    auto result = kvs->deserialize_recover();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test deserialize_recover, key crc recovery fails
TEST_F(KvsImplTest, deserializeRecoverKeyCrcRecoveryFail)
{

    metaDataToFill.magic = key_value_storage::KVP_SYNC;
    // 144B have been read prior to reaching the key crc value, so 4096-144=3952 ensures that when the key crc value is read, the next block is read
    metaDataToFill.keyLength = 3952U;
    metaDataToFill.valueLength = 1U;
    metaDataToFill.type = 1U;

    // deserializeRecoverMagic();
    setUpDefault();

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mpipe, recover(_, _))
        .WillOnce(Invoke(fileHeaderKvsMetaDataRecoverTwoBlocks))
        .WillOnce(Return(Result<uint32_t>::FromError(PerErrc::kExtInternal)));
    auto result = kvs->deserialize_recover();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test deserialize_recover, value recovery fails
TEST_F(KvsImplTest, deserializeRecoverValueRecoveryFail)
{

    metaDataToFill.magic = key_value_storage::KVP_SYNC;
    metaDataToFill.keyLength = 1U;
    metaDataToFill.valueLength = 4096U;  // 4096B value length will guarantee a 2nd block read during the value recovery
    metaDataToFill.type = 1U;

    // deserializeRecoverMagic();
    setUpDefault();

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mpipe, recover(_, _))
        .WillOnce(Invoke(fileHeaderKvsMetaDataRecoverTwoBlocks))
        .WillOnce(Return(Result<uint32_t>::FromError(PerErrc::kExtInternal)));
    auto result = kvs->deserialize_recover();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test deserialize_recover, value crc recovery fails
TEST_F(KvsImplTest, deserializeRecoverValueCrcRecoveryFail)
{

    metaDataToFill.magic = key_value_storage::KVP_SYNC;
    // 144B have been read prior to reaching the value's crc value, so 4096-149=3947 ensures that when the value's crc value is read, the next block is read
    metaDataToFill.keyLength = 1U;
    metaDataToFill.valueLength = 3947U;
    metaDataToFill.type = 1U;

    // deserializeRecoverMagic();
    setUpDefault();

    EXPECT_CALL(*mockConfigKeyValueStoragePtr, name()).WillOnce(Return("dummyName"));
    EXPECT_CALL(*mockCrcPtr, calc(_, _, _, _)).WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
    EXPECT_CALL(*mpipe, recover(_, _))
        .WillOnce(Invoke(fileHeaderKvsMetaDataRecoverTwoBlocks))
        .WillOnce(Return(Result<uint32_t>::FromError(PerErrc::kExtInternal)));
    auto result = kvs->deserialize_recover();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

/// @brief test deserialize_recover test all CRC read fails possible to read one key and data

TEST_F(KvsImplTest, deserializeAnyCrcRecoverFails)
{
    for (int i = 0; i < 13; ++i)
    {
        EXPECT_EQ(0, deserializeCrcRecoverFails(i));
        Mock::VerifyAndClearExpectations(mockCrcFactoryPtr);
        Mock::VerifyAndClearExpectations(mockCrcPtr);
    }
}

/// @brief test deserialize_recover test all bad CRC possible to Recover one key and data

TEST_F(KvsImplTest, deserializerecoverAnyBadCrcFails)
{
    for (int i = 0; i < 13; ++i)
    {
        EXPECT_EQ(0, deserializeRecoverBadCrc(i));
        Mock::VerifyAndClearExpectations(mockCrcFactoryPtr);
        Mock::VerifyAndClearExpectations(mockCrcPtr);
    }
}

/// @brief test deserialize_recover, end magic but valueLength not ok

TEST_F(KvsImplTest, deserializeRecoverEndMagicWrongValueLengthFails)
{
    metaDataToFill.magic = key_value_storage::KVS_END;
    metaDataToFill.keyLength = 0U;
    metaDataToFill.type = 0U;
    auto result = deserializeRecoverMagic();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kValidationFailed, result.Error());
}

/// @brief test deserialize_recover, end magic but keyLength not ok

TEST_F(KvsImplTest, deserializeRecoverEndMagicEndWrongkeyLengthFails)
{
    metaDataToFill.magic = key_value_storage::KVS_END;
    metaDataToFill.valueLength = 0U;
    metaDataToFill.type = 0U;
    auto result = deserializeRecoverMagic();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kValidationFailed, result.Error());
}

/// @brief test deserialize_recover, end magic but type not ok

TEST_F(KvsImplTest, deserializeRecoverEndMagicEndWrongTypeFails)
{
    metaDataToFill.magic = key_value_storage::KVS_END;
    metaDataToFill.valueLength = 0U;
    metaDataToFill.keyLength = 0U;
    auto result = deserializeRecoverMagic();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kValidationFailed, result.Error());
}

/// @brief test deserialize_recover, end magic and all other values ok

TEST_F(KvsImplTest, deserializeRecoverEndMagicSuccess)
{
    metaDataToFill.magic = key_value_storage::KVS_END;
    metaDataToFill.valueLength = 0U;
    metaDataToFill.keyLength = 0U;
    metaDataToFill.type = 0U;
    auto result = deserializeRecoverMagic();
    EXPECT_TRUE(result);
}

/// @brief test deserialize_recover, normal magic but valueLength is bad

TEST_F(KvsImplTest, deserializeRecoverNormalMagicValueLengthFailed)
{
    metaDataToFill.valueLength = 0U;
    auto result = deserializeRecoverMagic();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kValidationFailed, result.Error());
}

/// @brief test deserialize_recover, normal magic but keyLength is bad

TEST_F(KvsImplTest, deserializeRecoverNormalMagicKeyLengthFailed)
{
    metaDataToFill.keyLength = 0U;
    auto result = deserializeRecoverMagic();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kValidationFailed, result.Error());
}

/// @brief test deserialize_recover, normal magic but type is bad

TEST_F(KvsImplTest, deserializeRecoverNormalMagicTypeFailed)
{
    metaDataToFill.type = 0U;
    auto result = deserializeRecoverMagic();
    EXPECT_FALSE(result);
    EXPECT_EQ(PerErrc::kValidationFailed, result.Error());
}

TEST_F(KvsImplTest, ConvertDataConfigToKvsValue_uint8)
{
    ara::core::String configType = "uint8_t";
    ara::core::String configValue = "1";
    KvsImpl::KvsValue KV;
    auto result = kvs->ConvertSingleDataConfigToKvsValue(configType, configValue, KV);
    EXPECT_TRUE(result);
    EXPECT_EQ((key_value_storage::KVS_DATA_TYPE_INT | key_value_storage::KVS_DATA_TYPE_UNSIGNED |
               key_value_storage::KVS_DATA_TYPE_BIT_LENGTH_8),
              KV.type);
}

TEST_F(KvsImplTest, ConvertDataConfigToKvsValue_uint8_overflow)
{
    ara::core::String configType = "uint8_t";
    ara::core::String configValue = "256";
    KvsImpl::KvsValue KV;
    auto result = kvs->ConvertSingleDataConfigToKvsValue(configType, configValue, KV);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtArithmeticOverflow, result.Error());
}

TEST_F(KvsImplTest, ConvertDataConfigToKvsValue_uint16)
{
    ara::core::String configType = "uint16_t";
    ara::core::String configValue = "";
    KvsImpl::KvsValue KV;
    auto result = kvs->ConvertSingleDataConfigToKvsValue(configType, configValue, KV);
    EXPECT_TRUE(result);
    EXPECT_EQ((key_value_storage::KVS_DATA_TYPE_INT | key_value_storage::KVS_DATA_TYPE_UNSIGNED |
               key_value_storage::KVS_DATA_TYPE_BIT_LENGTH_16),
              KV.type);
}

TEST_F(KvsImplTest, ConvertDataConfigToKvsValue_uint32)
{
    ara::core::String configType = "uint32_t";
    ara::core::String configValue = "";
    KvsImpl::KvsValue KV;
    auto result = kvs->ConvertSingleDataConfigToKvsValue(configType, configValue, KV);
    EXPECT_TRUE(result);
    EXPECT_EQ((key_value_storage::KVS_DATA_TYPE_INT | key_value_storage::KVS_DATA_TYPE_UNSIGNED |
               key_value_storage::KVS_DATA_TYPE_BIT_LENGTH_32),
              KV.type);
}

TEST_F(KvsImplTest, ConvertDataConfigToKvsValue_uint64)
{
    ara::core::String configType = "uint64_t";
    ara::core::String configValue = "";
    KvsImpl::KvsValue KV;
    auto result = kvs->ConvertSingleDataConfigToKvsValue(configType, configValue, KV);
    EXPECT_TRUE(result);
    EXPECT_EQ((key_value_storage::KVS_DATA_TYPE_INT | key_value_storage::KVS_DATA_TYPE_UNSIGNED |
               key_value_storage::KVS_DATA_TYPE_BIT_LENGTH_64),
              KV.type);
}

TEST_F(KvsImplTest, ConvertDataConfigToKvsValue_int8)
{
    ara::core::String configType = "int8_t";
    ara::core::String configValue = "1";
    KvsImpl::KvsValue KV;
    auto result = kvs->ConvertSingleDataConfigToKvsValue(configType, configValue, KV);
    EXPECT_TRUE(result);
    EXPECT_EQ((key_value_storage::KVS_DATA_TYPE_INT | key_value_storage::KVS_DATA_TYPE_SIGNED |
               key_value_storage::KVS_DATA_TYPE_BIT_LENGTH_8),
              KV.type);
}

TEST_F(KvsImplTest, ConvertDataConfigToKvsValue_int8_overflow)
{
    ara::core::String configType = "int8_t";
    ara::core::String configValue = "128";
    KvsImpl::KvsValue KV;
    auto result = kvs->ConvertSingleDataConfigToKvsValue(configType, configValue, KV);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtArithmeticOverflow, result.Error());
}

TEST_F(KvsImplTest, ConvertDataConfigToKvsValue_int16)
{
    ara::core::String configType = "int16_t";
    ara::core::String configValue = "";
    KvsImpl::KvsValue KV;
    auto result = kvs->ConvertSingleDataConfigToKvsValue(configType, configValue, KV);
    EXPECT_TRUE(result);
    EXPECT_EQ((key_value_storage::KVS_DATA_TYPE_INT | key_value_storage::KVS_DATA_TYPE_SIGNED |
               key_value_storage::KVS_DATA_TYPE_BIT_LENGTH_16),
              KV.type);
}

TEST_F(KvsImplTest, ConvertDataConfigToKvsValue_int32)
{
    ara::core::String configType = "int32_t";
    ara::core::String configValue = "";
    KvsImpl::KvsValue KV;
    auto result = kvs->ConvertSingleDataConfigToKvsValue(configType, configValue, KV);
    EXPECT_TRUE(result);
    EXPECT_EQ((key_value_storage::KVS_DATA_TYPE_INT | key_value_storage::KVS_DATA_TYPE_SIGNED |
               key_value_storage::KVS_DATA_TYPE_BIT_LENGTH_32),
              KV.type);
}

TEST_F(KvsImplTest, ConvertDataConfigToKvsValue_int64)
{
    ara::core::String configType = "int64_t";
    ara::core::String configValue = "";
    KvsImpl::KvsValue KV;
    auto result = kvs->ConvertSingleDataConfigToKvsValue(configType, configValue, KV);
    EXPECT_TRUE(result);
    EXPECT_EQ((key_value_storage::KVS_DATA_TYPE_INT | key_value_storage::KVS_DATA_TYPE_SIGNED |
               key_value_storage::KVS_DATA_TYPE_BIT_LENGTH_64),
              KV.type);
}

TEST_F(KvsImplTest, ConvertDataConfigToKvsValue_bool)
{
    ara::core::String configType = "bool";
    ara::core::String configValue = "";
    KvsImpl::KvsValue KV;
    auto result = kvs->ConvertSingleDataConfigToKvsValue(configType, configValue, KV);
    EXPECT_TRUE(result);
    EXPECT_EQ(key_value_storage::KVS_DATA_TYPE_BOOL, KV.type);
}

TEST_F(KvsImplTest, ConvertDataConfigToKvsValue_float)
{
    ara::core::String configType = "float";
    ara::core::String configValue = "";
    KvsImpl::KvsValue KV;
    auto result = kvs->ConvertSingleDataConfigToKvsValue(configType, configValue, KV);
    EXPECT_TRUE(result);
    EXPECT_EQ(key_value_storage::KVS_DATA_TYPE_FLOAT, KV.type);
}

TEST_F(KvsImplTest, ConvertDataConfigToKvsValue_double)
{
    ara::core::String configType = "double";
    ara::core::String configValue = "";
    KvsImpl::KvsValue KV;
    auto result = kvs->ConvertSingleDataConfigToKvsValue(configType, configValue, KV);
    EXPECT_TRUE(result);
    EXPECT_EQ(key_value_storage::KVS_DATA_TYPE_DOUBLE, KV.type);
}

TEST_F(KvsImplTest, ConvertDataConfigToKvsValue_invalid)
{
    ara::core::String configType = "invalid";
    ara::core::String configValue = "";
    KvsImpl::KvsValue KV;
    auto result = kvs->ConvertSingleDataConfigToKvsValue(configType, configValue, KV);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(KvsImplTest, ConvertDataConfigToKvsValue_arrayNodata)
{
    ara::core::String configType = "arrayNodata";
    ara::core::Vector<ara::core::StringView> configValue {};
    KvsImpl::KvsValue KV;
    auto result = kvs->ConvertArrayDataConfigToKvsValue(configType, configValue, KV);
    EXPECT_TRUE(result);
    EXPECT_EQ((key_value_storage::KVS_DATA_TYPE_VECTOR | key_value_storage::KVS_DATA_TYPE_INT |
               key_value_storage::KVS_DATA_TYPE_UNSIGNED | key_value_storage::KVS_DATA_TYPE_BIT_LENGTH_8),
              KV.type);
    EXPECT_TRUE(KV.value.empty());
}

TEST_F(KvsImplTest, ConvertDataConfigToKvsValue_arrayException)
{
    ara::core::String configType = "arrayException";
    ara::core::String configValue = "5:exception";
    ara::core::Vector<ara::core::String> returnSplitValue = { "5", "exception" };
    KvsImpl::KvsValue KV;
    auto result = kvs->ConvertSingleDataConfigToKvsValue(configType, configValue, KV);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(KvsImplTest, ConvertDataConfigToKvsValue_Vector)
{
    ara::core::String configType = "vector";
    KvsImpl::KvsValue KV;
    ara::core::Vector<ara::core::StringView> configValue { "5", "6" };
    auto result = kvs->ConvertArrayDataConfigToKvsValue(configType, configValue, KV);
    EXPECT_TRUE(result);
    EXPECT_EQ((key_value_storage::KVS_DATA_TYPE_VECTOR | key_value_storage::KVS_DATA_TYPE_INT |
               key_value_storage::KVS_DATA_TYPE_UNSIGNED | key_value_storage::KVS_DATA_TYPE_BIT_LENGTH_8),
              KV.type);
    EXPECT_EQ(configValue.size(), KV.value.size());
}

TEST_F(KvsImplTest, ConvertDataConfigToKvsValue_VectorIncorrectValue)
{
    ara::core::String configType = "vector";
    KvsImpl::KvsValue KV;
    ara::core::Vector<ara::core::StringView> configValue { "5", "incorrectValue" };
    auto result = kvs->ConvertArrayDataConfigToKvsValue(configType, configValue, KV);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtInternal, result.Error());
}

TEST_F(KvsImplTest, ConvertDataConfigToKvsValue_VectorOverflowValue)
{
    ara::core::String configType = "vector";
    KvsImpl::KvsValue KV;
    ara::core::Vector<ara::core::StringView> configValue { "5", "256" };
    auto result = kvs->ConvertArrayDataConfigToKvsValue(configType, configValue, KV);
    ASSERT_FALSE(result);
    EXPECT_EQ(PerErrc::kExtArithmeticOverflow, result.Error());
}

/// @brief test getSerializeSize(Temporary storage is empty)

TEST_F(KvsImplTest, getSerializeSizeZero)
{
    setUpDefault();
    // arrange
    // act
    auto result = kvs->getSerializeSize();
    ASSERT_TRUE(result);
    ASSERT_EQ(0U, result.Value());
}

/// @brief test getSerializeSize(Temporary storage isn't empty)

TEST_F(KvsImplTest, getSerializeSizeNonZero)
{
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();
    // act
    auto result = kvs->getSerializeSize();
    ASSERT_TRUE(result);
    ASSERT_LT(0U, result.Value());
}

/// @brief test initFileGroupSize

TEST_F(KvsImplTest, initFileGroupSize)
{
    setUpDefault();
    // arrange
    StringView uri { "/dummyUri" };
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris()).WillRepeatedly(Return(Span<const StringView>(&uri, 1)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(1000U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(400U)));
    // act
    auto result = kvs->initFileGroupSize();
    ASSERT_TRUE(result);
    ASSERT_EQ(600U, result.Value());
}

/// @brief test initFileGroupSize(kFileNotFound in getOccupiedSize)

TEST_F(KvsImplTest, initFileGroupSizeFileNotFoundIngetOccupiedSize)
{
    setUpDefault();
    // arrange
    StringView uri { "//dummyUri" };
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris()).WillRepeatedly(Return(Span<const StringView>(&uri, 1)));
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kFileNotFound)));
    // act
    auto result = kvs->initFileGroupSize();
    ASSERT_FALSE(result);
    ASSERT_EQ(PerErrc::kFileNotFound, result.Error());
}

/// @brief test initFileGroupSize(kFileNotFound in getOccupiedSizeSingleObject)
/// This case does not actually occur because the route has already successfully getOccupiedSize() with the same
/// directory path.

TEST_F(KvsImplTest, initFileGroupSizeFileNotFoundIngetOccupiedSizeSingleObject)
{
    setUpDefault();
    // arrange
    EXPECT_CALL(*mockPerElementHelperPtr, getStorageUserDataPath(_))
        .WillOnce(Return(utils::pmr::String("/dummyUri/user_data")));
    StringView uri { "/dummyUri" };
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, deploymentUris()).WillRepeatedly(Return(Span<const StringView>(&uri, 1)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSize(_, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(1000U)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getOccupiedSizeSingleObject(_))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kFileNotFound)));
    // act
    auto result = kvs->initFileGroupSize();
    ASSERT_FALSE(result);
    ASSERT_EQ(PerErrc::kFileNotFound, result.Error());
}

/// @brief test reserveStorage and confirmReservedStorage

TEST_F(KvsImplTest, ProcResouceManagemanet)
{
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();
    int32_t delta = 100;
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asMOutOfN())
        .WillOnce(Return(config::RedundancyHandlingMOutOfN(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, november()).WillOnce(Return(3));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, 3, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));
    RsvIdT rsvid = 10;
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue(rsvid)));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_)).WillOnce(Return(ara::core::Result<RsvSizeT>::FromValue(delta)));
    // act
    auto preResult = kvs->reserveStorage();
    ASSERT_TRUE(preResult);
    ara::core::Result<void> wtresult = ara::core::Result<void>::FromValue();
    auto preFileGroupSize = kvs->m_fileGroupSize;
    auto postresult = kvs->confirmReservedStorage(preResult.Value(), wtresult);
    ASSERT_TRUE(postresult);
    ASSERT_EQ(preFileGroupSize + delta, kvs->m_fileGroupSize);
}

/// @brief test reserveStorage(error in getSerializeSize)
/// Currently calculateFileGroupSize() does not return an error, so this test does not exist.

/// @brief test reserveStorage(group size calculate failed error in reserveStorage)

TEST_F(KvsImplTest, reserveStorageFileGroupSizeCalculateFailed)
{
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asMOutOfN())
        .WillOnce(Return(config::RedundancyHandlingMOutOfN(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, november()).WillOnce(Return(0));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, false))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow)));

    // act
    auto preResult = kvs->reserveStorage();
    ASSERT_FALSE(preResult);
    ASSERT_EQ(preResult.Error(), PerErrc::kExtArithmeticOverflow);
}

/// @brief test reserveStorage(error in getSerializeSize)
/// Currently calculateFileGroupSize() does not return an error, so this test does not exist.

/// @brief test reserveStorage(error in reserveStorage)

TEST_F(KvsImplTest, reserveStorageErrorInreserveStorage)
{
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asMOutOfN())
        .WillOnce(Return(config::RedundancyHandlingMOutOfN(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, november()).WillOnce(Return(0));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, false))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_))
        .WillOnce(Return(ara::core::Result<RsvIdT>::FromError(PerErrc::kOutOfStorageSpace)));
    // act
    auto preResult = kvs->reserveStorage();
    ASSERT_FALSE(preResult);
    ASSERT_EQ(preResult.Error(), PerErrc::kOutOfStorageSpace);
}

/// @brief test confirmReservedStorage(Error in write process)

TEST_F(KvsImplTest, confirmReservedStorageErrorInWrite)
{
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));
    RsvIdT rsvid = 10;
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue(rsvid)));
    EXPECT_CALL(*mockSizeObserverPtr, cancelStorage(_));
    // act
    auto preResult = kvs->reserveStorage();
    ASSERT_TRUE(preResult);
    ara::core::Result<void> wtresult = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    auto preFileGroupSize = kvs->m_fileGroupSize;
    auto postresult = kvs->confirmReservedStorage(preResult.Value(), wtresult);
    ASSERT_FALSE(postresult);
    ASSERT_EQ(preFileGroupSize, kvs->m_fileGroupSize);
}

/// @brief test confirmReservedStorage(Error in confirmStorage)

TEST_F(KvsImplTest, confirmReservedStorageErrorInconfirmStorage)
{
    setUpDefault();
    // arrange
    auto keys = PrepareKvsMap();
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asMOutOfN())
        .WillOnce(Return(config::RedundancyHandlingMOutOfN(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, november()).WillOnce(Return(0));
    EXPECT_CALL(*mockConfigKeyValueStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockFileSystemHelperPtr, getTotalFileGroupSize(_, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0U)));
    RsvIdT rsvid = 10;
    EXPECT_CALL(*mockSizeObserverPtr, reserveStorage(_)).WillOnce(Return(ara::core::Result<RsvIdT>::FromValue(rsvid)));
    EXPECT_CALL(*mockSizeObserverPtr, confirmStorage(_))
        .WillOnce(Return(ara::core::Result<RsvSizeT>::FromError(PerErrc::kExtInternal)));
    // act
    auto preResult = kvs->reserveStorage();
    ASSERT_TRUE(preResult);
    ara::core::Result<void> wtresult = ara::core::Result<void>::FromValue();
    auto preFileGroupSize = kvs->m_fileGroupSize;
    auto postresult = kvs->confirmReservedStorage(preResult.Value(), wtresult);
    ASSERT_FALSE(postresult);
    ASSERT_EQ(preFileGroupSize, kvs->m_fileGroupSize);
}

/// @brief Test fixture to verify that Key Value Storage API aborts if ara::per is not initialized
class KvsImpl_Abort_F : public ::testing::Test
{
protected:
    /// @brief Constructor
    KvsImpl_Abort_F() noexcept : key_value_storage_impl_ { nullptr }
    {
        mockCrcFactoryPtr = new MockCrcFactory();
        mockCrcPtr = new MockCrc();
        mockPersistencyPtr = new MockPersistency();
        mockPersistencyHelper = new MockPersistencyHelper();
        mockDeserializerPtr = new MockDeserializer();
    }

    /// @brief Destructor
    ~KvsImpl_Abort_F() noexcept
    {
        delete mockPersistencyHelper;
        delete mockPersistencyPtr;
        delete mockCrcPtr;
        delete mockCrcFactoryPtr;
        delete mockDeserializerPtr;
    }

    /// @brief The following method is invoked automatically before each test case
    void
    SetUp() final
    {
        EXPECT_CALL(*mockCrcFactoryPtr, create(::testing::_, ::testing::_))
            .WillOnce(Return(ara::core::Result<std::shared_ptr<CICrc>>::FromValue(std::make_shared<StubCrc>())));
        EXPECT_CALL(*mockCrcPtr, calc(::testing::_, ::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(Return(ara::core::Result<uint64_t>::FromValue(CRC_DEFAULT)));
        std::unique_ptr<CIPipe> ci_pipe { std::make_unique<MockCIPipe>() };
        auto sizeObserver = std::shared_ptr<resource_management::SizeObserver>();
        key_value_storage_impl_ = std::make_unique<KvsImpl>(config::KeyValueStorage(utils::mocked), sizeObserver);
        ASSERT_TRUE(key_value_storage_impl_->connectPipe(std::move(nullptr)).HasValue());
    }

    /// @brief The following method is invoked automatically after each test case
    void
    TearDown() final
    {
        key_value_storage_impl_.reset();
    }

protected:
    std::unique_ptr<KvsImpl> key_value_storage_impl_;
};

/// @brief Verify that GetAllKey aborts if ara::per is not initialized
TEST_F(KvsImpl_Abort_F, GetAllKey)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation = [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        key_value_storage_impl_->GetAllKeys();
    };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that KeyExists aborts if ara::per is not initialized
TEST_F(KvsImpl_Abort_F, KeyExists)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation = [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        key_value_storage_impl_->KeyExists("key1");
    };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that RemoveKey aborts if ara::per is not initialized
TEST_F(KvsImpl_Abort_F, RemoveKey)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation = [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        key_value_storage_impl_->RemoveKey("key1");
    };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that RemoveAllKeys aborts if ara::per is not initialized
TEST_F(KvsImpl_Abort_F, RemoveAllKeys)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation = [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        key_value_storage_impl_->RemoveAllKeys();
    };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that SyncToStorage aborts if ara::per is not initialized
TEST_F(KvsImpl_Abort_F, SyncToStorage)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation = [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        key_value_storage_impl_->SyncToStorage();
    };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that DiscardPendingChanges aborts if ara::per is not initialized
TEST_F(KvsImpl_Abort_F, DiscardPendingChanges)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation = [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        key_value_storage_impl_->DiscardPendingChanges();
    };
    EXPECT_DEATH(operation(), ".*");
}

/// @brief Verify that ResetKey aborts if ara::per is not initialized
TEST_F(KvsImpl_Abort_F, ResetKey)
{
    // The EXPECT_DEATH is executed as child process. To synchronize the EXPECT_CALL with EXPECT_DEATH, must be executed
    // in lambda otherwise EXPECT_CALL would fail.
    auto operation = [this]() {
        EXPECT_CALL(*mockPersistencyHelper, AbortIfPersistencyNotInitialized()).WillOnce(::testing::Invoke([]() {
            std::abort();
        }));
        key_value_storage_impl_->ResetKey("key1");
    };
    EXPECT_DEATH(operation(), ".*");
}

}  // namespace kvs_impl_ut

/////////////////////////////////////////////////////////

///
/// @brief generic main for tests
///
/// @param[in] argc number of arguments
/// @param[in] argv argument list
/// @return 0 if all tests run successfully
///
int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
