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

/// @file         ucm/tar/utl/fs/path_walk.h
/// @brief
/// @copyright    ETAS GmbH 2024
/// @author       Vesselin Mladenov
/// @version
/// @remarks
/// @ingroup      bosch_vrte_ucm_tar_utl_fs

#ifndef SAFE_TAR__UCM_TAR_UTL__PATH_WALK_H_
#define SAFE_TAR__UCM_TAR_UTL__PATH_WALK_H_

#include <dirent.h>
#include <sys/stat.h>

#include <functional>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/tar/fun/lifo.h"
#include "ucm/tar/err/error.h"
#include "ucm/tar/fun/vector.h"
#include "ucm/tar/fun/result.h"
#include "ucm/tar/utl/fs/root_path.h"

/// @addtogroup bosch_vrte_ucm_tar_utl_fs
/// @{

namespace bosch {
namespace vrte {
namespace ucm {
namespace tar {
namespace utl {
namespace fs {

/// @class PathWalk path_walk.h ucm/tar/utl/fs/path_walk.h
/// @ingroup bosch_vrte_ucm_tar_utl_fs
/// @brief The class encapsulates operations for walking file tree in
/// a safe manner.
///
class PathWalk
{
#if defined(UCMS_GTEST_SOURCES)
    friend class TestUT__ucm_tar_utl_fs__PathWalk;
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, is_dotpath1);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, is_dotpath2);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, is_dotpath3);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, is_dotpath4);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, is_dotpath5);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, tell_dir1);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, tell_dir2);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, seek_dir);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, ctor);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, curr_dir1);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, curr_dir2);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, open_dir1);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, open_dir2);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, open_dir3);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, open_dir4);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, open_dir5);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, open_dir6);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, close_dir1);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, close_dir2);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, close_dir3);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, close_dir4);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, closedirs1);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, skip1);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, skip2);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, skip3);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, dirwalk1);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, dirwalk2);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, dirwalk3);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, dirwalk4);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, dirwalk5);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, dirwalk6);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, dirwalk7);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, dirwalk8);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, reopen_dir1);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, reopen_dir2);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, reopen_dir3);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, state_ifdir1);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, state_ifdir2);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, state_ifreg1);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, state_ifreg2);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, state_dirend1);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, state_dirend2);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, state_dirend3);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, state_dirend4);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, walk1);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, walk2);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, walk3a);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, walk3b);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, walk4);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, walk5);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, walk6);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, walk7);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, walk8);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, walk_node);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, deltree1);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, deltree2);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, create_directories);
    FRIEND_TEST(TestUT__ucm_tar_utl_fs__PathWalk, copypath1);
#endif

    struct DIRInfo
    {
        DIR* dirp_{nullptr};
        long dloc_{0L};
    };

    enum class State : unsigned
    {
        kSkip,
        kError,
        kIFDIR,
        kIFREG,
        kDIREnd,
    };

    struct Result
    {
        State state_{State::kSkip};
        err::Error error_{0};
        // RULECHECKER_comment(1, 1, check_union_object, "AZB-66714 - The object type is provided by the external library", false);
        struct stat statbuf_{};
    };

    /// @brief Check if a directory entry is "." or ".."
    static bool is_dotpath(const char* path) noexcept;

    /// @brief Save information for the current directory stream.
    static err::Error tell_dir(DIRInfo& dpos) noexcept;

    /// @brief Load information for the current directory stream.
    static err::Error seek_dir(DIRInfo& dpos) noexcept;

public:
    constexpr static const unsigned f_recursive{0x01U};
    //constexpr static const unsigned f_symfollow = 0x02U;
    constexpr static const unsigned f_dirreport{0x04U};
    //constexpr static const unsigned f_symreport = 0x08U;
    constexpr static const unsigned f_filreport{0x10U};
    //constexpr static const unsigned f_devreport = 0x04U;

    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860: The constexpr is used at least once at another location
    constexpr static const unsigned f_defaults{f_recursive | f_dirreport |
                                               f_filreport};

    using walk_callback =
        std::function<err::Error(const RootPath& path, const struct stat& st)>;

    explicit PathWalk(RootPath& rpath, std::size_t limit,
                      unsigned int flags) noexcept;

    // RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    PathWalk(PathWalk&&)      = default;
    PathWalk(const PathWalk&) = delete;

    PathWalk& operator=(PathWalk&&)      = delete;
    PathWalk& operator=(const PathWalk&) = delete;

    virtual ~PathWalk();

    /// @brief Walk the directory tree in a safe manner.
    /// @param[in] limit Maximum number of DIR strctures to use.
    /// @param[in] flags Flags for traversal, see POSIX nftw
    /// @param[in] fn Callback invoked for each entry in the directory.
    /// @returns the first error returned by fn, or err::Error{0}
    err::Error walk(walk_callback& fn) noexcept;

    /// @brief remove the directories tree created for the extraction
    /// @returns the first error occurred, or err::Error{0}
    err::Error deltree() noexcept;

    /// @brief Copy the extracted directory tree into the destination folder
    /// @param[in] target folder
    /// @returns the first error occurred, or err::Error{0}
    err::Error copytree(const fun::string&) noexcept;

    virtual err::Error
    copypath(const fun::string& dst,
             const RootPath& rootpath,
             const struct stat& st) noexcept;

private:
    /// @brief Return the current DIR handle on the stack.
    DIRInfo* curr_dir() noexcept;

    /// @brief Open a handle for the current PosixPath
    /// @return lib::err::Error as result of operation
    err::Error open_dir() noexcept;

    /// @brief Restart scanning if the underlying element disappears.
    /// @return lib::err::Error as result of operation
    err::Error reopen_dir() noexcept;

    /// @brief Pop the current DIR handle from the stack.
    err::Error close_dir() noexcept;

    /// @brief Close all opend DIR handles.
    void closedirs() noexcept;

    /// @brief Check if a directory entry should be skipped.
    bool skip(struct dirent& entry, struct stat& st) noexcept;

    /// @brief Process one readdir entry.
    Result dirwalk(DIR* dirp) noexcept;

    /// @brief Process State::kIFDIR
    fun::Result<DIRInfo*, err::Error> state_ifdir() noexcept;

    /// @brief Process State::kIFREG
    err::Error state_ifreg(const Result& res, walk_callback& fn) noexcept;

    /// @brief Process State::kDIREnd
    fun::Result<DIRInfo*, err::Error>
    state_dirend(const Result& res, walk_callback& fn) noexcept;

    fun::Result<PathWalk::DIRInfo*, err::Error>
    walk_node(walk_callback& fn, Result& result, DIRInfo* dirinfo) noexcept;

    /// @brief Create the new directories in the target one
    static err::Error create_directories(const RootPath&, const fun::string&,
                                         fun::string&) noexcept;

private:
    bool quit_{false};
    bool reopen_{false};
    fun::LIFO lifo_;
    RootPath& path_;
    unsigned int flags_;
    fun::vector<DIRInfo> dirpvec_{};
};

}  // namespace fs
}  // namespace utl
}  // namespace tar
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

/// @}

#endif  // SAFE_TAR__UCM_TAR_UTL__PATH_WALK_H_
