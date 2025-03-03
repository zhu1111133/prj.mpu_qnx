/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

// mocks header file
#include "tests/mocks/config/mock_config_file_storage.h"
#include "tests/mocks/config/mock_config_redundancy.h"
#include "tests/mocks/pipeline/mock_cblockdriver.h"
#include "tests/mocks/pipeline/mock_driver.h"
#include "tests/mocks/pipeline/mock_pipe.h"
#include "tests/mocks/utils/mock_crc.h"
#include "tests/mocks/utils/mock_crcfactory.h"
#include "utils/global_constants.h"

#include "ara/core/pmr/memory_resource.h"
#include "ara/core/pmr/safe_memory_resource.h"

#include "tests/mocks/mock_lock_guard.h"
#include "tests/mocks/mock_logging.h"

#include <limits>

// custom mock
namespace utils
{

class MockCustomCrcFactory : public MockCrcFactory
{
public:
    virtual ~MockCustomCrcFactory()
    { }

    // ICrcFactory interface - calls the mock if setup if not static stub function
    virtual ara::core::Result<std::shared_ptr<CICrc>>
    create(std::size_t length, CrcAlgo algorithm)
    {
        (void)length;
        (void)algorithm;
        return CreateStub();
    }

    MOCK_METHOD2(create_mock, ara::core::Result<std::shared_ptr<CICrc>>(std::size_t length, CrcAlgo algorithm));

    static ara::core::Result<std::shared_ptr<CICrc>>
    CreateStub(void)
    {
        // use emplace and pop_back for FIFO of CRC objs
        auto retVal = CrcShrdPtrs_m.back();
        CrcShrdPtrs_m.pop_back();
        return retVal;
    }

    static void
    AddCrcObjToCreate(std::shared_ptr<CICrc> crcShrdPtr)
    {
        // use emplace and pop_back for FIFO of CRC objs
        CrcShrdPtrs_m.emplace(CrcShrdPtrs_m.begin(), ara::core::Result<std::shared_ptr<CICrc>>::FromValue(crcShrdPtr));
    }

    static void
    AddErrToCreate(ara::core::Result<std::shared_ptr<CICrc>> errRes)
    {
        // use emplace and pop_back for FIFO of CRC objs
        CrcShrdPtrs_m.emplace(CrcShrdPtrs_m.begin(), errRes);
    }

    static std::vector<ara::core::Result<std::shared_ptr<CICrc>>> CrcShrdPtrs_m;
};

}  // namespace utils

// front include header files from units under test, to avoid being manipulated by macro substitution
#include "pipeline/blockdriver.h"
#include "pipeline/pipe.h"
#include "utils/ccrc_factory.h"
#include "utils/logging.h"

#include "ara/core/array.h"

// Replace mocks and get access to private member vars with macro substitution
#define CCrcFactory MockCustomCrcFactory
#define CCrc MockCrcPipe
#define private public
#define SizeObserverDriver MockSizeObserverDriver

namespace pipeline
{
class MockSizeObserverDriver : public MockCDriver
{
public:
    MockSizeObserverDriver(std::shared_ptr<pipeline::CIDriver>, unsigned int, unsigned long, unsigned int)
    { }
};

}  // namespace pipeline

static const char* mockGetEnvResult = nullptr;

extern "C" const char*
mockGetenv(const char*)
{
    return mockGetEnvResult;
}

// stub for range over test
namespace std
{
static bool use_stub { false };
static int stub_limit_max_value { 0 };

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
        return std::numeric_limits<T>::min();
    }
};
}  // namespace std

#include "pipeline/redundancy.h"
#define lock_guard LockGuardOverride
#define getenv mockGetenv
#define numeric_limits stub_numeric_limits
#include "pipeline/redundancy.cpp"
#undef numeric_limits
#undef getenv
#undef lock_guard
#undef CCrcFactory
#undef CCrc
#undef private

using ::testing::_;
using ::testing::AtLeast;
using ::testing::Invoke;
using ::testing::Return;

std::vector<ara::core::Result<std::shared_ptr<CICrc>>> utils::MockCustomCrcFactory::CrcShrdPtrs_m;

using pipeline::CIDriver;
using pipeline::CIPipe;
using pipeline::Redundancy;
using utils::CICrc;

using namespace ara::per;
using namespace std;
using ara::per::PerErrc;

class Redundancy_UT : public ::testing::Test
{
public:
    config::RedundancyHandling mockedRedundancyHandling { utils::mocked };

    ara::core::pmr::polymorphic_allocator<void> allocator;
    // object under test
    Redundancy RedundancyTestObj { allocator };

    // mock object and raw ptrs
    std::shared_ptr<CICrc> mockCrcIfBlk_m;
    MockCrc* mockCrcIfBlkRawPtr_m;

    std::shared_ptr<CICrc> mockCrcIfElmnt_m;
    MockCrc* mockCrcIfElmntRawPtr_m;

    std::shared_ptr<CIDriver> mockDrvIf_m;
    MockCDriver* mockDrvIfRawPtr_m;

    std::unique_ptr<CIPipe> mockPipe_m;
    MockCIPipe* mockPipeRawPtr_m;

    // other helpers
    uint8_t buffer_m[4096];

protected:
    void
    SetUp() override
    {
        mockConfigFileStoragePtr = std::make_unique<MockConfigFileStorage>();
        mockConfigRedundancyHandlingPtr = std::make_unique<MockConfigRedundancyHandling>();
        mockConfigRedundancyHandlingMOutOfNPtr = std::make_unique<MockConfigRedundancyHandlingMOutOfN>();
        mockConfigRedundancyHandlingChecksumPtr = std::make_unique<MockConfigRedundancyHandlingChecksum>();

        mockCrcIfBlk_m = std::make_shared<MockCrc>();
        mockCrcIfBlkRawPtr_m = dynamic_cast<MockCrc*>(mockCrcIfBlk_m.get());

        mockCrcIfElmnt_m = std::make_shared<MockCrc>();
        mockCrcIfElmntRawPtr_m = dynamic_cast<MockCrc*>(mockCrcIfElmnt_m.get());

        mockDrvIf_m = std::make_shared<MockCDriver>();
        mockDrvIfRawPtr_m = dynamic_cast<MockCDriver*>(mockDrvIf_m.get());

        mockPipe_m = make_unique<MockCIPipe>();
        mockPipeRawPtr_m = dynamic_cast<MockCIPipe*>(mockPipe_m.get());

        // always clear all the setup for create
        utils::MockCustomCrcFactory::CrcShrdPtrs_m.clear();

        ::memset(buffer_m, 0, sizeof(buffer_m));

        LockGuardFunctionPointer = nullptr;
        LockGuardFunctionArg = nullptr;
        mockGetEnvResult = nullptr;
        ara::core::pmr::safe_memory_resource memoryResource { utils::GlobalConstants::PAGE_SIZE * 120U };
        ara::core::pmr::polymorphic_allocator<void> allocator { &memoryResource };
    }

    void
    TearDown() override
    {
        // check all the create setup is called and there is no residual, equivalent to setup expectation is not called
        ASSERT_EQ(utils::MockCustomCrcFactory::CrcShrdPtrs_m.size(), 0U) << "utils::MockCustomCrcFactory::CrcShrdPtrs_"
                                                                            "m contains an uncleared obj";

        testing::Mock::VerifyAndClearExpectations(mockConfigFileStoragePtr.get());
        testing::Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingPtr.get());
        testing::Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingMOutOfNPtr.get());
        testing::Mock::VerifyAndClearExpectations(mockConfigRedundancyHandlingChecksumPtr.get());
        mockConfigFileStoragePtr.reset();
        mockConfigRedundancyHandlingPtr.reset();
        mockConfigRedundancyHandlingMOutOfNPtr.reset();
        mockConfigRedundancyHandlingChecksumPtr.reset();
    }

    void
    redundancyHelper(int redunM, int redunN, bool redunCrc)
    {
        if ((redunN > 0) || (redunCrc))
        {
            // The contents of the span doesn't matter, because parseConfig() will just check if the returned span is empty
            EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandlings())
                .WillOnce(Return(Span<const config::RedundancyHandling>({ mockedRedundancyHandling })));

            if (redunN > 0)
            {
                EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
                    .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
                EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asMOutOfN())
                    .WillOnce(Return(config::RedundancyHandlingMOutOfN(utils::mocked)));
                EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, mike()).WillOnce(Return(redunM));
                EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, november()).WillOnce(Return(redunN));

                utils::MockCustomCrcFactory::AddCrcObjToCreate(mockCrcIfElmnt_m);
            }
            else
            {
                EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
                    .WillOnce(Return(ara::core::nullopt));
            }

            if (redunCrc)
            {
                EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
                    .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
                EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asCrc())
                    .WillOnce(Return(config::RedundancyHandlingCrc(utils::mocked)));
                EXPECT_CALL(*mockConfigRedundancyHandlingChecksumPtr, algorithmFamily())
                    .WillOnce(Return(config::RedundancyHandlingChecksum::AlgorithmFamily::CRC_J1850));
                EXPECT_CALL(*mockConfigRedundancyHandlingChecksumPtr, length()).WillOnce(Return(8U));

                utils::MockCustomCrcFactory::AddCrcObjToCreate(mockCrcIfBlk_m);
            }
            else
            {
                EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
                    .WillOnce(Return(ara::core::nullopt));
            }
        }
        else
        {
            EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandlings())
                .WillOnce(Return(Span<const config::RedundancyHandling>()));
        }
    }

    // invoked as dbdriver read
    template <uint64_t CRC_DATA>
    static ara::core::Result<uint32_t>
    crcTableSingleEntryFiller(const int32_t index, uint8_t* block, const uint32_t blockId)

    {
        (void)index;
        (void)blockId;
        uint64_t crcData = CRC_DATA;
        uint32_t crcSize = sizeof(uint64_t);
        std::memcpy(block, reinterpret_cast<uint8_t*>(&crcData), crcSize);

        return ara::core::Result<uint32_t>::FromValue(crcSize);
    }
};

namespace redundancy_ut
{

/// @brief Unit Tests of the Redundancy class implementation
///
/// @page RedundancyUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Redundancy_UT
///      :id: TS_UT_REDUNDANCY
///      :status: accepted
///      :tags: test_interface, test_equi_class
///
///  **Test Goal:**
///
///  Redundancy Framework implementation together with its Functions are tested.
///
/// @endverbatim
/// @}

TEST_F(Redundancy_UT, parseConfigSuccess)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, false);

    // test call
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));

    // check expected results
    ASSERT_EQ(RedundancyTestObj.m_blockCrc.get(), nullptr) << "Block CRC member variable is not a nullptr";
    ASSERT_EQ(RedundancyTestObj.m_elementCrc.get(), nullptr) << "Element CRC member variable is not a nullptr";
}

TEST_F(Redundancy_UT, parseConfigMoNFactoryFailure)
{
    // setup mocks and stubs
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandlings())
        .WillOnce(Return(Span<const config::RedundancyHandling>({ mockedRedundancyHandling })));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asMOutOfN())
        .WillOnce(Return(config::RedundancyHandlingMOutOfN(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, mike()).WillOnce(Return(2U));
    EXPECT_CALL(*mockConfigRedundancyHandlingMOutOfNPtr, november()).WillOnce(Return(3U));

    utils::MockCustomCrcFactory::AddErrToCreate(
        ara::core::Result<std::shared_ptr<CICrc>>::FromError(PerErrc::kExtInternal));

    // test call
    auto parseRes = RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked));

    // check expected results
    ASSERT_FALSE(parseRes);
    ASSERT_EQ(parseRes.Error(), PerErrc::kExtInternal);
}

TEST_F(Redundancy_UT, parseConfigMoNSuccess)
{
    // setup mocks and stubs
    redundancyHelper(2, 3, false);

    // test call
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));

    // check expected results
    ASSERT_NE(RedundancyTestObj.m_blockCrc.get(), nullptr) << "Block CRC member variable is not a valid pointer";
    ASSERT_EQ(RedundancyTestObj.m_elementCrc.get(), nullptr) << "Element CRC member variable is not a nullptr";
}

TEST_F(Redundancy_UT, parseConfigCRCFailure)
{
    // setup mocks and stubs
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandlings())
        .WillOnce(Return(Span<const config::RedundancyHandling>({ mockedRedundancyHandling })));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::M_OUT_OF_N))
        .WillOnce(Return(ara::core::nullopt));
    EXPECT_CALL(*mockConfigFileStoragePtr, redundancyHandling(config::RedundancyHandling::Kind::CHECKSUM_CRC))
        .WillOnce(Return(config::RedundancyHandling(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingPtr, asCrc()).WillOnce(Return(config::RedundancyHandlingCrc(utils::mocked)));
    EXPECT_CALL(*mockConfigRedundancyHandlingChecksumPtr, algorithmFamily())
        .WillOnce(Return(config::RedundancyHandlingChecksum::AlgorithmFamily::CRC_J1850));

    utils::MockCustomCrcFactory::AddErrToCreate(
        ara::core::Result<std::shared_ptr<CICrc>>::FromError(PerErrc::kExtInternal));

    // test call
    auto parseRes = RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked));

    // check expected results
    ASSERT_FALSE(parseRes);
    ASSERT_EQ(parseRes.Error(), PerErrc::kExtInternal);
}

TEST_F(Redundancy_UT, parseConfigCRCSuccess)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, true);

    // test call
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));

    // check expected results
    ASSERT_EQ(RedundancyTestObj.m_blockCrc.get(), nullptr) << "Block CRC member variable is not a nullptr";
    ASSERT_NE(RedundancyTestObj.m_elementCrc.get(), nullptr) << "Element CRC member variable is not a valid pointer";
}

TEST_F(Redundancy_UT, parseConfigMoNCRCSuccess)
{
    // setup mocks and stubs
    redundancyHelper(2, 3, true);

    // test call
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));

    // check expected results
    ASSERT_NE(RedundancyTestObj.m_blockCrc.get(), nullptr) << "Block CRC member variable is not a valid pointer";
    ASSERT_NE(RedundancyTestObj.m_elementCrc.get(), nullptr) << "Element CRC member variable is not a valid pointer";
}

TEST_F(Redundancy_UT, connectPipeNullFails)
{
    // test call
    auto connectResult = RedundancyTestObj.connectPipe(nullptr);
    ASSERT_FALSE(connectResult) << "connected a nullptr as pipe";
    ASSERT_EQ(connectResult.Error(), PerErrc::kExtInternal) << "Invalid Error code";
}

TEST_F(Redundancy_UT, connectDriverNullFails)
{
    // test call
    auto connectResult = RedundancyTestObj.connectDriver(nullptr);
    ASSERT_FALSE(connectResult) << "connected a nullptr as driver";
    ASSERT_EQ(connectResult.Error(), PerErrc::kExtInternal) << "Invalid Error code";
}

TEST_F(Redundancy_UT, connectDriverCRCNoReadSuccess)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, false);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
}

TEST_F(Redundancy_UT, connectDriverCRCWithValidMinimumConfigurationNoReadSuccess)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, false);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));

    // test call
    mockGetEnvResult = "60000U";
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
}

TEST_F(Redundancy_UT, connectDriverCRCReadFails)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, true);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));

    // test call
    auto connectRes = RedundancyTestObj.connectDriver(mockDrvIf_m);
    ASSERT_TRUE(connectRes);

    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));

    auto result = RedundancyTestObj.readBlockCrcTable();

    // check expected results
    ASSERT_FALSE(result) << "result expected to fail";
    ASSERT_EQ(result.Error(), ara::per::PerErrc::kIntegrityCorrupted) << "Incorrect error code returned";
}

TEST_F(Redundancy_UT, connectDriverCRCReadSuccess)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, true);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .Times(2)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(4096U)))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    ASSERT_TRUE(RedundancyTestObj.readBlockCrcTable());
}

TEST_F(Redundancy_UT, readSuccess)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, false);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _)).Times(1).WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto readRes = RedundancyTestObj.read(buffer_m, 0, CheckValidity::ENABLE);

    // check expected results
    ASSERT_TRUE(readRes);
    ASSERT_EQ(readRes.Value(), 100U);
}

TEST_F(Redundancy_UT, readInvalidParam)
{
    // test call
    auto readRes = RedundancyTestObj.read(nullptr, 0, CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(readRes);
    ASSERT_EQ(readRes.Error(), PerErrc::kExtParameter);
}

TEST_F(Redundancy_UT, readNoPipeAndDriver)
{
    // test call
    auto readRes = RedundancyTestObj.read(buffer_m, 0, CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(readRes);
    ASSERT_EQ(readRes.Error(), PerErrc::kExtInternal);
}

TEST_F(Redundancy_UT, readPipeFwdSuccess)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, false);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    EXPECT_CALL(*mockPipeRawPtr_m, read(_, _, _)).WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectPipe(std::move(mockPipe_m)));
    auto readRes = RedundancyTestObj.read(buffer_m, 0, CheckValidity::ENABLE);

    // check expected results
    ASSERT_TRUE(readRes);
    ASSERT_EQ(readRes.Value(), 100U);
}

TEST_F(Redundancy_UT, readFails)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, false);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto readRes = RedundancyTestObj.read(buffer_m, 0, CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(readRes);
    ASSERT_EQ(readRes.Error(), PerErrc::kExtInternal);
}

TEST_F(Redundancy_UT, readCRCOpenFilesInfoFails)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, true);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));

    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromError(PerErrc::kExtInternal)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto readRes = RedundancyTestObj.read(buffer_m, 0, CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(readRes);
    ASSERT_EQ(readRes.Error(), ara::per::PerErrc::kIntegrityCorrupted);
}

TEST_F(Redundancy_UT, readCRCOpenCrcTableReadFails)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, true);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));

    utils::pmr::Vector<CIDriver::FileInfo> filesInfo = { { -1 }, { 0 } };
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromValue(filesInfo)));

    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto readRes = RedundancyTestObj.read(buffer_m, 0, CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(readRes);
    ASSERT_EQ(readRes.Error(), ara::per::PerErrc::kIntegrityCorrupted);
}

TEST_F(Redundancy_UT, readCRCMismatchFails)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, true);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));

    utils::pmr::Vector<CIDriver::FileInfo> filesInfo = { { -1 }, { 0 } };
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromValue(filesInfo)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .Times(2)
        .WillOnce(Invoke(crcTableSingleEntryFiller<0x123456789ABCDEFULL>))  // for CRC
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)));    // for original file
    EXPECT_CALL(*mockCrcIfBlkRawPtr_m, calc(_, _, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0xFEDCBA987654321ULL)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto readRes = RedundancyTestObj.read(buffer_m, 0, CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(readRes);
    ASSERT_EQ(readRes.Error(), ara::per::PerErrc::kValidationFailed);
}

TEST_F(Redundancy_UT, readCRCSuccess)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, true);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));

    // fill up CRC
    utils::pmr::Vector<CIDriver::FileInfo> filesInfo = { { -1 }, { 0 } };
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromValue(filesInfo)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .Times(2)
        .WillOnce(Invoke(crcTableSingleEntryFiller<0x123456789ABCDEFULL>))  // for CRC
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)));    // for original file
    EXPECT_CALL(*mockCrcIfBlkRawPtr_m, calc(_, _, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0x123456789ABCDEFULL)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto readRes = RedundancyTestObj.read(buffer_m, 0, CheckValidity::ENABLE);

    // check expected results
    ASSERT_TRUE(readRes);
    ASSERT_EQ(readRes.Value(), 100U);
}

TEST_F(Redundancy_UT, readCRCCalcCRCFails)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, true);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    utils::pmr::Vector<CIDriver::FileInfo> filesInfo = { { -1 }, { 0 } };
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromValue(filesInfo)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .Times(2)
        .WillOnce(Invoke(crcTableSingleEntryFiller<0x123456789ABCDEFULL>))  // for CRC
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)));    // for original file
    EXPECT_CALL(*mockCrcIfBlkRawPtr_m, calc(_, _, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kExtGeneric)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto readRes = RedundancyTestObj.read(buffer_m, 0, CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(readRes);
    ASSERT_EQ(readRes.Error(), ara::per::PerErrc::kValidationFailed);
}

TEST_F(Redundancy_UT, readCRCBlockCRCNotExistsFails)
{
    // CRC table for a block is non existent in the CRC table

    // setup mocks and stubs
    redundancyHelper(0, 0, true);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    utils::pmr::Vector<CIDriver::FileInfo> filesInfo = { { -1 }, { 0 } };
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromValue(filesInfo)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .Times(2)
        .WillOnce(Invoke(crcTableSingleEntryFiller<0x123456789ABCDEFULL>))  // for CRC
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)));    // for original file

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto readRes = RedundancyTestObj.read(
        buffer_m, 1, CheckValidity::ENABLE);  // reading the block for which CRC entry in table does not exist

    // check expected results
    ASSERT_FALSE(readRes);
    ASSERT_EQ(readRes.Error(), ara::per::PerErrc::kValidationFailed);
}

TEST_F(Redundancy_UT, readCRCBlockNotExistsFails)
{
    // often we read the non existent next block to see if the read does not fail but returns with value 0

    // setup mocks and stubs
    redundancyHelper(0, 0, true);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    utils::pmr::Vector<CIDriver::FileInfo> filesInfo = { { -1 }, { 0 } };
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromValue(filesInfo)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .Times(2)
        .WillOnce(Invoke(crcTableSingleEntryFiller<0x123456789ABCDEFULL>))  // for CRC
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(0U)));      // for original file

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto readRes = RedundancyTestObj.read(buffer_m, 1, CheckValidity::ENABLE);  // reading the block for which does not exist

    // check expected results
    ASSERT_TRUE(readRes);
    ASSERT_EQ(readRes.Value(), 0U);
}

TEST_F(Redundancy_UT, readCRCMasterUnreadableFails)
{
    // often we read the non existent next block to see if the read does not fail but returns with value 0

    // setup mocks and stubs
    redundancyHelper(0, 0, true);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    utils::pmr::Vector<CIDriver::FileInfo> filesInfo = { { -1 }, { 0 } };
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromValue(filesInfo)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .Times(2)
        .WillOnce(Invoke(crcTableSingleEntryFiller<0x123456789ABCDEFULL>))  // for CRC
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(
            ara::per::PerErrc::kPhysicalStorageFailure)));  // master copy read failed

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto readRes = RedundancyTestObj.read(buffer_m, 0, CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(readRes);
    ASSERT_EQ(readRes.Error(), ara::per::PerErrc::kValidationFailed);
    // TODO: what is expected kValidationFailed or kPhysicalStorageFailure?
}

TEST_F(Redundancy_UT, readMONFailure)
{
    // setup mocks and stubs
    redundancyHelper(2, 3, false);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));

    // fill up CRC
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .Times(4)
        .WillRepeatedly(Return(ara::core::Result<uint32_t>::FromValue(100U)));  // for original file and N copies
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    EXPECT_CALL(*mockCrcIfElmntRawPtr_m, calc(_, _, _, _))
        .Times(4)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0x1234ULL)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0x5678ULL)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0xDEF0ULL)));

    // test call
    auto readRes = RedundancyTestObj.read(buffer_m, 0, CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(readRes);
    ASSERT_EQ(readRes.Error(), ara::per::PerErrc::kValidationFailed);
}

TEST_F(Redundancy_UT, readMONMasterFailSuccess)
{
    // setup mocks and stubs
    redundancyHelper(2, 3, false);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));

    // fill up CRC
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .Times(4)
        .WillRepeatedly(Return(ara::core::Result<uint32_t>::FromValue(100U)));  // for original file and N copies
    EXPECT_CALL(*mockCrcIfElmntRawPtr_m, calc(_, _, _, _))
        .Times(4)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0xDEF0ULL)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0x9ABCULL)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0xDEF0ULL)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto readRes = RedundancyTestObj.read(buffer_m, 0, CheckValidity::ENABLE);

    // check expected results
    ASSERT_TRUE(readRes);
    ASSERT_TRUE(RedundancyTestObj.m_recoveredFlag);
    ASSERT_EQ(readRes.Value(), 100U);
}

TEST_F(Redundancy_UT, readMONSuccess)
{
    // setup mocks and stubs
    redundancyHelper(2, 3, false);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));

    // fill up CRC
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .Times(4)
        .WillRepeatedly(Return(ara::core::Result<uint32_t>::FromValue(100U)));  // for original file and N copies
    EXPECT_CALL(*mockCrcIfElmntRawPtr_m, calc(_, _, _, _))
        .Times(4)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0x1234ULL)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0x5678ULL)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0x9ABCULL)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0x1234ULL)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto readRes = RedundancyTestObj.read(buffer_m, 0, CheckValidity::ENABLE);

    // check expected results
    ASSERT_TRUE(readRes);
    ASSERT_FALSE(RedundancyTestObj.m_recoveredFlag);
    ASSERT_EQ(readRes.Value(), 100U);
}

TEST_F(Redundancy_UT, readCRCMismatchFailsMONSuccess)
{
    // setup mocks and stubs
    RedundancyTestObj.m_isOpen = true;
    RedundancyTestObj.m_crcEnabled = true;
    RedundancyTestObj.m_redunEnabled = true;
    redundancyHelper(2, 3, true);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));

    EXPECT_CALL(*mockCrcIfBlkRawPtr_m, calc(_, _, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0xFEDCBA987654321ULL)));

    // fill up CRC
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .Times(4)
        .WillRepeatedly(Return(ara::core::Result<uint32_t>::FromValue(100U)));  // for original file and N copies
    EXPECT_CALL(*mockCrcIfElmntRawPtr_m, calc(_, _, _, _))
        .Times(4)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0x1234ULL)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0x5678ULL)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0x9ABCULL)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0x1234ULL)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto readRes = RedundancyTestObj.read(buffer_m, 0, CheckValidity::ENABLE);

    // check expected results
    ASSERT_TRUE(readRes);
    ASSERT_TRUE(RedundancyTestObj.m_recoveredFlag);
    ASSERT_EQ(readRes.Value(), 100U);
}

TEST_F(Redundancy_UT, readMONReadFailRedundantSuccess)
{
    // setup mocks and stubs
    redundancyHelper(2, 3, false);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));

    // fill up CRC
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .Times(4)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(
            ara::per::PerErrc::kPhysicalStorageFailure)))  // master copy read has failed
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(
            ara::per::PerErrc::kPhysicalStorageFailure)))  // one of the redundant copy failed
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)));
    EXPECT_CALL(*mockCrcIfElmntRawPtr_m, calc(_, _, _, _))
        .Times(2)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0x1234ULL)))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0x1234ULL)));  // CRC for N copies

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto readRes = RedundancyTestObj.read(buffer_m, 0, CheckValidity::ENABLE);

    // check expected results
    ASSERT_TRUE(readRes);
    ASSERT_TRUE(RedundancyTestObj.m_recoveredFlag);
    ASSERT_EQ(readRes.Value(), 100U);
}

TEST_F(Redundancy_UT, writeSuccess)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, false);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, write(_, _, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto writeRes = RedundancyTestObj.write(buffer_m, 0, 100, CheckValidity::ENABLE);

    // check expected results
    ASSERT_TRUE(writeRes);
    ASSERT_EQ(writeRes.Value(), 100U);
}

TEST_F(Redundancy_UT, writeInvalidParam)
{
    // test call
    auto writeRes = RedundancyTestObj.write(nullptr, 0, 100, CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(writeRes);
    ASSERT_EQ(writeRes.Error(), PerErrc::kExtParameter);
}

TEST_F(Redundancy_UT, writeNoPipeAndDriver)
{
    // test call
    auto writeRes = RedundancyTestObj.write(buffer_m, 0, 100, CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(writeRes);
    ASSERT_EQ(writeRes.Error(), PerErrc::kExtInternal);
}

TEST_F(Redundancy_UT, writePipeFwdSuccess)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, false);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    EXPECT_CALL(*mockPipeRawPtr_m, write(_, _, _, _)).WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectPipe(std::move(mockPipe_m)));
    auto writeRes = RedundancyTestObj.write(buffer_m, 0, 100, CheckValidity::ENABLE);

    // check expected results
    ASSERT_TRUE(writeRes);
    ASSERT_EQ(writeRes.Value(), 100U);
}

TEST_F(Redundancy_UT, writeFailure)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, false);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, write(_, _, _, _))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto writeRes = RedundancyTestObj.write(buffer_m, 0, 100, CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(writeRes);
    ASSERT_EQ(writeRes.Error(), PerErrc::kExtInternal);
}

TEST_F(Redundancy_UT, writeCRCNewBlockSuccess)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, true);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    utils::pmr::Vector<CIDriver::FileInfo> filesInfo = { { -1 }, { 0 } };
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromValue(filesInfo)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(0U)));  // for reading CRC from meta file, no data in metafile
    EXPECT_CALL(*mockDrvIfRawPtr_m, write(_, _, _, _))
        .Times(2)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(8U)));
    EXPECT_CALL(*mockCrcIfBlkRawPtr_m, calc(_, _, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0x1234ULL)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto writeRes = RedundancyTestObj.write(buffer_m, 0, 100, CheckValidity::ENABLE);

    // check expected results
    ASSERT_TRUE(writeRes);
    ASSERT_EQ(writeRes.Value(), 100U);
}

TEST_F(Redundancy_UT, writeCRCRewriteBlockSuccess)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, true);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    utils::pmr::Vector<CIDriver::FileInfo> filesInfo = { { -1 }, { 0 } };
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromValue(filesInfo)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .Times(1)
        .WillOnce(Invoke(crcTableSingleEntryFiller<0xCDEFULL>));  // for reading CRC from meta file
    EXPECT_CALL(*mockDrvIfRawPtr_m, write(_, _, _, _))
        .Times(2)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(8U)));
    EXPECT_CALL(*mockCrcIfBlkRawPtr_m, calc(_, _, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0x1234ULL)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto writeRes = RedundancyTestObj.write(buffer_m, 0, 100, CheckValidity::ENABLE);

    // check expected results
    ASSERT_TRUE(writeRes);
    ASSERT_EQ(writeRes.Value(), 100U);
}

TEST_F(Redundancy_UT, writeFullCrcBlockSuccess)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, true);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    utils::pmr::Vector<CIDriver::FileInfo> filesInfo = { { -1 }, { 0 } };
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromValue(filesInfo)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .Times(1)
        .WillOnce(Invoke(crcTableSingleEntryFiller<0xCDEFULL>));  // for reading CRC from meta file
    EXPECT_CALL(*mockDrvIfRawPtr_m, write(_, _, _, _))
        .Times(2)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(4096U)));
    EXPECT_CALL(*mockCrcIfBlkRawPtr_m, calc(_, _, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0x1234ULL)));

    // setup the test object ready for a write
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto check = RedundancyTestObj.open(CheckValidity::ENABLE);
    ASSERT_TRUE(check);

    // test call with 512 CRC values
    RedundancyTestObj.m_crcBlockVector = utils::pmr::Vector<uint64_t>(512, 123);  // 512 CRC values of 64b = 4096B
    std::cout << "RedundancyTestObj.m_crcBlockVector.size(): " << RedundancyTestObj.m_crcBlockVector.size() << std::endl;
    auto writeRes = RedundancyTestObj.write(buffer_m, 0, 100, CheckValidity::ENABLE);

    // check expected results
    ASSERT_TRUE(writeRes);
    ASSERT_EQ(writeRes.Value(), 100U);
}

TEST_F(Redundancy_UT, writeCRCOpenFilesInfoFailure)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, true);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromError(PerErrc::kExtInternal)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto writeRes = RedundancyTestObj.write(buffer_m, 0, 100, CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(writeRes);
    ASSERT_EQ(writeRes.Error(), ara::per::PerErrc::kIntegrityCorrupted);
}

TEST_F(Redundancy_UT, writeCRCOpenCrcTableReadFailure)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, true);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    utils::pmr::Vector<CIDriver::FileInfo> filesInfo = { { -1 }, { 0 } };
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromValue(filesInfo)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));  // for reading CRC from meta file

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto writeRes = RedundancyTestObj.write(buffer_m, 0, 100, CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(writeRes);
    ASSERT_EQ(writeRes.Error(), ara::per::PerErrc::kIntegrityCorrupted);
}

TEST_F(Redundancy_UT, writeCRCFailure)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, true);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    utils::pmr::Vector<CIDriver::FileInfo> filesInfo = { { -1 }, { 0 } };
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromValue(filesInfo)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .Times(1)
        .WillOnce(Invoke(crcTableSingleEntryFiller<0xCDEFULL>));  // for reading CRC from meta file
    EXPECT_CALL(*mockDrvIfRawPtr_m, write(_, _, _, _))
        .Times(2)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockCrcIfBlkRawPtr_m, calc(_, _, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0x1234ULL)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto writeRes = RedundancyTestObj.write(buffer_m, 0, 100, CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(writeRes);
    ASSERT_EQ(writeRes.Error(), PerErrc::kExtInternal);
}

TEST_F(Redundancy_UT, writeCRCPartialWriteFailure)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, true);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    utils::pmr::Vector<CIDriver::FileInfo> filesInfo = { { -1 }, { 0 } };
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromValue(filesInfo)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .Times(1)
        .WillOnce(Invoke(crcTableSingleEntryFiller<0xCDEFULL>));  // for reading CRC from meta file
    EXPECT_CALL(*mockDrvIfRawPtr_m, write(_, _, _, _))
        .Times(2)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(1U)));  // write for CRC data expected to write 8 bytes
    EXPECT_CALL(*mockCrcIfBlkRawPtr_m, calc(_, _, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0x1234ULL)));  // computed CRC for wite block

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto writeRes = RedundancyTestObj.write(buffer_m, 0, 100, CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(writeRes);
    ASSERT_EQ(writeRes.Error(), PerErrc::kExtInternal);
}

TEST_F(Redundancy_UT, writeCRCCalcCRCFailure)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, true);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    utils::pmr::Vector<CIDriver::FileInfo> filesInfo = { { -1 }, { 0 } };
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromValue(filesInfo)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .Times(1)
        .WillOnce(Invoke(crcTableSingleEntryFiller<0xCDEFULL>));  // for reading CRC from meta file
    EXPECT_CALL(*mockDrvIfRawPtr_m, write(_, _, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)));
    EXPECT_CALL(*mockCrcIfBlkRawPtr_m, calc(_, _, _, _))
        .Times(1)
        .WillOnce(Return(
            ara::core::Result<uint64_t>::FromError(PerErrc::kExtGeneric)));  // computed CRC for wite block has failed

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto writeRes = RedundancyTestObj.write(buffer_m, 0, 100, CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(writeRes);
    ASSERT_EQ(writeRes.Error(), PerErrc::kExtInternal);
}

TEST_F(Redundancy_UT, writeMONSuccess)
{
    // setup mocks and stubs
    redundancyHelper(2, 3, false);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, write(_, _, _, _))
        .Times(4)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto writeRes = RedundancyTestObj.write(buffer_m, 0, 100, CheckValidity::ENABLE);

    // check expected results
    ASSERT_TRUE(writeRes);
    ASSERT_EQ(writeRes.Value(), 100U);
}

TEST_F(Redundancy_UT, writeMONFailure)
{
    // setup mocks and stubs
    redundancyHelper(2, 3, false);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, write(_, _, _, _))
        .Times(3)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto writeRes = RedundancyTestObj.write(buffer_m, 0, 100, CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(writeRes);
    ASSERT_EQ(writeRes.Error(), PerErrc::kExtInternal);
}

TEST_F(Redundancy_UT, writeMONPartialWriteFailure)
{
    // setup mocks and stubs
    redundancyHelper(2, 3, false);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, write(_, _, _, _))
        .Times(3)
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(
            99U)));  // the entire data was not written into the redundancy, failure

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto writeRes = RedundancyTestObj.write(buffer_m, 0, 100, CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(writeRes);
    ASSERT_EQ(writeRes.Error(), PerErrc::kExtInternal);
}

TEST_F(Redundancy_UT, ioctlPipeFwdSuccess)
{
    // setup mocks and stubs
    EXPECT_CALL(*mockPipeRawPtr_m, ioctl(_, _)).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectPipe(std::move(mockPipe_m)));
    auto ioctlRes = RedundancyTestObj.ioctl(PipeIoctl::SYNC);

    // check expected results
    ASSERT_TRUE(ioctlRes);
}

TEST_F(Redundancy_UT, ioctlDriverSyncSuccess)
{
    // setup mocks and stubs
    EXPECT_CALL(*mockDrvIfRawPtr_m, sync()).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto ioctlRes = RedundancyTestObj.ioctl(PipeIoctl::SYNC);

    // check expected results
    ASSERT_TRUE(ioctlRes);
}

TEST_F(Redundancy_UT, ioctlDriverReopenNullptrFailure)
{
    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto ioctlRes = RedundancyTestObj.ioctl(PipeIoctl::REOPEN, nullptr);

    // check expected results
    ASSERT_FALSE(ioctlRes);
}

TEST_F(Redundancy_UT, ioctlDriverReopenSuccess)
{
    // setup mocks and stubs
    EXPECT_CALL(*mockDrvIfRawPtr_m, reopen(_)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    utils::ExtnOpenMode openMode;
    auto ioctlRes = RedundancyTestObj.ioctl(PipeIoctl::REOPEN, &openMode);

    // check expected results
    ASSERT_TRUE(ioctlRes);
}

TEST_F(Redundancy_UT, ioctlDriverResetSuccess)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, false);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto ioctlRes = RedundancyTestObj.ioctl(PipeIoctl::RESET);

    // check expected results
    ASSERT_TRUE(ioctlRes);
}

TEST_F(Redundancy_UT, ioctlDriverResetCrcSuccess)
{
    // setup mocks and stubs
    redundancyHelper(0, 0, true);
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));

    // fill up CRC
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .WillOnce(Invoke(crcTableSingleEntryFiller<0x123456789ABCDEFULL>));  // for CRC in read CRC table again

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto ioctlRes = RedundancyTestObj.ioctl(PipeIoctl::RESET);

    // check expected results
    ASSERT_TRUE(ioctlRes);
}

TEST_F(Redundancy_UT, ioctlDriverCloseSuccess)
{
    // setup mocks and stubs
    EXPECT_CALL(*mockDrvIfRawPtr_m, close()).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto ioctlRes = RedundancyTestObj.ioctl(PipeIoctl::CLOSE);

    // check expected results
    ASSERT_TRUE(ioctlRes);
}

TEST_F(Redundancy_UT, ioctlDriverInvalidCmdFails)
{
    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto ioctlRes = RedundancyTestObj.ioctl(PipeIoctl(100));  // invalid ioctl cmd

    // check expected results
    ASSERT_FALSE(ioctlRes);
    ASSERT_EQ(ioctlRes.Error(), PerErrc::kExtInternal);
}

TEST_F(Redundancy_UT, ioctlNoPipeAndDriverFails)
{
    // test call
    auto ioctlRes = RedundancyTestObj.ioctl(PipeIoctl::SYNC);

    // check expected results
    ASSERT_FALSE(ioctlRes);
    ASSERT_EQ(ioctlRes.Error(), PerErrc::kExtInternal);
}

TEST_F(Redundancy_UT, seekPipeSuccess)
{
    // setup mocks and stubs
    EXPECT_CALL(*mockPipeRawPtr_m, seek_p(_)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectPipe(std::move(mockPipe_m)));
    auto seekRes = RedundancyTestObj.seek_p(0);

    // check expected results
    ASSERT_TRUE(seekRes);
}

TEST_F(Redundancy_UT, seekDriverSuccess)
{
    // setup mocks and stubs
    EXPECT_CALL(*mockDrvIfRawPtr_m, seek(_)).Times(1).WillOnce(Return(ara::core::Result<void>::FromValue()));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto seekRes = RedundancyTestObj.seek_p(0);

    // check expected results
    ASSERT_TRUE(seekRes);
}

TEST_F(Redundancy_UT, seekNoPipeAndDriverFails)
{
    // test call
    auto seekRes = RedundancyTestObj.seek_p(0);

    // check expected results
    ASSERT_FALSE(seekRes);
    ASSERT_EQ(seekRes.Error(), PerErrc::kExtInternal);
}

TEST_F(Redundancy_UT, tellPipeSuccess)
{
    // setup mocks and stubs
    EXPECT_CALL(*mockPipeRawPtr_m, tell_p()).Times(1).WillOnce(Return(ara::core::Result<uint32_t>::FromValue(10U)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectPipe(std::move(mockPipe_m)));
    auto tellRes = RedundancyTestObj.tell_p();

    // check expected results
    ASSERT_TRUE(tellRes);
    ASSERT_EQ(tellRes.Value(), 10U);
}

TEST_F(Redundancy_UT, tellDriverSuccess)
{
    // setup mocks and stubs
    EXPECT_CALL(*mockDrvIfRawPtr_m, tell()).Times(1).WillOnce(Return(ara::core::Result<uint32_t>::FromValue(10U)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto tellRes = RedundancyTestObj.tell_p();

    // check expected results
    ASSERT_TRUE(tellRes);
    ASSERT_EQ(tellRes.Value(), 10U);
}

TEST_F(Redundancy_UT, tellNoPipeAndDriverFails)
{
    // test call
    auto tellRes = RedundancyTestObj.tell_p();

    // check expected results
    ASSERT_FALSE(tellRes);
    ASSERT_EQ(tellRes.Error(), PerErrc::kExtInternal);
}

// cover untestable part in private member functions

TEST_F(Redundancy_UT, checkBlockCrcElementCrcNullFails)
{
    auto crcRes = ara::core::Result<uint64_t>::FromValue(0U);

    // test call
    auto blockCrcRes = RedundancyTestObj.checkBlockCrc(buffer_m, 0, ara::core::Result<uint32_t>::FromValue(0U), crcRes);

    // check expected results
    ASSERT_FALSE(blockCrcRes);
    ASSERT_EQ(blockCrcRes.Error(), PerErrc::kExtInternal);
}

TEST_F(Redundancy_UT, checkBlockMOutOfNBlockCrcNullFails)
{
    // test call
    auto blockMonRes = RedundancyTestObj.checkBlockMOutOfN(buffer_m, 0, ara::core::Result<uint64_t>::FromValue(0U));

    // check expected results
    ASSERT_FALSE(blockMonRes);
    ASSERT_EQ(blockMonRes.Error(), PerErrc::kExtInternal);
}

TEST_F(Redundancy_UT, writeBlockCrcElementCrcNullFails)
{
    // test call
    auto blockCrcRes = RedundancyTestObj.writeBlockCrc(buffer_m, 0, 0);

    // check expected results
    ASSERT_FALSE(blockCrcRes);
    ASSERT_EQ(blockCrcRes.Error(), PerErrc::kExtInternal);
}

TEST_F(Redundancy_UT, checkIntegrityGetFilesInfoFails)
{
    // prepare and expect
    RedundancyTestObj.m_crcEnabled = false;
    RedundancyTestObj.m_redunM = 3;
    RedundancyTestObj.m_redunN = 5;

    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(
            Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromError(PerErrc::kIntegrityCorrupted)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto integrityResult = RedundancyTestObj.checkIntegrity(CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(integrityResult);
}

TEST_F(Redundancy_UT, checkIntegrityMasterMissingFailsWithCheckValidityEnable)
{
    // prepare and expect
    RedundancyTestObj.m_crcEnabled = true;
    RedundancyTestObj.m_redunM = 3;
    RedundancyTestObj.m_redunN = 5;

    utils::pmr::Vector<CIDriver::FileInfo> filesInfo = { { -1 }, { 1 }, { 2 }, { 3 }, { 4 }, { 5 } };
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromValue(filesInfo)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto integrityResult = RedundancyTestObj.checkIntegrity(CheckValidity::ENABLE);

    // check expected results
    ASSERT_TRUE(integrityResult);
}

TEST_F(Redundancy_UT, checkIntegrityMasterMissingFailsWithCheckValiditySkip)
{
    // prepare and expect
    RedundancyTestObj.m_crcEnabled = true;
    RedundancyTestObj.m_redunM = 3;
    RedundancyTestObj.m_redunN = 5;

    utils::pmr::Vector<CIDriver::FileInfo> filesInfo = { { -1 }, { 1 }, { 2 }, { 3 }, { 4 }, { 5 } };
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromValue(filesInfo)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto integrityResult = RedundancyTestObj.checkIntegrity(CheckValidity::SKIP);

    // check expected results
    ASSERT_TRUE(integrityResult);
}

TEST_F(Redundancy_UT, checkIntegrityCrcMissingFailsWithCheckValidityEnable)
{
    // prepare and expect
    RedundancyTestObj.m_crcEnabled = true;
    RedundancyTestObj.m_redunM = 3;
    RedundancyTestObj.m_redunN = 5;

    utils::pmr::Vector<CIDriver::FileInfo> filesInfo = { { 0 }, { 1 }, { 2 }, { 3 }, { 4 }, { 5 } };
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromValue(filesInfo)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto integrityResult = RedundancyTestObj.checkIntegrity(CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(integrityResult);
}

TEST_F(Redundancy_UT, checkIntegrityCrcMissingFailsWithCheckValiditySkip)
{
    // prepare and expect
    RedundancyTestObj.m_crcEnabled = true;
    RedundancyTestObj.m_redunM = 3;
    RedundancyTestObj.m_redunN = 5;

    utils::pmr::Vector<CIDriver::FileInfo> filesInfo = { { 0 }, { 1 }, { 2 }, { 3 }, { 4 }, { 5 } };
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromValue(filesInfo)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto integrityResult = RedundancyTestObj.checkIntegrity(CheckValidity::SKIP);

    // check expected results
    ASSERT_TRUE(integrityResult);
}

TEST_F(Redundancy_UT, checkIntegrityNoMinimumCopiesFails)
{
    // prepare and expect
    RedundancyTestObj.m_crcEnabled = true;
    RedundancyTestObj.m_redunM = 3;
    RedundancyTestObj.m_redunN = 5;

    utils::pmr::Vector<CIDriver::FileInfo> filesInfo = { { -1 }, { 0 }, { 1 } };
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromValue(filesInfo)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto integrityResult = RedundancyTestObj.checkIntegrity(CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(integrityResult);
}

TEST_F(Redundancy_UT, checkIntegrityMinimumCopiesSuccess)
{
    // prepare and expect
    RedundancyTestObj.m_crcEnabled = true;
    RedundancyTestObj.m_redunM = 3;
    RedundancyTestObj.m_redunN = 5;

    utils::pmr::Vector<CIDriver::FileInfo> filesInfo = { { -1 }, { 0 }, { 2 }, { 4 } };
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromValue(filesInfo)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto integrityResult = RedundancyTestObj.checkIntegrity(CheckValidity::ENABLE);

    // check expected results
    ASSERT_TRUE(integrityResult);
}

TEST_F(Redundancy_UT, checkIntegrityInvalidFilesFails)
{
    // prepare and expect
    RedundancyTestObj.m_crcEnabled = true;
    RedundancyTestObj.m_redunM = 3;
    RedundancyTestObj.m_redunN = 5;

    utils::pmr::Vector<CIDriver::FileInfo> filesInfo = { { -1 }, { 0 }, { 2 }, { 4 }, { 6 } };
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromValue(filesInfo)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto integrityResult = RedundancyTestObj.checkIntegrity(CheckValidity::ENABLE);

    // check expected results
    ASSERT_FALSE(integrityResult);
}

TEST_F(Redundancy_UT, checkIntegrityAllFilesExistSuccess)
{
    // prepare and expect
    RedundancyTestObj.m_crcEnabled = true;
    RedundancyTestObj.m_redunM = 3;
    RedundancyTestObj.m_redunN = 5;

    utils::pmr::Vector<CIDriver::FileInfo> filesInfo = { { -1 }, { 0 }, { 1 }, { 2 }, { 3 }, { 4 }, { 5 } };
    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromValue(filesInfo)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto integrityResult = RedundancyTestObj.checkIntegrity(CheckValidity::ENABLE);

    // check expected results
    ASSERT_TRUE(integrityResult);
}

TEST_F(Redundancy_UT, openAlreadyDone)
{
    RedundancyTestObj.m_isOpen = true;
    auto check = RedundancyTestObj.open(CheckValidity::ENABLE);
    ASSERT_TRUE(check);
}

TEST_F(Redundancy_UT, openRaiseCondition)
{
    RedundancyTestObj.m_isOpen = false;
    LockGuardFunctionPointer = [](void* arg) {
        auto kvsRedundancy = reinterpret_cast<Redundancy*>(arg);
        kvsRedundancy->m_isOpen = true;
    };
    LockGuardFunctionArg = reinterpret_cast<void*>(&RedundancyTestObj);
    auto check = RedundancyTestObj.open(CheckValidity::ENABLE);
    ASSERT_TRUE(check);
}

TEST_F(Redundancy_UT, recover_invalid_block)
{
    // test call
    auto readRes = RedundancyTestObj.recover(nullptr, 0);

    // check expected results
    ASSERT_FALSE(readRes);
    ASSERT_EQ(readRes.Error(), PerErrc::kExtParameter);
}

TEST_F(Redundancy_UT, recover_open_fails)
{
    // test setup
    RedundancyTestObj.m_crcEnabled = true;
    RedundancyTestObj.m_redunEnabled = false;

    EXPECT_CALL(*mockDrvIfRawPtr_m, getFilesInfo())
        .WillOnce(
            Return(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>::FromError(PerErrc::kIntegrityCorrupted)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto readRes = RedundancyTestObj.recover(buffer_m, 0);

    // check expected results
    ASSERT_FALSE(readRes);
    ASSERT_EQ(readRes.Error(), ara::per::PerErrc::kIntegrityCorrupted);
}

TEST_F(Redundancy_UT, recover_implicit_recovery)
{
    // test setup
    RedundancyTestObj.m_isOpen = true;

    EXPECT_CALL(*mockPipeRawPtr_m, read(_, _, _)).WillOnce(Return(ara::core::Result<uint32_t>::FromValue(100U)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectPipe(std::move(mockPipe_m)));
    auto readRes = RedundancyTestObj.recover(buffer_m, 0);

    // check expected results
    ASSERT_TRUE(readRes);
    ASSERT_EQ(readRes.Value(), 100U);
}

TEST_F(Redundancy_UT, recover_redundancy_not_configured)
{
    // test setup
    RedundancyTestObj.m_isOpen = true;
    RedundancyTestObj.m_crcEnabled = true;
    RedundancyTestObj.m_redunEnabled = false;

    EXPECT_CALL(*mockPipeRawPtr_m, read(_, _, _))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.connectPipe(std::move(mockPipe_m)));
    auto readRes = RedundancyTestObj.recover(buffer_m, 0);

    // check expected results
    ASSERT_FALSE(readRes);
    ASSERT_EQ(readRes.Error(), PerErrc::kExtInternal);
}

TEST_F(Redundancy_UT, recover_m_elementCrc_failed)
{
    // test setup
    RedundancyTestObj.m_isOpen = true;
    RedundancyTestObj.m_crcEnabled = true;
    RedundancyTestObj.m_redunEnabled = true;

    redundancyHelper(0, 0, false);
    EXPECT_CALL(*mockPipeRawPtr_m, read(_, _, _))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    ASSERT_TRUE(RedundancyTestObj.connectPipe(std::move(mockPipe_m)));
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto readRes = RedundancyTestObj.recover(buffer_m, 0);

    // check expected results
    ASSERT_FALSE(readRes);
    ASSERT_EQ(readRes.Error(), PerErrc::kExtInternal);
}

TEST_F(Redundancy_UT, recover_m_dbdriver_read_failed)
{
    // test setup
    RedundancyTestObj.m_isOpen = true;
    RedundancyTestObj.m_crcEnabled = true;
    RedundancyTestObj.m_redunEnabled = true;

    redundancyHelper(1, 1, true);
    EXPECT_CALL(*mockPipeRawPtr_m, read(_, _, _))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    ASSERT_TRUE(RedundancyTestObj.connectPipe(std::move(mockPipe_m)));
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto readRes = RedundancyTestObj.recover(buffer_m, 0);

    // check expected results
    ASSERT_FALSE(readRes);
    ASSERT_EQ(readRes.Error(), ara::per::PerErrc::kValidationFailed);
}

TEST_F(Redundancy_UT, recover_outOfBoundBlock)
{
    // test setup
    RedundancyTestObj.m_isOpen = true;
    RedundancyTestObj.m_crcEnabled = true;
    RedundancyTestObj.m_redunEnabled = true;

    redundancyHelper(1, 1, true);
    EXPECT_CALL(*mockPipeRawPtr_m, read(_, _, _))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    ASSERT_TRUE(RedundancyTestObj.connectPipe(std::move(mockPipe_m)));
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto readRes = RedundancyTestObj.recover(buffer_m, 1);

    // check expected results
    ASSERT_FALSE(readRes);
    ASSERT_EQ(readRes.Error(), ara::per::PerErrc::kValidationFailed);
}

TEST_F(Redundancy_UT, recover_redundant_crc_match_not_found)
{
    // test setup
    RedundancyTestObj.m_isOpen = true;
    RedundancyTestObj.m_crcEnabled = true;
    RedundancyTestObj.m_redunEnabled = true;
    RedundancyTestObj.m_crcBlockVector.push_back(0xFEDCBA987654321ULL);

    redundancyHelper(2, 2, true);
    EXPECT_CALL(*mockPipeRawPtr_m, read(_, _, _))
        .WillOnce(Return(Result<uint32_t>::FromError(PerErrc::kExtInternal)));  // master read fails
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .Times(4)
        .WillOnce(Return(Result<uint32_t>::FromError(PerErrc::kExtInternal)))  // file 1 read in checkBlockCrc fails
        .WillOnce(Return(Result<uint32_t>::FromValue(21U)))                    // file 2 read in checkBlockCrc succeeds
        .WillOnce(Return(Result<uint32_t>::FromError(PerErrc::kExtInternal)))  // file 2 read in checkBlockMOutOfN fails
        .WillOnce(Return(Result<uint32_t>::FromValue(21U)));  // file 2 read in checkBlockMOutOfN succeeds

    EXPECT_CALL(*mockCrcIfBlkRawPtr_m, calc(_, _, _, _))
        .WillOnce(Return(Result<uint64_t>::FromValue(0x0123456789ABCDEFULL)));  // invalid crc for file 2

    // test call
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    ASSERT_TRUE(RedundancyTestObj.connectPipe(std::move(mockPipe_m)));
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto readRes = RedundancyTestObj.recover(buffer_m, 0);

    // check expected results
    ASSERT_FALSE(readRes);
    ASSERT_EQ(readRes.Error(), PerErrc::kValidationFailed);
}

TEST_F(Redundancy_UT, recover_redundant_crcmatch_found)
{
    // test setup
    RedundancyTestObj.m_isOpen = true;
    RedundancyTestObj.m_crcEnabled = true;
    RedundancyTestObj.m_redunEnabled = true;
    RedundancyTestObj.m_crcBlockVector.push_back(0xFEDCBA987654321ULL);

    redundancyHelper(1, 1, true);
    EXPECT_CALL(*mockPipeRawPtr_m, read(_, _, _))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromError(PerErrc::kExtInternal)));  // master read fails
    EXPECT_CALL(*mockDrvIfRawPtr_m, read(_, _, _))
        .WillOnce(Return(ara::core::Result<uint32_t>::FromValue(40U)));  // redundant file read succeeds

    EXPECT_CALL(*mockCrcIfBlkRawPtr_m, calc(_, _, _, _))
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0xFEDCBA987654321ULL)));

    // test call
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    ASSERT_TRUE(RedundancyTestObj.connectPipe(std::move(mockPipe_m)));
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));
    auto readRes = RedundancyTestObj.recover(buffer_m, 0);

    // check expected results
    ASSERT_TRUE(readRes);
    ASSERT_EQ(readRes.Value(), 40U);
}

/// @brief getRecoveredFlag, flag is true
///
TEST_F(Redundancy_UT, getRecoveredFlagisTrue)
{
    // test setup
    RedundancyTestObj.m_recoveredFlag = true;
    auto result = RedundancyTestObj.getRecoveredFlag();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), true);
}

/// @brief getRecoveredFlag, flag is false
///
TEST_F(Redundancy_UT, getRecoveredFlagisFalse)
{
    // test setup
    RedundancyTestObj.m_recoveredFlag = false;
    auto result = RedundancyTestObj.getRecoveredFlag();
    ASSERT_TRUE(result);
    EXPECT_EQ(result.Value(), false);
}

/// @brief clearRecoveredFlag
///
TEST_F(Redundancy_UT, clearRecoveredFlag)
{
    // test setup
    RedundancyTestObj.m_recoveredFlag = true;
    auto result = RedundancyTestObj.clearRecoveredFlag();
    ASSERT_TRUE(result);
    EXPECT_EQ(RedundancyTestObj.m_recoveredFlag, false);
}

/// @brief writeBlockCrc test for write bytes overflow case
///
TEST_F(Redundancy_UT, writeBlockCrcWriteBytesOverflow)
{
    Redundancy testObject { allocator };

    // setup mocks and stubs
    redundancyHelper(2, 3, true);

    ASSERT_TRUE(testObject.parseConfig(config::FileStorage(utils::mocked)));

    testObject.m_isOpen = true;
    testObject.m_crcEnabled = true;
    testObject.m_redunEnabled = true;

    EXPECT_CALL(*mockCrcIfBlkRawPtr_m, calc(_, _, _, _))
        .Times(1)
        .WillOnce(Return(ara::core::Result<uint64_t>::FromValue(0xFEDCBA987654321ULL)));

    std::use_stub = true;
    stub_limit_max_value = 1;
    uint64_t buffer = 0xFFFFFFFFFFFFFFFFU;
    auto blockCrcRes = testObject.writeBlockCrc(reinterpret_cast<uint8_t*>(&buffer), 0, 8);
    ASSERT_FALSE(blockCrcRes);
    ASSERT_EQ(blockCrcRes.Error(), PerErrc::kExtArithmeticOverflow);
    std::use_stub = false;
}

/// @brief checkintegrity test for m_redunN overflow case
///
TEST_F(Redundancy_UT, checkintegrityRedunNOverflow)
{
    Redundancy testObject { allocator };

    // setup mocks and stubs
    redundancyHelper(2, 3, true);

    ASSERT_TRUE(testObject.parseConfig(config::FileStorage(utils::mocked)));

    testObject.m_isOpen = true;
    testObject.m_crcEnabled = true;
    testObject.m_redunEnabled = true;
    testObject.m_redunN = 1;

    std::use_stub = true;
    stub_limit_max_value = 0;
    auto result = testObject.checkIntegrity(CheckValidity::ENABLE);
    ASSERT_FALSE(result);
    std::use_stub = false;
}

// Test implicitRecovery directly to simplify setting the test object's m_elementCrc pointer to nullptr
TEST_F(Redundancy_UT, implicitRecovery_m_elementCrc_nullptr)
{
    // test setup
    RedundancyTestObj.m_isOpen = true;
    RedundancyTestObj.m_crcEnabled = true;
    RedundancyTestObj.m_redunEnabled = true;

    redundancyHelper(1, 1, true);

    // setup the object
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    ASSERT_TRUE(RedundancyTestObj.connectPipe(std::move(mockPipe_m)));
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));

    // Cache m_elementCrc
    auto tmpCrc = RedundancyTestObj.m_elementCrc;
    RedundancyTestObj.m_elementCrc = nullptr;

    // test call
    auto res = RedundancyTestObj.implicitRecovery(buffer_m, 0, Result<uint32_t>::FromValue(0U));

    // check expected results
    ASSERT_FALSE(res);
    ASSERT_EQ(res.Error(), PerErrc::kExtInternal);

    // Set m_elementCrc back to the original object
    RedundancyTestObj.m_elementCrc = tmpCrc;
}

// Test implicitRecovery directly to simplify setting the test object's m_blockCrc pointer to nullptr
TEST_F(Redundancy_UT, implicitRecovery_m_blockCrc_nullptr)
{
    // test setup
    RedundancyTestObj.m_isOpen = true;
    RedundancyTestObj.m_crcEnabled = true;
    RedundancyTestObj.m_redunEnabled = true;

    redundancyHelper(1, 1, true);

    // setup the object
    ASSERT_TRUE(RedundancyTestObj.parseConfig(config::FileStorage(utils::mocked)));
    ASSERT_TRUE(RedundancyTestObj.connectPipe(std::move(mockPipe_m)));
    ASSERT_TRUE(RedundancyTestObj.connectDriver(mockDrvIf_m));

    // Cache m_blockCrc
    auto tmpCrc = RedundancyTestObj.m_blockCrc;
    RedundancyTestObj.m_blockCrc = nullptr;

    // test call
    auto res = RedundancyTestObj.implicitRecovery(buffer_m, 0, Result<uint32_t>::FromValue(0U));

    // check expected results
    ASSERT_FALSE(res);
    ASSERT_EQ(res.Error(), PerErrc::kExtInternal);

    // Set m_blockCrc back to the original object
    RedundancyTestObj.m_blockCrc = tmpCrc;
}

}  //namespace redundancy_ut

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
