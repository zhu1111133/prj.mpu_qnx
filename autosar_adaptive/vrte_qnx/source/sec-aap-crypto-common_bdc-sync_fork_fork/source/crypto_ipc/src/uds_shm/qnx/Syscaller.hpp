/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#ifndef SOURCE_CRYPTO_IPC_SRC_UDS_SHM_SYSCALLER_HPP
#define SOURCE_CRYPTO_IPC_SRC_UDS_SHM_SYSCALLER_HPP

#include <memory>

#include <sys/dispatch.h>
#include <sys/iofunc.h>
#include <sys/neutrino.h>
#include <sys/types.h>

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{
// Interface for system calls
class Syscaller
{
public:
    using Uptr = std::unique_ptr<Syscaller>;

    Syscaller() = default;

    virtual ~Syscaller() = default;

    virtual int ShmOpen(const char* name, int oflag, mode_t mode) const noexcept = 0;
    virtual int ShmUnlink(const char* name) const noexcept = 0;

    virtual int Fchown(int fd, uid_t owner, gid_t group) const noexcept = 0;
    virtual int Ftruncate(int fd, off_t length) const noexcept = 0;
    virtual int Close(int fd) const noexcept = 0;

    virtual void*
    Mmap(void* addr, size_t length, int prot, int flags, int fd, off_t offset) const noexcept = 0;

    virtual int Munmap(void* addr, size_t length) const noexcept = 0;

    virtual int
    MsgReceive(int chid, void* msg, size_t bytes, struct _msg_info* info) const noexcept = 0;

    virtual int
    ConnectAttach(uint32_t nd, pid_t pid, int chid, unsigned index, int flags) const noexcept = 0;

    virtual int ConnectDetach(int coid) const noexcept = 0;

    virtual int MsgError(int rcvid, int error) const noexcept = 0;

    virtual int MsgReply(int rcvid, long status, const void* msg, size_t bytes) const noexcept = 0;

    virtual int ChannelCreate(unsigned flags) const noexcept = 0;

    virtual int ChannelDestroy(int chid) const noexcept = 0;

    virtual int
    ConnectClientInfo(int scoid, struct _client_info* info, int ngroups) const noexcept = 0;

    virtual name_attach_t*
    name_attach(dispatch_t* dpp, const char* path, unsigned flags) const noexcept = 0;

    virtual int name_detach(name_attach_t* attach, unsigned flags) const noexcept = 0;

    virtual int name_open(const char* name, int flags) const noexcept = 0;

    virtual int name_close(int coid) const noexcept = 0;

    virtual long MsgSend(int coid,
                         const void* smsg,
                         size_t sbytes,
                         void* rmsg,
                         size_t rbytes) const noexcept = 0;

    virtual int TimerTimeout(clockid_t id,
                             int flags,
                             const struct sigevent* notify,
                             const uint64_t* ntime,
                             uint64_t* otime) const noexcept = 0;

protected:
    Syscaller(const Syscaller&) = default;
    Syscaller& operator=(const Syscaller&) = default;
    Syscaller(Syscaller&&) = default;
    Syscaller& operator=(Syscaller&&) = default;
};

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
