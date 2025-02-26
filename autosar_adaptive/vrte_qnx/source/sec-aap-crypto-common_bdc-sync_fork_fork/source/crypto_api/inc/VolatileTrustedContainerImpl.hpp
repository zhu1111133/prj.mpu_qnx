/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef LIBS_SRC_CRYPTO_API_INCLUDE_VOLATILETRUSTEDCONTAINER_HPP_
#define LIBS_SRC_CRYPTO_API_INCLUDE_VOLATILETRUSTEDCONTAINER_HPP_

#include "volatile_trusted_container.h"

namespace ara
{
namespace crypto
{
/// See the parent VolatileTrustedContainer
class VolatileTrustedContainerImpl : public VolatileTrustedContainer
{
public:
    /// @brief Constructor
    VolatileTrustedContainerImpl(IOInterface::Uptr&& ioInterface);

    /// See the parent VolatileTrustedContainer
    IOInterface& GetIOInterface() const noexcept override;

    /// Custom new
    static void* operator new(std::size_t count) noexcept;
    /// Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    /// @brief unique pointer to IOInterface
    IOInterface::Uptr mIOInterface;
};

} // namespace crypto
} // namespace ara

#endif
