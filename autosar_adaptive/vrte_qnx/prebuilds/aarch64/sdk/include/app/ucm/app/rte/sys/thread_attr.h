//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/app/rte/sys/thread_attr.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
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

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/sys/pthread_attr.h"
#include "ucm/lib/rte/sys/thread_attr.h"

/// @addtogroup bosch_vrte_ucm_lib_rte_sys
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace app {
namespace rte {
namespace sys {

/// @class ThreadAttr thread_attr.h ucm/app/rte/sys/thread_attr.h
/// @ingroup bosch_vrte_ucm_app_rte_sys
/// @brief POSIX implementation of thread attributes class
///
/// @test UT as defined per the process
/// @test CT test if the implementation properly applies the attributes and
/// the thread name for the OS platform.
class ThreadAttr : public ucm::lib::rte::sys::ThreadAttr
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_app_rte_sys__ThreadAttr, CTor);
#endif

    using Base = ucm::lib::rte::sys::ThreadAttr;

public:
    /// @brief ThreadAttr object constructor.
    /// @param[in] name Thread's name
    /// @note The thread name is a meaningful C language string, whose length
    /// is restricted to 16 characters, including the terminating null byte.
    explicit ThreadAttr(ucm::lib::fun::string&& name);

    /// @brief ThreadAttr object constructor.
    /// @param[in] name Thread's name
    /// @param[in] attr POSIX threads attribute structure
    explicit ThreadAttr(ucm::lib::fun::string&& name,
                        const pthread_attr_t* attr);
    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    ThreadAttr(ThreadAttr&&)      = default;
    ThreadAttr(const ThreadAttr&) = delete;

    ThreadAttr& operator=(ThreadAttr&&)      = delete;
    ThreadAttr& operator=(const ThreadAttr&) = delete;

    ~ThreadAttr() = default;

    /// @brief Apply the attributes for the calling thread.
    bool apply() const noexcept override;

    /// @brief Implementation specific method to return the POSIX
    /// thread attributes in an lvalue context.
    ucm::lib::sys::PThreadAttr& getattr() & noexcept;

    /// @brief Implementation specific method to return the POSIX
    /// thread attributes in a const lvalue context.
    const ucm::lib::sys::PThreadAttr& getattr() const& noexcept;

private:
    ucm::lib::sys::PThreadAttr attr_;
};

inline ucm::lib::sys::PThreadAttr& ThreadAttr::getattr() & noexcept
{
    return attr_;
}

inline const ucm::lib::sys::PThreadAttr& ThreadAttr::getattr() const& noexcept
{
    return attr_;
}

}  // namespace sys
}  // namespace rte
}  // namespace app
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_APP_RTE_SYS__THREAD_ATTR_H_
