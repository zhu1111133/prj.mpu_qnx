#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_SYMMETRICKEYWRAPPERCTXHANDLER_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_SYMMETRICKEYWRAPPERCTXHANDLER_HPP_

#include "CryptoHandlerCommon.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
class SymmetricKeyWrapperCtxHandler : public CryptoHandlerCommon
{
public:
    /// @brief Constructor
    SymmetricKeyWrapperCtxHandler(ipc::Connection::Uptr&& conn) noexcept;

    /// @brief Send request to the back-end to wrap the key material
    /// @param[in] iReqID
    /// @param[in] keyId
    /// @returns Wrapped key/seed material
    ara::core::Result<core::Vector<core::Byte>> wrap(const ipc::ReqID iReqID,
                                                     const std::uint32_t keyId) const;

    /// @brief Send request to the back-end to unwrap the key/seed material
    /// @param[in] iReqID iReqID Req id to the back-end
    /// @param[in] iData iData Key/seed material to be unwrapped
    /// @param[in] iCryptoAlgId iCryptoAlgId Algorithm id used
    /// @param[in] iAllowedUsageFlags iAllowedUsageFlags Allowed usage
    /// @param[out] outId Out id. Used for key/seed id
    /// @param[out] oKeyActualSz_1 Unwrapped material size
    /// @param[out] outVersion Version
    ara::core::Result<void> unwrap(const ipc::ReqID iReqID,
                                   ReadOnlyMemRegion iData,
                                   const std::uint64_t iCryptoAlgId,
                                   const std::uint32_t iAllowedUsageFlags,
                                   std::uint32_t& outId,
                                   crypto::Guid& outGenerator,
                                   std::size_t& oKeyActualSz1,
                                   std::uint64_t& outVersion) const;

    /// @brief Send request to the back-end to unwrap the key/seed material
    /// @param[in] iReqID Req id to the back-end
    /// @param[in] iData Key/seed material to be unwrapped
    /// @param[in] iCryptoAlgId Algorithm id used
    /// @param[in] iAllowedUsageFlags Allowed usage
    /// @param[out] outId_1 Out id. Used for key/seed id
    /// @param[out] outId_2 Out id. Used for key/seed id
    /// @param[out] outGenerator Out id. Used for generator id
    /// @param[out] oKeyActualSz_1 Unwrapped material size
    /// @param[out] oKeyActualSz_2 Unwrapped material size
    /// @param[out] outVersion Version
    ara::core::Result<void> unwrap(const ipc::ReqID iReqID,
                                   ReadOnlyMemRegion iData,
                                   const std::uint64_t iCryptoAlgId,
                                   const std::uint32_t iAllowedUsageFlags,
                                   std::uint32_t& outId1,
                                   std::uint32_t& outId2,
                                   crypto::Guid& outGenerator,
                                   std::size_t& oKeyActualSz1,
                                   std::size_t& oKeyActualSz2,
                                   std::uint64_t& outVersion) const;
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif
