//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/rte/sys/thread_attr.h
/// @brief
/// @copyright    Robert Bosch GmbH 2020
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sys

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_ATTR_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_ATTR_H_

#include <pthread.h>

#include <limits>
#include "ucm/lib/fun/string.h"
#include <utility>

#include "ucm/mock/sequence.h"
#include "ucm/lib/sys/pthread_attr.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sys {

class ThreadAttr : virtual protected ucm::mock::Sequence
{
protected:
    explicit ThreadAttr(fun::string&&) {}

public:
    ThreadAttr(ThreadAttr&&)      = default;
    ThreadAttr(const ThreadAttr&) = delete;

    ThreadAttr& operator=(ThreadAttr&&)      = delete;
    ThreadAttr& operator=(const ThreadAttr&) = delete;

    virtual ~ThreadAttr() = default;

    virtual bool apply() const noexcept { return pop<bool>(); }

    const fun::string& name() const noexcept
    {
        return pop<const fun::string&>();
    }
};

}  // namespace sys
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_ATTR_H_
