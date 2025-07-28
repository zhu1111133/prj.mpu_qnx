//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/app/rte/sys/thread_attr/ucm/app/rte/sys/thread_attr.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_app_rte_sys

#ifndef UCM_AAP_LIBRARY__UCM_APP_RTE_SYS__THREAD_ATTR_H_
#define UCM_AAP_LIBRARY__UCM_APP_RTE_SYS__THREAD_ATTR_H_

#include <pthread.h>

#include <limits>
#include "ucm/lib/fun/string.h"
#include <utility>

#include "ucm/mock/sequence.h"
#include "ucm/lib/sys/pthread_attr.h"
#include "ucm/lib/rte/sys/thread_attr.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace rte {
namespace sys {

class ThreadAttr : public ucm::lib::rte::sys::ThreadAttr,
                   virtual protected ucm::mock::Sequence
{
    using Base = ucm::lib::rte::sys::ThreadAttr;

public:
    explicit ThreadAttr(ucm::lib::fun::string&& name) : Base(std::move(name)) {}

    explicit ThreadAttr(ucm::lib::fun::string&& name, const pthread_attr_t*)
        : Base(std::move(name))
    {}

    ThreadAttr(ThreadAttr&&)      = default;
    ThreadAttr(const ThreadAttr&) = delete;

    ThreadAttr& operator=(ThreadAttr&&)      = delete;
    ThreadAttr& operator=(const ThreadAttr&) = delete;

    ~ThreadAttr() = default;

    bool apply() const noexcept override { return pop<bool>(); }

    ucm::lib::sys::PThreadAttr& getattr() & noexcept
    {
        return pop<ucm::lib::sys::PThreadAttr&>();
    }

    const ucm::lib::sys::PThreadAttr& getattr() const& noexcept
    {
        return pop<const ucm::lib::sys::PThreadAttr&>();
    }
};

}  // namespace sys
}  // namespace rte
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_RTE_SYS__THREAD_ATTR_H_
