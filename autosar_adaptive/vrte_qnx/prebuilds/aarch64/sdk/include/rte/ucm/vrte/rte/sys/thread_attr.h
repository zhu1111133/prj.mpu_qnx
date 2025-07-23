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

/// @file         ucm/vrte/rte/sys/thread_attr.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup bosch_vrte_ucm_vrte_rte_sys

#ifndef UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SYS__THREAD_ATTR_H_
#define UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SYS__THREAD_ATTR_H_

#include "ucm/lib/fun/string.h"

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/rte/sys/thread_attr.h"

/// @addtogroup bosch_vrte_ucm_vrte_rte_sys
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace vrte {
namespace rte {
namespace sys {

/// @class ThreadAttr thread_attr.h ucm/vrte/rte/sys/thread_attr.h
/// @ingroup bosch_vrte_ucm_vrte_rte_sys
/// @brief VRTE implementation of thread attributes class
///
class ThreadAttr : public ucm::lib::rte::sys::ThreadAttr
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_vrte_rte_sys__ThreadAttr, CTor);
#endif

    using Base = ucm::lib::rte::sys::ThreadAttr;

public:
    /// @brief ThreadAttr object constructor.
    /// @param[in] name Thread's name
    /// @note The thread name is a meaningful C language string, whose length
    /// is restricted to 16 characters, including the terminating null byte.
    explicit ThreadAttr(ucm::lib::fun::string&& name,
                        ucm::lib::fun::string&& attr);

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

    const ucm::lib::fun::string& getattr() const noexcept;

private:
    ucm::lib::fun::string attr_;
};

inline const ucm::lib::fun::string& ThreadAttr::getattr() const noexcept
{
    return attr_;
}

}  // namespace sys
}  // namespace rte
}  // namespace vrte
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_PROCESSING_VRTE__UCM_VRTE_RTE_SYS__THREAD_ATTR_H_
