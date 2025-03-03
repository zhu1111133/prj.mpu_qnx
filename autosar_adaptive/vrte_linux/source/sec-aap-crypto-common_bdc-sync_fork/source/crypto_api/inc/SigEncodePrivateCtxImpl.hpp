/*
 * SigEncodePrivateCtxImpl.hpp
 *
 *  Created on: Nov 11, 2019
 *      Author: silvi
 */

#ifndef LIBS_SRC_CRYPTO_API_INCLUDE_SIGENCODEPRIVATECTXIMPL_HPP_
#define LIBS_SRC_CRYPTO_API_INCLUDE_SIGENCODEPRIVATECTXIMPL_HPP_

#include "CryptoPrimitiveIdImpl.hpp"
#include "ExtensionServiceImpl.hpp"
#include "SigEncodePrivateCtxHandler.hpp"
#include "sig_encode_private_ctx.h"
#include "ErrorHandlerSigEncodePrivateCtx.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
class SigEncodePrivateCtxImpl : public SigEncodePrivateCtx
{
public:
    /// @brief Constructor.
    SigEncodePrivateCtxImpl(AlgId iAlgId,
                            CryptoProvider* cryptoProvider,
                            ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;
    bool IsInitialized() const noexcept override;

    ExtensionService::Uptr GetExtensionService() const noexcept override;
    core::Result<void> SetKey(const PrivateKey& key) noexcept override;
    core::Result<void> Reset() noexcept override;
    std::size_t GetMaxInputSize(bool suppressPadding = false) const noexcept override;
    std::size_t GetMaxOutputSize(bool suppressPadding = false) const noexcept override;

    core::Result<core::Vector<core::Byte>>
    SignAndEncode(ReadOnlyMemRegion in) const noexcept override;

    CryptoProvider& MyProvider() const noexcept override;

private:
    AlgId m_AlgId{};

    std::unique_ptr<ExtensionServiceImpl> m_ExtensionService{};
    std::unique_ptr<CryptoPrimitiveIdImpl> m_PrimitiveId{};
    std::unique_ptr<SigEncodePrivateCtxHandler> m_handler{};
    std::unique_ptr<ErrorHandlerSigEncodePrivateCtx> m_ErrorHandler{};
    CryptoProvider* m_Provider{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* LIBS_SRC_CRYPTO_API_INCLUDE_SIGENCODEPRIVATECTXIMPL_HPP_ */
