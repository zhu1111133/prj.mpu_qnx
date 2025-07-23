// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
//  Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
// =============================================================================================
#include <ara/tsync/synchronized_time_base_status.h>

namespace ara {
namespace tsync {

SynchronizedTimeBaseStatus::SynchronizedTimeBaseStatus() noexcept
    : sync_status_(SynchronizationStatus::kNotSynchronizedUntilStartup), leap_jump_(LeapJump::kTimeLeapNone) {
}

SynchronizationStatus SynchronizedTimeBaseStatus::GetSynchronizationStatus() const noexcept {
    return sync_status_;
}

LeapJump SynchronizedTimeBaseStatus::GetLeapJump() const noexcept {
    return leap_jump_;
}

ara::tsync::Timestamp SynchronizedTimeBaseStatus::GetCreationTime() const noexcept {
    return creation_time_;
}

ara::core::Span<const ara::core::Byte> SynchronizedTimeBaseStatus::GetUserData() const noexcept {
    return user_data_;
}

SynchronizedTimeBaseStatus::SynchronizedTimeBaseStatus(SynchronizedTimeBaseStatus&& other) noexcept
    : sync_status_(std::move(other.sync_status_)),
      leap_jump_(std::move(other.leap_jump_)),
      creation_time_(std::move(other.creation_time_)),
      user_data_(std::move(other.user_data_)) {
}

SynchronizedTimeBaseStatus::SynchronizedTimeBaseStatus(const SynchronizedTimeBaseStatus& other) noexcept
    : sync_status_(other.sync_status_),
      leap_jump_(other.leap_jump_),
      creation_time_(other.creation_time_),
      user_data_(other.user_data_) {
}

SynchronizedTimeBaseStatus& SynchronizedTimeBaseStatus::operator=(SynchronizedTimeBaseStatus&& other) & noexcept {
    sync_status_ = std::move(other.sync_status_);
    leap_jump_ = std::move(other.leap_jump_);
    creation_time_ = std::move(other.creation_time_);
    user_data_ = std::move(other.user_data_);

    return *this;
}

SynchronizedTimeBaseStatus& SynchronizedTimeBaseStatus::operator=(const SynchronizedTimeBaseStatus& other) noexcept {
    sync_status_ = other.sync_status_;
    leap_jump_ = other.leap_jump_;
    creation_time_ = other.creation_time_;
    user_data_ = other.user_data_;

    return *this;
}

}  // namespace tsync
}  // namespace ara
