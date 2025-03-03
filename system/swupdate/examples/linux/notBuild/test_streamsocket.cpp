

/// ==============================================================================
/// C O P Y R I G H T
/// ------------------------------------------------------------------------------
/// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
///
/// The reproduction, distribution and utilization of this file as
/// well as the communication of its contents to others without express
/// authorization is prohibited. Offenders will be held liable for the
/// payment of damages. All rights reserved in the event of the grant
/// of a patent, utility model or design.
/// ==============================================================================

/// @file         examples/linux/test_streamsocket.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks
#include "Poco/Net/StreamSocket.h"

#include "Poco/Net/SocketAddress.h"
#include "Poco/Net/StreamSocket.h"
#include "Poco/Net/SocketStream.h"
#include "Poco/StreamCopier.h"
#include <iostream>
#include "logcontextcapturer.hpp"
#include "sourcelocation.hpp"
#include "consolechannel.hpp"
#include "oncetoken.hpp"
#include "threadhelper.hpp"
#include "logwrapper.hpp"
#include "filechannelbase.hpp"

using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::utl;
int main(int argc, char** argv)
{
    const char* ipaddr = "127.0.0.1";            // the server address.
    Poco::Net::SocketAddress sa(ipaddr, 20003);  // the server port.
    Poco::Net::StreamSocket socket(sa);
    Poco::Net::SocketStream str(socket);

    LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("aaa", LogLevel::LError);
    FileChannelBase::Ptr filechannel = make_shared<FileChannelBase>("filechannel", "./test.log");

    Logger::get()->add(logChannel);
    Logger::get()->add(filechannel);
    Logger::get()->setLevel(LogLevel::LDebug);

    std::string cmd_line;
    while (cin.good()) {
        InfoL << "1.input payload" << endl;
        InfoL << "0.exit" << endl;

        DebugL << "> please input action number:" << endl;
        try {
            cout << "> ";
            getline(cin, cmd_line);
            if (cmd_line == "1") {
                std::string input;
                getline(cin, input);
                str << input;
            }

            else if (cmd_line == "0") {
                return 0;
            }
            else {
                ErrorL << "Action error" << std::endl;
            }
        }
        catch (std::exception& ex) {
            ErrorL << ex.what() << endl;
        }

        std::cout << "\n---------------------------------------------------------------" << std::endl;
    }
    return 0;
}