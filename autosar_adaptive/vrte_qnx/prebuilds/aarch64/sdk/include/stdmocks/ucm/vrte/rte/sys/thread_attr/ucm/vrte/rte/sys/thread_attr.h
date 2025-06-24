//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         VRTE_UT/stdmocks/ucm/vrte/rte/sys/thread_attr/ucm/app/rte/sys/thread_attr.h
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_app_rte_sys

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SYS__THREAD_ATTR_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SYS__THREAD_ATTR_H_

#include "ucm/lib/fun/string.h"

#include "ucm/lib/rte/sys/thread_attr.h"
#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace sys {

class ThreadAttr : public ucm::lib::rte::sys::ThreadAttr,
                   virtual protected ucm::mock::Sequence
{
    using Base = ucm::lib::rte::sys::ThreadAttr;

public:
    explicit ThreadAttr(ucm::lib::fun::string&& name, ucm::lib::fun::string&&)
        : Base(std::move(name))
    {}

    ThreadAttr(ThreadAttr&&)      = default;
    ThreadAttr(const ThreadAttr&) = delete;

    ThreadAttr& operator=(ThreadAttr&&)      = delete;
    ThreadAttr& operator=(const ThreadAttr&) = delete;

    ~ThreadAttr() = default;

    bool apply() const noexcept override { return pop<bool>(); }

    const ucm::lib::fun::string getattr() const& noexcept
    {
        return pop<const ucm::lib::fun::string&>();
    }
};

}  // namespace sys
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SYS__THREAD_ATTR_H_
