//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2020-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#ifndef ARA_CORE_MEMORYMOCK_H_
#define ARA_CORE_MEMORYMOCK_H_

#include <gmock/gmock.h>

class MemoryMock final {
   public:
    MOCK_METHOD1(MemoryAllocate, void*(std::size_t));
    MOCK_METHOD1(MemoryDeallocate, void(void*));
};

// Declare the mock object and initialize it in the test module
extern std::unique_ptr<MemoryMock> mem_mock;

#endif  // ARA_CORE_MEMORYMOCK_H_
