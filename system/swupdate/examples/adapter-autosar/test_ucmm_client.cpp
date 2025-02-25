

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
#include "ara/ucm/pkgmgr/packagemanagement_proxy.h"
#include "ara/ucm/pkgmgr/packagemanagement_common.h"
#include "ara/ucm/pkgmgr/packagemanagement_skeleton.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_common.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_proxy.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_skeleton.h"
#include "logcontextcapturer.hpp"
#include "consolechannel.hpp"
#include "commonconst.hpp"
#include <sys/param.h>
#include <stdlib.h>
#include <libgen.h>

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
char* progname;

void usage()
{
    printf("Usage: %s [-p payload] [-i num]\n",
           progname);
    printf("-p: payload size.\n");
    printf("-i: service id.\n");
    printf("-s: stress test cycle num.\n");
    exit(-1);
}

ara::core::Future<ara::ucm::pkgmgr::OutputTransferData> tryTransferData(std::shared_ptr<Proxy> araproxy, const TransferIdType& softwarePackageId, const ByteVectorType& dataBlock, UInt64 blockCounter, UInt16 tryNum)
{
    ara::core::Future<ara::ucm::pkgmgr::OutputTransferData> future{};
    while (tryNum > 0) {
        // wait_for will return immediately once future is ready
        future = araproxy->TransferData(softwarePackageId, dataBlock, blockCounter);
        if (future.wait_for(std::chrono::seconds(20)) == ara::core::future_status::kTimeout) {
            InfoL << " TransferData Timeout ";
            InfoL << "try resend block counter " << blockCounter;
            sleep(5);
        }
        else {
            return future;
        }
        tryNum--;
    }
    return future;
}

int transferData(std::shared_ptr<Proxy> araproxy, int payloadSize)
{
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
    // const std::string zip_path("/cache/update/alan/swp/nv/MasterSoc/app_1.zip");
    const std::string zip_path("/ota/app_1");
    int fd = open(zip_path.c_str(), O_RDONLY);
    InfoL << "fd: " << fd;
    if (fd == -1) {
        ErrorL << "fd == -1";
        return -1;
    }
    //const int BUF_SIZE = payloadSize;
    char* buf = new char[payloadSize];
    //char buf[BUF_SIZE] = {0};
    int index = ota_const::INIT_BLOCK_COUNTER;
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

        //auto data = araproxy->TransferData(res.transfer_id, vec, index++);
        auto data = tryTransferData(araproxy, res.transfer_id, vec, index++, 3);
        //if (result_type::kReady == data.wait_for(std::chrono::seconds(10))) {
        if (data.valid()) {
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
    return 0;
}

int processSwPackage(std::shared_ptr<Proxy> araproxy)
{
    TransferIdType transferIdType;
    auto futureProcess = araproxy->ProcessSwPackage(transferIdType);

    if (result_type::kReady == futureProcess.wait_for(std::chrono::seconds(20 * 60))) {
        auto res = futureProcess.get();
        (void)res;
        InfoL << "ProcessSwPackage ok";
        return 0;
    }
    else {
        InfoL << "ProcessSwPackage timeout";
        return -1;
    }
}

int getHistory(std::shared_ptr<Proxy> araproxy, UInt64 startTime, UInt64 endTime)
{
    CampaignHistoryType campaignHistory;
    ara::core::Future<ara::ucm::pkgmgr::OutputGetHistory> future = araproxy->GetHistory(startTime, endTime);
    if (future.wait_for(std::chrono::seconds(20)) == ara::core::future_status::kTimeout) {
        ErrorL << "Timeout at " << __func__ << ":" << __LINE__;
        return -1;
    }
    ara::core::Result<ara::ucm::pkgmgr::OutputGetHistory, ara::core::ErrorCode> result = future.GetResult();
    if (result.HasValue()) {
        GetHistoryVectorType ucmHistory = result.Value().history;
        campaignHistory.HistoryVector.HistoryVector.insert(campaignHistory.HistoryVector.HistoryVector.end(), ucmHistory.begin(), ucmHistory.end());
        for (auto it : campaignHistory.HistoryVector.HistoryVector) {
            InfoL << "history FailureError: " << it.FailureError;
        }
    }
    else {
        // this would terminate the process if it is not an Error
        const ara::core::ErrorCode& error = result.Error();
        ErrorL << "GetHistory no value error: " << error;
        return -1;
    }
    InfoL << "GetHistory ok ";
    return 0;
}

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
    int stress = 0;
    while ((c = getopt(argc, argv, "p:i:s:")) != -1) {
        switch (c) {
        case 'p':
            payloadSize = std::stoi(optarg);
            break;
        case 'i':
            instanceId = optarg;
            break;
        case 's':
            stress = std::stoi(optarg);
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

    //    InfoL << "Please instance id:";
    //    std::string cmd_id;
    //    getline(cin, cmd_id);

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
                    InfoL << "1.TransferData(including Start and Exit phases)" << endl;
                    InfoL << "2.GetSwProcessProgress" << endl;
                    InfoL << "3.ProcessSwPackage" << endl;
                    InfoL << "4.Activate" << endl;
                    InfoL << "5.Finish" << endl;
                    InfoL << "6.GetId" << endl;
                    InfoL << "7.stress test TransferData and ProcessSwPackage";
                    InfoL << "8.GetHistory";
                    InfoL << "0.exit" << endl;

                    DebugL << "> please input action number:" << endl;
                    try {
                        cout << "> ";
                        getline(cin, cmd_line);
                        if (cmd_line == "1") {
                            int result = transferData(araproxy, payloadSize);
                            if (result != 0) {
                                return -1;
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
                        else if (cmd_line == "3") {
                            processSwPackage(araproxy);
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
                            auto futureFinish = araproxy->Finish();

                            if (result_type::kReady == futureFinish.wait_for(std::chrono::seconds(30))) {
                                auto res = futureFinish.get();
                                InfoL << "Finish r: " << static_cast<int32_t>(res.error_code);
                            }
                            else {
                                ErrorL << "Can't Finish";
                            }
                        }
                        else if (cmd_line == "6") {
                            ara::core::Future<ara::ucm::pkgmgr::OutputGetId> future = araproxy->GetId();
                            // wait_for will return immediately once future is ready
                            if (future.wait_for(std::chrono::seconds(20)) == ara::core::future_status::kTimeout) {
                                ErrorL << "Timeout at " << __func__ << ":" << __LINE__ << ", could not get ucmid for instance ";
                                return false;
                            }

                            ara::core::Result<ara::ucm::pkgmgr::OutputGetId, ara::core::ErrorCode> result = future.GetResult();
                            if (result.HasValue()) {
                                UCMIdentifierType id = result.Value().get_id;
                                InfoL << "ucm id: " << id;
                            }
                            else {
                                const ara::core::ErrorCode& error = result.Error();
                                ErrorL << "GetId() error: " << error;
                                return false;
                            }
                        }
                        else if (cmd_line == "7") {
                            for (int i = 0; i < stress; i++) {
                                InfoL << "cycle " << i;
                                int result = transferData(araproxy, payloadSize);
                                if (result == 0) {
                                    result = processSwPackage(araproxy);
                                }
                                if (result != 0) {
                                    break;
                                }
                                sleep(10);
                            }
                        }
                        else if (cmd_line == "8") {
                            int result = getHistory(araproxy, 0, 0);
                            if (result != 0) {
                                break;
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
