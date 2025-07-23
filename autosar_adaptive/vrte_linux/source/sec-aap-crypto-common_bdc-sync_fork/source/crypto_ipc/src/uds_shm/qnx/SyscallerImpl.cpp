#include "SyscallerImpl.hpp"
#include "CryptoLog.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{

int SyscallerImpl::ShmOpen(const char* name, int oflag, mode_t mode) const noexcept
{
    return shm_open(name, oflag, mode);
}

int SyscallerImpl::ShmUnlink(const char* name) const noexcept
{
    return shm_unlink(name);
}

int SyscallerImpl::Fchown(int fd, uid_t owner, gid_t group) const noexcept
{
    return fchown(fd, owner, group);
}

int SyscallerImpl::Ftruncate(int fd, off_t length) const noexcept
{
    return ftruncate(fd, length);
}

int SyscallerImpl::Close(int fd) const noexcept
{
    return close(fd);
}

void* SyscallerImpl::Mmap(void* addr, size_t length, int prot, int flags, int fd, off_t offset)
    const noexcept
{
    return mmap(addr, length, prot, flags, fd, offset);
}

int SyscallerImpl::Munmap(void* addr, size_t length) const noexcept
{
    return munmap(addr, length);
}

int SyscallerImpl::MsgReceive(int chid,
                              void* msg,
                              size_t bytes,
                              struct _msg_info* info) const noexcept
{
    return ::MsgReceive(chid, msg, bytes, info);
}

int SyscallerImpl::ConnectAttach(uint32_t nd,
                                 pid_t pid,
                                 int chid,
                                 unsigned index,
                                 int flags) const noexcept
{
    return ::ConnectAttach(nd, pid, chid, index, flags);
}

int SyscallerImpl::ConnectDetach(int coid) const noexcept
{
    return ::ConnectDetach(coid);
}

int SyscallerImpl::MsgError(int rcvid, int error) const noexcept
{
    return ::MsgError(rcvid, error);
}

int SyscallerImpl::MsgReply(int rcvid, long status, const void* msg, size_t bytes) const noexcept
{
    return ::MsgReply(rcvid, status, msg, bytes);
}

int SyscallerImpl::ChannelCreate(unsigned flags) const noexcept
{
    return ::ChannelCreate(flags);
}

int SyscallerImpl::ConnectClientInfo(int scoid,
                                     struct _client_info* info,
                                     int ngroups) const noexcept
{
    return ::ConnectClientInfo(scoid, info, ngroups);
}

int SyscallerImpl::ChannelDestroy(int chid) const noexcept
{
    return ::ChannelDestroy(chid);
}

name_attach_t*
SyscallerImpl::name_attach(dispatch_t* dpp, const char* path, unsigned flags) const noexcept
{
    return ::name_attach(dpp, path, flags);
}

int SyscallerImpl::name_detach(name_attach_t* attach, unsigned flags) const noexcept
{
    return ::name_detach(attach, flags);
}

int SyscallerImpl::name_open(const char* name, int flags) const noexcept
{
    return ::name_open(name, flags);
}

int SyscallerImpl::name_close(int coid) const noexcept
{
    return ::name_close(coid);
}

long SyscallerImpl::MsgSend(int coid,
                            const void* smsg,
                            size_t sbytes,
                            void* rmsg,
                            size_t rbytes) const noexcept
{
    return ::MsgSend(coid, smsg, sbytes, rmsg, rbytes);
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
