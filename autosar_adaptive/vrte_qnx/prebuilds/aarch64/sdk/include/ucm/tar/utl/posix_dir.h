//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2024 by ETAS GmbH. All rights reserved.
//
// This file is property of ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//==============================================================================

/// @file         ucm/tar/utl/posix_dir.h
/// @brief
/// @copyright    ETAS GmBH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_tar_utl

#ifndef SAFE_TAR__UCM_TAR_UTL__POSIX_DIR_H_
#define SAFE_TAR__UCM_TAR_UTL__POSIX_DIR_H_

#include <ftw.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/stat.h>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

/// @addtogroup bosch_vrte_ucm_tar_utl
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {
namespace utl {

/// @brief Wrapper around ::chdir.
/// @param[in] path Path to change CWD to.
/// @return EINVAL if path == nullptr
/// @return Return the value as per ::chdir and set errno on error.
int chdir(const char* path) noexcept;

/// @brief Wrapper around ::mkdir.
/// @param[in] path Path to create.
/// @param[in] mode e file permission bits of the new directory.
/// @return EINVAL if path == nullptr
/// @return Return the value as per ::mkdir and set errno on error.
int mkdir(const char* path, mode_t mode) noexcept;

/// @brief Wrapper around POSIX opendir
/// @param[in] dirname The name of the directory for the directory stream.
/// @return an open directory stream, on success
/// @return nullptr on failure; errno is set
/// @note the POSIX call internally might allocate memory.
DIR* opendir(const char* dirname) noexcept;

/// @brief Wrapper around POSIX closedir
/// @param[in] dir Previously open directory stream.
/// @return 0 on success
/// @return -1 on failure, errno is set.
/// @note the POSIX call internally might deallocate memory.
int closedir(DIR* dir) noexcept;

/// @brief Wrapper around POSIX readdir
/// @param[in] dir Previously open directory stream.
/// @return A directory entry on success
/// @return nullptr on failure or end of stream.
struct dirent* readdir(DIR* dir) noexcept;

/// @brief Wrapper around POSIX seekdir
/// @param[in] dir Previously open directory stream.
/// @param[in] loc Location in the directory stream.
void seekdir(DIR* dir, long loc) noexcept;

/// @brief Wrapper around POSIX telldir
/// @param[in] dir Previously open directory stream.
/// @return current location in the directory stream, on success
/// @return -1 on error, errno set
long telldir(DIR* dir) noexcept;

}  // namespace utl
}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // SAFE_TAR__UCM_TAR_UTL__POSIX_DIR_H_
