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
#include <sys/mman.h>

#include <cstring>
#include <mutex>

#include "ara/core/abort.h"
#include "ara/core/span.h"
#include "ara/core/utility.h"
#define private public
#include "tsync-utility-lib/SharedMemTimeBaseReader.h"
#include "tsync-utility-lib/SharedMemTimeBaseWriter.h"
#include "internal/TsyncConfigTypes.h"
#undef private
#include "matcher_operators.h"
#include "mocks/include/SysCallsReadWriteLockMock.h"
#include "mocks/include/SysCallsShMemMock.h"

using ara::core::Byte;
using ara::core::Span;
using namespace ara::tsync;

std::unique_ptr<::testing::NiceMock<SysCallsShMemMock>> ara::tsync::shared_mem_mock;
std::unique_ptr<testing::NiceMock<SysCallsReadWriteLockMock>> ara::tsync::rw_lock_mock;

class SharedMemTimeBaseReaderTestFixture : public ::testing::Test {
   public:
    static const int32_t EXIT_CODE;

   protected:
    void SetUp() override {
        tb_reader_ = std::make_unique<SharedMemTimeBaseReader>(shared_mem_name_, kSharedMemPageSize);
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

using ReadConfigTypes = ::testing::Types<TsyncTimeDomainConfig, TsyncConsumerConfig, TsyncProviderConfig>;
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

// Test whether Open will open shared memory in case of success case.
TEST_F(SharedMemTimeBaseReaderTestFixture, AlignedSkip_BeyondBounds_Fails) {
    // Act and assert
    EXPECT_NO_THROW(tb_reader_->Open());

    ASSERT_TRUE(tb_reader_->SetPosition(4094));
    bool res = AlignedSkip<ITimeBaseReader, uint64_t>(*tb_reader_);
    ASSERT_FALSE(res);
}

// Test whether Open will abort in case if the first call to mmap fails and returns nullptr.
TEST_F(SharedMemTimeBaseReaderTestFixture, Open_MmapProtWriteReturnsMapFailed_Aborts) {
    // Arrange
    ASSERT_EXIT(
        {
            EXPECT_CALL(*shared_mem_mock,
                        OsMmap(::testing::_, ::testing::_, PROT_WRITE, ::testing::_, ::testing::_, ::testing::_))
                .WillOnce(::testing::Return(MAP_FAILED));

            // Act
            tb_reader_->Open();
        },
        ::testing::ExitedWithCode(EXIT_CODE), "OsMmap failed");
}

// Test whether Open will abort in case if the second call to mmap fails and returns nullptr.
TEST_F(SharedMemTimeBaseReaderTestFixture, Open_MmapProtReadReturnsMapFailed_Aborts) {
    // Arrange
    ASSERT_EXIT(
        {
            EXPECT_CALL(*shared_mem_mock,
                        OsMmap(::testing::_, ::testing::_, PROT_READ, ::testing::_, ::testing::_, ::testing::_))
                .WillOnce(::testing::Return(MAP_FAILED));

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

// Test that when calling Close with an invalid internal state, no errors happen
TEST_F(SharedMemTimeBaseReaderTestFixture, Close_WithInvalidState_Succeeds) {
    // Arrange
    tb_reader_->state_ = ITimeBaseAccessor::State::Open;

    // Act
    tb_reader_->Close();

    // ASSERT
    SUCCEED();
}

// Test whether GetAccessor will return a valid instance
TEST_F(SharedMemTimeBaseReaderTestFixture, GetAccessor_OnCall_ReturnsValidInstance) {
    // Act
    auto &acc = tb_reader_->GetAccessor();

    // Assert
    ASSERT_EQ(acc.GetName(), tb_reader_->GetName());
    ASSERT_EQ(acc.GetState(), tb_reader_->GetState());
}

// Test that SetPosition will fail when called on closed writer.
TEST_F(SharedMemTimeBaseReaderTestFixture, SetPosition_MemoryNotOpened_Fails) {
    // Act
    auto res = tb_reader_->SetPosition(10);

    // ASSERT
    ASSERT_FALSE(res);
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

// Test that reading to a void pointer fails with a closed reader
TEST_F(SharedMemTimeBaseReaderTestFixture, ReadVoidPointer_WithClosedReader_Fails) {
    // Arrange
    void *p;

    // Act
    auto res = tb_reader_->Read(&p, 1);

    // ASSERT
    ASSERT_FALSE(res);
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

// Test that reading a string on a closed reader fails
TEST_F(SharedMemTimeBaseReaderTestFixture, ReadString_WithClosedReader_Fails) {
    // Arrange & Act
    ara::core::String str{};
    auto res = tb_reader_->Read(str);

    // Assert
    ASSERT_FALSE(res);
    ASSERT_TRUE(str.empty());
}

// Test that an empty ara::core::String can be read successfully
TEST_F(SharedMemTimeBaseReaderTestFixture, Read_EmptyString_Succeeds) {
    // Arrange
    auto writer = std::make_unique<SharedMemTimeBaseWriter>(this->shared_mem_name_, kSharedMemPageSize, true);
    writer->Open();
    writer->lock();
    writer->Write(ara::core::String());
    writer->unlock();

    tb_reader_->Open();

    // Act
    tb_reader_->lock();
    ara::core::String str{};
    auto res = tb_reader_->Read(str);
    tb_reader_->unlock();

    // Assert
    ASSERT_TRUE(res);
    ASSERT_TRUE(str.empty());
}


// Test that an ara::core::String can be read successfully
TEST_F(SharedMemTimeBaseReaderTestFixture, Read_String_Succeeds) {
    // Arrange
    auto writer = std::make_unique<SharedMemTimeBaseWriter>(this->shared_mem_name_, kSharedMemPageSize, true);
    const ara::core::String s("TEST");

    writer->Open();
    writer->lock();
    writer->Write(s);
    writer->unlock();

    tb_reader_->Open();

    // Act
    tb_reader_->lock();
    ara::core::String str;
    auto res = tb_reader_->Read(str);
    tb_reader_->unlock();

    // Assert
    ASSERT_TRUE(res);
    ASSERT_EQ(str, s);
}

// Test that an ara::core::String can be read successfully
TEST_F(SharedMemTimeBaseReaderTestFixture, Read_StringWithInvalidLength_Fails) {
    // Arrange
    auto writer = std::make_unique<SharedMemTimeBaseWriter>(this->shared_mem_name_, kSharedMemPageSize, true);
    const ara::core::String s("TEST");

    writer->Open();
    writer->lock();
    writer->Write(s);
    writer->unlock();

    // cut of string early
    mem_region_[sizeof(pthread_rwlock_t) + sizeof(uint32_t) + 3] = 0;

    tb_reader_->Open();

    // Act
    tb_reader_->lock();
    ara::core::String str;
    auto res = tb_reader_->Read(str);
    tb_reader_->unlock();

    // Assert
    ASSERT_FALSE(res);
}

TEST_F(SharedMemTimeBaseReaderTestFixture, ReadString_OnOutOfBounds_Fails) {
    // Arrange
    tb_reader_->Open();
    tb_reader_->lock();
    tb_reader_->current_read_offset_ = tb_reader_->max_size_;

    // Act
    ara::core::String str;
    auto res = tb_reader_->Read(str);
    tb_reader_->unlock();

    // Assert
    ASSERT_FALSE(res);
}

TEST_F(SharedMemTimeBaseReaderTestFixture, ReadString_OnOutOfBounds2_Fails) {
    // Arrange
    auto writer = std::make_unique<SharedMemTimeBaseWriter>(this->shared_mem_name_, kSharedMemPageSize, true);
    writer->Open();
    writer->lock();
    writer->SetPosition(kSharedMemPageSize - sizeof(uint32_t));
    // write string length at the very end of the shared memory region
    writer->Write(5u);
    writer->unlock();
    tb_reader_->Open();
    tb_reader_->lock();
    // set read offset so the string length can be read successfully
    tb_reader_->SetPosition(kSharedMemPageSize - sizeof(uint32_t));

    // Act
    ara::core::String s;
    auto res = tb_reader_->Read(s);
    tb_reader_->unlock();

    // Assert
    ASSERT_FALSE(res);
}

// Test that an empty ara::core::StringView can be read successfully
TEST_F(SharedMemTimeBaseReaderTestFixture, Read_EmptyStringView_Succeeds) {
    // Arrange
    auto writer = std::make_unique<SharedMemTimeBaseWriter>(this->shared_mem_name_, kSharedMemPageSize, true);
    writer->Open();
    writer->lock();
    writer->Write(ara::core::StringView());
    writer->unlock();
    tb_reader_->Open();

    // Act
    tb_reader_->lock();
    ara::core::StringView string_view;
    auto res = tb_reader_->Read(string_view);
    tb_reader_->unlock();

    // Assert
    ASSERT_TRUE(res);
    ASSERT_TRUE(string_view.empty());
}

// Test that an ara::core::StringView can be read successfully
TEST_F(SharedMemTimeBaseReaderTestFixture, Read_StringView_Succeeds) {
    // Arrange
    auto writer = std::make_unique<SharedMemTimeBaseWriter>(this->shared_mem_name_, kSharedMemPageSize, true);
    const ara::core::StringView sv("TEST");
    writer->Open();
    writer->lock();
    writer->Write(sv);
    writer->unlock();
    tb_reader_->Open();

    // Act
    tb_reader_->lock();
    ara::core::StringView read_sv;
    auto res = tb_reader_->Read(read_sv);
    tb_reader_->unlock();

    // Assert
    ASSERT_TRUE(res);
    ASSERT_EQ(sv, read_sv);
}

// Test that an ara::core::StringView cannot be read on a closed reader
TEST_F(SharedMemTimeBaseReaderTestFixture, ReadStringView_WithClosedReader_Fails) {
    // Arrange

    // Act
    ara::core::StringView read_sv;
    auto res = tb_reader_->Read(read_sv);

    // Assert
    ASSERT_FALSE(res);
}

TEST_F(SharedMemTimeBaseReaderTestFixture, ReadStringView_OnOutOfBounds_Fails) {
    // Arrange
    tb_reader_->Open();
    tb_reader_->lock();
    tb_reader_->current_read_offset_ = tb_reader_->max_size_;

    // Act
    ara::core::StringView read_sv;
    auto res = tb_reader_->Read(read_sv);
    tb_reader_->unlock();

    // Assert
    ASSERT_FALSE(res);
}

TEST_F(SharedMemTimeBaseReaderTestFixture, ReadStringView_OnOutOfBounds2_Fails) {
    // Arrange
    auto writer = std::make_unique<SharedMemTimeBaseWriter>(this->shared_mem_name_, kSharedMemPageSize, true);
    writer->Open();
    writer->lock();
    writer->SetPosition(kSharedMemPageSize - sizeof(uint32_t));
    // write string length at the very end of the shared memory region
    writer->Write(5u);
    writer->unlock();
    tb_reader_->Open();
    tb_reader_->lock();
    // set read offset so the string length can be read successfully
    tb_reader_->SetPosition(kSharedMemPageSize - sizeof(uint32_t));

    // Act
    ara::core::StringView read_sv;
    auto res = tb_reader_->Read(read_sv);
    tb_reader_->unlock();

    // Assert
    ASSERT_FALSE(res);
}


// Test that reading a span fails with a closed reader
TEST_F(SharedMemTimeBaseReaderTestFixture, ReadSpan_WithClosedReader_Fails) {
    // Arrange
    Span<const Byte> span;

    // Act
    auto res = tb_reader_->Read(span);

    // Assert
    ASSERT_FALSE(res);
}

// Test that ReadField on a closed reader fails
TEST_F(SharedMemTimeBaseReaderTestFixture, ReadField_WithClosedReader_Fails) {
    // Arrange
    int32_t dat;

    // Act
    auto res = tb_reader_->ReadField(dat);

    // Assert
    ASSERT_EQ(res, 0);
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
    auto writer = std::make_unique<SharedMemTimeBaseWriter>(this->shared_mem_name_, kSharedMemPageSize, true);
    writer->Open();

    this->tb_reader_->Open();

    memset(&this->struct_, 42, sizeof(this->struct_));

    writer->lock();
    writer->Write(this->struct_);
    writer->unlock();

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

void fillConfig(TsyncConsumerConfig &cfg) {
    cfg.name = "test";
    cfg.time_slave_config.is_valid = true;
    cfg.time_slave_config.follow_up_timeout_value = std::chrono::milliseconds(42);
    cfg.time_slave_config.time_leap_future_threshold = std::chrono::milliseconds(42);
    cfg.time_slave_config.time_leap_healing_counter = 42U;
    cfg.time_slave_config.time_leap_past_threshold = std::chrono::milliseconds(42);
}

void fillConfig(TsyncProviderConfig &cfg) {
    cfg.name = "test";
    cfg.time_master_config.immediate_resume_time = std::chrono::milliseconds(42);
    cfg.time_master_config.is_system_wide_global_time_master = true;
    cfg.time_master_config.is_valid = true;
    cfg.time_master_config.sync_period = std::chrono::milliseconds(42);
    cfg.time_sync_correction_config.allow_provider_rate_correction = true;
    cfg.time_sync_correction_config.num_rate_corrections_per_measurement_duration = 42U;
    cfg.time_sync_correction_config.offset_correction_adaption_interval = std::chrono::milliseconds(42);
    cfg.time_sync_correction_config.offset_correction_jump_threshold = std::chrono::milliseconds(42);
    cfg.time_sync_correction_config.rate_deviation_measurement_duration = std::chrono::milliseconds(42);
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

// Test whether Read for complex data types returns true and correct data in case memory was opened before.
// config Read/Writes implictly set the offsets of the structs in shmem, so this must be handled in a
// separate test fixture
TYPED_TEST(SharedMemTimeBaseReaderReadConfigTypeTestFixture, Read_MemoryOpened_ReturnCorrectData) {
    // Arrange
    this->tb_reader_->Open();
    fillConfig(this->struct_);

    SharedMemTimeBaseWriter writer(this->tb_reader_->GetName(), kSharedMemPageSize);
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

TYPED_TEST(SharedMemTimeBaseReaderReadConfigTypeTestFixture, Read_MemoryNotOpened_ReturnsError) {
    // Arrange
    auto res = this->tb_reader_->Read(this->read_data_);

    // Assert
    ASSERT_EQ(res, false);
}


TEST(Lib_SharedMemTimeBaseReader, Construction_With_MissingLeadingSlashInName_CorrectsName) {
    // Arrange
    ara::core::String reader_name = "TestReader";
    ara::core::String corrected_reader_name = "/" + reader_name;

    // Act
    SharedMemTimeBaseReader reader(reader_name, 4096);

    // Assert
    ASSERT_EQ(reader.shm_name_, corrected_reader_name);
}

}  // namespace lib_sharedmemtimebasereader_ut
}  // namespace testing
