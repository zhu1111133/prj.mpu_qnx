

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

/// @file         examples/adapter-autosar/test_ucm_parm_client.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks
#include "ara/runtime.h"
#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"

#include <iostream>
#include "com/bosch/wave3/param/paraminterfacepackage_proxy.h"
#include "logcontextcapturer.hpp"
#include "consolechannel.hpp"
#include "commonconst.hpp"
#include "typesdefine.hpp"
#include <sys/param.h>
#include <stdlib.h>
#include <libgen.h>

using namespace bosch::bsw;

using InstanceId = UInt32;
using PortPath = ara::core::StringView;
using namespace std;

using bosch::bsw::swupdate::log::ConsoleChannel;
using bosch::bsw::swupdate::log::LogChannel;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::log::LogLevel;
using Proxy = com::bosch::wave3::param::proxy::ParamInterfacePackageProxy;
using Handle = com::bosch::wave3::param::proxy::ParamInterfacePackageProxy::HandleType;

using com::bosch::wave3::param::OutputInstall;
using com::bosch::wave3::param::OutputGetInfo;
using com::bosch::wave3::param::OutputFinish;
using com::bosch::wave3::param::OutputRollback;


using namespace std;
char* progname;

void usage()
{
    printf("Usage: %s [-p payload] [-i num]\n",
           progname);
    printf("-p: payload size.\n");
    printf("-i: service id.\n");
    exit(-1);
}

inline std::ostringstream& operator<<(std::ostringstream& out, const OutputInstall& result)
{
    static Map<ParamInstallResultType, String> strCodeMap =
        {
            {ParamInstallResultType::kSuccess, "kSuccess"},
            {ParamInstallResultType::kFailed, "kFailed"},

        };
    out << strCodeMap[result.install_result] << " ";

    return out;
}

// inline std::ostringstream& operator<<(std::ostringstream& out, const ParamVersionInfoType& version)
// {
//     out << std::string(version.c_str());
//     return out;
// }


int main(int argc, char* argv[])
{
    ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false) {
        cout << "Initialize failed" << endl;
        return -1;
    }
    progname = basename(argv[0]);
    int c;
    int payloadSize = 0;
    std::string instanceId;

    while ((c = getopt(argc, argv, "p:i:s:")) != -1) {
        switch (c) {
        case 'p':
            payloadSize = std::stoi(optarg);
            break;
        case 'i':
            instanceId = optarg;
            break;
        default:
            usage();
            break;
        }
    }

    if (payloadSize == 0) {
        payloadSize = 62000;
    }
    if (instanceId.empty()) {
        instanceId = "1";
    }

    LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("aaa", LogLevel::LTrace);
    Logger::get()->add(logChannel);
    // 可以统一设置log等级，也可以单独设置log等级
    Logger::get()->setLevel(LogLevel::LDebug);

    ara::exec::ExecutionClient exec_client;
    static_cast<void>(ara::Runtime::GetInstance("test_ara_com_client-4_24"));  // This function initialises COM-Runtime


    DebugL << "Init";
    ara::com::InstanceIdentifier l_instance(instanceId);
    // Do a onetime shot to find service
    // auto serviceHandlesResult = Proxy::FindService(l_instance);
    auto serviceHandlesResult = Proxy::FindService(l_instance);
    if (serviceHandlesResult.HasValue()) {
        // Take the service that was found first
        auto serviceHandles = serviceHandlesResult.Value();

        if (0 != serviceHandles.size()) {
            cout << "Service found size:" << serviceHandles.size() << endl;
            std::shared_ptr<Proxy> araproxy = std::shared_ptr<Proxy>(new Proxy(serviceHandles[0]));
            if (araproxy != nullptr) {
                cout << "find OK" << endl;
                std::string cmd_line;
                while (cin.good()) {
                    InfoL << "1.Install(cache/update/bsw/parameter.zip)" << endl;
                    InfoL << "2.GetInfo" << endl;
                    InfoL << "3.Finish" << endl;
                    InfoL << "4.Rollback" << endl;
                    InfoL << "0.exit" << endl;

                    DebugL << "> please input action number:" << endl;
                    try {
                        cout << "> ";
                        getline(cin, cmd_line);
                        if (cmd_line == "1") {
                            auto start = araproxy->Install("/cache/update/bsw/parameter.zip", "/cache/update/bsw/manifest.json");
                            OutputInstall res;
                            if (result_type::kReady == start.wait_for(std::chrono::seconds(3))) {
                                res = start.get();
                                InfoL << "Install ok " << res;
                            }
                            else {
                                ErrorL << "Install error, future timeout";
                                return -1;
                            }
                        }
                        else if (cmd_line == "2") {
                            auto start = araproxy->GetInfo();
                            OutputGetInfo res;
                            if (result_type::kReady == start.wait_for(std::chrono::seconds(3))) {
                                res = start.get();
                                std::cout << res.version_info.c_str() <<std::endl;
                                // InfoL << res.version_info << std::endl;
                            }
                            else {
                                ErrorL << "GetInfo error, future timeout";
                                return -1;
                            }
                        }
                        else if (cmd_line == "3") {
                            auto start = araproxy->Finish();
                            OutputFinish res;
                            if (result_type::kReady == start.wait_for(std::chrono::seconds(3))) {
                                res = start.get();
                                InfoL << "Finish res: " << static_cast<int32_t>(res.error_code);
                            }
                            else {
                                ErrorL << "Finish error, future timeout";
                                return -1;
                            }
                        }
                        else if (cmd_line == "4") {
                            auto start = araproxy->Rollback();
                            OutputRollback res;
                            if (result_type::kReady == start.wait_for(std::chrono::seconds(3))) {
                                res = start.get();
                                InfoL << "Rollback res: " << static_cast<int32_t>(res.error_code);
                            }
                            else {
                                ErrorL << "Rollback error, future timeout";
                                return -1;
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
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
    }
    ErrorL << "no value";
    return 0;
}
