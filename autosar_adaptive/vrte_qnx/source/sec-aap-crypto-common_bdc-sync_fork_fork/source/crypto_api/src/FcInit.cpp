/// @copyright 2024 DENSO CORPORATION. All rights reserved.

#include "FcInit.hpp"

#include <cstdio>

#include "CryptoGlobalMemoryPool.hpp"
#include "ObjectAllocator.hpp"
#include "entrypoint/CryptoProviderRegistryFactory.hpp"

extern "C" void ara_core_fcinit(ara::core::Vector<ara::core::String>* features,
                                ara::core::Result<ara::core::InitializationStatus>* result)
{
    printf("libcrypto_api: init invoked\n");

    // coverity[autosar_cpp14_a4_7_1_violation] Cannot lead to data loss
    constexpr size_t kCryptoMemoryPoolCapacity{static_cast<size_t>(10U * 1024U * 1024U)}; // 10 MB

    if (features == nullptr || result == nullptr)
    {
        printf("libcrypto_api: init failed features or result is null \n");
        return;
    }

    ara::crypto::GlobalMemoryPool::get().initialize(kCryptoMemoryPoolCapacity);
    printf("libcrypto_api: mem pool size: %zu\n", kCryptoMemoryPoolCapacity);

    const size_t objAllocatorSize{ara::crypto::GetObjectAllocator().GetNeededSize()};

    auto* objAllocatorMem = ara::crypto::GlobalMemoryPool::get().allocate(objAllocatorSize);

    auto isInit = ara::crypto::GetObjectAllocator().Init(objAllocatorMem, objAllocatorSize);
    printf("libcrypto_api: ObjectAllocator init ok: %d\n", static_cast<int>(isInit));

    const auto cprInitResult = ara::crypto::CryptoProviderRegistryFactory::GetInstance().Init();
    printf("libcrypto_api: CryptoProviderRegistry init ok: %d\n",
           static_cast<int>(cprInitResult.HasValue()));

    features->push_back(ara::core::String("libcrypto_api"));
    *result =
        ara::core::Result<ara::core::InitializationStatus>{ara::core::InitializationStatus::DONE};

    printf("libcrypto_api: init done\n");
}

extern "C" void ara_core_fcdeinit(ara::core::Result<void>* result)
{
    printf("libcrypto_api: deinit invoked\n");

    if (result == nullptr)
    {
        printf("libcrypto_api: deinit failed result is null\n");
        return;
    }

    ara::crypto::CryptoProviderRegistryFactory::GetInstance().Deinit();

    ara::crypto::GlobalMemoryPool::get().deinitialize();

    *result = ara::core::Result<void>::FromValue();

    printf("libcrypto_api: deinit done\n");
}
