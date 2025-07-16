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

#include "common.hpp"
#include "pipc/sd/Runtime.hpp"

int main()
{
    SharedBarrier barrier{"publisher_abort", 2};
    SharedBarrier barrier2{"publisher_abort_reconnect", 2};

    // Sync on re-init phase of aborted publisher process
    barrier2.wait();
    pipc::sd::Runtime::GetInstance("Publisher_Abort");

    runPublisher(publisherIdAbort, barrier);

    return EXIT_SUCCESS;
}
