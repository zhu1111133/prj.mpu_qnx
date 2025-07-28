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

/// @file         ucm/lib/rte/sys/thread_attr.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_lib_rte_sys

#ifndef UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_ATTR_H_
#define UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_ATTR_H_

#include <pthread.h>

#include "ucm/lib/fun/string.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_lib_rte_sys
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace rte {
namespace sys {

/// @class ThreadAttr thread_attr.h ucm/lib/rte/sys/thread_attr.h
/// @ingroup bosch_vrte_ucm_lib_rte_sys
/// @brief Thread attributes class
///
/// The ThreadAttr class encapsulates the attributes needed for thread creation.
/// Note that this is a variation point, depending on the runtime environment.
///
class ThreadAttr
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadAttr, CTor);
    FRIEND_TEST(Test__ucm_lib_rte_sys__ThreadAttr, Apply);
#endif

public:
    /// @brief ThreadAttr object constructor.
    /// @param[in] name Thread's name
    explicit ThreadAttr(fun::string&& name);

    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    ThreadAttr(ThreadAttr&&)      = default;
    ThreadAttr(const ThreadAttr&) = delete;

    ThreadAttr& operator=(ThreadAttr&&)      = delete;
    ThreadAttr& operator=(const ThreadAttr&) = delete;

    virtual ~ThreadAttr() = default;

    /// @brief Read accessor for the thread name.
    const fun::string& name() const noexcept;

    /// @brief Apply the attributes for the calling thread.
    ///
    /// @note the implementor should always call this method first
    /// i.e. Base::apply() and proceed in the derived method only if this one
    /// returns successfully.
    virtual bool apply() const noexcept;

private:
    fun::string name_;
};

inline const fun::string& ThreadAttr::name() const noexcept
{
    return name_;
}

}  // namespace sys
}  // namespace rte
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_RTE_SYS__THREAD_ATTR_H_
