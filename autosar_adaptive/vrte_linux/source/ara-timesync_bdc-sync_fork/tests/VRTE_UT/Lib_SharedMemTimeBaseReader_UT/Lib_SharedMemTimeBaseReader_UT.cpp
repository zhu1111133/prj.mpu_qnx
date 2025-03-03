// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022-2023 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
#include <gtest/gtest.h>
#include <sys/mman.h>

#include <cstring>
#include <mutex>

#include "ara/core/abort.h"
#include "ara/core/span.h"
#include "ara/core/utility.h"
#define private public
#include "internal/SharedMemTimeBaseReader.h"
#include "internal/SharedMemTimeBaseWriter.h"
#include "internal/TsyncConfigTypes.h"
#undef private
#include "matcher_operators.h"
#include "mocks/include/SysCallsReadWriteLockMock.h"
#include "mocks/include/SysCallsShMemMock.h"

using ara::core::Byte;
using ara::core::Span;
using namespace ara::tsync;
std::unique_ptr<SysCallsShMemMock> ara::tsync::shared_mem_mock;
std::unique_ptr<SysCallsReadWriteLockMock> ara::tsync::rw_lock_mock;


class SharedMemTimeBaseReaderTestFixture : public ::testing::Test {
   public:
    static const int32_t EXIT_CODE;

   protected:
    void SetUp() override {
        tb_reader_ = std::make_unique<SharedMemTimeBaseReader>(shared_mem_name_);
        shared_mem_mock = std::make_unique<SysCallsShMemMock>();
        rw_lock_mock = std::make_unique<SysCallsReadWriteLockMock>();

        // Setup default expectations for success cases
        ON_CALL(*shared_mem_mock, OsShmOpen(::testing::_, ::testing::_, ::testing::_))
            .WillByDefault(::testing::Return(32768));
        ON_CALL(*shared_mem_mock, OsFtruncate(::testing::_, ::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*shared_mem_mock,
                OsMmap(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
            .WillByDefault(::testing::Return(mem_region_));
        ON_CALL(*shared_mem_mock, OsClose(::testing::_)).WillByDefault(::testing::Return(0));

        // install abort handler for our death tests
        ara::core::SetAbortHandler(&AbortHandler);
        // As we use here singleton mock object, clear expectations after each test
        ::testing::Mock::AllowLeak(shared_mem_mock.get());
    }

    void TearDown() override {
        tb_reader_.reset();
        shared_mem_mock.reset();
        rw_lock_mock.reset();

        ara::core::SetAbortHandler(nullptr);
    }

    static void AbortHandler() noexcept {
        // the mock has to be reset here, otherwise the expectations for our death tests
        // will never be met/evaluated.
        shared_mem_mock.reset();
        rw_lock_mock.reset();
        std::exit(EXIT_CODE);
    }

    std::string shared_mem_name_ = "/test";
    uint8_t mem_region_[4096];
    std::unique_ptr<SharedMemTimeBaseReader> tb_reader_;
};

template <class Type>
class SharedMemTimeBaseReaderReadComplexTypeTestFixture : public SharedMemTimeBaseReaderTestFixture {
   protected:
    Type struct_;
    Type read_data_;
};


template <class Type>
class SharedMemTimeBaseReaderReadConfigTypeTestFixture : public SharedMemTimeBaseReaderTestFixture {
   protected:
    Type struct_;
    Type read_data_;
};

template <class Type>
class SharedMemTimeBaseReaderReadTestFixture : public SharedMemTimeBaseReaderTestFixture {
   protected:
    Type value_ = 42;
    Type read_value_ = 0;
};

const int32_t SharedMemTimeBaseReaderTestFixture::EXIT_CODE = 42;

using ReadComplexTypes = ::testing::Types<TSync_TimeStampType, TSync_UserDataType, TSync_VirtualLocalTimeType>;
TYPED_TEST_SUITE(SharedMemTimeBaseReaderReadComplexTypeTestFixture, ReadComplexTypes);

using ReadConfigTypes = ::testing::Types<TsyncConsumerConfig, TsyncProviderConfig>;
TYPED_TEST_SUITE(SharedMemTimeBaseReaderReadConfigTypeTestFixture, ReadConfigTypes);


using ReadTypes =
    ::testing::Types<float, double, int8_t, int16_t, int32_t, int64_t, uint8_t, uint16_t, uint32_t, uint64_t>;
TYPED_TEST_SUITE(SharedMemTimeBaseReaderReadTestFixture, ReadTypes);

namespace testing {
namespace lib_sharedmemtimebasereader_ut {

// Test whether Open will open shared memory in case of success case.
TEST_F(SharedMemTimeBaseReaderTestFixture, Open_SuccessCase_OpenSharedMem) {
    // Act and assert
    EXPECT_NO_THROW(tb_reader_->Open());
}

// Test whether Open will open shared memory in case of success case.
TEST_F(SharedMemTimeBaseReaderTestFixture, Open_AlreadyOpened_WillNotOpenSharedMemory) {
    // Arrange
    tb_reader_->Open();

    EXPECT_CALL(*shared_mem_mock, OsShmOpen(::testing::_, ::testing::_, ::testing::_)).Times(0);

    // Act and assert
    tb_reader_->Open();
}

// Test whether Open will abort in case if shm_open will fail and returns -1.
TEST_F(SharedMemTimeBaseReaderTestFixture, Open_FailedToOpenSharedMemory_Aborts) {
    // Arrange
    ASSERT_EXIT(
        {
            EXPECT_CALL(*shared_mem_mock, OsShmOpen(::testing::_, ::testing::_, ::testing::_))
                .WillOnce(::testing::Return(-1));

            // Act
            tb_reader_->Open();
        },
        ::testing::ExitedWithCode(EXIT_CODE), "Unable to open shared memory file");
}

// Test whether Open will abort in case if the first call to mmap fails and returns nullptr.
TEST_F(SharedMemTimeBaseReaderTestFixture, Open_MmapProtWriteReturnsNullPtr_Aborts) {
    // Arrange
    ASSERT_EXIT(
        {
            EXPECT_CALL(*shared_mem_mock,
                        OsMmap(::testing::_, ::testing::_, PROT_WRITE, ::testing::_, ::testing::_, ::testing::_))
                .WillOnce(::testing::Return(nullptr));

            // Act
            tb_reader_->Open();
        },
        ::testing::ExitedWithCode(EXIT_CODE), "OsMmap failed");
}

// Test whether Open will abort in case if the second call to mmap fails and returns nullptr.
TEST_F(SharedMemTimeBaseReaderTestFixture, Open_MmapProtReadReturnsNullPtr_Aborts) {
    // Arrange
    ASSERT_EXIT(
        {
            EXPECT_CALL(*shared_mem_mock,
                        OsMmap(::testing::_, ::testing::_, PROT_READ, ::testing::_, ::testing::_, ::testing::_))
                .WillOnce(::testing::Return(nullptr));

            // Act
            tb_reader_->Open();
        },
        ::testing::ExitedWithCode(EXIT_CODE), "OsMmap failed");
}

// Test whether Close will output message to stderr if munmap fails
TEST_F(SharedMemTimeBaseReaderTestFixture, Close_MunmapFails_OutputsError) {
    // Arrange
    tb_reader_->Open();
    testing::internal::CaptureStderr();
    EXPECT_CALL(*shared_mem_mock, OsMunmap(::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(-1));

    // Act
    tb_reader_->Close();

    // Assert
    auto output = testing::internal::GetCapturedStderr();
    EXPECT_THAT(output, ::testing::MatchesRegex(".*munmap failed with.*"));
}

// Test whether GetName will return correct name of shared memory name.
TEST_F(SharedMemTimeBaseReaderTestFixture, GetName_SucessCase_ReturnCorrectName) {
    // Act
    auto name = tb_reader_->GetName();

    // Assert
    ASSERT_EQ(name, shared_mem_name_);
}

// Test whether GetState will return correct state of shared memory.
TEST_F(SharedMemTimeBaseReaderTestFixture, GetState_MemoryNotOpened_ReturnCorrectState) {
    // Act
    auto res = tb_reader_->GetState();

    // Assert
    ASSERT_EQ(res, ITimeBaseAccessor::State::Closed);
}

// Test whether GetState will return correct state of shared memory after open call.
TEST_F(SharedMemTimeBaseReaderTestFixture, GetState_MemoryOpened_ReturnCorrectState) {
    // Arrange
    tb_reader_->Open();

    // Act
    auto res = tb_reader_->GetState();

    // Assert
    ASSERT_EQ(res, ITimeBaseAccessor::State::Open);
}

// Test whether Skip returns false in case memory not opened yet.
TEST_F(SharedMemTimeBaseReaderTestFixture, Skip_MemoryNotOpened_ReturnFalse) {
    // Act
    auto res = tb_reader_->Skip(10);

    // Assert
    ASSERT_EQ(res, false);
}

// Test whether Skip returns true and increments offset if the memory was opened.
TEST_F(SharedMemTimeBaseReaderTestFixture, Skip_MemoryOpened_IncrementOffset) {
    // Arrange
    tb_reader_->Open();
    std::size_t initial_offset = sizeof(TsyncReadWriteLock);
    std::size_t skip_bytes_count = 10;
    uint8_t test = 42;
    uint8_t read_data = 0;
    mem_region_[initial_offset + skip_bytes_count] = test;

    // Act
    auto res = tb_reader_->Skip(skip_bytes_count);
    tb_reader_->Read(read_data);

    // Assert
    ASSERT_EQ(res, true);
    ASSERT_EQ(read_data, test);
}

// Test that an empty span can be read successfully
TEST_F(SharedMemTimeBaseReaderTestFixture, Read_EmptySpan_Succeeds) {
    // Arrange
    tb_reader_->Open();

    // set size of span
    mem_region_[sizeof(pthread_rwlock_t)] = 0;

    // Act
    tb_reader_->lock();
    Span<const Byte> span;
    auto res = tb_reader_->Read(span);
    tb_reader_->unlock();

    // Assert
    ASSERT_TRUE(res);
    ASSERT_EQ(span.size(), 0);
}

// Test that a span can be read successfully
TEST_F(SharedMemTimeBaseReaderTestFixture, Read_Span_Succeeds) {
    // Arrange
    tb_reader_->Open();
    static constexpr uint8_t span_size = 3;

    // set size of span
    mem_region_[sizeof(pthread_rwlock_t)] = span_size;
    // set span data
    mem_region_[sizeof(pthread_rwlock_t) + 1] = 1;
    mem_region_[sizeof(pthread_rwlock_t) + 2] = 2;
    mem_region_[sizeof(pthread_rwlock_t) + 3] = 3;

    // Act
    tb_reader_->lock();
    Span<const Byte> span;
    auto res = tb_reader_->Read(span);
    tb_reader_->unlock();

    // Assert
    ASSERT_TRUE(res);
    ASSERT_EQ(span.size(), span_size);
    uint8_t *p = &mem_region_[0] + sizeof(pthread_rwlock_t) + 1;

    for (auto b : span) {
        ASSERT_EQ(static_cast<uint32_t>(*p), static_cast<uint32_t>(static_cast<uint8_t>(b)));
        ++p;
    }
}

// Test that a zero copy in place read succeeds
TEST_F(SharedMemTimeBaseReaderTestFixture, Read_ZeroCopy_Succeeds) {
    // Arrange
    tb_reader_->Open();
    uint8_t data[]{1, 9, 4, 7, 43};

    std::memcpy(&mem_region_[sizeof(pthread_rwlock_t)], data, sizeof(data));

    // Act
    tb_reader_->lock();
    void *p;
    auto res = tb_reader_->Read(&p, sizeof(data));
    tb_reader_->unlock();

    // Assert
    ASSERT_TRUE(res);
    ASSERT_EQ(p, &mem_region_[sizeof(pthread_rwlock_t)]);

    uint8_t *pb = static_cast<uint8_t *>(p);

    for (auto b : data) {
        ASSERT_EQ(b, *pb);
        ++pb;
    }
}

// Test whether Read is capable to read plain data types.
TYPED_TEST(SharedMemTimeBaseReaderReadTestFixture, Read_CorrectData_ReturnCorrectData) {
    // Arrange
    this->tb_reader_->Open();
    std::size_t offset = sizeof(pthread_rwlock_t);
    memcpy(&this->mem_region_[offset], &this->value_, sizeof(this->value_));

    // Act
    this->tb_reader_->lock();
    auto res = this->tb_reader_->Read(this->read_value_);
    this->tb_reader_->unlock();

    // Assert
    ASSERT_EQ(res, true);
    ASSERT_EQ(this->read_value_, this->value_);
}

// Test whether Read for complex data types returns false if memory was not opened before.
TYPED_TEST(SharedMemTimeBaseReaderReadComplexTypeTestFixture, Read_MemoryNotOpened_ReturnFalse) {
    // Act
    auto res = this->tb_reader_->Read(this->struct_);

    // Assert
    ASSERT_EQ(res, false);
}

// Test whether Read for complex data types returns true and correct data in case memory was opened before.
TYPED_TEST(SharedMemTimeBaseReaderReadComplexTypeTestFixture, Read_MemoryOpened_ReturnCorrectData) {
    // Arrange
    this->tb_reader_->Open();
    memset(&this->struct_, 42, sizeof(this->struct_));
    std::size_t offset = sizeof(pthread_rwlock_t);
    memcpy(&this->mem_region_[offset], &this->struct_, sizeof(this->struct_));

    // Act
    this->tb_reader_->lock();
    auto res = this->tb_reader_->Read(this->read_data_);
    this->tb_reader_->unlock();

    // Assert
    ASSERT_EQ(res, true);
    ASSERT_EQ(memcmp(&this->read_data_, &this->struct_, sizeof(this->struct_)), 0);
}

// Test whether Read for complex data types returns false if memory was not opened before.
TYPED_TEST(SharedMemTimeBaseReaderReadConfigTypeTestFixture, Read_MemoryNotOpened_ReturnFalse) {
    // Act
    auto res = this->tb_reader_->Read(this->struct_);

    // Assert
    ASSERT_EQ(res, false);
}


void fillConfig(TsyncConsumerConfig& cfg) {
    cfg.isValid = true;
    cfg.followUpTimeoutValue = std::chrono::milliseconds(42);
    cfg.timeLeapFutureThreshold = std::chrono::milliseconds(42);
    cfg.timeLeapHealingCounter = 42U;
    cfg.timeLeapPastThreshold = std::chrono::milliseconds(42);
}

void fillConfig(TsyncProviderConfig& cfg) {
    cfg.allowProviderRateCorrection = true;
    cfg.immediateResumeTime = std::chrono::milliseconds(42);
    cfg.isSystemWideGlobalTimeMaster = true;
    cfg.isValid = true;
    cfg.numRateCorrectionsPerMeasurementDuration = 42U;
    cfg.offsetCorrectionAdaptionInterval = std::chrono::milliseconds(42);
    cfg.offsetCorrectionJumpThreshold = std::chrono::milliseconds(42);
    cfg.rateDeviationMeasurementDuration = std::chrono::milliseconds(42);
    cfg.syncPeriod = std::chrono::milliseconds(42);
}


// Test whether Read for complex data types returns true and correct data in case memory was opened before.
// config Read/Writes implictly set the offsets of the structs in shmem, so this must be handled in a
// separate test fixture
TYPED_TEST(SharedMemTimeBaseReaderReadConfigTypeTestFixture, Read_MemoryOpened_ReturnCorrectData) {
    // Arrange
    this->tb_reader_->Open();
    fillConfig(this->struct_);

    SharedMemTimeBaseWriter writer(this->tb_reader_->GetName());
    writer.Open();
    writer.lock();
    writer.Write(this->struct_);
    writer.unlock();

    // Act
    this->tb_reader_->lock();
    auto res = this->tb_reader_->Read(this->read_data_);
    this->tb_reader_->unlock();

    // Assert
    ASSERT_EQ(res, true);
    ASSERT_EQ(this->read_data_, this->struct_);
}


}  // namespace lib_sharedmemtimebasereader_ut
}  // namespace testing
