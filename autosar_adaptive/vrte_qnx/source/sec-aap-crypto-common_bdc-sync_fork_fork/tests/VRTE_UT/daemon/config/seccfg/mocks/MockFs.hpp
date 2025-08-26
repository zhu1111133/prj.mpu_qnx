#ifndef DAEMON_CONFIG_SECCFG_MOCKFS_HPP
#define DAEMON_CONFIG_SECCFG_MOCKFS_HPP

#include <gmock/gmock.h>

#include "config/seccfg/fs/Fs.hpp"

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
namespace test
{
using namespace ::testing;

class MockFs : public Fs
{
public:
    MOCK_METHOD(int, Stat, (const char*, struct stat*), (const, noexcept, override));

    MOCK_METHOD(int, Open, (const char*, int), (const, noexcept, override));

    MOCK_METHOD(int,
                Open,
                (const char* pathname, int flags, mode_t mode),
                (const, noexcept, override));

    MOCK_METHOD(int, Close, (int), (const, noexcept, override));

    MOCK_METHOD(ssize_t, Read, (int, void* ptr, size_t), (const, noexcept, override));

    MOCK_METHOD(ssize_t, Write, (int, const void*, size_t), (const, noexcept, override));

    MOCK_METHOD(int, Fsync, (int), (const, noexcept, override));

    MOCK_METHOD(int,
                Rename,
                (const char* oldpath, const char* newpath),
                (const, noexcept, override));
};

} // namespace test
} // namespace fs
} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
