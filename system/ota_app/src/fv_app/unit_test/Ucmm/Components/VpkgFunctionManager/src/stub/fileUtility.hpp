#ifndef UCMM_VPKGFUNCTIONMANAGER_FILEUTILITY_STUB_HPP
#define UCMM_VPKGFUNCTIONMANAGER_FILEUTILITY_STUB_HPP

#include "typesdefine.hpp"
#include <ostream>

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
struct File
{
    String path{};
};

inline bool& fileExistsResultStorage()
{
    static bool value = false;
    return value;
}

inline UInt64& fileSizeResultStorage()
{
    static UInt64 value = 0U;
    return value;
}

inline Vector<File>& allFilesAndDirsStorage()
{
    static Vector<File> value{};
    return value;
}

static bool& g_fileExistsResult = fileExistsResultStorage();
static UInt64& g_fileSizeResult = fileSizeResultStorage();
static Vector<File>& g_allFilesAndDirs = allFilesAndDirsStorage();

inline bool fileExists(const String&)
{
    return g_fileExistsResult;
}

inline UInt64 fileGetSize(const String&)
{
    return g_fileSizeResult;
}

inline int& g_allFilesCallCount() { static int v = 0; return v; }
inline int& g_allFilesEmptyOnCall() { static int v = 0; return v; }

inline Vector<File> getAllFilesAndDirs(const String&)
{
    g_allFilesCallCount()++;
    if (g_allFilesEmptyOnCall() > 0 && g_allFilesCallCount() == g_allFilesEmptyOnCall()) {
        return {};
    }
    return g_allFilesAndDirs;
}

inline bool& createPathResultStorage()
{
    static bool value = true;
    return value;
}

inline bool& dirExistsResultStorage()
{
    static bool value = false;
    return value;
}

static bool& g_createPathResult = createPathResultStorage();
static bool& g_dirExistsResult = dirExistsResultStorage();

inline int& g_createPathCallCount() { static int v = 0; return v; }
inline int& g_createPathFailOnCall() { static int v = 0; return v; }

inline bool createPath(const String&)
{
    g_createPathCallCount()++;
    if (g_createPathFailOnCall() > 0 && g_createPathCallCount() == g_createPathFailOnCall()) {
        return false;
    }
    return g_createPathResult;
}
inline bool createDir(const String&) { return true; }
inline bool dirExists(const String&) { return g_dirExistsResult; }
inline void deleteAllFiles(const String&) {}
inline bool deleteFile(const String&) { return true; }
inline std::size_t dirGetSize(const String&) { return 0U; }
inline UInt64 getDiskSpace(const String&) { return static_cast<UInt64>(1024ULL * 1024ULL * 1024ULL); }
inline void printFile(std::ostream& out, const String&) { out << ""; }

}  // namespace utl
}  // namespace swupdate
}  // namespace bsw
}  // namespace bosch

#endif
