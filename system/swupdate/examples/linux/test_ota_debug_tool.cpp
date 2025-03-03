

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

/// @file         examples/linux/test_ota_debug_tool.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks
#include <iostream>
#include <unistd.h>
#include <typesdefine.hpp>

#include <Poco/Net/DatagramSocket.h>
#include <Poco/Net/SocketAddress.h>
#include <Poco/Timestamp.h>
#include <Poco/DateTimeFormatter.h>

#include "logcontextcapturer.hpp"
#include "sourcelocation.hpp"
#include "consolechannel.hpp"
#include "oncetoken.hpp"
#include "threadhelper.hpp"
#include "logwrapper.hpp"
#include "filechannel.hpp"
#include "serialzers.hpp"
#include "event.hpp"
#include "jsonpersistence.hpp"
#include "typesdefine.hpp"
#include "executable.hpp"

using namespace std;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::utl;
using namespace bosch::bsw;

using bosch::bsw::swupdate::com::SeqId;
using DatagramSocket = Poco::Net::DatagramSocket;
using SocketAddress = Poco::Net::SocketAddress;
using Timespan = Poco::Timespan;
using bosch::bsw::swupdate::per::JsonPersistence;
using bosch::bsw::swupdate::per::Persistence;
namespace Executable
{
static void signalHandler(std::int32_t signal)
{
    static_cast<void>(signal);
    Executable::stopMain = true;
}
}  // namespace Executable

int main()
{
    LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("XXX", LogLevel::LTrace);
    Logger::get()->add(logChannel);
    ThreadHelper::setThreadName("debug_tool");

    Persistence::Ptr otaClientPer = std::make_shared<JsonPersistence>(String("/ota/bsw/persist/ota.db"));
    Persistence::Ptr pkgPer = std::make_shared<JsonPersistence>(String("/ota/bsw/persist/pkg.db"));

    std::string cmd_line;
    while (cin.good() && Executable::stopMain.load() == false) {
        InfoL << "1.Set Skip Check Vehicle Condition ON" << endl;
        InfoL << "2.Set Skip Check Vehicle Condition OFF" << endl;
        InfoL << "3.Set Next BootChain Failed for Test ON" << endl;
        InfoL << "4.Set Next BootChain Failed for Test OFF" << endl;
        InfoL << "5.Set Default BootChain Failed for Test ON" << endl;
        InfoL << "6.Set Default BootChain Failed for Test OFF" << endl;
        InfoL << "0.exit" << endl;

        DebugL << "> please input action number:" << endl;
        try {
            cout << "> ";
            getline(cin, cmd_line);
            if (cmd_line == "1") {
                const String FLAG{"SkipCheckVehicleConditionForTestField"};
                otaClientPer->StoreValue(FLAG, static_cast<UInt16>(1));

                UInt16 defaultvalue{0};
                Bool value = static_cast<Bool>(otaClientPer->GetValue(FLAG, defaultvalue));

                if (value) {
                    ErrorL << "Current Status: Skip Check Vehicle Condition ON" << endl;
                }
                else {
                    WarnL << "Current Status: Can't Skip Check Vehicle Condition (3km/h,P) OFF" << endl;
                }
            }
            else if (cmd_line == "2") {
                const String FLAG{"SkipCheckVehicleConditionForTestField"};
                otaClientPer->StoreValue(FLAG, static_cast<UInt16>(0));

                UInt16 defaultvalue{0};
                Bool value = static_cast<Bool>(otaClientPer->GetValue(FLAG, defaultvalue));

                if (value) {
                    WarnL << "Current Status: Skip Check Vehicle Condition ON" << endl;
                }
                else {
                    WarnL << "Current Status: Can't Skip Check Vehicle Condition (3km/h,P) OFF" << endl;
                }
            }
            else if (cmd_line == "3") {
                const String FLAG{"SetNextBootChainFailedForTestField"};
                pkgPer->StoreValue(FLAG, static_cast<UInt16>(1));

                UInt16 defaultvalue{0};
                Bool value = static_cast<Bool>(pkgPer->GetValue(FLAG, defaultvalue));

                if (value) {
                    WarnL << "Current Status: Set Next BootChain Failed for Test ON" << endl;
                }
                else {
                    WarnL << "Current Status: Set Next BootChain Failed for Test OFF" << endl;
                }
            }
            else if (cmd_line == "4") {
                const String FLAG{"SetNextBootChainFailedForTestField"};
                pkgPer->StoreValue(FLAG, static_cast<UInt16>(0));

                UInt16 defaultvalue{0};
                Bool value = static_cast<Bool>(pkgPer->GetValue(FLAG, defaultvalue));

                if (value) {
                    WarnL << "Current Status: Set Next BootChain Failed for Test ON" << endl;
                }
                else {
                    WarnL << "Current Status: Set Next BootChain Failed for Test OFF" << endl;
                }
            }
            else if (cmd_line == "5") {
                const String FLAG{"SetDefaultBootChainFailedForTestField"};
                pkgPer->StoreValue(FLAG, static_cast<UInt16>(1));

                UInt16 defaultvalue{0};
                Bool value = static_cast<Bool>(pkgPer->GetValue(FLAG, defaultvalue));

                if (value) {
                    WarnL << "Current Status: Set Default BootChain Failed for Test ON" << endl;
                }
                else {
                    WarnL << "Current Status: Set Default BootChain Failed for Test OFF" << endl;
                }
            }
            else if (cmd_line == "6") {
                const String FLAG{"SetDefaultBootChainFailedForTestField"};
                pkgPer->StoreValue(FLAG, static_cast<UInt16>(0));

                UInt16 defaultvalue{0};
                Bool value = static_cast<Bool>(pkgPer->GetValue(FLAG, defaultvalue));

                if (value) {
                    WarnL << "Current Status: Set Default BootChain Failed for Test ON" << endl;
                }
                else {
                    WarnL << "Current Status: Set Default BootChain Failed for Test OFF" << endl;
                }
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

    std::cout << "Main: Stopped!" << std::endl;
    return (0);
}  //main