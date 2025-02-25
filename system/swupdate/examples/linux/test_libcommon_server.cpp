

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

/// @file         examples/linux/test_libcommon_server.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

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

/// @file         examples/linux/test_common_if.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks
#include <iostream>
#include <unistd.h>
#include <Poco/Net/DatagramSocket.h>
#include <Poco/Net/SocketAddress.h>
#include <Poco/Timestamp.h>
#include <Poco/DateTimeFormatter.h>
#include <iomanip>

#include "logcontextcapturer.hpp"
#include "sourcelocation.hpp"
#include "consolechannel.hpp"
#include "oncetoken.hpp"
#include "threadhelper.hpp"
#include "logwrapper.hpp"
#include "filechannel.hpp"

using namespace std;
using namespace bosch::bsw;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::utl;

void printData(char* buff, UInt32 n)
{
    stringstream ss;
    for (UInt32 i = 0; i < n; i++) {
        ss << std::setw(2) << std::hex << std::setfill('0') << static_cast<UInt32>(*(buff + i)) << " ";
    }
    DebugL << ss.str();
}

int main()
{
    LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("aaa", LogLevel::LTrace);
    Logger::get()->add(logChannel);
    ThreadHelper::setThreadName("test_log");

    Poco::Net::SocketAddress sa(Poco::Net::IPAddress(), 5001);

    Poco::Net::DatagramSocket dgs;
    dgs.bind(sa);

    char buffer[100] = {0};
    for (;;) {
        Poco::Net::SocketAddress sender;
        int n = dgs.receiveFrom(buffer, sizeof(buffer) - 1, sender);
        buffer[n] = '\0';
        std::cout << sender.toString() << ": " << buffer << std::endl;
        printData(buffer, 100);
        Poco::Timestamp now;
        Vector<UInt8> data{0xf0, 0x14, 0x01, 0x55, 0x00, 0x00, 0xb0};
        // dgs.sendBytes(response.data(), response.size());
        dgs.connect(sender);
        dgs.sendTo(data.data(), data.size(), sender);
        std::cout << "send " << std::endl;
        sleep(1);
    }

}  //main
