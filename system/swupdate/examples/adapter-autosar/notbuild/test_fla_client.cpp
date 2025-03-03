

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

/// @file         examples/adapter-autosar/test_ucmm_client.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

#include "ara/runtime.h"
#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"

#include <iostream>
#include "typesdefine.hpp"
#include "ara/ucm/pkgmgr/packagemanagement_proxy.h"
#include "ara/ucm/pkgmgr/packagemanagement_common.h"
#include "ara/ucm/pkgmgr/packagemanagement_skeleton.h"
#include "logcontextcapturer.hpp"
#include "consolechannel.hpp"

using namespace bosch::bsw;
using bosch::bsw::swupdate::log::ConsoleChannel;
using bosch::bsw::swupdate::log::LogChannel;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::log::LogLevel;
using Proxy = ara::ucm::pkgmgr::proxy::PackageManagementProxy;
using Handle = ara::ucm::pkgmgr::proxy::PackageManagementProxy::HandleType;
using InstanceId = UInt32;
using PortPath = ara::core::StringView;

using ara::ucm::pkgmgr::OutputTransferData;
using ara::ucm::pkgmgr::OutputTransferExit;
using ara::ucm::pkgmgr::OutputTransferStart;

using namespace std;

const std::string APP3_PATH = "/cache/update/app_3";

int main(int argc, char* argv[])
{
    ara::core::Result<void> rt{ara::core::Initialize()};
    if (rt.HasValue() == false) {
        cout << "Initialize failed" << endl;
        return -1;
    }

    int payloadSize = 0;
    if (argc == 2) {
        payloadSize = std::stoi(argv[1]);
    }
    else {
        payloadSize = 62000;
    }

    LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("aaa", LogLevel::LTrace);
    Logger::get()->add(logChannel);
    // 可以统一设置log等级，也可以单独设置log等级
    Logger::get()->setLevel(LogLevel::LDebug);

    ara::exec::ExecutionClient exec_client;
    static_cast<void>(ara::Runtime::GetInstance("test_ara_com_client-4_24"));  // This function initialises COM-Runtime

    //    InfoL << "Please instance id:";
    //    std::string cmd_id;
    //    getline(cin, cmd_id);

    DebugL << "Init";
    ara::com::InstanceIdentifier l_instance("3");
    // Do a onetime shot to find service
    auto serviceHandlesResult = Proxy::FindService(l_instance);
    // auto serviceHandlesResult = Proxy::FindService();
    if (serviceHandlesResult.HasValue()) {
        // Take the service that was found first
        auto serviceHandles = serviceHandlesResult.Value();

        if (0 != serviceHandles.size()) {
            cout << "Service found size:" << serviceHandles.size() << endl;
            std::unique_ptr<Proxy> araproxy = std::unique_ptr<Proxy>(new Proxy(serviceHandles[0]));
            if (araproxy != nullptr) {
                cout << "find OK" << endl;
                std::string cmd_line;
                while (cin.good()) {
                    InfoL << "1.TransferData(including Start and Exit phases)" << endl;
                    InfoL << "2.GetSwProcessProgress" << endl;
                    InfoL << "3.ProcessSwPackage" << endl;
                    InfoL << "4.Activate" << endl;
                    InfoL << "5.Finish" << endl;
                    InfoL << "6.Revert" << endl;
                    InfoL << "7.RollBack" << endl;
                    InfoL << "0.exit" << endl;

                    DebugL << "> please input action number:" << endl;
                    try {
                        cout << "> ";
                        getline(cin, cmd_line);
                        if (cmd_line == "3") {
                            TransferIdType transferIdType;
                            auto futureProcess = araproxy->ProcessSwPackage(transferIdType);

                            if (result_type::kReady == futureProcess.wait_for(std::chrono::seconds(3))) {
                                auto res = futureProcess.get();
                                (void)res;
                                InfoL << "ProcessSwPackage : " << static_cast<int32_t>(res.error_code);
                            }
                            else {
                                InfoL << "Can't ProcessSwPackage";
                            }
                        }
                        else if (cmd_line == "2") {
                            TransferIdType transferIdType;
                            auto futureProcess = araproxy->GetSwProcessProgress(transferIdType);

                            if (result_type::kReady == futureProcess.wait_for(std::chrono::seconds(3))) {
                                auto res = futureProcess.get();
                                InfoL << "GetSwProcessProgress progress: " << static_cast<int32_t>(res.progress) << "%";
                            }
                            else {
                                ErrorL << "Can't GetSwProcessProgress";
                            }
                        }
                        else if (cmd_line == "1") {
                            auto start = araproxy->TransferStart(0xFF);
                            OutputTransferStart res;
                            if (result_type::kReady == start.wait_for(std::chrono::seconds(3))) {
                                res = start.get();
                                InfoL << "TransferStart ok, transfer_id[0]: " << res.transfer_id[0];
                            }
                            else {
                                ErrorL << "TransferStart error, future timeout";
                                return -1;
                            }

                            int fd = open(APP3_PATH.c_str(), O_RDONLY);
                            InfoL << "fd: " << fd;
                            if (fd == -1) {
                                ErrorL << "can't open file: " << APP3_PATH;
                                return -1;
                            }
                            //const int BUF_SIZE = payloadSize;
                            char* buf = new char[payloadSize];
                            //char buf[BUF_SIZE] = {0};
                            int index = 0;
                            while (true) {
                                ssize_t n = read(fd, buf, payloadSize);
                                if (n != payloadSize) {
                                    InfoL << "n: " << n;
                                    if (n == 0) {
                                        InfoL << "read(1) done";
                                        close(fd);
                                        break;
                                    }
                                }
                                ByteVectorType vec(buf, buf + n);

                                auto data = araproxy->TransferData(res.transfer_id, vec, index++);
                                if (result_type::kReady == data.wait_for(std::chrono::seconds(10))) {
                                    auto res = data.get();
                                    // InfoL << "TransferData ok, error_code: " << static_cast<int>(res.error_code);
                                }
                                else {
                                    ErrorL << "TransferData error, future timeout";
                                    return -1;
                                }
                            }
                            delete[] buf;

                            auto exit = araproxy->TransferExit(res.transfer_id);
                            if (result_type::kReady == exit.wait_for(std::chrono::seconds(3))) {
                                auto res = exit.get();
                                InfoL << "TransferExit ok, error_code: " << static_cast<int>(res.error_code);
                            }
                            else {
                                ErrorL << "TransferExit error, future timeout";
                                return -1;
                            }
                        }
                        else if (cmd_line == "4") {
                            //                            auto futureProcess = araproxy->GetUpgradeResult();
                            //
                            //                            if (result_type::kReady == futureProcess.wait_for(std::chrono::seconds(3))) {
                            //                                auto res = futureProcess.get();
                            //                            }
                            //                            else {
                            //                                ErrorL << "Can't GetUpgradeResult";
                            //                            }
                            auto futureActivate = araproxy->Activate();

                            if (result_type::kReady == futureActivate.wait_for(std::chrono::seconds(30))) {
                                auto res = futureActivate.get();
                                InfoL << "Activate r: " << static_cast<int32_t>(res.error_code);
                            }
                            else {
                                ErrorL << "Can't Activate";
                            }
                        }
                        else if (cmd_line == "5") {
                            auto futureProcess = araproxy->Finish();

                            if (result_type::kReady == futureProcess.wait_for(std::chrono::seconds(5))) {
                                auto res = futureProcess.get();
                                (void)res;
                                InfoL << "Finish : " << static_cast<int32_t>(res.error_code);
                            }
                            else {
                                InfoL << "Can't Finish";
                            }
                        }
                        else if (cmd_line == "6") {
                            auto futureProcess = araproxy->RevertProcessedSwPackages();

                            if (result_type::kReady == futureProcess.wait_for(std::chrono::seconds(3))) {
                                auto res = futureProcess.get();
                                (void)res;
                                InfoL << "RevertProcessedSwPackages : " << static_cast<int32_t>(res.error_code);
                            }
                            else {
                                InfoL << "Can't RevertProcessedSwPackages";
                            }
                        }
                        else if (cmd_line == "7") {
                            auto futureProcess = araproxy->Rollback();

                            if (result_type::kReady == futureProcess.wait_for(std::chrono::seconds(3))) {
                                auto res = futureProcess.get();
                                (void)res;
                                InfoL << "Rollback : " << static_cast<int32_t>(res.error_code);
                            }
                            else {
                                InfoL << "Can't Rollback";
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
