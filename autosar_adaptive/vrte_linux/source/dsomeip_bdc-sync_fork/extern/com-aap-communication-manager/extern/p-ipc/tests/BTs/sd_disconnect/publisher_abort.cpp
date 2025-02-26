/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "common.hpp"
#include "pipc/sd/Runtime.hpp"

int main()
{
    pipc::sd::Runtime::GetInstance("Publisher_Abort");
    SharedBarrier barrier{"publisher_abort", 2};

    runPublisher(publisherIdAbort, barrier, true);

    return EXIT_SUCCESS;
}
