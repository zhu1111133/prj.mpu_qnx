/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#ifndef TESTS_UT_IPC_UDSSHM_MOCKS_MOCKSYSCALLERQNX_HPP
#define TESTS_UT_IPC_UDSSHM_MOCKS_MOCKSYSCALLERQNX_HPP

#include "qnx/Syscaller.hpp"

#include <gmock/gmock.h>

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{
namespace ut
{
using namespace ::testing;

class MockSyscaller : public Syscaller
{
public:
    std::unique_ptr<name_attach_t> channel;

    MockSyscaller()
    {
        channel = std::make_unique<name_attach_t>();

        ON_CALL(*this, name_attach).WillByDefault(Return(channel.get()));
    }

    MOCK_METHOD(int,
                ShmOpen,
                (const char* name, int oflag, mode_t mode),
                (const, noexcept, override));

    MOCK_METHOD(int, ShmUnlink, (const char* name), (const, noexcept, override));

    MOCK_METHOD(int, Fchown, (int fd, uid_t owner, gid_t group), (const, noexcept, override));
    MOCK_METHOD(int, Ftruncate, (int fd, off_t length), (const, noexcept, override));
    MOCK_METHOD(int, Close, (int fd), (const, noexcept, override));

    MOCK_METHOD(void*,
                Mmap,
                (void* addr, size_t length, int prot, int flags, int fd, off_t offset),
                (const, noexcept, override));

    MOCK_METHOD(int, Munmap, (void* addr, size_t length), (const, noexcept, override));

    MOCK_METHOD(int,
                MsgReceive,
                (int chid, void* msg, size_t bytes, struct _msg_info* info),
                (const, noexcept, override));

    MOCK_METHOD(int,
                ConnectAttach,
                (uint32_t nd, pid_t pid, int chid, unsigned index, int flags),
                (const, noexcept, override));

    MOCK_METHOD(int, ConnectDetach, (int coid), (const, noexcept, override));

    MOCK_METHOD(int, MsgError, (int rcvid, int error), (const, noexcept, override));

    MOCK_METHOD(int,
                MsgReply,
                (int rcvid, long status, const void* msg, size_t bytes),
                (const, noexcept, override));

    MOCK_METHOD(int, ChannelCreate, (unsigned flags), (const, noexcept, override));

    MOCK_METHOD(int, ChannelDestroy, (int chid), (const, noexcept, override));

    MOCK_METHOD(int,
                ConnectClientInfo,
                (int scoid, struct _client_info* info, int ngroups),
                (const, noexcept, override));

    MOCK_METHOD(name_attach_t*,
                name_attach,
                (dispatch_t * dpp, const char* path, unsigned flags),
                (const, noexcept, override));

    MOCK_METHOD(int,
                name_detach,
                (name_attach_t * attach, unsigned flags),
                (const, noexcept, override));

    MOCK_METHOD(int, name_open, (const char* name, int flags), (const, noexcept, override));

    MOCK_METHOD(int, name_close, (int coid), (const, noexcept, override));

    MOCK_METHOD(long,
                MsgSend,
                (int coid, const void* smsg, size_t sbytes, void* rmsg, size_t rbytes),
                (const, noexcept, override));

    MOCK_METHOD(int,
                TimerTimeout,
                (clockid_t id,
                 int flags,
                 const struct sigevent* notify,
                 const uint64_t* ntime,
                 uint64_t* otime),
                (const, noexcept, override));
};

} // namespace ut
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
