#ifndef CRYPTO_DAEMON_SVC_CONFIG_SECCFG_FS_HPP
#define CRYPTO_DAEMON_SVC_CONFIG_SECCFG_FS_HPP

#include <iostream>
//#include <cstdint>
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
class Fs
{
public:
    Fs() = default;

    virtual ~Fs() = default;

    virtual int Stat(const char* path, struct stat* statbuf) const noexcept = 0;

    virtual FILE* Fopen(const char* filename, const char* mode) const noexcept = 0;

    virtual int Fclose(FILE* stream) const noexcept = 0;

    virtual size_t Fread(void* ptr, size_t size, size_t nmemb, FILE* stream) const noexcept = 0;

    virtual size_t
    Fwrite(const void* ptr, size_t size, size_t nmemb, FILE* stream) const noexcept = 0;

    virtual int Fflush(FILE* stream) const noexcept = 0;

    virtual int Ferror(FILE* stream) const noexcept = 0;

    virtual int Fseek(FILE* stream, long offset, int whence) const noexcept = 0;

protected:
    Fs(const Fs&) = default;
    Fs& operator=(const Fs&) = default;
    Fs(Fs&&) = default;
    Fs& operator=(Fs&&) = default;
};

} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
