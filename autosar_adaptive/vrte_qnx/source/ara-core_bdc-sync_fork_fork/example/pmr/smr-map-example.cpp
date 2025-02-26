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

#include <ara/core/map.h>
#include <ara/core/vector.h>
#include <ara/core/pmr/safe_memory_resource.h>
template <class T>
using PmrVector = ara::core::Vector<T, ara::core::pmr::polymorphic_allocator<T>>;

template <class Key, class T, class Compare = std::less<Key>>
using PmrMap = ara::core::Map<Key, T, Compare, ara::core::pmr::polymorphic_allocator<std::pair<const Key, T>>>;

enum Sensor { kVoltage, kLidar, kRain};

using CalibrationDataType = PmrVector<std::uint16_t>;

constexpr std::size_t cap = 2048UL;
int main() {
  auto buff = ::operator new(cap);
  {
    ara::core::pmr::safe_memory_resource smr(buff, cap);
    ara::core::pmr::polymorphic_allocator<std::uint16_t> vector_alloc(&smr);
    ara::core::pmr::polymorphic_allocator<std::pair<const Sensor, CalibrationDataType>> map_alloc(&smr);
    PmrMap<Sensor, CalibrationDataType> map(map_alloc);
    map.insert(map.end(), {kVoltage, CalibrationDataType{{1, 2}, vector_alloc}});
    map.insert(map.end(), {kLidar, CalibrationDataType{{3, 4, 5, 6, 7, 8}, vector_alloc}});
    map.insert(map.end(), {kRain, CalibrationDataType{{9, 10, 11}, vector_alloc}});
  } // smr is out of scope here, its safe to release buff
  ::operator delete(buff);
}