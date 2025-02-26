//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_UTILS_STUB_SEMAPHORE_HPP
#define PIPC_UTILS_STUB_SEMAPHORE_HPP

#include "mockins/pipc/utils/Semaphore.hpp"

#include <memory>

void sigint_handler(int);

namespace pipc
{
namespace utils
{
class StubSemaphore
{
public:
    mockin::Semaphore mockSemaphore;

    template<typename... Args>
    StubSemaphore(Args&&...)
    {
        EXPECT_CALL(mockSemaphore, wait).WillOnce([&]() { sigint_handler(SIGINT); });
        EXPECT_CALL(mockSemaphore, post).Times(1);
    }

    void wait()
    {
        mockSemaphore.wait();
    }

    void post()
    {
        mockSemaphore.post();
    }
};

} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_STUB_SEMAPHORE_HPP
