/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef SRC_CRYPTO_API_INC_IOINTERFACEHANDLER_HPP_
#define SRC_CRYPTO_API_INC_IOINTERFACEHANDLER_HPP_

#include "ObjectHandles.hpp"
#include "IpcCommonTypes.hpp"
#include "AdaptiveCryptoUtils.hpp"

namespace ara
{
namespace crypto
{
/// @brief ipc handler requests for IOInterface
class IOInterfaceHandler : public KeyHandlerCommon
{
public:
    /// @brief Constructor.
    using KeyHandlerCommon::KeyHandlerCommon;

    /// @brief Checks if the IOInterface is valid
    /// @param[in] ioIHandle
    /// @param[in] version
    bool IsValid(IOIHandle ioIHandle, IOIVersion version) const noexcept;

    /// @brief Decrements the reference count
    /// @param[in] ioIHandle
    /// @param[in] instanceHandle
    /// @param[in] isWriteable
    void DecrementRefCount(IOIHandle ioIHandle, IOIInstanceHandle instanceHandle, bool isWriteable) const noexcept;
};

} //namespace crypto
} //namespace ara

#endif /* SRC_CRYPTO_API_INC_IOINTERFACEHANDLER_HPP_ */
