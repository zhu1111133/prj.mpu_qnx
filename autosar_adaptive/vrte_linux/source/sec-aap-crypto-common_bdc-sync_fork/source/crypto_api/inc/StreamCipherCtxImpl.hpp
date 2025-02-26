/*
 * StreamChiperCtxImpl.hpp
 *
 *  Created on: Apr 23, 2019
 *      Author: silvi
 */

#ifndef CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_STREAMCIPHERCTXIMPL_HPP_
#define CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_STREAMCIPHERCTXIMPL_HPP_

#include "BlockServiceImpl.hpp"
#include "CryptoPrimitiveIdImpl.hpp"
#include "ErrorHandlerStreamCipherCtx.hpp"
#include "IpcCommonTypes.hpp"
#include "StreamCipherCtxHandler.hpp"
#include "cryobj/crypto_primitive_id.h"
#include "stream_cipher_ctx.h"

namespace ara
{
namespace crypto
{
namespace cryp
{
class StreamCipherCtxImpl : public StreamCipherCtx
{
public:
    /// @brief Constructor
    StreamCipherCtxImpl(AlgId iAlgId,
                        CryptoProvider* cryptoProvider,
                        ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    bool IsInitialized() const noexcept override;

    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    BlockService::Uptr GetBlockService() const noexcept override;
    bool IsBytewiseMode() const noexcept override;
    bool IsSeekableMode() const noexcept override;
    core::Result<void> Seek(std::int64_t offset, bool fromBegin = true) noexcept override;

    core::Result<core::Vector<core::Byte>> ProcessBlocks(ReadOnlyMemRegion in) noexcept override;
    core::Result<void> ProcessBlocks(ReadWriteMemRegion inOut) noexcept override;
    core::Result<core::Vector<core::Byte>> ProcessBytes(ReadOnlyMemRegion in) noexcept override;
    core::Result<core::Vector<core::Byte>> FinishBytes(ReadOnlyMemRegion in) noexcept override;

    /// @copydoc ara::crypto::cryp::StreamCipherCtx::CountBytesInCache()
    /// @note This is a stub implementation
    std::size_t CountBytesInCache() const noexcept override;

    core::Result<void>
    SetKey(const SymmetricKey& key,
           CryptoTransform transform = CryptoTransform::kEncrypt) noexcept override;
    core::Result<CryptoTransform> GetTransformation() const noexcept override;
    core::Result<void> Start(ReadOnlyMemRegion iv = ReadOnlyMemRegion()) noexcept override;
    core::Result<void> Start(const SecretSeed& iv) noexcept override;
    core::Result<void> Reset() noexcept override;

    CryptoProvider& MyProvider() const noexcept override;

private:
    core::Result<core::Vector<core::Byte>> process(ReadOnlyMemRegion in) const;

    core::Result<core::Vector<core::Byte>> finishWithoutPadding(ReadOnlyMemRegion in);

    core::Result<core::Vector<core::Byte>> finishWithPadding(ReadOnlyMemRegion in);

    CryptoTransform m_DirectTransform;
    AlgId m_AlgId;

    BlockServiceImpl m_BlockService;
    CryptoPrimitiveIdImpl m_PrimitiveId;
    std::unique_ptr<StreamCipherCtxHandler> m_handler;
    std::unique_ptr<ErrorHandlerStreamCipher> m_ErrorHandler{};
    CryptoProvider* mProvider;

    std::vector<uint8_t> mBytesCache{};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_STREAMCHIPERCTXIMPL_HPP_ */
