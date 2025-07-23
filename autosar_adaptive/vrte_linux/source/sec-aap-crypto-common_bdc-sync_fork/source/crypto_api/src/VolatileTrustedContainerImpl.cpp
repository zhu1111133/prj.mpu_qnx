#include "VolatileTrustedContainerImpl.hpp"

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

} // namespace crypto
} // namespace ara
