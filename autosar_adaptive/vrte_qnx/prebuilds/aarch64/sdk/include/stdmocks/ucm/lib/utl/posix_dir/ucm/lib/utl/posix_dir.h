// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH and ETAS GmbH.
//  Any unauthorized copy, use or distribution is an offensive act
//  against international law and may be prosecuted under federal law.
//  Its content is company confidential.
// =============================================================================

/// @file         tests/VRTE_UT/stdmocks/ucm/lib/utl/posix_dir/ucm/lib/utl/posix_dir.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_lib_utl

#ifndef UCMS_PLATFORM__UCM_LIB_UTL__POSIX_DIR_H_
#define UCMS_PLATFORM__UCM_LIB_UTL__POSIX_DIR_H_

#include <ftw.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/stat.h>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/mock/sequence.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace utl {

inline int chdir(const char*) noexcept
{ return ucm::mock::Sequence::pop<int>(); }

inline int mkdir(const char*, mode_t) noexcept
{ return ucm::mock::Sequence::pop<int>(); }

inline DIR* opendir(const char*) noexcept
{
    errno = ucm::mock::Sequence::pop<int>();
    return ucm::mock::Sequence::pop<DIR*>();
}

inline int closedir(DIR*) noexcept
{
    errno = ucm::mock::Sequence::pop<int>();
    return ucm::mock::Sequence::pop<int>();
}

inline struct dirent* readdir(DIR*) noexcept
{
    errno = ucm::mock::Sequence::pop<int>();
    return ucm::mock::Sequence::pop<struct dirent*>();
}

inline long telldir(DIR*) noexcept
{
    errno = ucm::mock::Sequence::pop<int>();
    return ucm::mock::Sequence::pop<long>();
}

inline void seekdir(DIR*, long) noexcept {}

}  // namespace utl
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // UCMS_PLATFORM__UCM_LIB_UTL__POSIX_DIR_H_
