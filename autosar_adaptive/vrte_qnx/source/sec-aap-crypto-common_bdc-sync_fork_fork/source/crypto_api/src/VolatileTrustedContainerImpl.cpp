/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#include "VolatileTrustedContainerImpl.hpp"
#include "ObjectAllocator.hpp"

namespace ara
{
namespace crypto
{
VolatileTrustedContainerImpl::VolatileTrustedContainerImpl(IOInterface::Uptr&& ioInterface):
    VolatileTrustedContainer(),
    mIOInterface{std::move(ioInterface)}
{
}

IOInterface& VolatileTrustedContainerImpl::GetIOInterface() const noexcept
{
    return *mIOInterface;
}
// coverity[autosar_cpp14_a18_5_9_violation:FALSE] see #64289
// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void* VolatileTrustedContainerImpl::operator new(std::size_t count) noexcept
{
    return GetObjectAllocator().AllocVolatileTrustedContainer(count);
}

// coverity[cert_mem55_cpp_violation:FALSE] see #64289
void VolatileTrustedContainerImpl::operator delete(void* ptr) noexcept
{
    // coverity[throw_exception_indirectly:FALSE] see #64289
    GetObjectAllocator().FreeVolatileTrustedContainer(ptr);
}

} // namespace crypto
} // namespace ara
