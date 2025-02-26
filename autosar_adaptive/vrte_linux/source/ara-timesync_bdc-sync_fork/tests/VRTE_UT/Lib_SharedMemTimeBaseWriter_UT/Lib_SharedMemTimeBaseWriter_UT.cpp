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
#define private public
#include "internal/SharedMemTimeBaseWriter.h"
#undef private
#include "internal/SharedMemTimeBaseReader.h"
#include "internal/TsyncConfigTypes.h"
#include "ara/core/abort.h"
#include "ara/core/span.h"
#include "ara/core/utility.h"
#include "matcher_operators.h"
#include "mocks/include/SysCallsReadWriteLockMock.h"
#include "mocks/include/SysCallsShMemMock.h"

using ara::core::Byte;
using ara::core::Span;

using namespace ara::tsync;
std::unique_ptr<SysCallsShMemMock> ara::tsync::shared_mem_mock;
std::unique_ptr<SysCallsReadWriteLockMock> ara::tsync::rw_lock_mock;

class SharedMemTimeBaseWriterTestFixture : public ::testing::Test {
   public:
    static const int32_t EXIT_CODE;

   protected:
    void SetUpWriter(const std::string& name) {
        shared_mem_name_ = name;
        tb_writer_ = std::make_unique<SharedMemTimeBaseWriter>(shared_mem_name_);
    }

    void SetUp() override {
        tb_writer_ = std::make_unique<SharedMemTimeBaseWriter>(shared_mem_name_);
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
        tb_writer_.reset();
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
    std::unique_ptr<SharedMemTimeBaseWriter> tb_writer_;
};

const int32_t SharedMemTimeBaseWriterTestFixture::EXIT_CODE = 42;

template <class Type>
class SharedMemTimeBaseWriterComplexWriteTestFixture : public SharedMemTimeBaseWriterTestFixture {
   protected:
    Type struct_;
    Type* mem_ = reinterpret_cast<Type*>(reinterpret_cast<uint8_t*>(&this->mem_region_) + sizeof(pthread_rwlock_t));
};

template <class Type>
class SharedMemTimeBaseWriterConfigWriteTestFixture : public SharedMemTimeBaseWriterTestFixture {
   protected:
    Type written_struct_;
    Type read_struct_;
};

template <class Type>
class SharedMemTimeBaseWriterWriteTestFixture : public SharedMemTimeBaseWriterTestFixture {
   protected:
    Type value_ = 42;
    Type* mem_ = reinterpret_cast<Type*>(reinterpret_cast<uint8_t*>(&this->mem_region_) + sizeof(pthread_rwlock_t));
};

using WriteTypes =
    ::testing::Types<float, double, int8_t, int16_t, int32_t, int64_t, uint8_t, uint16_t, uint32_t, uint64_t>;
TYPED_TEST_SUITE(SharedMemTimeBaseWriterWriteTestFixture, WriteTypes);

using WriteComplexTypes = ::testing::Types<TSync_TimeStampType, TSync_UserDataType, TSync_VirtualLocalTimeType>;
TYPED_TEST_SUITE(SharedMemTimeBaseWriterComplexWriteTestFixture, WriteComplexTypes);

using WriteConfigTypes = ::testing::Types<TsyncConsumerConfig, TsyncProviderConfig>;
TYPED_TEST_SUITE(SharedMemTimeBaseWriterConfigWriteTestFixture, WriteConfigTypes);


namespace testing {
namespace lib_sharedmemtimebasewriter_ut {

// Test whether Open will open shared memory in case of success case.
TEST_F(SharedMemTimeBaseWriterTestFixture, Open_SuccessCase_OpenSharedMem) {
    // Act and assert
    EXPECT_NO_THROW(tb_writer_->Open());
}

// Test whether Unlink executes correctly if shmem is owned.
TEST_F(SharedMemTimeBaseWriterTestFixture, Close_ShMemIsOwned_UnlinkIsCalled) {
    // Arrange
    tb_writer_->is_owner_ = true;
    tb_writer_->Open();

    EXPECT_CALL(*shared_mem_mock, OsShmUnlink(::testing::_)).Times(1);

    // Act
    tb_writer_->Close();
}

// Test whether Open will open shared memory in case of success case if the name has a trailing /.
TEST_F(SharedMemTimeBaseWriterTestFixture, Open_SuccessCase_OpenSharedMemWithTrailingSlash) {
    // Act and assert
    SetUpWriter(shared_mem_name_ + "/");
    EXPECT_NO_THROW(tb_writer_->Open());
}

// Test whether WriteDefaults will succeed
TEST_F(SharedMemTimeBaseWriterTestFixture, WriteDefaults_Succeeds) {
    // Act
    tb_writer_->Open();
    auto res = tb_writer_->WriteDefaults();

    // Assert
    ASSERT_TRUE(res);
}

// Test whether Open will open shared memory in case of success case.
TEST_F(SharedMemTimeBaseWriterTestFixture, Open_AlreadyOpened_WillNotOpenSharedMemory) {
    // Arrange
    tb_writer_->Open();

    EXPECT_CALL(*shared_mem_mock, OsShmOpen(::testing::_, ::testing::_, ::testing::_)).Times(0);

    // Act and assert
    tb_writer_->Open();
}

// Test whether Open will abort in case if OsShmOpen will fail and return -1.
TEST_F(SharedMemTimeBaseWriterTestFixture, Open_FailedToOpenSharedMemory_Aborts) {
    // Arrange
    ASSERT_EXIT(
        {
            EXPECT_CALL(*shared_mem_mock, OsShmOpen(::testing::_, ::testing::_, ::testing::_))
                .WillOnce(::testing::Return(-1));

            // Act
            tb_writer_->Open();
        },
        ::testing::ExitedWithCode(EXIT_CODE), "Unable to open shared memory file");
}

// Test whether Open will abort in case if ftruncate fails and returns -1.
TEST_F(SharedMemTimeBaseWriterTestFixture, Open_FailedTruncate_Aborts) {
    // Arrange
    ASSERT_EXIT(
        {
            EXPECT_CALL(*shared_mem_mock, OsFtruncate(::testing::_, ::testing::_)).WillOnce(::testing::Return(-1));

            // act
            // OsFtruncate is only called for the owner
            tb_writer_->is_owner_ = true;
            tb_writer_->Open();
        },
        ::testing::ExitedWithCode(EXIT_CODE), "Unable to set shared memory block size");
}

// Test whether Open will abort in case if mmap fails returns nullptr.
TEST_F(SharedMemTimeBaseWriterTestFixture, Open_MmapReturnsNullPtr_Aborts) {
    // Arrange
    ASSERT_EXIT(
        {
            EXPECT_CALL(*shared_mem_mock,
                        OsMmap(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
                .WillOnce(::testing::Return(nullptr));

            // act
            tb_writer_->Open();
        },
        ::testing::ExitedWithCode(EXIT_CODE), "OsMmap failed");
}

// Test whether Close will output error in case munmap fails.
TEST_F(SharedMemTimeBaseWriterTestFixture, Close_MunmapReturnsError_OutputsMessage) {
    // Arrange
    tb_writer_->Open();
    testing::internal::CaptureStderr();
    EXPECT_CALL(*shared_mem_mock, OsMunmap(::testing::_, ::testing::_)).WillOnce(::testing::Return(-1));

    // Act
    tb_writer_->Close();

    // Assert
    auto output = testing::internal::GetCapturedStderr();
    EXPECT_THAT(output, ::testing::MatchesRegex(".*munmap failed with.*"));
}

// Test whether GetName will return correct name of shared memory name.
TEST_F(SharedMemTimeBaseWriterTestFixture, GetName_SucessCase_ReturnCorrectName) {
    // Act
    auto name = tb_writer_->GetName();

    // Assert
    ASSERT_EQ(name, shared_mem_name_);
}

// Test that writing of an empty byte span will succeed.
TEST_F(SharedMemTimeBaseWriterTestFixture, Write_EmptyByteSpan_Succeeds) {
    // Arrange
    tb_writer_->Open();

    // Act
    tb_writer_->lock();
    auto res = tb_writer_->Write(Span<Byte>());
    tb_writer_->unlock();

    // Assert
    ASSERT_TRUE(res);

    uint8_t* p = &mem_region_[0] + sizeof(pthread_rwlock_t);
    // compare size
    ASSERT_EQ(static_cast<uint32_t>(*p), 0);
}

// Test that writing of an non-empty byte span will succeed.
TEST_F(SharedMemTimeBaseWriterTestFixture, Write_ByteSpan_Succeeds) {
    // Arrange
    static constexpr const Byte span_data[] = {Byte(1), Byte(2), Byte(3)};
    tb_writer_->Open();

    // Act
    tb_writer_->lock();
    auto res = tb_writer_->Write(Span<const Byte>(span_data, 3));
    tb_writer_->unlock();

    // Assert
    ASSERT_TRUE(res);

    uint8_t* p = &mem_region_[0] + sizeof(pthread_rwlock_t);
    // compare size
    ASSERT_EQ(static_cast<std::size_t>(*p), sizeof(span_data));
    ++p;
    // compare bytes
    for (auto b : span_data) {
        ASSERT_EQ(static_cast<uint32_t>(*p), static_cast<uint32_t>(static_cast<uint8_t>(b)));
        ++p;
    }
}

// Test whether GetState will return correct state of shared memory.
TEST_F(SharedMemTimeBaseWriterTestFixture, GetState_MemoryNotOpened_ReturnCorrectState) {
    // Act
    auto res = tb_writer_->GetState();

    // Assert
    ASSERT_EQ(res, ITimeBaseAccessor::State::Closed);
}

// Test whether GetState will return correct state of shared memory after open call.
TEST_F(SharedMemTimeBaseWriterTestFixture, GetState_MemoryOpened_ReturnCorrectState) {
    // Arrange
    tb_writer_->Open();

    // Act
    auto res = tb_writer_->GetState();

    // Assert
    ASSERT_EQ(res, ITimeBaseAccessor::State::Open);
}

// Test whether Write writes correct time stamp data and returns true.
TEST_F(SharedMemTimeBaseWriterTestFixture, Write_ValidTimeStampData_ReturnTrue) {
    // Arrange
    TSync_TimeStampType data = {1, 40, 41, 42};
    tb_writer_->Open();
    auto offset = sizeof(pthread_rwlock_t);

    // Act
    tb_writer_->lock();
    auto res = tb_writer_->Write(data);
    tb_writer_->unlock();

    // Assert
    ASSERT_EQ(res, true);
    ASSERT_EQ(mem_region_[offset], data.timeBaseStatus);
    ASSERT_EQ(*reinterpret_cast<uint32_t*>(&mem_region_[offset + sizeof(data.timeBaseStatus)]), data.nanoseconds);
    ASSERT_EQ(
        *reinterpret_cast<uint32_t*>(&mem_region_[offset + sizeof(data.timeBaseStatus) + sizeof(data.nanoseconds)]),
        data.seconds);
    ASSERT_EQ(*reinterpret_cast<uint16_t*>(
                  &mem_region_[offset + sizeof(data.timeBaseStatus) + sizeof(data.nanoseconds) + sizeof(data.seconds)]),
              data.secondsHi);
}

// Test whether Skip returns false in case memory not opened yet.
TEST_F(SharedMemTimeBaseWriterTestFixture, Skip_MemoryNotOpened_ReturnFalse) {
    // Act
    auto res = tb_writer_->Skip(10);

    // Assert
    ASSERT_EQ(res, false);
}

// Test whether Skip returns true and increments offset if the memory was opened.
TEST_F(SharedMemTimeBaseWriterTestFixture, Skip_MemoryOpened_IncrementOffset) {
    // Arrange
    tb_writer_->Open();
    std::size_t initial_offset = sizeof(pthread_rwlock_t);
    std::size_t skip_bytes_count = 10;
    uint8_t test = 42;

    // Act
    tb_writer_->lock();
    auto res = tb_writer_->Skip(skip_bytes_count);
    tb_writer_->Write(test);
    tb_writer_->unlock();

    // Assert
    ASSERT_EQ(res, true);
    ASSERT_EQ(mem_region_[initial_offset + skip_bytes_count], test);
}

// Test whether Read is capable to read plain data types.
TYPED_TEST(SharedMemTimeBaseWriterWriteTestFixture, Write_Succeeds) {
    // Arrange
    this->tb_writer_->Open();

    // Act
    this->tb_writer_->lock();
    auto res = this->tb_writer_->Write(this->value_);
    this->tb_writer_->unlock();

    // Assert
    ASSERT_TRUE(res);
    ASSERT_EQ(this->value_, *(this->mem_));
}

// Test whether Read for complex data types returns false if memory was not opened before.
TYPED_TEST(SharedMemTimeBaseWriterComplexWriteTestFixture, Write_Succeeds) {
    // Arrange
    this->tb_writer_->Open();
    memset(&this->struct_, 42, sizeof(this->struct_));

    // Act
    this->tb_writer_->lock();
    auto res = this->tb_writer_->Write(this->struct_);
    this->tb_writer_->unlock();

    // Assert
    ASSERT_TRUE(res);
    ASSERT_EQ(memcmp(this->mem_, &this->struct_, sizeof(this->struct_)), 0);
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


// Test whether Read for complex data types returns false if memory was not opened before.
// config Read/Writes implictly set the offsets of the structs in shmem, so this must be handled in a
// separate test fixture
TYPED_TEST(SharedMemTimeBaseWriterConfigWriteTestFixture, Write_Succeeds) {
    // Arrange
    fillConfig(this->written_struct_);

    // Act
    this->tb_writer_->Open();
    this->tb_writer_->lock();
    auto res_write = this->tb_writer_->Write(this->written_struct_);
    this->tb_writer_->unlock();

    // Assert
    SharedMemTimeBaseReader reader(this->tb_writer_->GetName());
    reader.Open();
    reader.lock();
    auto res_read = reader.Read(this->read_struct_);
    reader.unlock();

    ASSERT_TRUE(res_write);
    ASSERT_TRUE(res_read);
    ASSERT_EQ(this->read_struct_, this->written_struct_);
}

}  // namespace lib_sharedmemtimebasewriter_ut
}  // namespace testing
