//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
/// @copyright (c) [2023] by Robert Bosch GmbH and ETAS GmbH
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <ara/core/pmr/safe_memory_resource.h>
#include <ara/core/map.h>
#include <ara/core/vector.h>

namespace your {
namespace fc_name_or_something_else {
namespace internal {
    // Capacity of the global memory pools
    const std::size_t map_memory_pool_capacity = 16777216;
    const std::size_t calibration_data_memory_pool_capacity = 6777216;
    // Creating tags 
    // Each global memory pool is accessed with it's respective tag
    class MP_MAP_TAG {};
    class MP_CALIBRATION_DATA_TAG {};
}
}
}

using MP_MAP = ara::core::pmr::GlobalSafeMemoryPool<your::fc_name_or_something_else::internal::MP_MAP_TAG>;
auto MP_MAP_CAP = your::fc_name_or_something_else::internal::map_memory_pool_capacity;
using MP_CALIB_DATA = ara::core::pmr::GlobalSafeMemoryPool<your::fc_name_or_something_else::internal::MP_CALIBRATION_DATA_TAG>;
auto MP_CALIB_DATA_CAP = your::fc_name_or_something_else::internal::calibration_data_memory_pool_capacity;

// Function cluster init function
void fc_init() {
    // Init stuff
    // ...
    // Initialize global memory pools
    MP_MAP::get().initialize(MP_MAP_CAP); // comment out this line and see what happens 
    MP_CALIB_DATA::get().initialize(MP_CALIB_DATA_CAP); 
}

// Function cluster deinit function
void fc_deinit() {
    // Deinit stuff
    // ...
    // Deinitialize global memory pools
    MP_MAP::get().deinitialize();
    MP_CALIB_DATA::get().deinitialize(); // comment out this line and see what happens 
}

int main() {
  // Initialize function cluster, set up memory pool
  fc_init();
  // Do stuff, create objects
  // Scoping here to make sure that all objects are deallocated before the cluster is deinitialized
  {
    enum Sensor { kVoltage, kLidar, kRain};
    using Key = Sensor;
    using CalibrationDataType =
        ara::core::Vector<std::uint16_t, ara::core::pmr::polymorphic_allocator<std::uint16_t>>;
    // Use memory_resource wrapper around global memory pool
    auto map_res = MP_MAP::get().get_memory_resource();
    auto calib_data_res = MP_CALIB_DATA::get().get_memory_resource();
    ara::core::pmr::polymorphic_allocator<std::uint16_t> vector_alloc(map_res);
    ara::core::pmr::polymorphic_allocator<std::pair<const Key, CalibrationDataType>> map_alloc(calib_data_res);
    using Comp = std::less<Key>;
    using Alloc = ara::core::pmr::polymorphic_allocator<std::pair<const Key, CalibrationDataType>>;
    // Use like any other polymorphic_allocator
    ara::core::Map<Key, CalibrationDataType, Comp, Alloc> map(map_alloc);
    map.insert(map.end(), {kVoltage, CalibrationDataType{{1, 2}, vector_alloc}});
    map.insert(map.end(), {kLidar, CalibrationDataType{{3, 4, 5, 6, 7, 8}, vector_alloc}});
    map.insert(map.end(), {kRain, CalibrationDataType{{9, 10, 11}, vector_alloc}});
  }
  // Deinitialize function cluster and memory pool
  fc_deinit();
}