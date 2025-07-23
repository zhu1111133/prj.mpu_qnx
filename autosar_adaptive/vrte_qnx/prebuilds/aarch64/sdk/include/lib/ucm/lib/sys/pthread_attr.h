//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/lib/sys/pthread_attr.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_sys

#ifndef UCM_AAP_LIBRARY__UCM_LIB_SYS__PTHREAD_ATTR__H_
#define UCM_AAP_LIBRARY__UCM_LIB_SYS__PTHREAD_ATTR__H_

#include <pthread.h>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_lib_sys
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace sys {

/// @class PThreadAttr pthread_attr.h ucm/lib/sys/pthread_attr.h
/// @ingroup bosch_vrte_ucm_lib_sys
/// @brief C++ Wrapper around the POSIX threads attributes
///
/// No one should directly use the POSIX thread attributes through-out
/// UCMS sources. The class provides convenient mechanism for initializing
/// and using POSIX threads attributes, and in the same time - convenience for
/// mocking when it comes to UTs.
///
/// @note Should copy or move construction semantics are required, it must be
/// taken into consideration that pthread_attr_t is an opaque data structure.
/// This means that one should create custom copy/move constructors and
/// rely on pthread_attr_get*/pthread_attr_set* functions to copy the
/// parameters. Also should be noted that a move construction is essentially
/// reduced to copy construction.
///
class PThreadAttr
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_sys__PThreadAttr, CTor);
    FRIEND_TEST(Test__ucm_lib_sys__PThreadAttr, Accessor);
    FRIEND_TEST(Test__ucm_lib_sys__PThreadAttr, CopyCTor);
    FRIEND_TEST(Test__ucm_lib_sys__PThreadAttr, MoveCTor);
    FRIEND_TEST(Test__ucm_lib_sys__PThreadAttr, CopyAssign);
    FRIEND_TEST(Test__ucm_lib_sys__PThreadAttr, MoveAssign);
#endif

public:
    /// @brief Default constructor of the class.
    /// The underlying opaque pthread_attr_t object is initialized with the
    /// default values coming from the OS. Memory allocation operations are
    /// possible internally to pthread_attr_init.
    ///
    /// @test Formally test construction and destruction of the object (CTor).
    explicit PThreadAttr() noexcept;

    /// @brief Default constructor of the class.
    /// The underlying opaque pthread_attr_t object is initialized with the
    /// default values coming from the OS. Memory allocation operations are
    /// possible internally to pthread_attr_init.
    ///
    /// @test Formally test construction and destruction of the object (CTor).
    explicit PThreadAttr(const pthread_attr_t* attr) noexcept;

    /// @brief Move constructor for the class.
    /// The underlying opaque object is initialized with the default values from
    /// the OS, and then @ref copy method is used to take the actual values
    /// from the rvalue object.
    PThreadAttr(PThreadAttr&& other);
    PThreadAttr(const PThreadAttr&) = delete;

    PThreadAttr& operator=(PThreadAttr&&)      = delete;
    PThreadAttr& operator=(const PThreadAttr&) = delete;

    /// @brief Class destructor.
    /// Destroy the underlying opaque pthread_attr_t object, possibly reclaiming
    /// any allocated during the initialization and use resources.
    virtual ~PThreadAttr();

    /// @brief Return reference to the underlying object.
    pthread_attr_t& posix_attr() & noexcept;

    /// @brief Return reference to the underlying object.
    const pthread_attr_t& posix_attr() const& noexcept;

private:
    // RULECHECKER_comment(1, 1, check_union_object, "AZB-66714 - The object type is provided by the external library", false);
    pthread_attr_t attr_{};

    /// @brief Copy pthread_attr values from one object to another.
    static void copy(pthread_attr_t* dst, const pthread_attr_t* src) noexcept;
};

inline pthread_attr_t& PThreadAttr::posix_attr() & noexcept
{
    return attr_;
}

inline const pthread_attr_t& PThreadAttr::posix_attr() const& noexcept
{
    return attr_;
}

}  // namespace sys
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCM_AAP_LIBRARY__UCM_LIB_SYS__PTHREAD_ATTR__H_
