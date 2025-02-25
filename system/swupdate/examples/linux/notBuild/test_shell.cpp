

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
#include "udsmessage.hpp"
#include "ridmessage.hpp"
#include "didmessage.hpp"
#include <iostream>
#include <unistd.h>
#include "logcontextcapturer.hpp"
#include "sourcelocation.hpp"
#include "consolechannel.hpp"
#include "oncetoken.hpp"
#include "threadhelper.hpp"
#include "logwrapper.hpp"
#include "filechannelbase.hpp"

using namespace std;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::utl;

using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::utl;

bool runCommand(std::string cmd, char* msg, uint32_t size)
{
    DebugL << (std::string("run shell command :") + cmd);
    uint32_t retry = 3;
    uint32_t interval = 100;
    bool ret = false;

    while (retry--) {
        FILE* f = NULL;
        if ((f = popen(cmd.c_str(), "r")) == NULL) {
            DebugL << (std::string("popen error! errno: ") + std::to_string(errno) + std::string(" reasons: ") + std::string(strerror(errno)));
            ret = false;
        }
        else {
            if ((size != 0) && (msg != NULL)) {
                size_t msg_size = fread(msg, sizeof(char), size, f);
                DebugL << (std::string("read buffer size:") + std::to_string(static_cast<int>(msg_size)));
            }

            int rv = pclose(f);
            if (WIFEXITED(rv)) {
                if (0 == WEXITSTATUS(rv)) {
                    DebugL << (cmd + std::string(" command successfully!"));
                    ret = true;
                    break;
                }
                else {
                    DebugL << (cmd + std::string(" exited, exit code: ") + std::to_string(WEXITSTATUS(rv)) + std::string(" reasons: ") + std::string(strerror(errno)));
                    ret = false;
                }
            }
            else {
                DebugL << (cmd + std::string(" subprocess exited, exit code: ") + std::to_string(WIFEXITED(rv)) + std::string(" reasons: ") + std::string(strerror(errno)));
                ret = false;
            }
        }
        sleep(interval);
    }

    return ret;
}

int main(int argc, char** argv)
{
    LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("aaa", LogLevel::LError);
    FileChannelBase::Ptr filechannel = make_shared<FileChannelBase>("filechannel", "./test.log");

    Logger::get()->add(logChannel);
    Logger::get()->add(filechannel);
    Logger::get()->setLevel(LogLevel::LDebug);

    char buff[1024] = {0};
    std::string cmd_line;
    while (cin.good()) {
        cout << "> ";
        getline(cin, cmd_line);
        runCommand(cmd_line, buff, 1024);
    }

    return 0;
}
