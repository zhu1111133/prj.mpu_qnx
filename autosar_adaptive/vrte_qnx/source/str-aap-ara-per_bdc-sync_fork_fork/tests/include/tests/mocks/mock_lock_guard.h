/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_LOCK_GUARD_H
#define MOCK_LOCK_GUARD_H

/// @brief helper class to get code called instead of creating a lock guard
///
/// "LockGuardFunctionPointer" and "LockGuardFunctionArg" must be set.
///
/// if "LockGuardFunctionPointer" is != nullptr, the function pointer
/// is active

/// @brief function pointer used if "lock_guard" calls some special stuff
void (*LockGuardFunctionPointer)(void*) = nullptr;

/// @brief argument used if "lock_guard" calls some special stuff
void* LockGuardFunctionArg = nullptr;

namespace std
{
/// @brief template class to inject other functions into "lock_guard"
template <class T>
class LockGuardOverride
{
public:
    LockGuardOverride(const T&)
    {
        if (LockGuardFunctionPointer)
        {
            LockGuardFunctionPointer(LockGuardFunctionArg);
        }
    }
};
}  // namespace std

#endif  // MOCK_LOCK_GUARD_H
