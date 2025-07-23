/// @copyright (c) 2024 ETAS GmbH . All rights reserved.
/// @file

#ifndef TLS_INC_PUBLIC_ITLSPSKMANAGER_HPP
#define TLS_INC_PUBLIC_ITLSPSKMANAGER_HPP

#include "TlsTypes.hpp"
#include "ara/core/optional.h"
#include "ara/core/result.h"
#include <functional>

namespace bosch
{
namespace vrte
{
namespace sec
{
namespace tls
{
namespace tlspskmanager
{
/// @brief PSK Manager interfaces
class PskManager
{
public:
    using Sptr = std::shared_ptr<PskManager>;

    /// @brief Function to add a PSK key with corresponding identity and identityhint (TLS1.2)
    /// @param psk_iSpec
    /// @param identity
    /// @param identityHint Identity hint (Only in TLS 1.2)
    /// @return Unique ID for the set Psk
    virtual ara::core::Result<PskId> AddPsk(ara::core::String psk_iSpec,
                                            ara::core::String identity,
                                            ara::core::String identityHint) = 0;

    /// @brief Function to add the PSK with identity hint
    /// @param psk_iSpec
    /// @param identity
    /// @return Unique Id for the configured PSK
    virtual ara::core::Result<PskId> AddPsk(ara::core::String psk_iSpec,
                                            ara::core::String identity) = 0;

    /// @brief Function sets or update the Idnetity of the configured PSK
    /// @param id
    /// @param identity New identity to be set for the PSK
    /// @return
    virtual ara::core::Result<void> SetPskIdentity(PskId id, ara::core::String identity) = 0;

    /// @brief Function to set and update the identity hint. Identity hint is applicable only for
    /// TLS1.2
    /// @param id
    /// @param identityHint new Identity hint
    /// @return
    virtual ara::core::Result<void> SetPskIdentityHint(PskId id,
                                                       ara::core::String identityHint) = 0;

    /// @brief Function to remove the configured psk
    /// @param id
    /// @return
    virtual ara::core::Result<void> RemovePsk(PskId id) = 0;

    /// @brief Gets the psk ispec of the configured psk
    /// @param id
    /// @return
    virtual ara::core::Result<ara::core::String> GetPskIspec(PskId id) = 0;

    /// @brief Gets the pks identity of the configured psk
    /// @param id
    /// @return
    virtual ara::core::Result<ara::core::String> GetPskIdentity(PskId id) = 0;

    /// @brief Gets the psk identity hint of the configured psk if available
    /// @param id
    /// @return
    virtual ara::core::Result<ara::core::String> GetPskIdentityHint(PskId id) = 0;

    virtual ~PskManager() = default;
};

} // namespace tlspskmanager
} // namespace tls
} // namespace sec
} // namespace vrte
} // namespace bosch

#endif
