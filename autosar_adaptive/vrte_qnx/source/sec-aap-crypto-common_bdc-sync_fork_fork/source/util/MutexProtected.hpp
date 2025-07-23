#ifndef CRYPTO_UTIL_MUTEXPROTECTED
#define CRYPTO_UTIL_MUTEXPROTECTED

#include <mutex>

namespace ara
{
namespace crypto
{

/// Protects access to a value with a mutex.
///
/// MutexProtected bundles up a mutex and a given value.
/// Provides two methods: WithUnique() and WithShared().
/// Both take a callback.
/// When called, they will lock the mutex, call the callback,
/// unlock the mutex and return the the callback's return value.
/// WithUnique() provides read-write access and WithShared() read-only access.
///
/// @note:
/// The callback should not return a reference/pointer to the value.
/// If it does, that reference/pointer will not be protected by the mutex
/// and therefore the value can be corrupted.
///
template<typename T>
class MutexProtected final
{
public:
    MutexProtected() = default;

    // clang-format off
    // RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "cannot pass by value since it can receive types which are not cheap to copy", true)
    // clang-format on
    MutexProtected(const T& v): mValue{v} {};

    ~MutexProtected() = default;

    MutexProtected(const MutexProtected&) = delete;
    MutexProtected& operator=(const MutexProtected&) = delete;
    MutexProtected(MutexProtected&&) = delete;
    MutexProtected& operator=(MutexProtected&&) = delete;

    /// @brief lock, execute callback with the value, unlock, and return
    template<typename Callback>
    auto WithUnique(Callback callback) -> decltype(auto)
    {
        // coverity[autosar_cpp14_m0_1_9_violation] Variable "l" is used to lock/unlock mutex - PWI #61941
        // coverity[autosar_cpp14_m0_1_3_violation] Variable "l" is used to lock/unlock mutex - PWI #61941
        std::lock_guard<std::mutex> l{mMutex};
        return callback(mValue);
    }

    /// @brief lock, execute callback with the value, unlock, and return
    template<typename Callback>
    auto WithShared(Callback callback) const -> decltype(auto)
    {   
        // coverity[autosar_cpp14_m0_1_9_violation] Variable "l" is used to lock/unlock mutex - PWI #61941
        // coverity[autosar_cpp14_m0_1_3_violation] Variable "l" is used to lock/unlock mutex - PWI #61941
        std::lock_guard<std::mutex> l{mMutex};
        return callback(mValue);
    }

private:
    T mValue{};
    mutable std::mutex mMutex{};
};

} // namespace crypto
} // namespace ara

#endif
