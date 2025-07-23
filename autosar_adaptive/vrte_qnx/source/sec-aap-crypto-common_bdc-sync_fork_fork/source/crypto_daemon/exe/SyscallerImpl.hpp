/// @copyright  2017-2023 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_DAEMON_SYSCALLERIMPL_HPP
#define CRYPTO_DAEMON_SYSCALLERIMPL_HPP

#include "Syscaller.hpp"

namespace ara
{
namespace crypto
{
namespace daemon
{
// clang-format off
// Symbol "SyscallerImpl" should be defined at block scope
// coverity[autosar_cpp14_m3_4_1_violation] it is not defined at block scope for us to be able to stub it.
class SyscallerImpl final : public Syscaller
// clang-format on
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
