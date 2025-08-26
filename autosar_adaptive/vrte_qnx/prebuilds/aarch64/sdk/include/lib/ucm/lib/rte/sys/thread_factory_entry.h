//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/rte/sys/thread_factory_entry.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sys

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_FACTORY_ENTRY_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_FACTORY_ENTRY_H_

#include <memory>
#include <functional>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/sys/thread_factory.h"

/// @addtogroup bosch_vrte_ucm_lib_rte_sys
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sys {

/// @class ThreadFactoryEntry thread_factory_entry.h ucm/lib/rte/sys/thread_factory_entry.h
/// @ingroup bosch_vrte_ucm_lib_rte_sys
/// @brief Convenience structure to keep ThreadFactory objects in ordered containers.
///
struct ThreadFactoryEntry
{
    using Type = ThreadPool::SchedClass;
    using Config = ThreadPool::Config;
    using Item = std::unique_ptr<ThreadFactory>;

    Type type_{};
    Config config_{};
    mutable Item item_{};
};

inline bool
operator<(const ThreadFactoryEntry& fk, const ThreadFactoryEntry::Type& lk)
{
    return fk.type_ < lk;
}

inline bool
operator<(const ThreadFactoryEntry::Type& lk, const ThreadFactoryEntry& fk)
{
    return lk < fk.type_;
}

inline bool
operator<(const ThreadFactoryEntry& fk1, const ThreadFactoryEntry& fk2)
{
    return fk1.type_ < fk2.type_;
}

}  // namespace sys
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

namespace std {

template <>
struct hash<bosch::vrte::ucm::lib::rte::sys::ThreadFactoryEntry>
{
    using Entry = bosch::vrte::ucm::lib::rte::sys::ThreadFactoryEntry;

    std::size_t operator()(const Entry& entry) const noexcept
    {
        return std::hash<Entry::Type>{}(entry.type_);
    }
};

template <>
// coverity[autosar_cpp14_m17_0_2_violation] #62103 - This is an overload of standard library, required for lookups to work
struct equal_to<bosch::vrte::ucm::lib::rte::sys::ThreadFactoryEntry>
{
    using Entry = bosch::vrte::ucm::lib::rte::sys::ThreadFactoryEntry;

    bool operator()(const Entry& lhs, const Entry& rhs) const
    {
        return lhs.type_ == rhs.type_;
    }
};

template <>
// coverity[autosar_cpp14_m17_0_2_violation] #62103 - This is an overload of standard library, required for lookups to work
struct less<bosch::vrte::ucm::lib::rte::sys::ThreadFactoryEntry>
{
    using Entry = bosch::vrte::ucm::lib::rte::sys::ThreadFactoryEntry;

    bool operator()(const Entry& lhs, const Entry& rhs) const
    {
        return lhs.type_ < rhs.type_;
    }
};

}  // namespace std

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_FACTORY_ENTRY_H_
