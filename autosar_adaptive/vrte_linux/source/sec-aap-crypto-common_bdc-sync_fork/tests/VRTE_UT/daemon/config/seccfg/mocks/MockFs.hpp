#ifndef DAEMON_CONFIG_SECCFG_MOCKFS_HPP
#define DAEMON_CONFIG_SECCFG_MOCKFS_HPP

#include <gmock/gmock.h>

#include "config/seccfg/Fs.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace test
{
using namespace ::testing;

class MockFs : public config::seccfg::Fs
{
public:
    MOCK_METHOD(int, Stat, (const char* path, struct stat* statbuf), (const, noexcept, override));

    MOCK_METHOD(FILE*,
                Fopen,
                (const char* filename, const char* mode),
                (const, noexcept, override));

    MOCK_METHOD(int, Fclose, (FILE * stream), (const, noexcept, override));

    MOCK_METHOD(size_t,
                Fread,
                (void* ptr, size_t size, size_t nmemb, FILE* stream),
                (const, noexcept, override));

    MOCK_METHOD(size_t,
                Fwrite,
                (const void* ptr, size_t size, size_t nmemb, FILE* stream),
                (const, noexcept, override));

    MOCK_METHOD(int, Fflush, (FILE * stream), (const, noexcept, override));

    MOCK_METHOD(int, Ferror, (FILE * stream), (const, noexcept, override));

    MOCK_METHOD(int, Fseek, (FILE * stream, long offset, int whence), (const, noexcept, override));
};

} // namespace test
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
