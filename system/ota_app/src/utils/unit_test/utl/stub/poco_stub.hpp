#pragma once

#include <fstream>
#include <istream>
#include <stdexcept>
#include <string>
#include <vector>

namespace Poco {

namespace StubControl {

inline bool throwOnFileOpen = false;
inline bool throwOnIgnore = false;
inline std::string digestHex = "FAKE_HASH";

inline void reset()
{
    throwOnFileOpen = false;
    throwOnIgnore = false;
    digestHex = "FAKE_HASH";
}

}  // namespace StubControl

// ===== DigestEngine =====
class DigestEngine {
public:
    using Digest = std::vector<unsigned char>;

    virtual ~DigestEngine() = default;

    virtual Digest digest() {
        return {'a','b','c'};
    }

    static std::string digestToHex(const Digest&, std::size_t = 0) {
        return StubControl::digestHex;
    }
};

// ===== 算法类 =====
class MD5Engine : public DigestEngine {};
class SHA1Engine : public DigestEngine {};
class SHA2Engine256 : public DigestEngine {};
class SHA2Engine384 : public DigestEngine {};
class SHA2Engine512 : public DigestEngine {};

// ===== 文件流 =====
class FileInputStream : public std::ifstream {
public:
    explicit FileInputStream(const char* path)
        : std::ifstream(path)
    {
        if (StubControl::throwOnFileOpen) {
            throw std::runtime_error("stubbed file open failure");
        }
    }
};

// ===== DigestInputStream =====
class DigestInputStream : public std::istream {
public:
    DigestInputStream(DigestEngine&, std::istream& is)
        : std::istream(is.rdbuf()) {}

    std::istream& ignore(std::streamsize n) {
        if (StubControl::throwOnIgnore) {
            throw std::runtime_error("stubbed stream ignore failure");
        }
        return std::istream::ignore(n);
    }
};

}  // namespace Poco