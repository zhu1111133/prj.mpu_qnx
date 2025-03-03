// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>

#define private public
#include "tsync-utility-lib/TsyncNamedSemaphore.h"
#undef private
#include "ara/core/abort.h"
#include "mocks/include/SysCallsNamedSemMock.h"

namespace ara {
namespace tsync {

std::unique_ptr<::testing::NiceMock<SysCallsNamedSemMock>> named_semaphore_mock;

}  // namespace tsync
}  // namespace ara

using namespace ara::tsync;

#include <iostream>

class TSyncNamedSemaphoreTestFixture : public ::testing::Test {
   public:
    static const int32_t EXIT_CODE;
    static const char* TEST_LOCK_NAME;

   protected:
    void SetUp() override {
        named_semaphore_mock = std::make_unique<::testing::NiceMock<SysCallsNamedSemMock>>();

        // Setup default expectations
        // unsignaled open
        ON_CALL(*named_semaphore_mock, OsSemOpen(::testing::StrEq(TEST_LOCK_NAME), ::testing::_, ::testing::_, 0))
            .WillByDefault(::testing::DoAll([this]() { this->sem_val_ = 0; }, ::testing::Return(&dummy_sem_)));
        // signaled open
        ON_CALL(*named_semaphore_mock, OsSemOpen(::testing::StrEq(TEST_LOCK_NAME), ::testing::_, ::testing::_, 1))
            .WillByDefault(::testing::DoAll([this]() { this->sem_val_ = 1; }, ::testing::Return(&dummy_sem_)));
        ON_CALL(*named_semaphore_mock, OsSemClose(::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*named_semaphore_mock, OsSemUnlink(::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*named_semaphore_mock, OsSemWait(::testing::_))
            .WillByDefault(::testing::DoAll(
                [this]() {
                    if (this->sem_val_ > 0) {
                        --this->sem_val_;
                    }
                },
                ::testing::Return(0)));
        ON_CALL(*named_semaphore_mock, OsSemPost(::testing::_))
            .WillByDefault(::testing::DoAll([this]() { ++this->sem_val_; }, ::testing::Return(0)));
        ON_CALL(*named_semaphore_mock, OsSemTryWait(::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*named_semaphore_mock, OsSemGetValue(::testing::_, ::testing::_))
            .WillByDefault(::testing::DoAll(testing::SetArgPointee<1>(::testing::ByRef(sem_val_)), testing::Return(0)));

        ::testing::Mock::AllowLeak(named_semaphore_mock.get());
        ara::core::SetAbortHandler(&AbortHandler);
    }

    void TearDown() override {
        // As we use here singleton mock object, clear expectations after each test
        named_semaphore_mock.reset(nullptr);
        ara::core::SetAbortHandler(nullptr);
    }

    static void AbortHandler() noexcept {
        // the mock has to be reset here, otherwise the expectations for our death tests
        // will never be met/evaluated.
        named_semaphore_mock.reset(nullptr);
        std::exit(TSyncNamedSemaphoreTestFixture::EXIT_CODE);
    }

    sem_t dummy_sem_;
    unsigned int sem_val_;
};

const int32_t TSyncNamedSemaphoreTestFixture::EXIT_CODE = 42;
const char* TSyncNamedSemaphoreTestFixture::TEST_LOCK_NAME = "TsyncNamedSemaphore_test";

namespace testing {
namespace lib_tsyncnamedsemaphore_ut {

TEST_F(TSyncNamedSemaphoreTestFixture, TsyncNamedSemaphore_SignaledState_TryLockSucceeds) {
    // arrange
    EXPECT_CALL(*named_semaphore_mock,
                OsSemOpen(::testing::StrEq(TEST_LOCK_NAME), ::testing::_, ::testing::_, ::testing::Eq(1)))
        .Times(1);
    EXPECT_CALL(*named_semaphore_mock, OsSemTryWait(::testing::_)).Times(1);
    EXPECT_CALL(*named_semaphore_mock, OsSemClose(::testing::_)).Times(1);
    EXPECT_CALL(*named_semaphore_mock, OsSemUnlink(::testing::StrEq(TEST_LOCK_NAME))).Times(1);

    TsyncNamedSemaphore lock(TEST_LOCK_NAME, TsyncNamedSemaphore::OpenMode::Signaled);

    // act
    auto result = lock.try_lock();

    // assert
    ASSERT_TRUE(result);
}

TEST_F(TSyncNamedSemaphoreTestFixture, TsyncNamedSemaphore_UnsignaledState_TryLockFails) {
    // arrange
    EXPECT_CALL(*named_semaphore_mock,
                OsSemOpen(::testing::StrEq(TEST_LOCK_NAME), ::testing::_, ::testing::_, ::testing::Eq(0)))
        .Times(1);
    EXPECT_CALL(*named_semaphore_mock, OsSemTryWait(::testing::_)).Times(1).WillOnce(::testing::Return(-1));
    EXPECT_CALL(*named_semaphore_mock, OsSemClose(::testing::_)).Times(1);
    EXPECT_CALL(*named_semaphore_mock, OsSemUnlink(::testing::StrCaseEq(TEST_LOCK_NAME))).Times(1);

    TsyncNamedSemaphore lock(TEST_LOCK_NAME, TsyncNamedSemaphore::OpenMode::Unsignaled);

    // act
    auto result = lock.try_lock();

    // assert
    EXPECT_FALSE(result);
}

TEST_F(TSyncNamedSemaphoreTestFixture, TsyncNamedSemaphore_SemOpenFailure_Aborts) {
    // arrange
    ASSERT_EXIT(
        {
            EXPECT_CALL(*named_semaphore_mock, OsSemOpen(::testing::_, ::testing::_, ::testing::_, ::testing::_))
                .Times(1)
                .WillOnce(::testing::Return(SEM_FAILED));

            // act
            TsyncNamedSemaphore sem(TEST_LOCK_NAME, TsyncNamedSemaphore::OpenMode::Signaled);
        },
        ::testing::ExitedWithCode(TSyncNamedSemaphoreTestFixture::EXIT_CODE), ".*failed to create semaphore.*");
}

TEST_F(TSyncNamedSemaphoreTestFixture, GetValue_OnError_ReturnsMinusOne) {
    // arrange
    EXPECT_CALL(*named_semaphore_mock,
                OsSemOpen(::testing::StrEq(TEST_LOCK_NAME), ::testing::_, ::testing::_, ::testing::Eq(1)))
        .Times(1);
    EXPECT_CALL(*named_semaphore_mock, OsSemGetValue(::testing::_, ::testing::_))
        .Times(1)
        .WillOnce(::testing::Return(-1));
    EXPECT_CALL(*named_semaphore_mock, OsSemClose(::testing::_)).Times(1);
    EXPECT_CALL(*named_semaphore_mock, OsSemUnlink(::testing::StrEq(TEST_LOCK_NAME))).Times(1);

    TsyncNamedSemaphore sem(TEST_LOCK_NAME, TsyncNamedSemaphore::OpenMode::Signaled);

    // act
    auto result = sem.get_value();

    // assert
    ASSERT_EQ(result, -1);
}

TEST_F(TSyncNamedSemaphoreTestFixture, GetValue_VariousSemaphoreStates_ReturnsCorrectValues) {
    // arrange
    EXPECT_CALL(*named_semaphore_mock,
                OsSemOpen(::testing::StrEq(TEST_LOCK_NAME), ::testing::_, ::testing::_, ::testing::Eq(0)))
        .Times(1);
    EXPECT_CALL(*named_semaphore_mock, OsSemWait(::testing::_)).Times(1);
    EXPECT_CALL(*named_semaphore_mock, OsSemPost(::testing::_)).Times(3);
    EXPECT_CALL(*named_semaphore_mock, OsSemGetValue(::testing::_, ::testing::_)).Times(5);
    EXPECT_CALL(*named_semaphore_mock, OsSemClose(::testing::_)).Times(1);
    EXPECT_CALL(*named_semaphore_mock, OsSemUnlink(::testing::StrEq(TEST_LOCK_NAME))).Times(1);

    TsyncNamedSemaphore lock(TEST_LOCK_NAME, TsyncNamedSemaphore::OpenMode::Unsignaled);

    // act and assert (various steps)
    int v = lock.get_value();
    ASSERT_EQ(0, v);
    lock.unlock();
    v = lock.get_value();
    ASSERT_EQ(1, v);
    lock.unlock();
    ASSERT_EQ(2, lock.get_value());
    lock.unlock();
    ASSERT_EQ(3, lock.get_value());
    lock.lock();
    ASSERT_EQ(2, lock.get_value());
}

TEST_F(TSyncNamedSemaphoreTestFixture, TryLock_UnsignaledSemapore_Fails) {
    // arrange
    EXPECT_CALL(*named_semaphore_mock,
                OsSemOpen(::testing::StrEq(TEST_LOCK_NAME), ::testing::_, ::testing::_, ::testing::Eq(0)))
        .Times(1);
    EXPECT_CALL(*named_semaphore_mock, OsSemTryWait(::testing::_)).Times(1).WillOnce(::testing::Return(-1));
    EXPECT_CALL(*named_semaphore_mock, OsSemClose(::testing::_)).Times(1);
    EXPECT_CALL(*named_semaphore_mock, OsSemUnlink(::testing::StrEq(TEST_LOCK_NAME))).Times(1);

    TsyncNamedSemaphore lock(TEST_LOCK_NAME, TsyncNamedSemaphore::OpenMode::Unsignaled);

    // act
    auto result = lock.try_lock();

    // assert
    ASSERT_FALSE(result);
}

TEST_F(TSyncNamedSemaphoreTestFixture, Lock_OnError_Aborts) {
    // arrange
    ASSERT_EXIT(
        {
            EXPECT_CALL(*named_semaphore_mock, OsSemWait(::testing::_)).Times(1).WillOnce(::testing::Return(-1));

            TsyncNamedSemaphore lock(TEST_LOCK_NAME, TsyncNamedSemaphore::OpenMode::Unsignaled);

            // act
            lock.lock();
        },
        ::testing::ExitedWithCode(TSyncNamedSemaphoreTestFixture::EXIT_CODE), ".*sem_wait failed for semaphore.*");
}

TEST_F(TSyncNamedSemaphoreTestFixture, Unlock_OnError_Aborts) {
    // arrange
    ASSERT_EXIT(
        {
            EXPECT_CALL(*named_semaphore_mock, OsSemPost(::testing::_)).Times(1).WillOnce(::testing::Return(-1));

            TsyncNamedSemaphore lock(TEST_LOCK_NAME, TsyncNamedSemaphore::OpenMode::Unsignaled);

            // act
            lock.unlock();
        },
        ::testing::ExitedWithCode(TSyncNamedSemaphoreTestFixture::EXIT_CODE), ".*sem_post failed for semaphore.*");
}

}  // namespace lib_tsyncnamedsemaphore_ut
}  // namespace testing
