#include <ara/tsync/synchronized_time_base_status.h>

namespace ara {
namespace tsync {

SynchronizedTimeBaseStatus::SynchronizedTimeBaseStatus() noexcept
    : _syncStatus(SynchronizationStatus::kNotSynchronizedUntilStartup), _leapJump(LeapJump::kTimeLeapNone) {
}

SynchronizationStatus SynchronizedTimeBaseStatus::GetSynchronizationStatus() const noexcept {
    return _syncStatus;
}

LeapJump SynchronizedTimeBaseStatus::GetLeapJump() const noexcept {
    return _leapJump;
}

ara::tsync::Timestamp SynchronizedTimeBaseStatus::GetCreationTime() const noexcept {
    return _creationTime;
}

ara::core::Span<const ara::core::Byte> SynchronizedTimeBaseStatus::GetUserData() const noexcept {
    return _userData;
}

SynchronizedTimeBaseStatus::SynchronizedTimeBaseStatus(SynchronizedTimeBaseStatus&& other) noexcept
    : _syncStatus(std::move(other._syncStatus)),
      _leapJump(std::move(other._leapJump)),
      _creationTime(std::move(other._creationTime)),
      _userData(std::move(other._userData)) {
}

SynchronizedTimeBaseStatus::SynchronizedTimeBaseStatus(const SynchronizedTimeBaseStatus& other) noexcept
    : _syncStatus(other._syncStatus),
      _leapJump(other._leapJump),
      _creationTime(other._creationTime),
      _userData(other._userData) {
}

SynchronizedTimeBaseStatus& SynchronizedTimeBaseStatus::operator=(SynchronizedTimeBaseStatus&& other) & noexcept {
    _syncStatus = std::move(other._syncStatus);
    _leapJump = std::move(other._leapJump);
    _creationTime = std::move(other._creationTime);
    _userData = std::move(other._userData);

    return *this;
}

SynchronizedTimeBaseStatus& SynchronizedTimeBaseStatus::operator=(const SynchronizedTimeBaseStatus& other) noexcept {
    _syncStatus = other._syncStatus;
    _leapJump = other._leapJump;
    _creationTime = other._creationTime;
    _userData = other._userData;

    return *this;
}

}  // namespace tsync
}  // namespace ara
