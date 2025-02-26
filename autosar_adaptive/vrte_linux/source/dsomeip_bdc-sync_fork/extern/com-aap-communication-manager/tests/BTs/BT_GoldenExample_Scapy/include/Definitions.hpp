/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef BT_GOLDENEXAMPLE_SCAPY_DEFINITIONS_HPP
#define BT_GOLDENEXAMPLE_SCAPY_DEFINITIONS_HPP

#include "ara/com/types.h"

const ara::com::InstanceIdentifier exampleInstance("17");

/**
 * @brief Requests that can be send to the scapy machine.
 */
enum RequestType : uint8_t
{
    OFFER_EXAMPLE          = 1,
    EXPECT_EVENT_SUBSCRIBE = 2,
    SEND_EVENT             = 3,
    EXPECT_METHOD_CALL     = 4
};

#endif
