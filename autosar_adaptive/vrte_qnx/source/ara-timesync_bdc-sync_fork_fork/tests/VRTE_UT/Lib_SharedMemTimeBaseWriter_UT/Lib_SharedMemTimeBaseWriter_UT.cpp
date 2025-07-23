// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
//  Copyright (c) 2022-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
// =============================================================================================
#include <gtest/gtest.h>
#define private public
#include "tsync-utility-lib/SharedMemTimeBaseWriter.h"
#undef private
#include "ara/core/abort.h"
#include "ara/core/array.h"
#include "ara/core/span.h"
#include "ara/core/utility.h"
#include "tsync-utility-lib/SharedMemTimeBaseReader.h"
#include "internal/TsyncConfigTypes.h"
#include "matcher_operators.h"
#include "mocks/include/SysCallsReadWriteLockMock.h"
#include "mocks/include/SysCallsShMemMock.h"

using ara::core::Array;
using ara::core::Byte;
using ara::core::Span;

#ifndef MAP_FAILED
#define MAP_FAILED ((void*)-1)
#endif

using namespace ara::tsync;
std::unique_ptr<::testing::NiceMock<SysCallsShMemMock>> ara::tsync::shared_mem_mock;
std::unique_ptr<::testing::NiceMock<SysCallsReadWriteLockMock>> ara::tsync::rw_lock_mock;

class SharedMemTimeBaseWriterTestFixture : public ::testing::Test {
   public:
    static const int32_t EXIT_CODE;

   protected:
    void SetUpWriter(const std::string& name) {
        shared_mem_name_ = name;
        tb_writer_ = std::make_unique<SharedMemTimeBaseWriter>(shared_mem_name_, kSharedMemPageSize);
    }

    void SetUp() override {
        tb_writer_ = std::make_unique<SharedMemTimeBaseWriter>(shared_mem_name_, kSharedMemPageSize);
        shared_mem_mock = std::make_unique<::testing::NiceMock<SysCallsShMemMock>>();
        rw_lock_mock = std::make_unique<testing::NiceMock<SysCallsReadWriteLockMock>>();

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

using WriteConfigTypes = ::testing::Types<TsyncTimeDomainConfig>;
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

// Test whether Unlink executes correctly if OsShmUnlink fails.
TEST_F(SharedMemTimeBaseWriterTestFixture, Close_ShMemIsOwned_UnlinkIsCalled_Fail) {
    // Arrange
    std::shared_ptr<SharedMemTimeBaseWriter> p_tb_writer = std::make_shared<SharedMemTimeBaseWriter>("TestWriter/", kSharedMemPageSize);
    p_tb_writer->is_owner_ = true;
    EXPECT_CALL(*shared_mem_mock, OsShmUnlink(::testing::_)).Times(1).WillOnce(Return(1));

    // Act
    tb_writer_->Unlink();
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
TEST_F(SharedMemTimeBaseWriterTestFixture, Open_MmapReturnsMapFailed_Aborts) {
    // Arrange
    ASSERT_EXIT(
        {
            EXPECT_CALL(*shared_mem_mock,
                        OsMmap(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
                .WillOnce(::testing::Return(MAP_FAILED));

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

// Test whether Close will succeed if Open was not called previously
TEST_F(SharedMemTimeBaseWriterTestFixture, Close_WithoutOpenCall_Succeeds) {
    // Arranged by fixture

    // Act
    tb_writer_->state_ = ITimeBaseAccessor::State::Open;
    tb_writer_->Close();

    // Assert
    SUCCEED();
}

// Test whether GetName will return correct name of shared memory name.
TEST_F(SharedMemTimeBaseWriterTestFixture, GetName_SuccessCase_ReturnCorrectName) {
    // Act
    auto name = tb_writer_->GetName();

    // Assert
    ASSERT_EQ(name, shared_mem_name_);
}

// Test whether GetAccessor will return a valid instance
TEST_F(SharedMemTimeBaseWriterTestFixture, GetAccessor_OnCall_ReturnsValidInstance) {
    // Act
    auto& acc = tb_writer_->GetAccessor();

    // Assert
    ASSERT_EQ(acc.GetName(), tb_writer_->GetName());
    ASSERT_EQ(acc.GetState(), tb_writer_->GetState());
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

// Test that writing of byte span that is truncated will succeed.
TEST_F(SharedMemTimeBaseWriterTestFixture, Write_BigByteSpan_Succeeds) {
    // Arrange
    tb_writer_->Open();
    // use a big array to make sure it will be truncated
    Array<Byte, 256> arr;

    // Act
    tb_writer_->lock();
    auto res = tb_writer_->Write(Span<Byte>(arr));
    tb_writer_->unlock();

    // Assert
    ASSERT_TRUE(res);

    uint8_t* p = &mem_region_[0] + sizeof(pthread_rwlock_t);
    // compare size
    ASSERT_EQ(static_cast<uint32_t>(*p), arr.size() - 1);
}

// Test that writing a byte span to a closed writer will fail
TEST_F(SharedMemTimeBaseWriterTestFixture, WriteSpan_ToClosedWriter_Fails) {
    // Act
    auto res = tb_writer_->Write(Span<Byte>());

    // Assert
    ASSERT_FALSE(res);
}

// Test that writing an ara::core::String to a closed writer will fail
TEST_F(SharedMemTimeBaseWriterTestFixture, WriteString_ToClosedWriter_Fails) {
    // Act
    auto res = tb_writer_->Write(ara::core::String());

    // Assert
    ASSERT_FALSE(res);
}

TEST_F(SharedMemTimeBaseWriterTestFixture, WriteStringView_ToClosedWriter_Fails) {
    // Act
    auto res = tb_writer_->Write(ara::core::StringView());

    // Assert
    ASSERT_FALSE(res);
}

TEST_F(SharedMemTimeBaseWriterTestFixture, WriteStringView_ToOpenWriter_Succeeds) {
    // Act
    tb_writer_->Open();
    tb_writer_->lock();
    auto res = tb_writer_->Write(ara::core::StringView("Test"));
    tb_writer_->unlock();
    tb_writer_->Close();
    // Assert
    ASSERT_TRUE(res);
}


// Test that writing the consumer config to a closed writer fails.
TEST_F(SharedMemTimeBaseWriterTestFixture, WriteConsumerConfig_ToClosedWriter_Fails) {
    // arrange
    TsyncConsumerConfig cfg;

    // act
    auto res = tb_writer_->Write(cfg);

    // assert
    ASSERT_FALSE(res);
}

// Test that writing to a closed writer fails.
TEST_F(SharedMemTimeBaseWriterTestFixture, WriteProviderConfig_ToClosedWriter_Fails) {
    // arrange
    TsyncProviderConfig cfg;

    // act
    auto res = tb_writer_->Write(cfg);

    // assert
    ASSERT_FALSE(res);
}

// Test that writing to a closed writer fails.
TEST_F(SharedMemTimeBaseWriterTestFixture, WriteFields_ToClosedWriter_Fails) {
    // arrange
    int32_t field = 0;
    // act
    auto res = tb_writer_->WriteFields(&field, 1);

    // assert
    ASSERT_EQ(res, 0);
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

// Test that SetPosition will fail when called on closed writer.
TEST_F(SharedMemTimeBaseWriterTestFixture, SetPosition_MemoryNotOpened_Fails) {
    // Act
    auto res = tb_writer_->SetPosition(10);

    // ASSERT
    ASSERT_FALSE(res);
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
    auto reader = std::make_unique<SharedMemTimeBaseReader>(this->shared_mem_name_, kSharedMemPageSize);
    TSync_TimeStampType data = {1, 40, 41, 42};
    tb_writer_->Open();

    // Act
    tb_writer_->lock();
    auto res = tb_writer_->Write(data);
    tb_writer_->unlock();

    // Assert
    ASSERT_EQ(res, true);

    TSync_TimeStampType read_data;
    reader->Open();
    reader->lock();
    reader->Read(read_data);
    reader->unlock();

    ASSERT_EQ(read_data.timeBaseStatus, data.timeBaseStatus);
    ASSERT_EQ(read_data.nanoseconds, data.nanoseconds);
    ASSERT_EQ(read_data.seconds, data.seconds);
    ASSERT_EQ(read_data.secondsHi, data.secondsHi);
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

TEST_F(SharedMemTimeBaseWriterTestFixture, WriteUserData_OnClosedWriter_Fails) {
    // Arrange
    auto p_tb_writer = std::make_shared<SharedMemTimeBaseWriter>(this->shared_mem_name_, kSharedMemPageSize);
    TSync_UserDataType data;
    data.userDataLength = 0;
    data.userByte0 = 0;
    data.userByte1 = 0;
    data.userByte2 = 0;

    auto res = p_tb_writer->Write(data);

    ASSERT_FALSE(res);
}

// Test whether Read for complex data types returns false if memory was not opened before.
TYPED_TEST(SharedMemTimeBaseWriterComplexWriteTestFixture, Write_Succeeds) {
    // Arrange
    auto reader = std::make_unique<SharedMemTimeBaseReader>(this->shared_mem_name_, kSharedMemPageSize);
    this->tb_writer_->Open();
    memset(&this->struct_, 42, sizeof(this->struct_));

    // Act
    this->tb_writer_->lock();
    auto res = this->tb_writer_->Write(this->struct_);
    this->tb_writer_->unlock();

    decltype(this->struct_) read_data;
    reader->Open();
    reader->lock();
    reader->Read(read_data);
    reader->unlock();

    // Assert
    ASSERT_TRUE(res);
    ASSERT_EQ(memcmp(&read_data, &this->struct_, sizeof(this->struct_)), 0);
}

void fillConfig(TsyncConsumerConfig& cfg) {
    cfg.name = "test";
    cfg.time_slave_config.is_valid = true;
    cfg.time_slave_config.follow_up_timeout_value = std::chrono::milliseconds(42);
    cfg.time_slave_config.time_leap_future_threshold = std::chrono::milliseconds(42);
    cfg.time_slave_config.time_leap_healing_counter = 42U;
    cfg.time_slave_config.time_leap_past_threshold = std::chrono::milliseconds(42);
}

void fillConfig(TsyncProviderConfig& cfg) {
    cfg.name ="test";
    cfg.time_master_config.immediate_resume_time = std::chrono::milliseconds(42);
    cfg.time_master_config.is_system_wide_global_time_master = true;
    cfg.time_master_config.is_valid = true;
    cfg.time_master_config.sync_period = std::chrono::milliseconds(42);
    cfg.time_sync_correction_config.num_rate_corrections_per_measurement_duration = 42U;
    cfg.time_sync_correction_config.offset_correction_adaption_interval = std::chrono::milliseconds(42);
    cfg.time_sync_correction_config.offset_correction_jump_threshold = std::chrono::milliseconds(42);
    cfg.time_sync_correction_config.rate_deviation_measurement_duration = std::chrono::milliseconds(42);
    cfg.time_sync_correction_config.allow_provider_rate_correction = true;
    cfg.time_sync_correction_config.is_valid = true;
}

void fillConfig(TsyncEthTimeDomain& cfg) {
    cfg.num_fup_data_id_entries = 16;
    cfg.vlan_priority = 2;
    cfg.message_format = TsyncEthMessageFormat::kIeee8021ASAutosar;
    cfg.is_valid = true;
}

void fillConfig(TsyncTimeDomainConfig& cfg) {
    cfg.domain_id = 12;
    cfg.debounce_time = std::chrono::milliseconds(1000);
    cfg.sync_loss_timeout = std::chrono::milliseconds(1000);
    fillConfig(cfg.eth_time_domain);
    fillConfig(cfg.consumer_config);
    fillConfig(cfg.provider_config);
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

    SharedMemTimeBaseReader reader(this->tb_writer_->GetName(), kSharedMemPageSize);
    reader.Open();
    reader.lock();
    auto res_read = reader.Read(this->read_struct_);
    reader.unlock();

    // Assert
    ASSERT_TRUE(res_write);
    ASSERT_TRUE(res_read);
    ASSERT_EQ(this->read_struct_, this->written_struct_);
}

TYPED_TEST(SharedMemTimeBaseWriterConfigWriteTestFixture, Write_State_Not_Open) {
    // Arrange
    fillConfig(this->written_struct_);

    // Act
    auto res_write = this->tb_writer_->Write(this->written_struct_);

    // Assert
    ASSERT_FALSE(res_write);
}

TEST(Lib_SharedMemTimeBaseWriter, Construction_With_MissingLeadingSlashInName_CorrectsName) {
    // Arrange
    ara::core::String writer_name = "TestWriter";
    ara::core::String corrected_writer_name = "/" + writer_name;

    // Act
    SharedMemTimeBaseWriter writer(writer_name, kSharedMemPageSize);

    // Assert
    ASSERT_EQ(writer.shm_name_, corrected_writer_name);
}

TEST_F(SharedMemTimeBaseWriterTestFixture, WriteField_Align_Null) {
    // Arrange
    auto max_size = 1;
    auto p_tb_writer = std::make_shared<SharedMemTimeBaseWriter>(this->shared_mem_name_, max_size);
    uint32_t data{10};
    
    p_tb_writer->Open();
    p_tb_writer->current_write_offset_ = max_size;
    auto res = p_tb_writer->WriteField(data);
    p_tb_writer.reset();
    
    ASSERT_EQ(res, 0);
}

TEST_F(SharedMemTimeBaseWriterTestFixture, WriteFields_Align_Null) {
    // Arrange
    auto max_size = 1;
    auto p_tb_writer = std::make_shared<SharedMemTimeBaseWriter>(this->shared_mem_name_, max_size);
    uint32_t data{10};
    
    p_tb_writer->Open();
    p_tb_writer->current_write_offset_ = max_size;
    auto res = p_tb_writer->WriteFields(&data, 1);
    p_tb_writer.reset();

    ASSERT_EQ(res, 0);
}

}  // namespace lib_sharedmemtimebasewriter_ut
}  // namespace testing
