/*
 * SymmetricBlockCipherCtxImpl.hpp
 *
 *  Created on: Apr 3, 2019
 *      Author: silvi
 */

#ifndef ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_SYMMETRICBLOCKCIPHERCTXIMPL_HPP_
#define ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_SYMMETRICBLOCKCIPHERCTXIMPL_HPP_

#include "mem_region.h"
#include "symmetric_block_cipher_ctx.h"

#include "CryptoPrimitiveIdImpl.hpp"
#include "CryptoServiceImpl.hpp"
#include "ErrorHandlerBlockCipherCtx.hpp"
#include "SymmetricBlockCipherCtxHandler.hpp"

namespace ara
{
namespace crypto
{
namespace cryp
{
class SymmetricBlockCipherCtxImpl : public SymmetricBlockCipherCtx
{
public:
    /// @brief Constructor
    SymmetricBlockCipherCtxImpl(AlgId iAlgId,
                                CryptoProvider* cryptoProvider,
                                ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    bool IsInitialized() const noexcept override;

    CryptoService::Uptr GetCryptoService() const noexcept override;
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;
    CryptoProvider& MyProvider() const noexcept override;

    //------------

    core::Result<void>
    SetKey(const SymmetricKey& key,
           CryptoTransform transform = CryptoTransform::kEncrypt) noexcept override;

    core::Result<CryptoTransform> GetTransformation() const noexcept override;

    /// @copydoc ara::crypto::cryp::SymmetricBlockCipherCtx::Reset()
    /// @note This is a stub implementation
    core::Result<void> Reset() noexcept override;

    core::Result<core::Vector<core::Byte>>
    ProcessBlocks(ReadOnlyMemRegion in) const noexcept override;

    core::Result<core::Vector<core::Byte>>
    ProcessBlock(ReadOnlyMemRegion in, bool suppressPadding = false) const noexcept override;

private:
    CryptoTransform m_DirectTransform{};
    AlgId m_AlgId{};

    std::unique_ptr<CryptoServiceImpl> m_CryptoService{};
    std::unique_ptr<CryptoPrimitiveIdImpl> m_PrimitiveId{};
    std::unique_ptr<SymmetricBlockCipherCtxHandler> m_handler{};
    std::unique_ptr<ErrorHandlerBlockCipherCtx> m_ErrorHandler{};
    CryptoProvider* mProvider{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_SYMMETRICBLOCKCIPHERCTXIMPL_HPP_ \
        */
