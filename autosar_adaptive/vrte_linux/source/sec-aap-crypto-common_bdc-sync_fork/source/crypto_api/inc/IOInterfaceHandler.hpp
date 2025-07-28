#ifndef SRC_CRYPTO_API_INC_IOINTERFACEHANDLER_HPP_
#define SRC_CRYPTO_API_INC_IOINTERFACEHANDLER_HPP_

#include "ObjectHandles.hpp"
#include "IpcCommonTypes.hpp"
#include "AdaptiveCryptoUtils.hpp"

namespace ara
{
namespace crypto
{

class IOInterfaceHandler : public KeyHandlerCommon
{
public:
    /// @brief Constructor.
    IOInterfaceHandler(ipc::Connection::Uptr&& conn) noexcept;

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
