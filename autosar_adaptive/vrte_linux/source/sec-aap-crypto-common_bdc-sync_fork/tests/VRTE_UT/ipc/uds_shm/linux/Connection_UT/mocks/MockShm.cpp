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

std::pair<Shm, bool>
Create(const Syscaller& sys, const std::string& name, size_t size, gid_t newGid) noexcept
{
    return MockShm::mPtr->Create(sys, name, size, newGid);
}

bool Destroy(const Syscaller& sys, Shm& s) noexcept
{
    return MockShm::mPtr->Destroy(sys, s);
}

std::pair<Shm, bool> Open(const Syscaller& sys, const std::string& name, size_t size) noexcept
{
    return MockShm::mPtr->Open(sys, name, size);
}

bool Close(const Syscaller& sys, Shm& s) noexcept
{
    return MockShm::mPtr->Close(sys, s);
}

std::string CreateShmFilename(uint64_t connectionId) noexcept
{
    return MockShm::mPtr->CreateShmFilename(connectionId);
}

} // namespace shm
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
