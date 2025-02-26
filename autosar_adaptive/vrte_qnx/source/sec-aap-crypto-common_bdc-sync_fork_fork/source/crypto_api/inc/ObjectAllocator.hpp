/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_API_INC_OBJECT_ALLOCATOR_HPP
#define CRYPTO_API_INC_OBJECT_ALLOCATOR_HPP

#include <memory>

namespace ara
{
namespace crypto
{
struct ObjectAllocatorImpl;

/// ObjectAllocator centralizes all SlotAllocator for all possible objects which can be allocated by
/// Crypto API
class ObjectAllocator final
{
public:
    /// ctor
    ObjectAllocator();

    /// Initialize the allocator using the given memory chunk
    bool Init(void* mem, size_t size);

    /// Get the maximum size needed by the allocator
    size_t GetNeededSize();

    /// Allocate a ara::crypto::cryp::CryptoContext
    void* AllocCryptoContext(size_t count) noexcept;
    /// Free a ara::crypto::cryp::CryptoContext
    void FreeCryptoContext(void* ptr) noexcept;

    /// Allocate a ara::crypto::cryp::CryptoProvider
    void* AllocCryptoProvider(size_t count) noexcept;
    /// Free a ara::crypto::cryp::CryptoProvider
    void FreeCryptoProvider(void* ptr) noexcept;

    /// Allocate a ara::crypto::cryp::CryptoCryptoPrimitiveId
    void* AllocCryptoPrimitiveId(size_t count) noexcept;
    /// Free a ara::crypto::cryp::CryptoCryptoPrimitiveId
    void FreeCryptoPrimitiveId(void* ptr) noexcept;

    /// Allocate a ara::crypto::cryp::CryptoObject
    void* AllocCryptoObject(size_t count) noexcept;
    /// Free a ara::crypto::cryp::CryptoObject
    void FreeCryptoObject(void* ptr) noexcept;

    /// Allocate a ara::crypto::cryp::CryptoService
    void* AllocCryptoService(size_t count) noexcept;
    /// Free a ara::crypto::cryp::CryptoService
    void FreeCryptoService(void* ptr) noexcept;

    /// Allocate a IPC Connection
    void* AllocConnectionClient(size_t count) noexcept;
    /// Free a IPC Connection
    void FreeConnectionClient(void* ptr) noexcept;

    /// Allocate a ara::crypto::IOInterface
    void* AllocIOInterface(size_t count) noexcept;
    /// Free a ara::crypto::IOInterface
    void FreeIOInterface(void* ptr) noexcept;

    /// Allocate a ara::crypto::VolatileTrustedContainer
    void* AllocVolatileTrustedContainer(size_t count) noexcept;
    /// Free a ara::crypto::VolatileTrustedContainer
    void FreeVolatileTrustedContainer(void* ptr) noexcept;

    /// Allocate a ara::crypto::keys::KeyStorageProvider
    void* AllocKeyStorageProvider(size_t count) noexcept;
    /// Free a ara::crypto::keys::KeyStorageProvider
    void FreeKeyStorageProvider(void* ptr) noexcept;

    /// Allocate a x509 object
    void* AllocCryptoX509Impl(size_t count) noexcept;
    /// Free a x509 object
    void FreeCryptoX509Impl(void* ptr) noexcept;

    /// Allocate a ara::crypto::keys::KeySlot
    void* AllocKeySlot(size_t count) noexcept;
    /// Free a ara::crypto::keys::KeySlot
    void FreeKeySlot(void* ptr) noexcept;

private:
    /// pointer to implemenation class
    std::unique_ptr<ObjectAllocatorImpl> mImpl;
};

/// Get ObjectAllocator instance
ObjectAllocator& GetObjectAllocator() noexcept;

} // namespace crypto
} // namespace ara

#endif
