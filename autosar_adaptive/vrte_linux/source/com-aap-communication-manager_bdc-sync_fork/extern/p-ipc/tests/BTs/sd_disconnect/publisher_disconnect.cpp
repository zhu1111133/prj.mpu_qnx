/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "common.hpp"
#include "pipc/sd/Runtime.hpp"

int main()
{
    pipc::sd::Runtime::GetInstance("Publisher_Disconnect");
    SharedBarrier barrier{"publisher_disconnect", 2};

    runPublisher(publisherIdDisconnect, barrier);
    runPublisher(publisherIdDisconnect, barrier);

    return EXIT_SUCCESS;
}
