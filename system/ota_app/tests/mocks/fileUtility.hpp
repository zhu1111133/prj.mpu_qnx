#pragma once
#include "typesdefine.hpp"
#include <cstdint>
#include <ostream>
#include <vector>

namespace bosch { namespace bsw { namespace swupdate { namespace utl {

inline std::size_t fileGetSize(const String&) { return 0; }
inline std::size_t dirGetSize(const String&) { return 0; }
inline void fileGetBuffer(const String&, char*, std::size_t) {}
inline void copyFile(const Char*, const Char*) {}

inline Bool fileExists(const String&) { return false; }
inline Bool dirExists(const String&)  { return false; }
inline Bool createDir(const String&)  { return false; }

inline String fileGetDir(const String& path)  { return path; }
inline String fileGetName(const String& path) { return path; }

inline void printFile(std::ostream& os, const String& fn) { os << fn; }
inline bool createPath(const Char*) { return false; }

inline bool tryLockFile(Int32, Int32) { return false; }
inline void unLockFile(Int32) {}

enum class FileType : UInt8 { kFile = 1, kDir = 2 };

class File {
public:
    File() = delete;
    File(const File&) = default;
    File(File&&) = default;
    File& operator=(const File&) = delete;
    File& operator=(File&&) = default;
    ~File() = default;

    explicit File(const String& p, FileType t)
        : m_Path(p), m_Type(t) {}

    String getPath() const { return m_Path; }
    std::uint64_t getNestCount() const { return m_nestCount; }
    bool isDirectory() const { return m_Type == FileType::kDir; }
    bool isFile() const { return m_Type == FileType::kFile; }

private:
    String   m_Path;
    FileType m_Type{FileType::kFile};
    UInt64   m_nestCount{0};
};

inline Vector<File> getAllFilesAndDirs(const String&) { return {}; }
inline void copyAllFiles(const String&, const String&) {}
inline void deleteAllFiles(const String&) {}
inline void deleteFile(const String&) {}
inline void renameFile(const String&, const String&) {}
inline String getCurrentPath() { return {}; }
inline UInt64 getDiskSpace(const String&) { return 0; }

}}}} // namespaces