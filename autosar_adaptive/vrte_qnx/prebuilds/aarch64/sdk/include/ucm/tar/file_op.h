//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/tar/file_op.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2024
/// @author       Arthur Pichlkostner
/// @version
/// @remarks

#ifndef SAFE_TAR__UCM_TAR__FILE_OP_H_
#define SAFE_TAR__UCM_TAR__FILE_OP_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include <sys/types.h>

#include "ara/core/array.h"
#include "ara/core/result.h"
#include "ucm/tar/fun/string.h"
#include "ucm/tar/err/error.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {

/// @brief File operation class
class FileOp final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_tar__file_op, Str_Exist);
    FRIEND_TEST(Test__ucm_tar__file_op, copytree);
#endif

public:
    /// @brief Set mtime for a file.
    /// @param file File to chown
    /// @param mtime The required mtime
    /// @return Error or success
    static err::Error setmtime(const char* file, time_t mtime) noexcept;

    /// @brief Set uid/gid for a file.
    /// @param file File to chown
    /// @param uid The required user id
    /// @param gid The required group id
    /// @return Error or success
    static err::Error chown(const char* file, uid_t uid, gid_t gid) noexcept;

    /// @brief Creates a directory including missing parent directories like the mkdirp command
    /// @param path Path of the directory
    /// @param mode Mode of the directory
    /// @param uid user id for the directory
    /// @param gid group id for the directory
    /// @return True if successfull
    static err::Error
    mkdirp(fun::string path, mode_t mode) noexcept;

    /// @brief Changes the mode of the path
    /// @param path Path for which the mode should be changed
    /// @param mode Mode
    /// @return Error or success
    static err::Error
    chmod(const fun::string& path, mode_t mode) noexcept;

    /// @brief Checks whether a directory exist. The input param. must refer to a directory
    /// @param dir_name directory name
    /// @return true, if the dir exist
    static bool is_existing_dir(const fun::string& dir_name) noexcept;

    /// @brief Returns the directory that contains the input path
    /// @param path path for which the directory should be extracted
    /// @return directory name
    static ara::core::Result<fun::string, err::Error>
    getdirname(const fun::string& path) noexcept;

    /// @brief Returns the basename of the given path
    /// @param path Path for which the basename should be extracted
    /// @return base path
    static ara::core::Result<fun::string, err::Error>
    getbasename(const fun::string& path) noexcept;

    /// @brief Recursively delete a file system tree.
    /// @param[in] path Root path for the tree.
    /// @return Error or success
    static err::Error deltree(const char* path) noexcept;

    /// @brief Copy a directory tree from a source path to a destination one
    /// @param[in] src_path source path
    /// @param[in] dst_path destination path
    static err::Error
    copytree(const char* src_path, const char* dest_path) noexcept;

private:
    static bool str_exist(char const* arg) noexcept;

    /// @brief Copies a string to an array and adds a 0 after the last copy position
    /// The size of the array must be larger than the string to add a 0 at the end
    /// @param in input string
    /// @param out output array
    /// @param size_out size of output array
    /// @return if the copy was successfull
    static bool copy_string_to_array(const fun::string& in, char* out,
                                     size_t size_out) noexcept;
};

}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // SAFE_TAR__UCM_TAR__FILE_OP_H_
