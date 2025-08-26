// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2018-2023 by Robert Bosch GmbH and ETAS GmbH.
//  All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         tests/VRTE_UT/ucm/lib/utl/object_locker/ucm/lib/utl/object_locker.h
/// @brief
/// @copyright    Robert Bosch GmbH 2020
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UTL__OBJECT_LOCKER_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UTL__OBJECT_LOCKER_H_

#include <functional>

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

class ObjectLocker : virtual protected ucm::mock::Sequence
{
public:
    explicit ObjectLocker() noexcept = default;

    // copy semantics
    ObjectLocker(const ObjectLocker&)            = delete;
    ObjectLocker& operator=(const ObjectLocker&) = delete;

    // move semantic
    ObjectLocker(ObjectLocker&&) noexcept   = delete;
    ObjectLocker& operator=(ObjectLocker&&) = delete;

    virtual ~ObjectLocker() = default;

    bool lock() noexcept { return pop<bool>(); }

    bool try_lock() noexcept { return lock(); }

    bool unlock() noexcept
    {
        bool cur = pop<bool>();
        if (cur) {
            if (on_release_) {
                on_release_();
            }
        }
        return cur;
    }

    virtual void touch() noexcept {}

    bool is_locked() const noexcept { return pop<bool>(); }

    void on_acquire(std::function<void()>&&) noexcept {}
    void on_release(std::function<void()>&& func) noexcept
    {
        on_release_ = std::move(func);
    }

protected:
    std::function<void()> on_release_{};
    std::function<void()> on_acquire_{};
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UTL__OBJECT_LOCKER_H_
