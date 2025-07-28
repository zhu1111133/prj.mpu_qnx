/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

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
