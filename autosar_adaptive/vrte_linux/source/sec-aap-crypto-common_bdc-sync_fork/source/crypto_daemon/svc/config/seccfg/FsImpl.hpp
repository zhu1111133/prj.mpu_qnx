#ifndef CRYPTO_DAEMON_SVC_CONFIG_SECCFG_FSIMPL_HPP
#define CRYPTO_DAEMON_SVC_CONFIG_SECCFG_FSIMPL_HPP

#include "Fs.hpp"

#include <sys/stat.h>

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

class FsImpl final : public Fs
{
public:
    int Stat(const char* path, struct stat* statbuf) const noexcept override
    {
        return ::stat(path, statbuf);
    }

    FILE* Fopen(const char* filename, const char* mode) const noexcept override
    {
        return std::fopen(filename, mode);
    }

    int Fclose(FILE* stream) const noexcept override
    {
        return std::fclose(stream);
    }

    size_t Fread(void* ptr, size_t size, size_t nmemb, FILE* stream) const noexcept override
    {
        return std::fread(ptr, size, nmemb, stream);
    }

    size_t Fwrite(const void* ptr, size_t size, size_t nmemb, FILE* stream) const noexcept override
    {
        return std::fwrite(ptr, size, nmemb, stream);
    }

    int Fflush(FILE* stream) const noexcept override
    {
        return std::fflush(stream);
    }

    int Ferror(FILE* stream) const noexcept override
    {
        return std::ferror(stream);
    };

    int Fseek(FILE* stream, long offset, int whence) const noexcept override
    {
        return std::fseek(stream, offset, whence);
    };
};

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
