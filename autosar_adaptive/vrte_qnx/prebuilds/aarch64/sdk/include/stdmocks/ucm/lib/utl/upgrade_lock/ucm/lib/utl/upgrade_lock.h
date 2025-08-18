//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/utl/upgrade_lock.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Hans Berghaell
/// @version
/// @remarks

#ifndef UCMS_PLATFORM__UCM_LIB_UTL__UPGRADE_LOCK_H_
#define UCMS_PLATFORM__UCM_LIB_UTL__UPGRADE_LOCK_H_

#include <mutex>
#include <atomic>
#include <functional>
#include <shared_mutex>
#include <condition_variable>

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

struct UpgradeLock;

class UpgradeMutex final : virtual protected ucm::mock::Sequence
{
public:
    std::mutex unique{};
    std::shared_timed_mutex shared{};
    std::condition_variable cv{};
    bool set_next_upgrade(UpgradeLock&) { return pop<bool>(); }
    void clr_next_upgrade(UpgradeLock&){};
};

class UpgradeLock final : virtual protected ucm::mock::Sequence
{
public:
    enum class Mode
    {
        deferred,     ///< no lock
        shared,       ///< blocking wait for a shared lock
        upgrade,      ///< blocking wait for a upgradable shared lock
        unique,       ///< blocking wait for a downgradable unique lock
        try_shared,   ///< non-blocking version of shared()
        try_upgrade,  ///< non-blocking version of upgrade()
        try_unique    ///< non-blocking version of unique()
    };

    using UMtx = std::mutex;
    using SMtx = std::shared_timed_mutex;

    ~UpgradeLock(){};
    explicit UpgradeLock(UpgradeMutex&, Mode){};

    UpgradeLock(UpgradeLock&&)                 = delete;
    UpgradeLock(UpgradeLock const&)            = delete;
    UpgradeLock& operator=(UpgradeLock&&)      = delete;
    UpgradeLock& operator=(UpgradeLock const&) = delete;

    void unlock() {}
    void shared() {}
    void upgrade() {}
    void unique() {}
    bool try_shared() { return pop<bool>(); }
    bool try_upgrade() { return pop<bool>(); }
    bool try_unique() { return pop<bool>(); }
    bool next_upgrade() { return pop<bool>(); }
    bool next_upgrade_wait() { return pop<bool>(); }

    template <typename T, typename U>
    bool retry_upgrade_if(T const&, U)
    {
        return pop<bool>();
    }

    explicit operator bool() const { return pop<bool>(); }

    template <typename T, typename U>
    void unique(T& lhs, U rhs)
    {
        lhs = rhs;
    }

    void unique(std::function<void()>&& fn) { fn(); }
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif // UCMS_PLATFORM__UCM_LIB_UTL__UPGRADE_LOCK_H_
