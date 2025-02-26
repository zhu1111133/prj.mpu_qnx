/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#include "ObjectAllocator.hpp"
#include <cstdlib>

namespace ara
{
namespace crypto
{
struct ObjectAllocatorImpl final
{
};

ObjectAllocator::ObjectAllocator(): mImpl{std::make_unique<ObjectAllocatorImpl>()}
{
}

bool ObjectAllocator::Init(void* mem, size_t size)
{
    return true;
}

size_t ObjectAllocator::GetNeededSize()
{
    return 1024U * 1024U;
}

void* ObjectAllocator::AllocCryptoContext(size_t count) noexcept
{
    return malloc(count);
}

void* ObjectAllocator::AllocCryptoProvider(size_t count) noexcept
{
    return malloc(count);
}

void* ObjectAllocator::AllocCryptoPrimitiveId(size_t count) noexcept
{
    return malloc(count);
}

void* ObjectAllocator::AllocCryptoService(size_t count) noexcept
{
    return malloc(count);
}

void* ObjectAllocator::AllocCryptoObject(size_t count) noexcept
{
    return malloc(count);
}

void* ObjectAllocator::AllocConnectionClient(size_t count) noexcept
{
    return malloc(count);
}

void* ObjectAllocator::AllocIOInterface(size_t count) noexcept
{
    return malloc(count);
}

void* ObjectAllocator::AllocVolatileTrustedContainer(size_t count) noexcept
{
    return malloc(count);
}

void* ObjectAllocator::AllocCryptoX509Impl(size_t count) noexcept
{
    return malloc(count);
}

void* ObjectAllocator::AllocKeyStorageProvider(size_t count) noexcept
{
    return malloc(count);
}

void* ObjectAllocator::AllocKeySlot(size_t count) noexcept
{
    return malloc(count);
}

void ObjectAllocator::FreeCryptoContext(void* ptr) noexcept
{
    free(ptr);
}

void ObjectAllocator::FreeCryptoProvider(void* ptr) noexcept
{
    free(ptr);
}

void ObjectAllocator::FreeCryptoPrimitiveId(void* ptr) noexcept
{
    free(ptr);
}

void ObjectAllocator::FreeCryptoObject(void* ptr) noexcept
{
    free(ptr);
}

void ObjectAllocator::FreeCryptoService(void* ptr) noexcept
{
    free(ptr);
}

void ObjectAllocator::FreeConnectionClient(void* ptr) noexcept
{
    free(ptr);
}

void ObjectAllocator::FreeIOInterface(void* ptr) noexcept
{
    free(ptr);
}

void ObjectAllocator::FreeVolatileTrustedContainer(void* ptr) noexcept
{
    free(ptr);
}

void ObjectAllocator::FreeCryptoX509Impl(void* ptr) noexcept
{
    free(ptr);
}

void ObjectAllocator::FreeKeyStorageProvider(void* ptr) noexcept
{
    free(ptr);
}

void ObjectAllocator::FreeKeySlot(void* ptr) noexcept
{
    free(ptr);
}

ObjectAllocator& GetObjectAllocator() noexcept
{
    static ObjectAllocator o;
    return o;
}

} // namespace crypto
} // namespace ara
