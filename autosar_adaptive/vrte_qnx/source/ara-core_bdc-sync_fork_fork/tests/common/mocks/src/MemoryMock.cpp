//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "mocks/include/MemoryMock.h"

namespace ara {
namespace core {
namespace internal {

void* MemoryAllocate(std::size_t count) {
    return mem_mock->MemoryAllocate(count);
}

void MemoryDeallocate(void* ptr) {
    mem_mock->MemoryDeallocate(ptr);
}

}  // namespace internal
}  // namespace core
}  // namespace ara
