/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#ifndef SOURCE_CRYPTO_IPC_SRC_UDS_SHM_SYSCALLERIMPL_HPP
#define SOURCE_CRYPTO_IPC_SRC_UDS_SHM_SYSCALLERIMPL_HPP

#include "Syscaller.hpp"
#include <sys/stat.h>

#include <sys/mman.h>
#include <unistd.h>

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

class SyscallerImpl final : public Syscaller
{
public:
    int ShmOpen(const char* name, int oflag, mode_t mode) const noexcept override;
    int ShmUnlink(const char* name) const noexcept override;

    int Fchown(int fd, uid_t owner, gid_t group) const noexcept override;

    int Ftruncate(int fd, off_t length) const noexcept override;

    int Close(int fd) const noexcept override;

    void* Mmap(void* addr, size_t length, int prot, int flags, int fd, off_t offset)
        const noexcept override;

    int Munmap(void* addr, size_t length) const noexcept override;

    int
    MsgReceive(int chid, void* msg, size_t bytes, struct _msg_info* info) const noexcept override;

    int ConnectAttach(uint32_t nd,
                      pid_t pid,
                      int chid,
                      unsigned index,
                      int flags) const noexcept override;

    int ConnectDetach(int coid) const noexcept override;

    int MsgError(int rcvid, int error) const noexcept override;

    int MsgReply(int rcvid, long status, const void* msg, size_t bytes) const noexcept override;

    int ChannelCreate(unsigned flags) const noexcept override;

    int ChannelDestroy(int chid) const noexcept override;

    int
    ConnectClientInfo(int scoid, struct _client_info* info, int ngroups) const noexcept override;

    name_attach_t*
    name_attach(dispatch_t* dpp, const char* path, unsigned flags) const noexcept override;

    int name_detach(name_attach_t* attach, unsigned flags) const noexcept override;

    int name_open(const char* name, int flags) const noexcept override;

    int name_close(int coid) const noexcept override;

    long MsgSend(int coid,
                 const void* smsg,
                 size_t sbytes,
                 void* rmsg,
                 size_t rbytes) const noexcept override;

    int TimerTimeout(clockid_t id,
                     int flags,
                     const struct sigevent* notify,
                     const uint64_t* ntime,
                     uint64_t* otime) const noexcept override;
};

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
