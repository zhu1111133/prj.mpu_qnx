

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         examples/linux/test_doip.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "doipmessage.hpp"
#include "typesdefine.hpp"
#include <iostream>
#include <iomanip>

using namespace bosch::bsw::swupdate::doip;
int main()
{
    auto* doip = new RoutingActivationRequest(0x0021, DOIP_ROUTING_ACTIVATION_TYPE_DEFAULT, 0xFFFFFFFF);
    doip->serialize();
    Vector<UInt8> data = doip->getBuffer();
    std::cout << data.size() << std::endl;
    for (auto const& item : data) {
        std::cout << std::setw(2)  << std::setfill('0')  <<std::hex << +item << " ";
    }
    return 0;
}