/// @copyright 2021 DENSO CORPORATION. All rights reserved.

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

ShmFilename CreateShmFilename(uint64_t connectionId) noexcept
{
    const core::StringView prefix{&kCryptoServiceShmPrefix[0]};
    const auto connectionIdStr = core::to_string(connectionId);

    ShmFilename filename{};

    memcpy(filename.data(), prefix.data(), prefix.size());

    // coverity[autosar_cpp14_m5_0_15_violation:TRUE] cannot avoid pointer arithmetic
    memcpy(filename.data() + prefix.size(), connectionIdStr.c_str(), connectionIdStr.size());

    return filename;
}

int SetAcl(const Acl& acl, int shmFd, uid_t userId) noexcept
{
    acl_t aclFd{static_cast<acl_t>(acl.AclGetFd(shmFd))};
    if (aclFd == nullptr)
    {
        LOG_ERROR << "Unable to retrieve the ACL access" << strerror(errno);
        return -1;
    }
    acl_permset_t aclPermset{};
    acl_entry_t aclEntry{};
    if (acl.AclCreateEntry(aclFd, &aclEntry) == -1)
    {
        static_cast<void>(acl.AclFree(aclFd));
        LOG_ERROR << "Failed to create ACL entry" << strerror(errno);
        return -1;
    }
    if (acl.AclSetTagType(aclEntry, ACL_USER) == -1)
    {
        static_cast<void>(acl.AclFree(aclFd));
        LOG_ERROR << "Failed to set ACL tag type" << strerror(errno);
        return -1;
    }
    if (acl.AclSetQualifier(aclEntry, &userId) == -1)
    {
        static_cast<void>(acl.AclFree(aclFd));
        LOG_ERROR << "Failed to set ACL qualifier" << strerror(errno);
        return -1;
    }
    if (acl.AclGetPermset(aclEntry, &aclPermset) == -1)
    {
        static_cast<void>(acl.AclFree(aclFd));
        LOG_ERROR << "Unable to retrieve the permission set from an ACL entry" << strerror(errno);
        return -1;
    }
    if (acl.AclClearPerms(aclPermset) == -1)
    {
        static_cast<void>(acl.AclFree(aclFd));
        LOG_ERROR << "Unable to clear the permissions from an ACL permission set"
                  << strerror(errno);
        return -1;
    }
    if (acl.AclAddPerm(aclPermset, static_cast<acl_perm_t>(ACL_READ)) == -1)
    {
        static_cast<void>(acl.AclFree(aclFd));
        LOG_ERROR << "Failed to add ACL read permission" << strerror(errno);
        return -1;
    }
    if (acl.AclAddPerm(aclPermset, static_cast<acl_perm_t>(ACL_WRITE)) == -1)
    {
        static_cast<void>(acl.AclFree(aclFd));
        LOG_ERROR << "Failed to add ACL write permission" << strerror(errno);
        return -1;
    }
    if (acl.AclCalcMask(&aclFd) == -1)
    {
        static_cast<void>(acl.AclFree(aclFd));
        LOG_ERROR << "Unable to calculate the file group class mask" << strerror(errno);
        return -1;
    }
    if (acl.AclValid(aclFd) == -1)
    {
        static_cast<void>(acl.AclFree(aclFd));
        LOG_ERROR << "ACL is invalid" << strerror(errno);
        return -1;
    }
    if (acl.AclSetFd(shmFd, aclFd) == -1)
    {
        static_cast<void>(acl.AclFree(aclFd));
        LOG_ERROR << "Failed to set the new permission" << strerror(errno);
        return -1;
    }
    static_cast<void>(acl.AclFree(aclFd));
    return 0;
}

// clang-format off
// RULECHECKER_comment(2, 9, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
std::pair<Shm, bool> Init(const Syscaller& sys,
                          const Acl& acl,
                          uint64_t connectionId,
                          size_t size,
                          int oflag,
                          mode_t mode,
                          bool changeGroup,
                          gid_t newGid = static_cast<gid_t>(-1),
                          uid_t newUid = static_cast<uid_t>(-1)) noexcept
{
    static_cast<void>(changeGroup);
    static_cast<void>(newGid);

    const auto name = CreateShmFilename(connectionId);

    // disable umask
    const uint oldUmask{umask(0U)};

    int fd{sys.ShmOpen(name.data(), oflag, mode)};
    if (fd == -1)
    {
        static_cast<void>(umask(oldUmask));
        LOG_ERROR << "shm_open'" << name.data() << "':" << std::strerror(errno);
        return {{}, false};
    }

    // restore umask
    static_cast<void>(umask(oldUmask));

    // New GID based shared memory permission handling implementation is currrently disabled.
    // if (changeGroup)
    // {
    //     if (sys.Fchown(fd, -1, newGid) == -1)
    //     {
    //         sys.Close(fd);
    //         sys.ShmUnlink(name.c_str());
    //         LOG_ERROR <<"fchown %s: %s", name.c_str(), strerror(errno));
    //         return {{}, false};
    //     }
    // }

    int rc{sys.Ftruncate(fd, static_cast<off_t>(size))};
    if (rc == -1)
    {
        sys.Close(fd);
        sys.ShmUnlink(name.data());
        LOG_ERROR << "ftruncate" << name.data() << ":" << strerror(errno);
        return {{}, false};
    }

    void* addr{sys.Mmap(nullptr, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0)};

    if (oflag == (O_RDWR | O_CREAT | O_EXCL))
    {
        int nRetval{SetAcl(acl, fd, newUid)};

        if (nRetval == -1)
        {
            sys.Close(fd);
            sys.ShmUnlink(name.data());
            LOG_ERROR << "setACL" << name.data() << ":" << strerror(errno);
            return {{}, false};
        }
    }

    sys.Close(fd);

    // RULECHECKER_comment(1, 1, check_c_style_cast, "cast is in system header", true)
    if (addr == MAP_FAILED)
    {
        sys.ShmUnlink(name.data());
        LOG_ERROR << "mmap" << name.data() << ":" << strerror(errno);
        return {{}, false};
    }

    auto r = Shm{addr, size, name};

    return {r, true};
}

bool Deinit(const Syscaller& sys, Shm& s, bool withUnlink) noexcept
{
    if (s.Addr != nullptr)
    {
        int rc{sys.Munmap(s.Addr, s.Size)};
        if (rc == -1)
        {
            LOG_ERROR << "munmap:" << strerror(errno);
            return false;
        }
    }

    const ShmFilename name{s.Name};

    s = Shm{};

    if (!withUnlink)
    {
        return true;
    }

    int rc{sys.ShmUnlink(name.data())};
    if (rc == -1)
    {
        LOG_ERROR << "shm_unlink:" << strerror(errno);
        return false;
    }

    return true;
}

} // namespace

// clang-format off
// RULECHECKER_comment(2, 6, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
std::pair<Shm, bool> Create(const Syscaller& sys,
                            const Acl& acl,
                            uint64_t connectionId,
                            size_t size,
                            gid_t newGid,
                            uid_t newUid) noexcept
{
    constexpr mode_t permissions{static_cast<mode_t>(S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP)};
    return Init(sys,
                acl,
                connectionId,
                size,
                O_RDWR | O_CREAT | O_EXCL,
                permissions,
                false,
                newGid,
                newUid);
}

bool Destroy(const Syscaller& sys, Shm& s) noexcept
{
    return Deinit(sys, s, true);
}

// clang-format off
// RULECHECKER_comment(3, 1, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
std::pair<Shm, bool>
Open(const Syscaller& sys, const Acl& acl, uint64_t connectionId, size_t size) noexcept
{
    return Init(sys, acl, connectionId, size, O_RDWR, 0U, false);
}

bool Close(const Syscaller& sys, Shm& s) noexcept
{
    return Deinit(sys, s, false);
}

} // namespace shm
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
