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

#include <ara/core/vector.h>
#include <ara/core/pmr/safe_memory_resource.h>

template <class T>
using PmrVector = ara::core::Vector<T, ara::core::pmr::polymorphic_allocator<T>>;

// For memory intensive tasks like storing sensor data
// the safe memory resource will acquire the
// memory space for the caller.

int main() {
  // required capacity in bytes
  std::size_t cap = static_cast<std::size_t>(16777216);
  // creating the safe memory resource
  ara::core::pmr::safe_memory_resource smr(cap);
  using T = long double;
  ara::core::pmr::polymorphic_allocator<T> allocator(&smr);
  PmrVector<long double> vec(allocator);
  std::size_t data_points_cap = static_cast<std::size_t>(1e5);
  bool sensor_is_active = true;  // is defined here only for this example, no actual sensor is used
  std::size_t data_point_counter = 0UL;
  do {
    vec.push_back(static_cast<long double>(data_point_counter) * static_cast<long double>(data_point_counter) *
                  3.14);
    ++data_point_counter;
  } while (sensor_is_active && (data_point_counter < data_points_cap));
}
