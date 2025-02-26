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
#include <ara/core/promise.h>
#include <ara/core/vector.h>

template <typename T>
using PmrVector = ara::core::Vector<T, ara::core::pmr::polymorphic_allocator<T>>;
using ara::core::Future;
using ara::core::Promise;

int main() {
  int value = -2;
  ara::core::pmr::safe_memory_resource res(3200);
  ara::core::pmr::polymorphic_allocator<int> allocator(&res);
  Promise<int> p(std::allocator_arg, allocator);
  auto p_future = p.get_future();
  p.set_value(value);
  int y = 0;
  int z = 0;
  auto end_result = p_future
                        // Pass the allocator to then() in order to use it to allocate the continuation
                        .then(allocator,
                              [&allocator, &y, &z](Future<int> f) {
                                  y += 1;
                                  z += 1;
                                  // Make sure to pass the allocator to the Vector constructor here!
                                  return PmrVector<int>({f.get(), y, z}, allocator);
                              })
                        // No allocator passed: Continuation will be allocated using the default allocator
                        .then([](Future<PmrVector<int>> f) { return f.get()[0]; });
}
