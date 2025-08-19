/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_DAEMON_SYSCALLER_HPP
#define CRYPTO_DAEMON_SYSCALLER_HPP

#include <cstdint>
#include <memory>
#include <unistd.h>

namespace ara
{
namespace crypto
{
namespace daemon
{
class Syscaller
{
public:
    Syscaller() = default;

    virtual ~Syscaller() = default;

    virtual int Pipe(int pipefd[2]) const = 0;

    virtual ssize_t Read(int fd, void* buf, size_t count) const = 0;

protected:
    Syscaller(const Syscaller&) = default;
    Syscaller& operator=(const Syscaller&) = default;
    Syscaller(Syscaller&&) = default;
    Syscaller& operator=(Syscaller&&) = default;
};

} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
