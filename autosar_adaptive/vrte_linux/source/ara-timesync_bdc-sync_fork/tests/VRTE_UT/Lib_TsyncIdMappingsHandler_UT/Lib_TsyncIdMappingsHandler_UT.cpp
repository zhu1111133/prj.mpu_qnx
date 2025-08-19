// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file      Lib_Timestamp_Existence_UT.cpp
/// @brief     unit tests - implementation
// =============================================================================

#include <ara/tsync/timestamp.h>
#include <gtest/gtest.h>

#include <cstring>
#include <string>
#include <type_traits>

#define private public
#include "internal/TsyncIdMappingsHandler.h"
#undef private
#include "mocks/include/SysCallsShMemMock.h"

using namespace ara::tsync;
using ::testing::Return;

std::unique_ptr<SysCallsShMemMock> ara::tsync::shared_mem_mock;

class TsyncIdMappingsHandlerFixture : public ::testing::Test {
   public:
    void SetUp() override {
        shared_mem_mock = std::make_unique<SysCallsShMemMock>();
        mappings_handler_.num_mappings_ = TsyncIdMappingsHandler::MAX_IDENTIFIERS;
        mappings_handler_.shared_mem_ =
            new TSync_TimeBaseIdentifierMappingLayoutType[TsyncIdMappingsHandler::MAX_IDENTIFIERS];
        mappings_handler_.shared_mem_->numMappings = TsyncIdMappingsHandler::MAX_IDENTIFIERS;

        for (std::size_t i = 0; i < TsyncIdMappingsHandler::MAX_IDENTIFIERS; ++i) {
            std::string instanceSpecifier = "/instanceSpecifier_for_" + std::to_string(i);
            std::strncpy(mappings_handler_.id_mappings_[i].instanceSpecifier, instanceSpecifier.c_str(),
                         TSYNC_INSTANCE_SPECIFIER_MAX_SIZE);
            std::strncpy(mappings_handler_.shared_mem_->mappings[i].instanceSpecifier, instanceSpecifier.c_str(),
                         TSYNC_INSTANCE_SPECIFIER_MAX_SIZE);
            mappings_handler_.id_mappings_[i].timeBaseId = static_cast<TSync_SynchronizedTimeBaseType>(i);
            mappings_handler_.shared_mem_->mappings[i].timeBaseId = static_cast<TSync_SynchronizedTimeBaseType>(i);
        }
    }

    void TearDown() override {
        if (mappings_handler_.shared_mem_) {
            delete[] mappings_handler_.shared_mem_;
            mappings_handler_.shared_mem_ = nullptr;
        }
        shared_mem_mock.reset();
    }

   public:
    TsyncIdMappingsHandler mappings_handler_;
    std::uint32_t invalidTimebaseId = 999;
    std::string invalid_time_base_name = "dose not exists";
    std::size_t invalid_id_mapping_no = 5;
};

namespace testing {
namespace lib_tsyncidmappingshandler_ut {

TEST_F(TsyncIdMappingsHandlerFixture, ctor) {
    // arrange
    TsyncIdMappingsHandler mh;

    // assert
    ASSERT_EQ(mh.shared_mem_, nullptr);
    ASSERT_EQ(mh.num_mappings_, 0);
    auto tmp = TsyncIdMappingsHandler::MAX_IDENTIFIERS;
    ASSERT_EQ(mh.id_mappings_.size(), tmp);
}

TEST_F(TsyncIdMappingsHandlerFixture, moveAssignment) {
    // arrange
    TsyncIdMappingsHandler mh1;

    auto copy_of_mh1_shared_mem_ = mh1.shared_mem_;
    auto copy_of_mh1_num_mappings_ = mh1.num_mappings_;
    auto copy_of_mh1_id_mappings_size = mh1.id_mappings_.size();

    // act
    TsyncIdMappingsHandler mh2 = std::move(mh1);

    // assert
    ASSERT_EQ(copy_of_mh1_shared_mem_, mh2.shared_mem_);
    ASSERT_EQ(copy_of_mh1_num_mappings_, mh2.num_mappings_);
    ASSERT_EQ(copy_of_mh1_id_mappings_size, mh2.id_mappings_.size());
}

TEST_F(TsyncIdMappingsHandlerFixture, UnmapSharedMemory_SharedMemPtr_IsNullptr) {
    // arrange
    EXPECT_CALL(*shared_mem_mock, OsMunmap(::testing::_, ::testing::_)).Times(1);

    // act
    mappings_handler_.UnmapSharedMemory();

    // assert
    ASSERT_EQ(mappings_handler_.shared_mem_, nullptr);
}

TEST_F(TsyncIdMappingsHandlerFixture, UnmapSharedMemory_SharedMemPtr_StaysNullptr) {
    // arrange
    mappings_handler_.shared_mem_ = nullptr;

    // act
    mappings_handler_.UnmapSharedMemory();

    // assert
    ASSERT_EQ(mappings_handler_.shared_mem_, nullptr);
}

TEST_F(TsyncIdMappingsHandlerFixture, PrepareSharedMemoryRead_SharedMemPtr_KeepsValue) {
    // arrange
    auto tmp = mappings_handler_.shared_mem_;
    EXPECT_CALL(*shared_mem_mock, OsShmOpen(::testing::_, ::testing::_, ::testing::_)).Times(0);

    // act
    mappings_handler_.PrepareSharedMemoryRead();

    // assert
    ASSERT_EQ(mappings_handler_.shared_mem_, tmp);
}

TEST_F(TsyncIdMappingsHandlerFixture, PrepareSharedMemoryRead_SharedMemPtr_StaysNullptr_OsShmOpenReturnsNegativeValue) {
    // arrange
    mappings_handler_.shared_mem_ = nullptr;
    EXPECT_CALL(*shared_mem_mock, OsShmOpen(::testing::_, ::testing::_, ::testing::_)).WillOnce(Return(-1));

    // act
    mappings_handler_.PrepareSharedMemoryRead();

    // assert
    ASSERT_EQ(mappings_handler_.shared_mem_, nullptr);
}

TEST_F(TsyncIdMappingsHandlerFixture, PrepareSharedMemoryRead_SharedMemPtr_PointsToMemory) {
    // arrange
    mappings_handler_.shared_mem_ = nullptr;
    auto memory_ptr = new TSync_TimeBaseIdentifierMappingLayoutType();
    EXPECT_CALL(*shared_mem_mock, OsShmOpen(::testing::_, ::testing::_, ::testing::_)).WillOnce(Return(1));
    EXPECT_CALL(*shared_mem_mock,
                OsMmap(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
        .WillOnce(Return(memory_ptr));

    // act
    mappings_handler_.PrepareSharedMemoryRead();

    // assert
    ASSERT_EQ(mappings_handler_.shared_mem_, memory_ptr);
}

TEST_F(TsyncIdMappingsHandlerFixture, PrepareSharedMemoryRead_SharedMemPtr_StaysNullptr_OsMmapReturnsNullptr) {
    // arrange
    mappings_handler_.shared_mem_ = nullptr;
    EXPECT_CALL(*shared_mem_mock, OsShmOpen(::testing::_, ::testing::_, ::testing::_)).WillOnce(Return(1));
    EXPECT_CALL(*shared_mem_mock,
                OsMmap(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
        .WillOnce(Return(nullptr));

    // act
    mappings_handler_.PrepareSharedMemoryRead();

    // assert
    ASSERT_EQ(mappings_handler_.shared_mem_, nullptr);
}

// only act since noting has to be checked
TEST_F(TsyncIdMappingsHandlerFixture, UnlinkSharedMemory_Success) {
    // act
    mappings_handler_.UnlinkSharedMemory();
}

TEST_F(TsyncIdMappingsHandlerFixture, CommitMappingsToSharedMemory_ReturnsFalseOn_OsShmOpen) {
    // arrange
    EXPECT_CALL(*shared_mem_mock, OsShmOpen(::testing::_, ::testing::_, ::testing::_)).WillOnce(Return(-1));

    // act + assert
    ASSERT_FALSE(mappings_handler_.CommitMappingsToSharedMemory());
}

TEST_F(TsyncIdMappingsHandlerFixture, CommitMappingsToSharedMemory_ReturnsFalseOn_OsFtruncate) {
    // arrange
    EXPECT_CALL(*shared_mem_mock, OsShmOpen(::testing::_, ::testing::_, ::testing::_)).WillOnce(Return(1));
    EXPECT_CALL(*shared_mem_mock, OsFtruncate(::testing::_, ::testing::_)).WillOnce(Return(1));

    // act + assert
    ASSERT_FALSE(mappings_handler_.CommitMappingsToSharedMemory());
}

TEST_F(TsyncIdMappingsHandlerFixture, CommitMappingsToSharedMemory_ReturnsFalseOn_OsMmap) {
    // arranged trough fixture
    EXPECT_CALL(*shared_mem_mock, OsShmOpen(::testing::_, ::testing::_, ::testing::_)).WillOnce(Return(1));
    EXPECT_CALL(*shared_mem_mock, OsFtruncate(::testing::_, ::testing::_)).WillOnce(Return(0));
    EXPECT_CALL(*shared_mem_mock,
                OsMmap(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
        .WillOnce(Return(nullptr));
    ;

    // act + assert
    ASSERT_FALSE(mappings_handler_.CommitMappingsToSharedMemory());
}

TEST_F(TsyncIdMappingsHandlerFixture, CommitMappingsToSharedMemory_ReturnsTrue) {
    // arrange
    mappings_handler_.num_mappings_ = 0;
    EXPECT_CALL(*shared_mem_mock, OsShmOpen(::testing::_, ::testing::_, ::testing::_)).WillOnce(Return(1));
    EXPECT_CALL(*shared_mem_mock, OsFtruncate(::testing::_, ::testing::_)).WillOnce(Return(0));
    EXPECT_CALL(*shared_mem_mock,
                OsMmap(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
        .WillOnce(Return(new TSync_TimeBaseIdentifierMappingLayoutType));
    EXPECT_CALL(*shared_mem_mock, OsMunmap(::testing::_, ::testing::_)).WillOnce(Return(0));

    // act
    auto ret = mappings_handler_.CommitMappingsToSharedMemory();

    // assert
    ASSERT_TRUE(ret);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetTimeBaseId_ReturnsTimeBaseId_OnSuccess) {
    // arranged trough fixture

    // act
    auto ret = mappings_handler_.GetTimeBaseId(mappings_handler_.id_mappings_[invalid_id_mapping_no].instanceSpecifier);

    // assert
    ASSERT_EQ(*ret, mappings_handler_.id_mappings_[invalid_id_mapping_no].timeBaseId);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetTimeBaseId_ReturnsEmptyOptional_OnNonexistentTbName) {
    // arranged trough fixture

    // act
    auto ret = mappings_handler_.GetTimeBaseId(invalid_time_base_name.c_str());

    // assert
    ASSERT_FALSE(ret.has_value());
}

TEST_F(TsyncIdMappingsHandlerFixture, GetTimeBaseId_ReturnsEmptyOptional_OnMumMappingsIsZeroAndShmIsNullptr) {
    // arranged trough fixture
    mappings_handler_.num_mappings_ = 0;
    mappings_handler_.shared_mem_ = nullptr;

    // act
    auto ret = mappings_handler_.GetTimeBaseId(invalid_time_base_name.c_str());

    // assert
    ASSERT_FALSE(ret.has_value());
}

TEST_F(TsyncIdMappingsHandlerFixture, GetTimeBaseId_ReturnsEmptyOptional_OnNoMappingsZeroAndShmNotNullptr) {
    // arranged trough fixture
    mappings_handler_.num_mappings_ = 0;

    // act
    auto ret = mappings_handler_.GetTimeBaseId(invalid_time_base_name.c_str());

    // assert
    ASSERT_FALSE(ret.has_value());
}

TEST_F(TsyncIdMappingsHandlerFixture, GetTimeBaseId_ReturnsTimeBaseId_OnNoMappingsZeroAndShmNotNullptr) {
    // arranged trough fixture
    mappings_handler_.num_mappings_ = 0;

    // act
    auto ret = mappings_handler_.GetTimeBaseId(mappings_handler_.id_mappings_[invalid_id_mapping_no].instanceSpecifier);

    // assert
    ASSERT_EQ(*ret, mappings_handler_.id_mappings_[invalid_id_mapping_no].timeBaseId);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetTimeBaseName_ReturnsTimeBaseName_OnSuccess) {
    // arranged trough fixture

    // act
    auto ret = mappings_handler_.GetTimeBaseName(mappings_handler_.id_mappings_[invalid_id_mapping_no].timeBaseId);

    // assert
    ASSERT_EQ((*ret).data(), mappings_handler_.id_mappings_[invalid_id_mapping_no].instanceSpecifier);
}

TEST_F(TsyncIdMappingsHandlerFixture, GetTimeBaseName_ReturnsEmptyOptional_OnNonexistentTimeBaseId) {
    // arranged trough fixture

    // act
    auto ret = mappings_handler_.GetTimeBaseName(invalidTimebaseId);

    // assert
    ASSERT_FALSE(ret.has_value());
}

TEST_F(TsyncIdMappingsHandlerFixture, GetTimeBaseName_ReturnsEmptyOptional_OnMumMappingsIsZeroAndShmIsNullptr) {
    // arranged trough fixture
    mappings_handler_.num_mappings_ = 0;
    mappings_handler_.shared_mem_ = nullptr;

    // act
    auto ret = mappings_handler_.GetTimeBaseName(invalidTimebaseId);

    // assert
    ASSERT_FALSE(ret.has_value());
}

TEST_F(TsyncIdMappingsHandlerFixture, GetTimeBaseName_ReturnsTimeBaseName_OnNoMappingsZeroAndShmNotNullptr) {
    // arranged trough fixture
    mappings_handler_.num_mappings_ = 0;

    // act
    auto ret = mappings_handler_.GetTimeBaseName(mappings_handler_.id_mappings_[invalid_id_mapping_no].timeBaseId);

    // assert
    ASSERT_EQ(*ret, mappings_handler_.id_mappings_[invalid_id_mapping_no].instanceSpecifier);
}

TEST_F(TsyncIdMappingsHandlerFixture, AddMapping_ReturnsFalse_OnNoMaxEntriesReached) {
    // arranged trough fixture
    mappings_handler_.num_mappings_ = TsyncIdMappingsHandler::MAX_IDENTIFIERS + 1;

    // act
    auto ret = mappings_handler_.AddMapping(mappings_handler_.id_mappings_[0].timeBaseId,
                                            mappings_handler_.id_mappings_[0].instanceSpecifier);

    // assert
    ASSERT_FALSE(ret);
}

TEST_F(TsyncIdMappingsHandlerFixture, AddMapping_ReturnsTrue_OnSuccess) {
    // arranged trough fixture
    mappings_handler_.num_mappings_ = mappings_handler_.num_mappings_ - 1;

    // act AddMapping increments num_mappings_ by one
    auto ret = mappings_handler_.AddMapping(mappings_handler_.id_mappings_[0].timeBaseId,
                                            mappings_handler_.id_mappings_[0].instanceSpecifier);

    // assert
    ASSERT_TRUE(ret);
}

}  // namespace lib_tsyncidmappingshandler_ut
}  // namespace testing
