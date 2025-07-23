// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
#include <gtest/gtest.h>
#define private public
#include "internal/TsyncReadWriteLock.h"
#undef private
#include "ara/core/abort.h"
#include "ara/core/span.h"
#include "ara/core/utility.h"
#include "mocks/include/SysCallsReadWriteLockMock.h"

using ara::core::Byte;
using ara::core::Span;

using namespace ara::tsync;
std::unique_ptr<SysCallsReadWriteLockMock> ara::tsync::rw_lock_mock;

class TSyncReadWriteLockTestFixture : public ::testing::Test {
   public:
    static const int32_t EXIT_CODE;

   protected:
    void SetUp() override {
        rw_lock_mock = std::make_unique<SysCallsReadWriteLockMock>();

        // Setup default expectations for success cases
        ON_CALL(*rw_lock_mock, OsRwLockInitAttr(::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*rw_lock_mock, OsRwLockDestroyAttr(::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*rw_lock_mock, OsRwLockAttrSetPShared(::testing::_, ::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*rw_lock_mock, OsRwLockInit(::testing::_, ::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*rw_lock_mock, OsRwLockTryReadLock(::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*rw_lock_mock, OsRwLockReadLock(::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*rw_lock_mock, OsRwLockTryWriteLock(::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*rw_lock_mock, OsRwLockWriteLock(::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*rw_lock_mock, OsRwLockUnlock(::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*rw_lock_mock, OsRwLockDestroyLock(::testing::_)).WillByDefault(::testing::Return(0));

        // install abort handler for our death tests
        ara::core::SetAbortHandler(&AbortHandler);
        // As we use here singleton mock object, clear expectations after each test
        ::testing::Mock::AllowLeak(rw_lock_mock.get());
    }

    void TearDown() override {
        rw_lock_mock.reset();

        ara::core::SetAbortHandler(nullptr);
    }

    static void AbortHandler() noexcept {
        // the mock has to be reset here, otherwise the expectations for our death tests
        // will never be met/evaluated.
        rw_lock_mock.reset();
        std::exit(EXIT_CODE);
    }
};

const int32_t TSyncReadWriteLockTestFixture::EXIT_CODE = 42;

namespace testing {
namespace lib_tsyncreadwritelock_ut {

TEST_F(TSyncReadWriteLockTestFixture, Open_OsRwLockInitAttrFail_Exit) {
    // Assert
    ASSERT_EXIT(
        {
            // Arange
            EXPECT_CALL(*rw_lock_mock, OsRwLockInitAttr(::testing::_)).WillOnce(::testing::Return(-1));

            // Act
            pthread_rwlock_t attr;
            TsyncReadWriteLock lock;
            lock.Open(&attr, TsyncReadWriteLock::LockMode::Read);
        },
        ::testing::ExitedWithCode(TSyncReadWriteLockTestFixture::EXIT_CODE), "pthreadrw_lock_attr_init failed");
}

TEST_F(TSyncReadWriteLockTestFixture, Open_OsRwLockAttrSetPSharedFail_Exit) {
    // Assert
    ASSERT_EXIT(
        {
            // Arange
            EXPECT_CALL(*rw_lock_mock, OsRwLockAttrSetPShared(::testing::_, ::testing::_))
                .WillOnce(::testing::Return(-1));

            // Act
            pthread_rwlock_t attr;
            TsyncReadWriteLock lock;
            lock.Open(&attr, TsyncReadWriteLock::LockMode::Read);
        },
        ::testing::ExitedWithCode(TSyncReadWriteLockTestFixture::EXIT_CODE), "pthreadrw_lock_attr_setpshared failed");
}

TEST_F(TSyncReadWriteLockTestFixture, Open_OsRwLockInitFail_Exit) {
    // Assert
    ASSERT_EXIT(
        {
            // Arange
            EXPECT_CALL(*rw_lock_mock, OsRwLockInit(::testing::_, ::testing::_)).WillOnce(::testing::Return(-1));

            // Act
            pthread_rwlock_t attr;
            TsyncReadWriteLock lock;
            lock.Open(&attr, TsyncReadWriteLock::LockMode::Write);
        },
        ::testing::ExitedWithCode(TSyncReadWriteLockTestFixture::EXIT_CODE), "pthreadrw_lock__init failed");
}

TEST_F(TSyncReadWriteLockTestFixture, try_lock_OsRwLockTryWriteLockSuccess_Success) {
    // Act
    pthread_rwlock_t attr;
    TsyncReadWriteLock lock;
    lock.Open(&attr, TsyncReadWriteLock::LockMode::Write);
    bool res = lock.try_lock();

    // Assert
    ASSERT_TRUE(res);
}

TEST_F(TSyncReadWriteLockTestFixture, lock_OsRwLockWriteLockFail_Exit) {
    // Assert
    ASSERT_EXIT(
        {
            // Arange
            EXPECT_CALL(*rw_lock_mock, OsRwLockWriteLock(::testing::_)).WillOnce(::testing::Return(-1));

            // Act
            pthread_rwlock_t attr;
            TsyncReadWriteLock lock;
            lock.Open(&attr, TsyncReadWriteLock::LockMode::Write);

            lock.lock();
        },
        ::testing::ExitedWithCode(TSyncReadWriteLockTestFixture::EXIT_CODE), "TsyncReadWriteLock::lock\\(\\) failed");
}

TEST_F(TSyncReadWriteLockTestFixture, unlock_OsRwLockUnlockFail_Exit) {
    // Assert
    ASSERT_EXIT(
        {
            // Arange
            EXPECT_CALL(*rw_lock_mock, OsRwLockUnlock(::testing::_)).WillOnce(::testing::Return(-1));

            // Act
            pthread_rwlock_t attr;
            TsyncReadWriteLock lock;
            lock.Open(&attr, TsyncReadWriteLock::LockMode::Write);

            lock.lock();
            lock.unlock();
        },
        ::testing::ExitedWithCode(TSyncReadWriteLockTestFixture::EXIT_CODE), "TsyncReadWriteLock::unlock\\(\\) failed");
}

}  // namespace lib_tsyncreadwritelock_ut
}  // namespace testing
