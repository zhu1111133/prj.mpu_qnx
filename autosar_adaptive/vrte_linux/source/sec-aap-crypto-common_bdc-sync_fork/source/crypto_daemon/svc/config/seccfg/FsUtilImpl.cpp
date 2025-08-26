#include "FsUtilImpl.hpp"

#include "CryptoLog.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace config
{
namespace seccfg
{
namespace
{
class FileCloser final
{
    FILE* mF{};
    const Fs& mFs;

public:
    FileCloser(const Fs& fs, FILE* f): mF{f}, mFs{fs} {};

    FileCloser(const FileCloser&) = delete;
    FileCloser& operator=(const FileCloser&) = delete;
    FileCloser(FileCloser&&) = delete;
    FileCloser& operator=(FileCloser&&) = delete;

    ~FileCloser()
    {
        static_cast<void>(mFs.Fclose(mF));
    }
};

} // namespace

FsUtilImpl::FsUtilImpl(const Fs& fs): FsUtil(), mFs{fs}
{
}

bool FsUtilImpl::ReadFile(const std::string& file, std::vector<uint8_t>& buf) const noexcept
{
    struct stat st;
    if (mFs.Stat(file.c_str(), &st) == -1)
    {
        CLOG_ERROR("fstat: file %s: %s", file.c_str(), strerror(errno));
        return false;
    }

    auto f = mFs.Fopen(file.c_str(), "rb");
    if (f == nullptr)
    {
        CLOG_ERROR("fopen: file %s: %s", file.c_str(), strerror(errno));
        return false;
    }
    FileCloser fcloser{mFs, f};

    buf.resize(static_cast<unsigned long>(st.st_size));

    auto nread = mFs.Fread(buf.data(), 1U, buf.size(), f);
    bool err{};
    err = static_cast<bool>(mFs.Ferror(f));
    if (err)
    {
        CLOG_ERROR("fread: file %s: %s", file.c_str(), strerror(errno));
        return false;
    }
    if (nread != buf.size())
    {
        CLOG_ERROR("file %s: short read: expected=%zu, read=%zu", file.c_str(), buf.size(), nread);
        return false;
    }

    return true;
}

bool FsUtilImpl::WriteFile(const std::string& file,
                           const std::vector<std::uint8_t>& buf) const noexcept
{
    auto f = mFs.Fopen(file.c_str(), "wb");
    if (f == nullptr)
    {
        CLOG_ERROR("fopen: file %s: %s", file.c_str(), strerror(errno));
        return false;
    }
    FileCloser fcloser{mFs, f};
    auto nwritten = mFs.Fwrite(buf.data(), 1U, buf.size(), f);
    bool err{};
    err = static_cast<bool>(mFs.Ferror(f));
    if (err)
    {
        CLOG_ERROR("fwrite: file %s: %s", file.c_str(), strerror(errno));
        return false;
    }
    if (nwritten != buf.size())
    {
        CLOG_ERROR("file %s: short write: expected=%zu, read=%zu",
                   file.c_str(),
                   buf.size(),
                   nwritten);
        return false;
    }
    if (mFs.Fflush(f) == EOF)
    {
        CLOG_ERROR("fflush: file %s: %s", file.c_str(), strerror(errno));
        return false;
    }
    return true;
}

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara
