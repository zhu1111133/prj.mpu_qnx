#ifndef PKGFUNCTIONMANAGER_FILEUTILITY_STUB_HPP
#define PKGFUNCTIONMANAGER_FILEUTILITY_STUB_HPP

#include "test_types.hpp"
#include <ostream>
#include <set>

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
namespace stub_state
{
inline std::set<String> existingFiles{};
inline std::set<String> existingDirs{};
inline UInt64 diskSpace = 1024ULL * 1024ULL * 1024ULL;
inline std::size_t dirSize = 0U;
inline std::function<bool(const String&)> fileExistsFunc{};
inline std::function<UInt64(const String&)> getDiskSpaceFunc{};

inline bool createDirResult = true;
inline int createDirCallCount = 0;
inline int createDirFailAfterN = -1;

inline void reset()
{
    existingFiles.clear();
    existingDirs.clear();
    diskSpace = 1024ULL * 1024ULL * 1024ULL;
    dirSize = 0U;
    fileExistsFunc = nullptr;
    getDiskSpaceFunc = nullptr;
    createDirResult = true;
    createDirCallCount = 0;
    createDirFailAfterN = -1;
}
}  // namespace stub_state

inline bool fileExists(const String& path)
{
    if (stub_state::fileExistsFunc) {
        return stub_state::fileExistsFunc(path);
    }
    return stub_state::existingFiles.count(path) > 0;
}

inline bool createPath(const String&)
{
    return true;
}

inline bool createDir(const String&)
{
    stub_state::createDirCallCount++;
    if (stub_state::createDirFailAfterN >= 0 &&
        stub_state::createDirCallCount > stub_state::createDirFailAfterN) {
        return false;
    }
    return stub_state::createDirResult;
}

inline bool dirExists(const String& path)
{
    return stub_state::existingDirs.count(path) > 0;
}

inline void deleteAllFiles(const String&)
{
}

inline bool deleteFile(const String&)
{
    return true;
}

inline std::size_t dirGetSize(const String&)
{
    return stub_state::dirSize;
}

inline UInt64 getDiskSpace(const String& path)
{
    if (stub_state::getDiskSpaceFunc) {
        return stub_state::getDiskSpaceFunc(path);
    }
    return stub_state::diskSpace;
}

inline void printFile(std::ostream& out, const String&)
{
    out << "";
}
}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
