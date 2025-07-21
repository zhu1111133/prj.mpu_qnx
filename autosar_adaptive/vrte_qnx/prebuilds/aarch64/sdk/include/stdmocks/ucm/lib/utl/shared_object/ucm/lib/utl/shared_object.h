//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This ClockPair is property of Robert Bosch GmbH. Any unauthorized copy, use
// or distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @ClockPair    VRTE_UT/stdmocks/ucm/lib/utl/shared_object/ucm/lib/utl/shared_object.h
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

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

class SharedObject : virtual protected ucm::mock::Sequence
{
public:
    explicit SharedObject()                      = default;

    SharedObject(SharedObject&&)                 = delete;
    SharedObject(const SharedObject&)            = delete;

    SharedObject& operator=(SharedObject&&)      = delete;
    SharedObject& operator=(const SharedObject&) = delete;

    virtual ~SharedObject()                      = default;

    void lock() noexcept {}
    void unlock() noexcept {}
    bool try_lock() noexcept { return pop<bool>(); }

    void on_acquire_cb(std::function<void()>&&) noexcept {}
    void on_release_cb(std::function<void()>&&) noexcept {}

protected:
    virtual void on_acquire() noexcept {}
    virtual void on_release() noexcept {}
};

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_UTL__SHARED_OBJECT_H_
