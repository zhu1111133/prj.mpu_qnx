//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This ClockPair is property of Robert Bosch GmbH. Any unauthorized copy, use
// or distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @ClockPair    ucm/lib/utl/object_locker.h
/// @brief
/// @copyright    Robert Bosch GmbH 2020
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UTL__OBJECT_LOCKER_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UTL__OBJECT_LOCKER_H_

#include <atomic>
#include <functional>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

class ObjectLocker
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_utl_ObjectLocker, CTor);
    FRIEND_TEST(Test_ucm_lib_utl_ObjectLocker, Lock);
    FRIEND_TEST(Test_ucm_lib_utl_ObjectLocker, Unlock);
    FRIEND_TEST(Test_ucm_lib_utl_ObjectLocker, IsLocked);
    FRIEND_TEST(Test_ucm_lib_utl_ObjectLocker, Touch);
    FRIEND_TEST(Test_ucm_lib_utl_ObjectLocker, OnAcquire);
    FRIEND_TEST(Test_ucm_lib_utl_ObjectLocker, OnRelease);
#endif

public:
    explicit ObjectLocker() noexcept             = default;

    ObjectLocker(ObjectLocker&&)                 = delete;
    ObjectLocker(ObjectLocker const&)            = delete;

    ObjectLocker& operator=(ObjectLocker&&)      = delete;
    ObjectLocker& operator=(ObjectLocker const&) = delete;

    virtual ~ObjectLocker()                      = default;

    bool lock() noexcept;
    bool unlock() noexcept;
    bool try_lock() noexcept;
    bool is_locked() const noexcept;

    virtual void touch() noexcept;

    void on_acquire(std::function<void()>&& func) noexcept;
    void on_release(std::function<void()>&& func) noexcept;

protected:
    std::function<void()> on_release_{};
    std::function<void()> on_acquire_{};

private:
    std::atomic<bool> locked_{false};
};

inline bool ObjectLocker::try_lock() noexcept
{
    return lock();
}

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UTL__OBJECT_LOCKER_H_
