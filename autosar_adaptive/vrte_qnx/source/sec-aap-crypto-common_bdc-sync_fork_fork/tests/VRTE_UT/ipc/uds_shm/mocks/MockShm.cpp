/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include "MockShm.hpp"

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

using namespace ut;

MockShm* MockShm::mPtr{nullptr};

std::pair<Shm, bool> Create(const Syscaller& sys,
                            const Acl& acl,
                            uint64_t connectionId,
                            size_t size,
                            gid_t newGid,
                            uid_t newUid) noexcept
{
    return MockShm::mPtr->Create(sys, acl, connectionId, size, newGid, newUid);
}

bool Destroy(const Syscaller& sys, Shm& s) noexcept
{
    return MockShm::mPtr->Destroy(sys, s);
}

std::pair<Shm, bool>
Open(const Syscaller& sys, const Acl& acl, uint64_t connectionId, size_t size) noexcept
{
    return MockShm::mPtr->Open(sys, acl, connectionId, size);
}

bool Close(const Syscaller& sys, Shm& s) noexcept
{
    return MockShm::mPtr->Close(sys, s);
}

core::String CreateShmFilename(uint64_t connectionId) noexcept
{
    return MockShm::mPtr->CreateShmFilename(connectionId);
}

} // namespace shm
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
