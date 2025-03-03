#include "ObjectAllocator.hpp"

#include "CryptoGlobalMemoryPool.hpp"
#include "ObjectLimits.hpp"
#include "SlotAllocator.hpp"

#include "ConnectionClient.hpp"

#include "AuthCipherCtxImpl.hpp"
#include "CryptoPrimitiveIdImpl.hpp"
#include "CryptoProviderImpl.hpp"
#include "DecryptorPrivateCtxImpl.hpp"
#include "EncryptorPublicCtxImpl.hpp"
#include "HashFunctionCtxImpl.hpp"
#include "IOInterfaceImpl.hpp"
#include "KeyAgreementPrivateCtxImpl.hpp"
#include "KeyDecapsulatorPrivateCtxImpl.hpp"
#include "KeyDerivationFunctionCtxImpl.hpp"
#include "KeyEncapsulatorPublicCtxImpl.hpp"
#include "MessageAuthnCodeCtxImpl.hpp"
#include "MsgRecoveryPublicCtxImpl.hpp"
#include "PrivateKeyImpl.hpp"
#include "PublicKeyImpl.hpp"
#include "RandomGeneratorCtxImpl.hpp"
#include "SigEncodePrivateCtxImpl.hpp"
#include "SignatureImpl.hpp"
#include "SignerPrivateCtxImpl.hpp"
#include "StreamCipherCtxImpl.hpp"
#include "SymmetricBlockCipherCtxImpl.hpp"
#include "SymmetricKeyImpl.hpp"
#include "SymmetricKeyWrapperCtxImpl.hpp"
#include "VerifierPublicCtxImpl.hpp"
#include "VolatileTrustedContainerImpl.hpp"

#include "keys/KeyStorageProviderImpl.hpp"

#include "x509/CertificateImpl.hpp"
#include "x509/X509ProviderImpl.hpp"
#include "x509/X509PublicKeyInfoImpl.hpp"

#include <cstdio>

namespace ara
{
namespace crypto
{
namespace
{

// coverity[autosar_cpp14_a0_1_3_violation:FALSE] Used by ObjectAllocatorImpl, see #53987
constexpr size_t CryptoContextMaxSize() noexcept
{
    return std::max({
        sizeof(cryp::AuthCipherCtxImpl),
        sizeof(cryp::DecryptorPrivateCtxImpl),
        sizeof(cryp::EncryptorPublicCtxImpl),
        sizeof(cryp::HashFunctionCtxImpl),
        sizeof(cryp::KeyAgreementPrivateCtxImpl),
        sizeof(cryp::KeyDecapsulatorPrivateCtxImpl),
        sizeof(cryp::KeyDerivationFunctionCtxImpl),
        sizeof(cryp::KeyEncapsulatorPublicCtxImpl),
        sizeof(cryp::MessageAuthnCodeCtxImpl),
        sizeof(cryp::MsgRecoveryPublicCtxImpl),
        sizeof(cryp::RandomGeneratorCtxImpl),
        sizeof(cryp::SigEncodePrivateCtxImpl),
        sizeof(cryp::SignerPrivateCtxImpl),
        sizeof(cryp::StreamCipherCtxImpl),
        sizeof(cryp::SymmetricBlockCipherCtxImpl),
        sizeof(cryp::SymmetricKeyWrapperCtxImpl),
        sizeof(cryp::VerifierPublicCtxImpl),
    });
}

// coverity[autosar_cpp14_a0_1_3_violation:FALSE] Used by ObjectAllocatorImpl, see #53987
constexpr size_t CryptoObjectMaxSize() noexcept
{
    return std::max({sizeof(cryp::SymmetricKeyImpl),
                     sizeof(cryp::PrivateKeyImpl),
                     sizeof(cryp::PublicKeyImpl),
                     sizeof(cryp::SecretSeedImpl),
                     sizeof(cryp::SignatureImpl)});
}

// coverity[autosar_cpp14_a0_1_3_violation:FALSE] Used by ObjectAllocatorImpl, see #53987
constexpr size_t CryptoExtensionServiceMaxSize() noexcept
{
    return std::max({sizeof(cryp::ExtensionServiceImpl),
                     sizeof(cryp::BlockServiceImpl),
                     sizeof(cryp::SignatureServiceImpl),
                     sizeof(cryp::CryptoServiceImpl)});
}

// coverity[autosar_cpp14_a0_1_3_violation:FALSE] Used by ObjectAllocatorImpl, see #53987
constexpr size_t CryptoX509ImplMaxSize() noexcept
{
    return std::max({sizeof(x509::CertificateImpl),
                     sizeof(x509::X509ProviderImpl),
                     sizeof(x509::X509PublicKeyInfoImpl)});
}

} // namespace

struct ObjectAllocatorImpl final
{
    SlotAllocator<CryptoContextMaxSize(), kCryptoContextsCount> cryptoContext{};
    SlotAllocator<sizeof(cryp::CryptoPrimitiveIdImpl), kCryptoContextsCount> cryptoPrimitiveId{};
    SlotAllocator<sizeof(cryp::CryptoProviderImpl), kCryptoProvidersCount> cryptoProvider{};
    SlotAllocator<CryptoExtensionServiceMaxSize(), kCryptoContextsCount> cryptoExtensionService{};
    SlotAllocator<CryptoObjectMaxSize(), kCryptoObjectsCount> cryptoObject{};
    SlotAllocator<sizeof(ipc::udsshm::ConnectionClient), kIpcConnectionsCount> ipcConnection{};
    SlotAllocator<sizeof(IOInterfaceImpl), kIOInterfaceCount> ioInterface{};
    SlotAllocator<sizeof(VolatileTrustedContainerImpl), kVolatileTrustedContainerCount>
        volatileTrustedContainer{};
    SlotAllocator<sizeof(keys::KeyStorageProviderImpl), kKeyStorageProvidersCount>
        keyStorageProvider{};
    SlotAllocator<CryptoX509ImplMaxSize(), kCryptoX509ImplCount> x509{};
    SlotAllocator<sizeof(keys::KeySlotImpl), kKeySlotsCount> keySlot{};
};

ObjectAllocator::ObjectAllocator(): mImpl{std::make_unique<ObjectAllocatorImpl>()}
{
}

// clang-format off
// RULECHECKER_comment(3, 1, check_max_instructions, "Cannot reduce the number of instructions", true)
// RULECHECKER_comment(2, 1, check_max_maintainable_code_lines, "Cannot reduce the number of lines any further", true)
// clang-format on
bool ObjectAllocator::Init(void* mem, size_t size)
{
    // Note: printf is used instead of ara::log because this is supposed to be called
    // during ara_core_fc_init where ara::log might not be available.

    printf("libcrypto_api: ObjectAllocator: CryptoContext: %zu, %zu\n",
           mImpl->cryptoContext.GetSlotSize(),
           mImpl->cryptoContext.GetSlotCount());
    printf("libcrypto_api: ObjectAllocator: CryptoProvider: %zu, %zu\n",
           mImpl->cryptoProvider.GetSlotSize(),
           mImpl->cryptoProvider.GetSlotCount());
    printf("libcrypto_api: ObjectAllocator: CryptoPrimitiveId: %zu, %zu\n",
           mImpl->cryptoPrimitiveId.GetSlotSize(),
           mImpl->cryptoPrimitiveId.GetSlotCount());
    printf("libcrypto_api: ObjectAllocator: CryptoExtensionService: %zu, %zu\n",
           mImpl->cryptoExtensionService.GetSlotSize(),
           mImpl->cryptoExtensionService.GetSlotCount());
    printf("libcrypto_api: ObjectAllocator: CryptoObject: %zu, %zu\n",
           mImpl->cryptoObject.GetSlotSize(),
           mImpl->cryptoObject.GetSlotCount());
    printf("libcrypto_api: ObjectAllocator: ConnectionClient: %zu, %zu\n",
           mImpl->ipcConnection.GetSlotSize(),
           mImpl->ipcConnection.GetSlotCount());
    printf("libcrypto_api: ObjectAllocator: IOInterface: %zu, %zu\n",
           mImpl->ioInterface.GetSlotSize(),
           mImpl->ioInterface.GetSlotCount());
    printf("libcrypto_api: ObjectAllocator: VolatileTrustedContainer: %zu, %zu\n",
           mImpl->volatileTrustedContainer.GetSlotSize(),
           mImpl->volatileTrustedContainer.GetSlotCount());
    printf("libcrypto_api: ObjectAllocator: KeyStorageProvider: %zu, %zu\n",
           mImpl->keyStorageProvider.GetSlotSize(),
           mImpl->keyStorageProvider.GetSlotCount());
    printf("libcrypto_api: ObjectAllocator: X509: %zu, %zu\n",
           mImpl->x509.GetSlotSize(),
           mImpl->x509.GetSlotCount());
    printf("libcrypto_api: ObjectAllocator: KeySlot: %zu, %zu\n",
           mImpl->keySlot.GetSlotSize(),
           mImpl->keySlot.GetSlotCount());

    printf("libcrypto_api: ObjectAllocator: total: %zu\n", GetNeededSize());

    if (mem == nullptr)
    {
        printf("libcrypto_api: ObjectAllocator::Init() error: received null ptr\n");
        return false;
    }
    if (size < GetNeededSize())
    {
        printf("libcrypto_api: ObjectAllocator::Init() error: size to small: want=%zu, have=%zu\n",
               GetNeededSize(),
               size);
        return false;
    }

    bool initOk{true};

    size_t offset{0U};
    std::uint8_t* pMem{static_cast<uint8_t*>(mem)};

    // init CryptoProvider pool
    {
        const auto slotMemSize = mImpl->cryptoProvider.GetSize();

        auto* slotMem = &pMem[offset];
        offset += slotMemSize;

        bool ok = mImpl->cryptoProvider.Init(slotMem, slotMemSize);
        printf("libcrypto_api: ObjectAllocator::Init(): init CryptoProvider pool: %d\n",
               static_cast<int>(ok));

        initOk &= ok;
    }

    // init CryptoContext pool
    {
        const auto slotMemSize = mImpl->cryptoContext.GetSize();

        auto* slotMem = &pMem[offset];
        offset += slotMemSize;

        bool ok = mImpl->cryptoContext.Init(slotMem, slotMemSize);
        printf("libcrypto_api: ObjectAllocator::Init(): init CryptoContext pool: %d\n",
               static_cast<int>(ok));

        initOk &= ok;
    }

    // init CryptoPrimitiveId pool
    {
        const auto slotMemSize = mImpl->cryptoPrimitiveId.GetSize();

        auto* slotMem = &pMem[offset];
        offset += slotMemSize;

        bool ok = mImpl->cryptoPrimitiveId.Init(slotMem, slotMemSize);
        printf("libcrypto_api: ObjectAllocator::Init(): init CryptoPrimitiveId pool: %d\n",
               static_cast<int>(ok));

        initOk &= ok;
    }

    // init CryptoExtensionService pool
    {
        const auto slotMemSize = mImpl->cryptoExtensionService.GetSize();

        auto* slotMem = &pMem[offset];
        offset += slotMemSize;

        bool ok = mImpl->cryptoExtensionService.Init(slotMem, slotMemSize);
        printf("libcrypto_api: ObjectAllocator::Init(): init ExtensionService pool: %d\n",
               static_cast<int>(ok));

        initOk &= ok;
    }

    // init CryptoObject pool
    {
        const auto slotMemSize = mImpl->cryptoObject.GetSize();

        auto* slotMem = &pMem[offset];
        offset += slotMemSize;

        bool ok = mImpl->cryptoObject.Init(slotMem, slotMemSize);
        printf("libcrypto_api: ObjectAllocator::Init(): init CryptoObject pool: %d\n",
               static_cast<int>(ok));

        initOk &= ok;
    }

    // init KeyStorageProvider pool
    {
        const auto slotMemSize = mImpl->keyStorageProvider.GetSize();

        auto* slotMem = &pMem[offset];
        offset += slotMemSize;

        bool ok = mImpl->keyStorageProvider.Init(slotMem, slotMemSize);
        printf("libcrypto_api: ObjectAllocator::Init(): init KeyStorageProvider pool: %d\n",
               static_cast<int>(ok));

        initOk &= ok;
    }

    // init CryptoX509Impl pool
    {
        const auto slotMemSize = mImpl->x509.GetSize();

        auto* slotMem = &pMem[offset];
        offset += slotMemSize;

        bool ok = mImpl->x509.Init(slotMem, slotMemSize);
        printf("libcrypto_api: ObjectAllocator::Init(): init CryptoX509Impl pool: %d\n",
               static_cast<int>(ok));

        initOk &= ok;
    }

    // init KeySlot pool
    {
        const auto slotMemSize = mImpl->keySlot.GetSize();

        auto* slotMem = &pMem[offset];
        offset += slotMemSize;

        bool ok = mImpl->keySlot.Init(slotMem, slotMemSize);
        printf("libcrypto_api: ObjectAllocator::Init(): init KeySlot pool: %d\n",
               static_cast<int>(ok));

        initOk &= ok;
    }

    // init ConnectionClient pool
    {
        const auto slotMemSize = mImpl->ipcConnection.GetSize();

        auto* slotMem = &pMem[offset];
        offset += slotMemSize;

        bool ok = mImpl->ipcConnection.Init(slotMem, slotMemSize);
        printf("libcrypto_api: ObjectAllocator::Init(): init ConnectionClient pool: %d\n",
               static_cast<int>(ok));

        initOk &= ok;
    }

    // init IOInterface pool
    {
        const auto slotMemSize = mImpl->ioInterface.GetSize();

        auto* slotMem = &pMem[offset];
        offset += slotMemSize;

        bool ok = mImpl->ioInterface.Init(slotMem, slotMemSize);
        printf("libcrypto_api: ObjectAllocator::Init(): init IOInterface pool: %d\n",
               static_cast<int>(ok));

        initOk &= ok;
    }

    // init VolatileTrustedContainer pool
    {
        const auto slotMemSize = mImpl->volatileTrustedContainer.GetSize();

        auto* slotMem = &pMem[offset];
        offset += slotMemSize;

        bool ok = mImpl->volatileTrustedContainer.Init(slotMem, slotMemSize);
        printf("libcrypto_api: ObjectAllocator::Init(): init VolatileTrustedContainer pool: %d\n",
               static_cast<int>(ok));

        initOk &= ok;
    }

    // make coverity happy
    static_cast<void>(offset);

    return initOk;
}

size_t ObjectAllocator::GetNeededSize()
{
    return mImpl->cryptoProvider.GetSize() + mImpl->cryptoContext.GetSize() +
           mImpl->cryptoPrimitiveId.GetSize() + mImpl->cryptoObject.GetSize() +
           mImpl->cryptoExtensionService.GetSize() + mImpl->keyStorageProvider.GetSize() +
           mImpl->x509.GetSize() + mImpl->keySlot.GetSize() + mImpl->ioInterface.GetSize() +
           mImpl->ipcConnection.GetSize() + mImpl->volatileTrustedContainer.GetSize();
}

void* ObjectAllocator::AllocCryptoContext(size_t count) noexcept
{
    void* ptr{mImpl->cryptoContext.Alloc(count)};
    return ptr;
}

void* ObjectAllocator::AllocCryptoProvider(size_t count) noexcept
{
    void* ptr{mImpl->cryptoProvider.Alloc(count)};
    return ptr;
}

void* ObjectAllocator::AllocCryptoPrimitiveId(size_t count) noexcept
{
    void* ptr{mImpl->cryptoPrimitiveId.Alloc(count)};
    return ptr;
}

void* ObjectAllocator::AllocCryptoService(size_t count) noexcept
{
    void* ptr{mImpl->cryptoExtensionService.Alloc(count)};
    return ptr;
}

void* ObjectAllocator::AllocCryptoObject(size_t count) noexcept
{
    void* ptr{mImpl->cryptoObject.Alloc(count)};
    return ptr;
}

void* ObjectAllocator::AllocConnectionClient(size_t count) noexcept
{
    void* ptr{mImpl->ipcConnection.Alloc(count)};
    return ptr;
}

void* ObjectAllocator::AllocIOInterface(size_t count) noexcept
{
    void* ptr{mImpl->ioInterface.Alloc(count)};
    return ptr;
}

void* ObjectAllocator::AllocVolatileTrustedContainer(size_t count) noexcept
{
    void* ptr{mImpl->volatileTrustedContainer.Alloc(count)};
    return ptr;
}

void* ObjectAllocator::AllocKeyStorageProvider(size_t count) noexcept
{
    void* ptr{mImpl->keyStorageProvider.Alloc(count)};
    return ptr;
}

void* ObjectAllocator::AllocCryptoX509Impl(size_t count) noexcept
{
    void* ptr{mImpl->x509.Alloc(count)};
    return ptr;
}

void* ObjectAllocator::AllocKeySlot(size_t count) noexcept
{
    void* ptr{mImpl->keySlot.Alloc(count)};
    return ptr;
}

void ObjectAllocator::FreeCryptoObject(void* ptr) noexcept
{
    mImpl->cryptoObject.Free(ptr);
}

void ObjectAllocator::FreeCryptoService(void* ptr) noexcept
{
    mImpl->cryptoExtensionService.Free(ptr);
}

void ObjectAllocator::FreeCryptoContext(void* ptr) noexcept
{
    mImpl->cryptoContext.Free(ptr);
}

void ObjectAllocator::FreeCryptoProvider(void* ptr) noexcept
{
    mImpl->cryptoProvider.Free(ptr);
}

void ObjectAllocator::FreeCryptoPrimitiveId(void* ptr) noexcept
{
    mImpl->cryptoPrimitiveId.Free(ptr);
}

void ObjectAllocator::FreeConnectionClient(void* ptr) noexcept
{
    mImpl->ipcConnection.Free(ptr);
}

void ObjectAllocator::FreeIOInterface(void* ptr) noexcept
{
    mImpl->ioInterface.Free(ptr);
}

void ObjectAllocator::FreeVolatileTrustedContainer(void* ptr) noexcept
{
    mImpl->volatileTrustedContainer.Free(ptr);
}

void ObjectAllocator::FreeKeyStorageProvider(void* ptr) noexcept
{
    mImpl->keyStorageProvider.Free(ptr);
}

void ObjectAllocator::FreeCryptoX509Impl(void* ptr) noexcept
{
    mImpl->x509.Free(ptr);
}

void ObjectAllocator::FreeKeySlot(void* ptr) noexcept
{
    mImpl->keySlot.Free(ptr);
}

ObjectAllocator& GetObjectAllocator() noexcept
{
    // clang-format off
    // RULECHECKER_comment(2, 1, check_static_object_dynamic_initialization, "singleton implemented with construct on first use idiom, init/deinit order problems not possible", true)
    // clang-format on
    static ObjectAllocator o{};
    return o;
}

} // namespace crypto
} // namespace ara
