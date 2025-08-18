//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act
// against international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/swc/fs/file_tree.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH.
/// @author       Maurizio Lanza (lma1mi)
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_FS__FILE_TREE_H_
#define UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_FS__FILE_TREE_H_

#include "ucm/lib/swc/fs/types.h"

#ifndef UCMS_GMOCK_TESTING
#include "ucm/mock/sequence.h"
#else
#include "gmock/gmock.h"
#endif

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace swc {
namespace fs {
#ifndef UCMS_GMOCK_TESTING
class FileTree : virtual protected ucm::mock::Sequence
{
public:
    static fun::vector<FileTree>
    remove_duplicates(const fun::vector<FileTree>&) noexcept
    {
        return pop<fun::vector<FileTree>>();
    }

    static FileTree remove_duplicates(const FileTree&) noexcept
    {
        return pop<FileTree>();
    }

    explicit FileTree(const Path& root, const PathList& files)
        : root_{root}
        , files_{files}
    {}

    FileTree(FileTree&&)      = default;
    FileTree(FileTree const&) = default;

    FileTree& operator=(FileTree&&)      = default;
    FileTree& operator=(FileTree const&) = default;

    const Path& root() const& noexcept { return root_; };
    Path& root() & noexcept { return root_; };
    Path&& root() && noexcept { return std::move(root_); };

    const PathList& files() const& noexcept { return files_; };
    PathList& files() & noexcept { return files_; };
    PathList&& files() && noexcept { return std::move(files_); };

    void root(Path&&) noexcept {};
    void files(PathList&&) noexcept {};

    void root(const Path&) noexcept {};
    void files(const PathList&) noexcept {};

    const Path& tgtroot() const& noexcept { return tgtroot_; }

    Path&& tgtroot() && noexcept { return std::move(tgtroot_); }

    void tgtroot(Path&& path) noexcept { tgtroot_ = std::move(path); }

private:
    Path root_{};
    Path tgtroot_{};
    PathList files_{};
};
#else

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weffc++"

class FileTree;
class FileTree_Mock
{
public:
    MOCK_METHOD(fun::vector<FileTree>, remove_duplicates,
                (const fun::vector<FileTree>& ftv), (noexcept));
    MOCK_METHOD((std::pair<Path, PathList>), remove_duplicates,
                (const FileTree& ft), (noexcept));
    MOCK_METHOD(const Path&, root, (), (const, ref(&), noexcept));
    MOCK_METHOD(Path&, root, (), (ref(&), noexcept));
    MOCK_METHOD(Path&&, root, (), (ref(&&), noexcept));
    MOCK_METHOD(const PathList&, files, (), (const, ref(&), noexcept));
    MOCK_METHOD(PathList&, files, (), (ref(&), noexcept));
    MOCK_METHOD(PathList&&, files, (), (ref(&&), noexcept));
    MOCK_METHOD(const Path&, tgtroot, (), (const, ref(&), noexcept));
    MOCK_METHOD(Path&&, tgtroot, (), (ref(&&), noexcept));

    FileTree_Mock()
    {
        using ::testing::An;
        using ::testing::Return;
        using ::testing::ReturnRef;
        //ON_CALL(*this, remove_duplicates(An<const fun::vector<FileTree>&>())).WillByDefault(Return());
        //ON_CALL(*this, remove_duplicates(An<const FileTree&>())).WillByDefault(Return());
        //ON_CALL(Const(*this), root).WillByDefault(Return());
        //ON_CALL(*this, root).WillByDefault(Return());
        //ON_CALL(*this, root).WillByDefault(Return());
        //ON_CALL(Const(*this), files).WillByDefault(Return());
        //ON_CALL(*this, files).WillByDefault(Return());
        //ON_CALL(*this, files).WillByDefault(Return());
        //ON_CALL(Const(*this), tgtroot).WillByDefault(Return());
        //ON_CALL(*this, tgtroot).WillByDefault(Return());
    }
};

#pragma GCC diagnostic pop

using FileTree_NiceMock = ::testing::NiceMock<FileTree_Mock>;
using FileTree_MockPtr  = std::unique_ptr<FileTree_NiceMock>;
extern FileTree_MockPtr FileTree_mock;

class FileTree
{
public:
    static FileTree_MockPtr make_mock()
    {
        return std::make_unique<FileTree_NiceMock>();
    }

    static FileTree_Mock& mock() { return *FileTree_mock; }

public:
    static fun::vector<FileTree>
    remove_duplicates(const fun::vector<FileTree>& ftv) noexcept
    {
        return mock().remove_duplicates(ftv);
    }

    static FileTree remove_duplicates(const FileTree& ft) noexcept
    {
        auto rv{mock().remove_duplicates(ft)};
        return FileTree{rv.first, std::move(rv.second)};
    };

    explicit FileTree(const Path& path, const PathList& files)
        : root_{path}
        , paths_{files}
    {}

    explicit FileTree(const Path& path, PathList&& files) noexcept
        : root_{path}
        , paths_{std::move(files)}
    {}

    FileTree(FileTree&&)      = default;
    FileTree(FileTree const&) = default;

    FileTree& operator=(FileTree&&)      = default;
    FileTree& operator=(FileTree const&) = default;

    const Path& root() const& noexcept { return mock().root(); };
    Path& root() & noexcept { return mock().root(); };
    Path&& root() && noexcept { return std::move(mock()).root(); };

    const PathList& files() const& noexcept { return mock().files(); };
    PathList& files() & noexcept { return mock().files(); };
    PathList&& files() && noexcept { return std::move(mock()).files(); };

    void root(Path&&) noexcept {};
    void files(PathList&&) noexcept {};

    void root(const Path&) noexcept {};
    void files(const PathList&) noexcept {};

    const Path& tgtroot() const& noexcept { return mock().tgtroot(); }

    Path&& tgtroot() && noexcept { return std::move(mock()).tgtroot(); }

    void tgtroot(Path&&) noexcept {}

private:
    Path root_{};
    PathList paths_{};
};

#endif

}  // namespace fs
}  // namespace swc
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch
#endif  //UCM_AAP_LIBRARY_LIB_UCM_LIB_SWC_FS__FILE_TREE_H_
