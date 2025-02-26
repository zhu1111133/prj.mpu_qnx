#ifndef TESTS_UT_DAEMON_EXE_SERVICEENTRYPOINT_MOCKSYSCALLER_HPP
#define TESTS_UT_DAEMON_EXE_SERVICEENTRYPOINT_MOCKSYSCALLER_HPP

#include "Syscaller.hpp"
#include "gmock/gmock.h"

namespace ara
{
namespace crypto
{
namespace daemon
{
struct MockSyscaller : public Syscaller
{
    MOCK_METHOD(int, Pipe, (int pipefd[2]), (const, override));
    MOCK_METHOD(ssize_t, Read, (int fd, void* buf, size_t count), (const, override));
};

} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
