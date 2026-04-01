#pragma once

#include <istream>
#include <map>
#include <ostream>
#include <string>
#include <utility>

namespace Poco {

class Path {
public:
    enum Style { PATH_UNIX = 0 };

    Path() = default;

    Path& parseDirectory(const char*) { return *this; }

    std::string toString(Style = PATH_UNIX) const { return m_path; }

private:
    std::string m_path;
};

template <typename TObj, typename TArgs>
class Delegate {
public:
    Delegate(TObj*, void (TObj::*)(const void*, TArgs&)) {}
};

template <typename TArgs>
class BasicEvent {
public:
    template <typename D>
    BasicEvent& operator+=(const D&) { return *this; }

    template <typename D>
    BasicEvent& operator-=(const D&) { return *this; }
};

class StreamCopier {
public:
    static std::streamsize copyStream(std::istream&, std::ostream&) { return 0; }
};

namespace Zip {

class ZipLocalFileHeader {
public:
    ZipLocalFileHeader() = default;
};

class ZipArchive {
public:
    using FileHeaders = std::map<std::string, ZipLocalFileHeader>;

    explicit ZipArchive(std::istream&) {}

    FileHeaders::const_iterator findHeader(const char*) const { return m_headers.end(); }

    FileHeaders::const_iterator headerEnd() const { return m_headers.end(); }

private:
    FileHeaders m_headers;
};

class Decompress {
public:
    Decompress(std::istream&, const Path&) {}

    std::map<std::string, bool> decompressAllFiles() { return {}; }

    BasicEvent<std::pair<const ZipLocalFileHeader, const std::string>> EError;
    BasicEvent<std::pair<const ZipLocalFileHeader, const Path>> EOk;
};

class ZipInputStream : public std::istream {
public:
    ZipInputStream(std::istream& is, const ZipLocalFileHeader&)
        : std::istream(is.rdbuf()) {}
};

}  // namespace Zip
}  // namespace Poco
