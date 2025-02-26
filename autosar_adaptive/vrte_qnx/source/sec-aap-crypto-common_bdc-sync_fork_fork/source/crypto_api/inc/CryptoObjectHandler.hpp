/// @copyright 2021 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTOOBJECTHANDLER_H_
#define CRYPTOOBJECTHANDLER_H_

#include "AdaptiveCryptoUtils.hpp"
#include "Connection.hpp"
#include "Listener.hpp"
#include "ObjectHandles.hpp"
#include "ara/core/result.h"
#include "ara/crypto/common/serializable.h"
#include "ara/crypto/cryp/cryobj/crypto_object.h"
#include "io_interface.h"
#include <cstdint>

namespace ara
{
namespace crypto
{
namespace cryp
{
/// @brief ipc handler requests for CryptoObject ReqIDs
class CryptoObjectHandler : public KeyHandlerCommon
{
public:
    /// @brief Constructor.
    using KeyHandlerCommon:: KeyHandlerCommon;
    
    /// @brief Sends back-end request for decrementing the crypto object reference count
    /// @param[in] handle back-end handle for the crypto object
    core::Result<void> DecrementRefCount(CryptoObjectHandle handle) const;

    /// @brief Sends back-end request for incrementing the crypto object reference count
    /// @param[in] handle back-end handle for the crypto object
    core::Result<void> IncrementRefCount(CryptoObjectHandle handle) const noexcept;

    /// @brief Saves a copy of the IOInterface container
    /// @param[in] container
    /// @param[in] objectHandleId
    core::Result<void> Save(IOInterface& container,
                            const cryp::CryptoObject::COIdentifier& objectHandleId) const noexcept;

    /// @brief Serialize publicly
    /// @param[in] objId
    /// @param[in] formatId
    core::Result<core::Vector<core::Byte>>
    ExportPublicly(std::uint32_t objId, Serializable::FormatId formatId) const noexcept;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif // CRYPTOOBJECTHANDLER_H_
