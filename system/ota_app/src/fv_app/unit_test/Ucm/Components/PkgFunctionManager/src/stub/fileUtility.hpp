#ifndef PKGFUNCTIONMANAGER_FILEUTILITY_STUB_HPP
#define PKGFUNCTIONMANAGER_FILEUTILITY_STUB_HPP

#include "test_types.hpp"
#include <ostream>

namespace bosch
{
namespace bsw
{
namespace swupdate
{
namespace utl
{
inline bool fileExists(const String&)
{
    return false;
}

inline bool createPath(const String&)
{
    return true;
}

inline bool createDir(const String&)
{
    return true;
}

inline bool dirExists(const String&)
{
    return false;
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
    return 0U;
}

inline UInt64 getDiskSpace(const String&)
{
    return static_cast<UInt64>(1024ULL * 1024ULL * 1024ULL);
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
