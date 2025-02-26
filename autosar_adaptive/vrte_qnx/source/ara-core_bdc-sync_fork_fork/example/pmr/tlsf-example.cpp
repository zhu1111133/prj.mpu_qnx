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

#include <ara/core/pmr/internal/tlsf.h>
#include <ara/core/vector.h>
#include <iostream>

struct  SpatialCoordinate{
  double x;
  double y;
  double z;
};

constexpr std::size_t cap = 2*sizeof(ara::core::tlsf::Control);
void PrintSpatialCoordinate(const SpatialCoordinate & sc) {
  std::cout << "(x,y,z) = (" << sc.x  << "," << sc.y << "," << sc.z << ")" << std::endl;
}

int main() {
  // Allocate memory
  auto buff = ::operator new(cap);
  {
    // This will initialize the control structure at the beginning of the memory region pointed to by buff.
    // It should be ensured that the allocated region is large enough to accommodate this.
    auto & ctrl = ara::core::tlsf::create_from_memory_pool(buff, cap);
    // Use ara::core::tlsf::malloc to allocate memory
    void* mem_ptr = ara::core::tlsf::malloc(sizeof(SpatialCoordinate), ctrl);
    SpatialCoordinate* point  = new(mem_ptr) SpatialCoordinate{1,2,3};
    PrintSpatialCoordinate(*point); // prints (x,y,z) = (1 2 3)
    // free allocated memory
    point->~SpatialCoordinate();
    ara::core::tlsf::free(mem_ptr, ctrl);
  } // smr is out of scope here, its safe to release buff
  ::operator delete(buff);
}