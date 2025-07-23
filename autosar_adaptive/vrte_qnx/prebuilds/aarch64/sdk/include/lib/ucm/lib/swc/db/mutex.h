//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/swc/db/mutex.h
/// @brief
/// @copyright    Robert Bosch GmbH 2020
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__MUTEX_H_
#define UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__MUTEX_H_

#include <shared_mutex>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace db {

class Mutex
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_ucm_lib_swc_DBMutex, CTor);
    FRIEND_TEST(Test_ucm_lib_swc_DBMutex, Lock);
    FRIEND_TEST(Test_ucm_lib_swc_DBMutex, TryLock);
    FRIEND_TEST(Test_ucm_lib_swc_DBMutex, TryLockFor);
    FRIEND_TEST(Test_ucm_lib_swc_DBMutex, LockShared);
    FRIEND_TEST(Test_ucm_lib_swc_DBMutex, TryLockShared);
    FRIEND_TEST(Test_ucm_lib_swc_DBMutex, TryLockSharedFor);
#endif

public:
    explicit Mutex() = default;

    Mutex(Mutex&&)      = delete;
    Mutex(Mutex const&) = delete;

    Mutex& operator=(Mutex&&)      = delete;
    Mutex& operator=(Mutex const&) = delete;

    virtual ~Mutex() = default;

    /// @brief Acquire lock to the Mutex.
    virtual void lock();

    /// @brief Release lock to the Mutex.
    virtual void unlock();

    /// @brief Check if lock to the Mutex can be acquired.
    virtual bool try_lock();

    /// @brief Check if lock to the Mutex can be acquired for given
    ///        number of seconds.
    /// @param[in] seconds Number of seconds
    virtual bool try_lock_for(unsigned long seconds);

    /// @brief Acquire shared lock to the Mutex.
    virtual void lock_shared();

    /// @brief Release a shared lock to the Mutex.
    virtual void unlock_shared();

    /// @brief Check if a shared lock to the Mutex can be acquired.
    virtual bool try_lock_shared();

    /// @brief Check if a shared lock to the Mutex can be acquired for given
    ///        number of seconds.
    /// @param[in] seconds Number of seconds
    virtual bool try_lock_shared_for(unsigned long seconds);

private:
    mutable std::shared_timed_mutex mutex_{};
};

}  // namespace db
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY_UCM_LIB_SWC_DB__MUTEX_H_
