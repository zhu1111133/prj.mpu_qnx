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

/// @file         ucm/lib/swc/fs/file_tree.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2023
/// @author       Maurizio Lanza (lma1mi)
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_FS__FILE_TREE_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_FS__FILE_TREE_H_

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

#include "ucm/lib/swc/fs/types.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace fs {

class FileTree
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test__ucm_lib_swc_fs__file_tree, Ctor);
    FRIEND_TEST(Test__ucm_lib_swc_fs__file_tree, root);
    FRIEND_TEST(Test__ucm_lib_swc_fs__file_tree, files);
    FRIEND_TEST(Test__ucm_lib_swc_fs__file_tree, remove_duplicates1);
    FRIEND_TEST(Test__ucm_lib_swc_fs__file_tree, remove_duplicates2);
#endif

public:
    static fun::vector<FileTree>
    remove_duplicates(const fun::vector<FileTree>& ft) noexcept;

    static FileTree remove_duplicates(const FileTree& ft) noexcept;

    explicit FileTree() noexcept = default;

    explicit FileTree(const Path& path, const PathList& files) noexcept;

    explicit FileTree(const Path& path, PathList&& files) noexcept;

    // RULECHECKER_comment(1, 2, check_incomplete_data_member_construction, "AZB-57333 - The default constructor member initialization is not required.", false);
    FileTree(FileTree&&)      = default;
    FileTree(FileTree const&) = default;

    FileTree& operator=(FileTree&&)      = default;
    FileTree& operator=(FileTree const&) = default;

    virtual ~FileTree() = default;

    /// @brief Get root path.
    /// @return path Root path object.
    const Path& root() const& noexcept;
    Path& root() & noexcept;
    Path&& root() && noexcept;

    /// @brief Get target root path.
    /// @return path Root path object.
    const Path& tgtroot() const& noexcept;
    Path&& tgtroot() && noexcept;

    /// @brief Get files under the root path.
    /// @return pathList Vector of Path objects of files.
    const PathList& files() const& noexcept;
    PathList& files() & noexcept;
    PathList&& files() && noexcept;

    /// @brief Set root path.
    /// @param[in] rootPath Path object containing root path.
    void root(Path&& path) noexcept;

    /// @brief Set target root path.
    /// @param[in] rootPath Path object containing root path.
    void tgtroot(Path&& path) noexcept;

    void tgtroot(const Path& path) noexcept;

    /// @brief Set PathList of files in the root path.
    /// @param[in] pathList A vector of Path objects of files.
    void files(PathList&& paths) noexcept;

    /// @brief Set root path.
    /// @param[in] rootPath A const reference to Path object containing root path.
    void root(const Path& path) noexcept;

    /// @brief Set PathList of files in the root path.
    /// @param[in] pathList A const reference to vector of Path objects of files.
    void files(const PathList& paths) noexcept;

private:
    Path root_{};
    Path tgtroot_{};
    PathList files_{};
};

inline const Path& FileTree::root() const& noexcept
{
    return root_;
}

inline Path& FileTree::root() & noexcept
{
    return root_;
}

inline const Path& FileTree::tgtroot() const& noexcept
{
    return tgtroot_;
}

inline const PathList& FileTree::files() const& noexcept
{
    return files_;
}

inline PathList& FileTree::files() & noexcept
{
    return files_;
}

inline Path&& FileTree::root() && noexcept
{
    return std::move(root_);
}

inline Path&& FileTree::tgtroot() && noexcept
{
    return std::move(tgtroot_);
}

inline PathList&& FileTree::files() && noexcept
{
    return std::move(files_);
}

}  // namespace fs
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch
#endif  //UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_FS__FILE_TREE_H_
