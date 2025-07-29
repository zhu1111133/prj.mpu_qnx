/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#include "Dir.hpp"

#include <fcntl.h>
#include <unistd.h>

#include "CryptoLog.hpp"
#include "ara/crypto/common/crypto_error_domain.h"
#include "config/seccfg/fs/Path.hpp"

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
namespace fs
{
namespace impl
{

namespace
{

struct File final
{
    Fs& fs;
    int fd{-1};
};

namespace file
{

bool Close(File* file) noexcept
{
    if (file == nullptr)
    {
        return true;
    }
    if (file->fd == -1)
    {
        return true;
    }
    int rc = file->fs.Close(file->fd);
    if (rc == -1)
    {
        LOG_ERROR << "close:" << strerror(errno);
        return false;
    }
    file->fd = -1;
    return true;
}
// coverity[autosar_cpp14_a7_1_5_violation] A variable of auto return type with trailing return type is auto
auto Closer(File* file) noexcept -> decltype(auto)
{
    return std::unique_ptr<File, bool (*)(File*)>{file, Close};
}

} // namespace file

} // namespace

Dir::Dir(Fs& fs): fs::Dir(), mFs{fs}
{
}

Dir::~Dir()
{
    Close();
}

bool Dir::Open(const char* path) noexcept
{
    auto ok = Close();
    if (!ok)
    {
        return false;
    }
    const int rc = mFs.Open(path, O_RDONLY | O_DIRECTORY);
    if (rc == -1)
    {
        LOG_ERROR << "open" << path << strerror(errno);
        return false;
    }
    mFd = rc;
    mPath = path;
    return true;
}

bool Dir::Close() noexcept
{
    if (mFd == -1)
    {
        return true;
    }
    const int rc = mFs.Close(mFd);
    if (rc == -1)
    {
        LOG_ERROR << "close" << mPath << strerror(errno);
        return false;
    }
    mFd = -1;
    mPath = nullptr;
    return true;
}

bool Dir::ReadFile(core::StringView filename, core::Vector<uint8_t>& data) const noexcept
{
    const auto filePath = path::Join(mPath, filename);

    // get file size and use it to resize the buffer
    {
        // RULECHECKER_comment(1, 4, check_union_object, "POSIX header", true)
        struct stat st
        {
        };
        if (mFs.Stat(filePath.c_str(), &st) == -1)
        {
            LOG_ERROR << "stat:" << filePath << strerror(errno);
            return false;
        }
        data.resize(static_cast<size_t>(st.st_size));
    }

    File f{mFs};
    f.fd = mFs.Open(filePath.c_str(), O_RDONLY);
    if (f.fd == -1)
    {
        LOG_ERROR << "open:" << filePath << strerror(errno);
        return false;
    }
    const auto fCloser = file::Closer(&f);

    const auto nread = mFs.Read(f.fd, data.data(), data.size());
    if (nread == -1)
    {
        LOG_ERROR << "read:" << filePath << strerror(errno);
        return false;
    }
    if (nread != static_cast<ssize_t>(data.size()))
    {
        LOG_ERROR << "short read:" << filePath << "read" << nread << "of" << data.size();
        return false;
    }

    return true;
}

bool Dir::WriteFile(core::StringView filename, core::Span<const std::uint8_t> data) const noexcept
{
    const auto realPath = path::Join(mPath, filename);
    const auto tempPath = realPath + "_temp";

    File temp{mFs};
    temp.fd = mFs.Open(tempPath.c_str(), O_CREAT | O_WRONLY | O_TRUNC, 0600U);
    if (temp.fd == -1)
    {
        LOG_ERROR << "open:" << tempPath << strerror(errno);
        return false;
    }
    const auto tempCloser{file::Closer(&temp)};

    auto nw = mFs.Write(temp.fd, data.data(), data.size());
    if (nw == -1)
    {
        LOG_ERROR << "write:" << tempPath << strerror(errno);
        return false;
    }
    if (nw != static_cast<ssize_t>(data.size()))
    {
        LOG_ERROR << "short write:" << tempPath << "wrote" << nw << "of" << data.size();
        return false;
    }

    int rc = mFs.Fsync(temp.fd);
    if (rc == -1)
    {
        LOG_ERROR << "failed to fsync temp file:" << strerror(errno);
        return false;
    }

    rc = mFs.Rename(tempPath.c_str(), realPath.c_str());
    if (rc == -1)
    {
        LOG_ERROR << "failed to rename:" << strerror(errno);
        return false;
    }

    return true;
}

} // namespace impl
} // namespace fs
} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara
