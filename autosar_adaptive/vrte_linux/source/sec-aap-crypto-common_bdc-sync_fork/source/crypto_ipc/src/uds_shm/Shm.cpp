#include "Shm.hpp"
#include "CryptoLog.hpp"

#include <cstring>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include "ipcConfig.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{
namespace shm
{
namespace
{

std::pair<Shm, bool> Init(const Syscaller& sys,
                          const std::string& name,
                          size_t size,
                          int oflag,
                          mode_t mode,
                          bool changeGroup,
                          gid_t newGid = -1) noexcept
{
    // disable umask
    const auto oldUmask = umask(0U);

    int fd = sys.ShmOpen(name.c_str(), oflag, mode);
    if (fd == -1)
    {
        static_cast<void>(umask(oldUmask));
        CLOG_ERROR("shm_open '%s': %s", name.c_str(), std::strerror(errno));
        return {{}, false};
    }

    // restore umask
    static_cast<void>(umask(oldUmask));

    if (changeGroup)
    {
        if (sys.Fchown(fd, -1, newGid) == -1)
        {
            sys.Close(fd);
            sys.ShmUnlink(name.c_str());
            CLOG_ERROR("fchown %s: %s", name.c_str(), strerror(errno));
            return {{}, false};
        }
    }

    int rc = sys.Ftruncate(fd, static_cast<off_t>(size));
    if (rc == -1)
    {
        sys.Close(fd);
        sys.ShmUnlink(name.c_str());
        CLOG_ERROR("ftruncate %s: %s", name.c_str(), strerror(errno));
        return {{}, false};
    }

    void* addr = sys.Mmap(nullptr, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);

    sys.Close(fd);

    if (addr == MAP_FAILED)
    {
        sys.ShmUnlink(name.c_str());
        CLOG_ERROR("mmap '%s: %s", name.c_str(), strerror(errno));
        return {{}, false};
    }

    auto r = Shm{addr, size, name};

    return {r, true};
}

bool Deinit(const Syscaller& sys, Shm& s, bool withUnlink) noexcept
{
    int rc = sys.Munmap(s.Addr, s.Size);
    if (rc == -1)
    {
        CLOG_ERROR("munmap: %s", strerror(errno));
        return false;
    }

    const auto name = s.Name;

    s = Shm{};

    if (!withUnlink)
    {
        return true;
    }

    rc = sys.ShmUnlink(name.c_str());
    if (rc == -1)
    {
        CLOG_ERROR("shm_unlink: %s", strerror(errno));
        return false;
    }

    return true;
}

} // namespace

std::pair<Shm, bool>
Create(const Syscaller& sys, const std::string& name, size_t size, gid_t newGid) noexcept
{
    constexpr auto permissions = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP;
    return Init(sys, name, size, O_RDWR | O_CREAT | O_EXCL, permissions, true, newGid);
}

bool Destroy(const Syscaller& sys, Shm& s) noexcept
{
    return Deinit(sys, s, true);
}

std::pair<Shm, bool> Open(const Syscaller& sys, const std::string& name, size_t size) noexcept
{
    return Init(sys, name, size, O_RDWR, 0, false, 0);
}

bool Close(const Syscaller& sys, Shm& s) noexcept
{
    return Deinit(sys, s, false);
}

std::string CreateShmFilename(uint64_t connectionId) noexcept
{
    std::string shmName;
    static_cast<void>(shmName.append(kCryptoServiceShmPrefix));
    static_cast<void>(shmName.append(std::to_string(connectionId)));
    return shmName;
}

} // namespace shm
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
