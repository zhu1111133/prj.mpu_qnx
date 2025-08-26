// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      Lib_SynchronizedTimeBaseConsumer_BT.cpp
/// @brief     binary tests - SynchronizedTimeBaseConsumer API
//=============================================================================

#include <gtest/gtest.h>

#include <algorithm>
// class under test
#include "ara/tsync/synchronized_time_base_status.h"
#include "internal/TsyncAccessMediator.h"

using ara::core::Byte;
using ara::core::Span;
using ara::tsync::LeapJump;
using ara::tsync::SynchronizationStatus;
using ara::tsync::SynchronizedTimeBaseStatus;
using ara::tsync::Timestamp;
using ara::tsync::TsyncAccessMediator;

const SynchronizationStatus sync_status = SynchronizationStatus::kSynchronized;
const LeapJump leap_jump = LeapJump::kTimeLeapFuture;
const Byte ud_arr[3] = {Byte(static_cast<unsigned char>(1)), Byte(static_cast<unsigned char>(2)),
                        Byte(static_cast<unsigned char>(3))};
const ara::core::Span<const Byte> ud_span = ud_arr;

namespace testing {
namespace lib_synchronizedtimebasestatus_ut {

TEST(SynchronizedTimeBaseStatus, Ctor) {
    SynchronizedTimeBaseStatus status = TsyncAccessMediator::GetSynchronizedTimeBaseStatusInstance();
    ASSERT_EQ(status.GetSynchronizationStatus(), SynchronizationStatus::kNotSynchronizedUntilStartup);
    ASSERT_EQ(status.GetLeapJump(), LeapJump::kTimeLeapNone);
    ASSERT_EQ(status.GetCreationTime().time_since_epoch(), Timestamp::duration::zero());
    ASSERT_TRUE(status.GetUserData().empty());
}

TEST(SynchronizedTimeBaseStatus, MoveCtor) {
    SynchronizedTimeBaseStatus status = TsyncAccessMediator::GetSynchronizedTimeBaseStatusInstance();

    Timestamp time_stamp(std::chrono::system_clock::now().time_since_epoch());

    TsyncAccessMediator::SetSynchronizedTimeBaseStatusSynchronizationStatus(status, sync_status);
    TsyncAccessMediator::SetSynchronizedTimeBaseStatusLeapJump(status, leap_jump);
    TsyncAccessMediator::SetSynchronizedTimeBaseStatusCreationTime(status, time_stamp);
    TsyncAccessMediator::SetSynchronizedTimeBaseStatusUserData(status, ud_span);

    SynchronizedTimeBaseStatus moved_status(std::move(status));
    ASSERT_EQ(moved_status.GetSynchronizationStatus(), sync_status);
    ASSERT_EQ(moved_status.GetLeapJump(), leap_jump);
    ASSERT_EQ(moved_status.GetCreationTime(), time_stamp);
    ASSERT_TRUE(std::equal(moved_status.GetUserData().begin(), moved_status.GetUserData().end(), ud_span.begin(),
                           ud_span.end()));
}

TEST(SynchronizedTimeBaseStatus, CopyCtor) {
    SynchronizedTimeBaseStatus status = TsyncAccessMediator::GetSynchronizedTimeBaseStatusInstance();

    Timestamp time_stamp(std::chrono::system_clock::now().time_since_epoch());

    TsyncAccessMediator::SetSynchronizedTimeBaseStatusSynchronizationStatus(status, sync_status);
    TsyncAccessMediator::SetSynchronizedTimeBaseStatusLeapJump(status, leap_jump);
    TsyncAccessMediator::SetSynchronizedTimeBaseStatusCreationTime(status, time_stamp);
    TsyncAccessMediator::SetSynchronizedTimeBaseStatusUserData(status, ud_span);

    SynchronizedTimeBaseStatus copied_status(status);
    ASSERT_EQ(copied_status.GetSynchronizationStatus(), sync_status);
    ASSERT_EQ(copied_status.GetLeapJump(), leap_jump);
    ASSERT_EQ(copied_status.GetCreationTime(), time_stamp);
    ASSERT_TRUE(std::equal(copied_status.GetUserData().begin(), copied_status.GetUserData().end(), ud_span.begin(),
                           ud_span.end()));
}

TEST(SynchronizedTimeBaseStatus, MoveAssignment) {
    SynchronizedTimeBaseStatus status = TsyncAccessMediator::GetSynchronizedTimeBaseStatusInstance();

    Timestamp time_stamp(std::chrono::system_clock::now().time_since_epoch());

    TsyncAccessMediator::SetSynchronizedTimeBaseStatusSynchronizationStatus(status, sync_status);
    TsyncAccessMediator::SetSynchronizedTimeBaseStatusLeapJump(status, leap_jump);
    TsyncAccessMediator::SetSynchronizedTimeBaseStatusCreationTime(status, time_stamp);
    TsyncAccessMediator::SetSynchronizedTimeBaseStatusUserData(status, ud_span);

    SynchronizedTimeBaseStatus moved_status = TsyncAccessMediator::GetSynchronizedTimeBaseStatusInstance();
    moved_status = std::move(status);
    ASSERT_EQ(moved_status.GetSynchronizationStatus(), sync_status);
    ASSERT_EQ(moved_status.GetLeapJump(), leap_jump);
    ASSERT_EQ(moved_status.GetCreationTime(), time_stamp);
    ASSERT_TRUE(std::equal(moved_status.GetUserData().begin(), moved_status.GetUserData().end(), ud_span.begin(),
                           ud_span.end()));
}

TEST(SynchronizedTimeBaseStatus, CopyAssignment) {
    SynchronizedTimeBaseStatus status = TsyncAccessMediator::GetSynchronizedTimeBaseStatusInstance();

    Timestamp time_stamp(std::chrono::system_clock::now().time_since_epoch());

    TsyncAccessMediator::SetSynchronizedTimeBaseStatusSynchronizationStatus(status, sync_status);
    TsyncAccessMediator::SetSynchronizedTimeBaseStatusLeapJump(status, leap_jump);
    TsyncAccessMediator::SetSynchronizedTimeBaseStatusCreationTime(status, time_stamp);
    TsyncAccessMediator::SetSynchronizedTimeBaseStatusUserData(status, ud_span);

    SynchronizedTimeBaseStatus copied_status = TsyncAccessMediator::GetSynchronizedTimeBaseStatusInstance();
    copied_status = status;
    ASSERT_EQ(copied_status.GetSynchronizationStatus(), sync_status);
    ASSERT_EQ(copied_status.GetLeapJump(), leap_jump);
    ASSERT_EQ(copied_status.GetCreationTime(), time_stamp);
    ASSERT_TRUE(std::equal(copied_status.GetUserData().begin(), copied_status.GetUserData().end(), ud_span.begin(),
                           ud_span.end()));
}

TEST(SynchronizedTimeBaseStatus, GetSynchronizationStatus) {
    SynchronizedTimeBaseStatus status = TsyncAccessMediator::GetSynchronizedTimeBaseStatusInstance();
    TsyncAccessMediator::SetSynchronizedTimeBaseStatusSynchronizationStatus(status, sync_status);
    ASSERT_EQ(status.GetSynchronizationStatus(), sync_status);
}

TEST(SynchronizedTimeBaseStatus, GetLeapJump) {
    SynchronizedTimeBaseStatus status = TsyncAccessMediator::GetSynchronizedTimeBaseStatusInstance();
    TsyncAccessMediator::SetSynchronizedTimeBaseStatusLeapJump(status, leap_jump);
    ASSERT_EQ(status.GetLeapJump(), leap_jump);
}

TEST(SynchronizedTimeBaseStatus, GetCreationTime) {
    SynchronizedTimeBaseStatus status = TsyncAccessMediator::GetSynchronizedTimeBaseStatusInstance();
    Timestamp time_stamp(std::chrono::system_clock::now().time_since_epoch());

    TsyncAccessMediator::SetSynchronizedTimeBaseStatusCreationTime(status, time_stamp);
    ASSERT_EQ(status.GetCreationTime(), time_stamp);
}

TEST(SynchronizedTimeBaseStatus, GetUserData) {
    SynchronizedTimeBaseStatus status = TsyncAccessMediator::GetSynchronizedTimeBaseStatusInstance();
    TsyncAccessMediator::SetSynchronizedTimeBaseStatusUserData(status, ud_span);
    ASSERT_TRUE(std::equal(status.GetUserData().begin(), status.GetUserData().end(), ud_span.begin(), ud_span.end()));
}

}  // namespace lib_synchronizedtimebasestatus_ut
}  // namespace testing
