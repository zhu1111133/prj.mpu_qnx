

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

/// @file         examples/adapter-autosar/test_ara_security.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

/* ara-libs */
#include "ara/log/logger.h"
#include "ara/core/future.h"
#include "ara/core/string_view.h"
#include "ara/core/string.h"
#include "ara/runtime.h"
#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"
#include <iostream>
#include <unistd.h>
#include "logcontextcapturer.hpp"
#include "sourcelocation.hpp"
#include "consolechannel.hpp"
#include "oncetoken.hpp"
#include "threadhelper.hpp"
#include "logwrapper.hpp"
#include "filechannelbase.hpp"

#include <vector>
#include <functional>
#include <string>

#include "com/bosch/wave3/sec_manager/secmanagerinterface_proxy.h"

using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::utl;

int main()
{
    ara::core::Result<void> rt{ara::core::Initialize()};

    if (rt.HasValue() == false) {
        cout << "Initialize failed" << endl;
        return -1;
    }

    LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("aaa", LogLevel::LError);
    FileChannelBase::Ptr filechannel = make_shared<FileChannelBase>("filechannel", "./test.log");

    Logger::get()->add(logChannel);
    Logger::get()->add(filechannel);
    Logger::get()->setLevel(LogLevel::LDebug);

    ThreadHelper::setThreadName("test_log");

    ara::exec::ExecutionClient exec_client;
    static_cast<void>(ara::Runtime::GetInstance("test_ara_security.cpp"));  // This function initialises COM-Runtime

    ara::com::InstanceIdentifier l_instance("1");
    // Do a onetime shot to find service
    auto serviceHandlesResult = com::bosch::wave3::sec_manager::proxy::SecManagerInterfaceProxy::FindService(l_instance);
    if (serviceHandlesResult.HasValue()) {
        // Take the service that was found first
        auto serviceHandles = serviceHandlesResult.Value();

        if (0 != serviceHandles.size()) {
            InfoL << "Service found size:" << serviceHandles.size() << endl;

            static auto araproxy = std::make_shared<com::bosch::wave3::sec_manager::proxy::SecManagerInterfaceProxy>(serviceHandles[0U]);

            Vector<UInt8> hash_vec{};

            if (araproxy != nullptr) {
                std::string cmd_line;
                while (cin.good()) {
                    InfoL << "1.GetHash" << endl;
                    InfoL << "2.RSAVerify" << endl;
                    InfoL << "0.exit" << endl;

                    DebugL << "> please input action number:" << endl;
                    try {
                        cout << "> ";
                        getline(cin, cmd_line);
                        if (cmd_line == "1") {

                            std::string package_path{""};
                            DebugL << "> please input package path:" << endl;
                            cout << "> ";
                            getline(cin, package_path);

                            gethashrequest hashrequest{
                                hashalgorithm::SHA_256,
                                package_path
                            };

                            ara::core::Future<com::bosch::wave3::sec_manager::OutputGetHash> future = araproxy->GetHash(hashrequest);
                            future.wait();
                            ara::core::Result<com::bosch::wave3::sec_manager::OutputGetHash, ara::core::ErrorCode> result = future.GetResult();

                            if (result.HasValue()) {
                                const com::bosch::wave3::sec_manager::OutputGetHash& out = result.Value();

                                if (out.hash_result.result == crypresult::SUCCESS) {
                                    stringstream ss;
                                    for (auto& item : out.hash_result.hash_str)
                                    {
                                        ss << std::hex <<static_cast<UInt32>(item) << " ";
                                    }
                                    hash_vec = out.hash_result.hash_str;
                                    DebugL << ss.str();
                                }
                                else
                                {
                                    ErrorL << "Get Hash Failed";
                                }
                            }


                        }
                        else if (cmd_line == "2") {

                            std::string rsa_path{""};
                            DebugL << "> please input rsa file path:" << endl;
                            cout << "> ";
                            getline(cin, rsa_path);

                            fstream fs(rsa_path,  std::ofstream::in);
                            stringstream ss;

                            Vector<UInt8> sigVec{};
                            while(!fs.eof())
                            {
                                char buff[6] = {0};
                                fs.read(buff, 6);
                                std::string str_buff{buff};
                                if (str_buff.substr(0,2) == "0x" && str_buff.length() >= 4)
                                {
                                    std::string str_hex = str_buff.substr(2,2);
                                    UInt8 ihex = static_cast<UInt8>(std::stoi(str_hex,nullptr,16));
                                    ss << std::hex << static_cast<UInt32>(ihex) << " ";
                                    sigVec.emplace_back(ihex);
                                }
                            }
                            DebugL << ss.str();
                            WarnL << sigVec.size();

                            fs.close();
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
            std::this_thread::sleep_for(std::chrono::seconds(500));
        }
    }
    return 0;
}
