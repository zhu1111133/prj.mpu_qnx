// ====================================================================================
// C O P Y R I G H T
// ------------------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// ====================================================================================

#include <unistd.h>

#include <iostream>

#include "ara/core/abort.h"
#include "ara/core/map.h"
#include "ara/core/pmr/safe_memory_resource.h"
#include "ara/core/vector.h"

std::size_t cap = static_cast<std::size_t>(16777216);

namespace ara {
namespace core {
namespace pmr {

template <class T>
using Vector = ara::core::Vector<T, ara::core::pmr::polymorphic_allocator<T>>;

template <class Key, class T, class Compare = std::less<Key>>
using Map = ara::core::Map<Key, T, Compare, ara::core::pmr::polymorphic_allocator<std::pair<const Key, T>>>;

}  // namespace pmr
}  // namespace core
}  // namespace ara

namespace ara {
namespace diag {
class MP_TAG {};
}  // namespace diag
}  // namespace ara

void fc_init() {
    // Initialize global memory pool in init function
    ara::core::pmr::GlobalSafeMemoryPool<ara::diag::MP_TAG>::get().initialize(cap);
}

void fc_main_logic() {
    std::cout << "Operator new will not be called\n==================\n" << std::endl;

    {
        std::cout << "################ Using global memory pool via polymorpihc_allocator ################"
                  << std::endl;

        enum Sensor { kVoltage, kLidar, kRainSensor };
        using Key = Sensor;
        using CalibrationDataType =
            ara::core::Vector<std::uint16_t, ara::core::pmr::polymorphic_allocator<std::uint16_t>>;

        // Use memory_resource wrapper around global memory pool
        auto resource = ara::core::pmr::GlobalSafeMemoryPool<ara::diag::MP_TAG>::get().get_memory_resource();
        ara::core::pmr::polymorphic_allocator<std::uint16_t> vector_alloc(resource);
        ara::core::pmr::polymorphic_allocator<std::pair<const Key, CalibrationDataType>> map_alloc(resource);

        ara::core::pmr::Map<Key, CalibrationDataType> map(map_alloc);

        map.insert(map.end(), {kVoltage, CalibrationDataType{{1, 2}, vector_alloc}});
        map.insert(map.end(), {kLidar, CalibrationDataType{{3, 4, 5, 6, 7, 8}, vector_alloc}});
        map.insert(map.end(), {kRainSensor, CalibrationDataType{{9, 10, 11}, vector_alloc}});

        std::cout << "#############################################" << std::endl << std::endl;
    }
}

void fc_deinit() {
    std::cout << "\n==================\nAll memory has to be freed before deinitializing the memory pool" << std::endl;
    ara::core::pmr::GlobalSafeMemoryPool<ara::diag::MP_TAG>::get().deinitialize();
}

int main() {
    // Init function of the FC
    fc_init();

    // Main logic of the FC
    fc_main_logic();

    // Deinit function of the fc
    fc_deinit();
}

void* operator new(std::size_t size) {
    std::cout << __FUNCTION__ << " was called\n";
    return std::malloc(size);
}

void* operator new[](std::size_t size) {
    return ::operator new(size);
}

void* operator new(std::size_t size, const std::nothrow_t&) noexcept {
    std::cout << "nothrow_t"
              << " ";
    return ::operator new(size);
}

void* operator new[](std::size_t size, const std::nothrow_t&) noexcept {
    return ::operator new(size);
}

void operator delete(void* ptr) noexcept {
    std::free(ptr);
}

void operator delete[](void* ptr) noexcept {
    ::operator delete(ptr);
}

void operator delete[](void* ptr, std::size_t) noexcept {
    ::operator delete[](ptr);
}

void operator delete(void* ptr, std::size_t) noexcept {
    ::operator delete(ptr);
}

void operator delete(void* ptr, const std::nothrow_t&) noexcept {
    ::operator delete(ptr);
}

void operator delete[](void* ptr, const std::nothrow_t&) noexcept {
    ::operator delete[](ptr);
}
