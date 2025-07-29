/// @copyright 2019 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_STREAMCIPHERCTXIMPL_HPP_
#define CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_STREAMCIPHERCTXIMPL_HPP_

#include "BlockServiceImpl.hpp"
#include "CryptoGlobalMemoryPool.hpp"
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
/// See parent StreamCipherCtx
class StreamCipherCtxImpl : public StreamCipherCtx
{
public:
    /// Constructor
    StreamCipherCtxImpl(AlgId iAlgId,
                        CryptoProvider* cryptoProvider,
                        ipc::Connection::Uptr&& conn) noexcept;

    //----------Inherited member functions
    /// See parent CryptoContext::IsInitialized
    bool IsInitialized() const noexcept override;

    /// See parent CryptoContext::GetCryptoPrimitiveId
    CryptoPrimitiveId::Uptr GetCryptoPrimitiveId() const noexcept override;

    /// See parent StreamCipherCtx::GetBlockService
    BlockService::Uptr GetBlockService() const noexcept override;
    /// See parent StreamCipherCtx::IsBytewiseMode
    bool IsBytewiseMode() const noexcept override;
    /// See parent StreamCipherCtx::IsSeekableMode
    bool IsSeekableMode() const noexcept override;
    /// See parent StreamCipherCtx::Seek(std::int64_t offset, bool fromBegin = true)
    core::Result<void> Seek(std::int64_t offset, bool fromBegin = true) noexcept override;

    /// See parent StreamCipherCtx::ProcessBlocks(ReadOnlyMemRegion in)
    core::Result<core::Vector<core::Byte>> ProcessBlocks(ReadOnlyMemRegion in) noexcept override;
    /// See parent StreamCipherCtx::ProcessBlocks(ReadWriteMemRegion inOut)
    core::Result<void> ProcessBlocks(ReadWriteMemRegion inOut) noexcept override;
    /// See parent StreamCipherCtx::ProcessBytes(ReadOnlyMemRegion in)
    core::Result<core::Vector<core::Byte>> ProcessBytes(ReadOnlyMemRegion in) noexcept override;
    /// See parent StreamCipherCtx::FinishBytes(ReadOnlyMemRegion in)
    core::Result<core::Vector<core::Byte>> FinishBytes(ReadOnlyMemRegion in) noexcept override;

    /// @copydoc ara::crypto::cryp::StreamCipherCtx::CountBytesInCache()
    /// @note This is a stub implementation
    std::size_t CountBytesInCache() const noexcept override;

    /// See parent StreamCipherCtx::SetKey(const SymmetricKey& key,CryptoTransform transform =
    /// CryptoTransform::kEncrypt)
    core::Result<void>
    SetKey(const SymmetricKey& key,
           CryptoTransform transform = CryptoTransform::kEncrypt) noexcept override;

    /// See parent StreamCipherCtx::GetTransformation
    core::Result<CryptoTransform> GetTransformation() const noexcept override;

    /// See parent StreamCipherCtx::Start(ReadOnlyMemRegion iv = ReadOnlyMemRegion())
    core::Result<void> Start(ReadOnlyMemRegion iv = ReadOnlyMemRegion()) noexcept override;

    /// See parent StreamCipherCtx::Start(const SecretSeed& iv)
    core::Result<void> Start(const SecretSeed& iv) noexcept override;

    /// See parent StreamCipherCtx::Reset
    core::Result<void> Reset() noexcept override;

    /// See parent CryptoContext::MyProvider
    CryptoProvider& MyProvider() const noexcept override;

    /// See parent StreamCipherCtx::ProcessSingleShot
    core::Result<std::size_t>
    ProcessSingleShot(ReadOnlyMemRegion dataIn,
                      ReadWriteMemRegion dataOut,
                      core::Optional<ReadOnlyMemRegion> iv) noexcept override;

    /// Custom new
    static void* operator new(std::size_t count) noexcept;
    /// Custom delete
    static void operator delete(void* ptr) noexcept;

private:
    /// local method used by StreamCipherCtxImpl::FinishBytes
    core::Result<core::Vector<core::Byte>> finishWithoutPadding(ReadOnlyMemRegion in);

    /// local method used by StreamCipherCtxImpl::FinishBytes
    core::Result<core::Vector<core::Byte>> finishWithPadding(ReadOnlyMemRegion in);

    /// the "direction" indicator: deploy the key for direct transformation
    CryptoTransform m_DirectTransform{};

    /// identifier of the target crypto algorithm
    AlgId m_AlgId{};

    /// shared smart pointer to BlockServiceImpl
    BlockServiceImpl m_BlockService{kAlgIdUndefined};

    /// vendor specific binary Crypto Primitive ID
    CryptoPrimitiveIdImpl m_PrimitiveId{};

    /// StreamCipherCtxHandler
    StreamCipherCtxHandler m_handler{};

    /// ErrorHandlerStreamCipher
    ErrorHandlerStreamCipher m_ErrorHandler{kAlgIdUndefined, m_BlockService};

    /// pointer to CryptoProvider
    CryptoProvider* mProvider{};

    bool mIsUsageViolationError{false};

    /// vector used for adding bytes to cache
    PmrVector<std::uint8_t> mBytesCache{GlobalMemoryPool::get().get_memory_resource()};
};

} // namespace cryp
} // namespace crypto
} // namespace ara

#endif /* CRYPTO_API_LIBS_SRC_CRYPTO_API_INCLUDE_STREAMCHIPERCTXIMPL_HPP_ */
