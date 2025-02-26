#ifndef CRYPTO_DAEMON_SYSCALLERIMPL_HPP
#define CRYPTO_DAEMON_SYSCALLERIMPL_HPP

#include "Syscaller.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
class SyscallerImpl final : public Syscaller
{
public:

    int Pipe(int pipefd[2]) const override
    {
        return ::pipe(pipefd);
    }

    ssize_t Read(int fd, void* buf, size_t count) const override
    {
        return ::read(fd, buf, count);
    }
};

} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
