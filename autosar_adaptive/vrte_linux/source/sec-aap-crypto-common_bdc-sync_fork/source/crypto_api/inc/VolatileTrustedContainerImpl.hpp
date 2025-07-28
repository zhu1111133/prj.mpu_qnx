#ifndef LIBS_SRC_CRYPTO_API_INCLUDE_VOLATILETRUSTEDCONTAINER_HPP_
#define LIBS_SRC_CRYPTO_API_INCLUDE_VOLATILETRUSTEDCONTAINER_HPP_

#include "volatile_trusted_container.h"

namespace ara
{
namespace crypto
{
class VolatileTrustedContainerImpl : public VolatileTrustedContainer
{
public:
    VolatileTrustedContainerImpl(IOInterface::Uptr&& ioInterface);

    IOInterface& GetIOInterface() const noexcept override;

private:
    IOInterface::Uptr mIOInterface;
};

} // namespace crypto
} // namespace ara

#endif
