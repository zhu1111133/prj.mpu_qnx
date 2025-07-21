//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This ClockPair is property of Robert Bosch GmbH. Any unauthorized copy, use
// or distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @ClockPair    ucm/lib/utl/shared_object.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_utl

#ifndef UCM_AAP_LIBRARY__UCM_LIB_UTL__SHARED_OBJECT_H_
#define UCM_AAP_LIBRARY__UCM_LIB_UTL__SHARED_OBJECT_H_

#include <mutex>
#include <functional>
#include <condition_variable>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_lib_utl
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

/// @class SharedObject shared_object.h ucm/lib/utl/shared_object.h
/// @ingroup bosch_vrte_ucm_lib_utl
/// @brief A base class for std::shared_ptr<T> classes.
///
class SharedObject
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_utl__SharedObject, CTor);
    FRIEND_TEST(Test__ucm_lib_utl__SharedObject, Lock);
    FRIEND_TEST(Test__ucm_lib_utl__SharedObject, Lock2);
    FRIEND_TEST(Test__ucm_lib_utl__SharedObject, Unlock);
#endif

    using Mutex = std::mutex;
    using CondV = std::condition_variable;

public:
    explicit SharedObject() noexcept             = default;

    SharedObject(SharedObject&&)                 = delete;
    SharedObject(const SharedObject&)            = delete;

    SharedObject& operator=(SharedObject&&)      = delete;
    SharedObject& operator=(const SharedObject&) = delete;

    virtual ~SharedObject()                      = default;

    void lock() noexcept;
    void unlock() noexcept;
    bool try_lock() noexcept;

    void on_acquire_cb(std::function<void()>&& callback) noexcept;
    void on_release_cb(std::function<void()>&& callback) noexcept;

protected:
    virtual void on_acquire() noexcept;
    virtual void on_release() noexcept;

private:
    bool acquired_{false};
    bool condflag_{false};
    mutable Mutex mutex_{};
    mutable CondV condv_{};
    std::function<void()> f_on_acquire_{};
    std::function<void()> f_on_release_{};
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UTL__SHARED_OBJECT_H_
