/// @copyright 2019 DENSO CORPORATION. All rights reserved.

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
/// See parent SymmetricBlockCipherCtx
class SymmetricBlockCipherCtxImpl : public SymmetricBlockCipherCtx
{
public:
    /// Constructor
    SymmetricBlockCipherCtxImpl(AlgId iAlgId,
                                CryptoProvider* cryptoProvider,
                                ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    /// See parent CryptoContext::IsInitialized
    bool IsInitialized() const noexcept override;

    /// See parent SymmetricBlockCipherCtx::GetCryptoService
    CryptoService::Uptr GetCryptoService() const noexcept override;
    /// See parent CryptoContext::GetCryptoPrimitiveId
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;
    /// See parent CryptoContext::MyProvider
    CryptoProvider& MyProvider() const noexcept override;

    //------------

    /// See parent SymmetricBlockCipherCtx::SetKey(const SymmetricKey& key,CryptoTransform transform
    /// = CryptoTransform::kEncrypt)
    core::Result<void>
    SetKey(const SymmetricKey& key,
           CryptoTransform transform = CryptoTransform::kEncrypt) noexcept override;

    /// See parent SymmetricBlockCipherCtx::GetTransformation
    core::Result<CryptoTransform> GetTransformation() const noexcept override;

    /// @copydoc ara::crypto::cryp::SymmetricBlockCipherCtx::Reset()
    /// @note This is a stub implementation
    core::Result<void> Reset() noexcept override;

    /// See parent SymmetricBlockCipherCtx::ProcessBlocks(ReadOnlyMemRegion in)
    core::Result<core::Vector<core::Byte>>
    ProcessBlocks(ReadOnlyMemRegion in) const noexcept override;

    /// See parent SymmetricBlockCipherCtx::ProcessBlock(ReadOnlyMemRegion in, bool suppressPadding
    /// = false)
    core::Result<core::Vector<core::Byte>>
    ProcessBlock(ReadOnlyMemRegion in, bool suppressPadding = false) const noexcept override;

    /// Custom new
    static void* operator new(std::size_t count) noexcept;
    /// Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    /// the "direction" indicator: deploy the key for direct transformation
    CryptoTransform m_DirectTransform{};
    /// identifier of the target crypto algorithm
    AlgId m_AlgId{};

    /// CryptoServiceImpl
    CryptoServiceImpl m_CryptoService{kAlgIdUndefined};

    /// CryptoPrimitiveIdImpl
    CryptoPrimitiveIdImpl m_PrimitiveId{};

    /// SymmetricBlockCipherCtxHandler
    SymmetricBlockCipherCtxHandler m_handler{};

    /// ErrorHandlerBlockCipherCtx
    ErrorHandlerBlockCipherCtx m_ErrorHandler{kAlgIdUndefined, m_CryptoService};

    /// pointer to CryptoProvider
    CryptoProvider* mProvider{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* ADAPTIVE_CRYPTO_LIBS_SRC_ADAPTIVE_API_INCLUDE_SYMMETRICBLOCKCIPHERCTXIMPL_HPP_ \
        */
