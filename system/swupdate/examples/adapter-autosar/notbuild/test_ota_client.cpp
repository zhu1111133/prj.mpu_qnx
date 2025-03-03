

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

/// @file         examples/adapter-autosar/test_ota_client.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       IGE1SZH
/// @version
/// @remarks

#include "ara/runtime.h"
#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"

#include <iostream>
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_common.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_proxy.h"
#include "ara/ucm/vpkgmgr/vehiclepackagemanagement_skeleton.h"
#include "errorcode.hpp"
#include "logcontextcapturer.hpp"
#include "consolechannel.hpp"
#include "fileUtility.hpp"
#include "upgradehistory.hpp"
#include "typesconvert.hpp"

using namespace bosch::bsw;
using bosch::bsw::swupdate::log::ConsoleChannel;
using bosch::bsw::swupdate::log::LogChannel;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::log::LogLevel;
using Proxy = ara::ucm::vpkgmgr::proxy::VehiclePackageManagementProxy;
using Handle = ara::ucm::vpkgmgr::proxy::VehiclePackageManagementProxy::HandleType;
using InstanceId = UInt32;
using PortPath = ara::core::StringView;

using namespace std;
namespace
{
inline bosch::bsw::swupdate::com::UpgradeResultType cmUpgradeResultType2UpgradeResultType(CM_UpgradeResultType cmUpgradeResult)
{
    // we define swupdate::com::UpgradeResultType the same as ucmm_types.hadl, it is ok to cast it directly
    return static_cast<bosch::bsw::swupdate::com::UpgradeResultType>(cmUpgradeResult);
}

inline bosch::bsw::swupdate::com::UpgradeResultVectorType cmUpgradeResultVectorType2UpgradeResultVectorType(const UpgradeResultVectorType& result)
{
    bosch::bsw::swupdate::com::UpgradeResultVectorType v;
    for (auto& it : result) {
        v.push_back(cmUpgradeResultType2UpgradeResultType(it));
    }
    return v;
}

inline bosch::bsw::swupdate::com::OTAUCMStepErrorType uCMStepErrorTypeConvert(const UCMStepErrorType& source)
{
    bosch::bsw::swupdate::com::OTAUCMStepErrorType target{};
    target.Id = source.Id;
    target.SoftwarePackageStep = bosch::bsw::swupdate::utl::enumTypeConvert<SoftwarePackageStepType, bosch::bsw::swupdate::com::OTASoftwarePackageStepType>(source.SoftwarePackageStep);
    target.ReturnedError = source.ReturnedError;
    return target;
}

inline bosch::bsw::swupdate::com::OTACampaignErrorType campaignErrorTypeConvert(const CampaignErrorType& source)
{
    bosch::bsw::swupdate::com::OTACampaignErrorType target{};
    target.CampaignFailure = bosch::bsw::swupdate::utl::enumTypeConvert<CampaignFailureType, bosch::bsw::swupdate::com::OTACampaignFailureType>(source.CampaignFailure);
    target.UCMStepError = uCMStepErrorTypeConvert(source.UCMStepError);
    return target;
}

inline bosch::bsw::swupdate::com::OTAGetHistoryType getHistoryTypeConvert(const GetHistoryType& source)
{
    bosch::bsw::swupdate::com::OTAGetHistoryType target{};
    target.Time = source.Time;
    target.Name = source.Name;
    target.Version = source.Version;
    target.Action = bosch::bsw::swupdate::utl::enumTypeConvert<ActionType, bosch::bsw::swupdate::com::OTAActionType>(source.Action);
    target.Resolution = bosch::bsw::swupdate::utl::enumTypeConvert<ResultType, bosch::bsw::swupdate::com::OTAResultType>(source.Resolution);
    target.FailureError = source.FailureError;
    return target;
}

inline bosch::bsw::swupdate::com::OTAHistoryVectorType historyVectorTypeConvert(const HistoryVectorType& source)
{
    bosch::bsw::swupdate::com::OTAHistoryVectorType target{};
    target.Id = source.Id;
    target.HistoryVector = bosch::bsw::swupdate::utl::vectorTypeConvert<GetHistoryVectorType, bosch::bsw::swupdate::com::OTAGetHistoryVectorType>(source.HistoryVector, &getHistoryTypeConvert);
    return target;
}

inline bosch::bsw::swupdate::com::OTACampaignHistoryType campaignHistoryTypeConvert(const CampaignHistoryType& source)
{
    bosch::bsw::swupdate::com::OTACampaignHistoryType target{};
    target.CampaignError = campaignErrorTypeConvert(source.CampaignError);
    target.HistoryVector = historyVectorTypeConvert(source.HistoryVector);
    return target;
}
}  // namespace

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
    static_cast<void>(ara::Runtime::GetInstance("test_ara_com_ota_client"));  // This function initialises COM-Runtime

    //    InfoL << "Please instance id:";
    //    std::string cmd_id;
    //    getline(cin, cmd_id);

    DebugL << "Init";
    ara::com::InstanceIdentifier l_instance("829");
    // Do a onetime shot to find service
    // auto serviceHandlesResult = Proxy::FindService(l_instance);
    auto serviceHandlesResult = Proxy::FindService(l_instance);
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
                    InfoL << "1.TransferVehiclePackage" << endl;
                    InfoL << "2.GetUpgradeResult" << endl;
                    InfoL << "3.Revert" << endl;
                    InfoL << "4.GetCampaignHistory" << endl;
                    InfoL << "0.exit" << endl;

                    DebugL << "> please input action number:" << endl;
                    try {
                        cout << "> ";
                        getline(cin, cmd_line);
                        if (cmd_line == "1") {
                            const std::string vehiclepkg("/cache/update/ige1szh/temp/vehiclepkg");
                            UInt64 filesize = swupdate::utl::fileGetSize(vehiclepkg.c_str());
                            UInt32 blockCounter = 1;
                            int fd = open(vehiclepkg.c_str(), O_RDONLY);
                            InfoL << "fd: " << fd;
                            if (fd == -1) {
                                ErrorL << "fd == -1";
                                return -1;
                            }
                            ara::core::Future<ara::ucm::vpkgmgr::OutputTransferVehiclePackage> future = araproxy->TransferVehiclePackage(filesize);
                            // wait_for will return immediately once future is ready
                            if (future.wait_for(std::chrono::seconds(20)) == ara::core::future_status::kTimeout) {
                                InfoL << "TransferVehiclePackage() Timeout";
                                return -1;
                            }
                            ara::core::Result<ara::ucm::vpkgmgr::OutputTransferVehiclePackage, ara::core::ErrorCode> result = future.GetResult();
                            if (!result.HasValue()) {
                                // this would terminate the process if it is not an Error
                                const ara::core::ErrorCode& error = result.Error();
                                ErrorL << "TransferVehiclePackage error: " << error;
                                return -1;
                            }
                            const ara::ucm::vpkgmgr::OutputTransferVehiclePackage& out = result.Value();

                            /* TransferData */
                            {
                                InfoL << "Use ServiceInterface TransferData().";
                                //const int BUF_SIZE = payloadSize;
                                char* buf = new char[payloadSize];
                                //char buf[BUF_SIZE] = {0};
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
                                    ara::core::Future<ara::ucm::vpkgmgr::OutputTransferData> future = araproxy->TransferData(out.transfer_id, vec, blockCounter);
                                    // wait_for will return immediately once future is ready
                                    if (future.wait_for(std::chrono::seconds(20)) == ara::core::future_status::kTimeout) {
                                        ErrorL << "TransferDataTimeout";
                                        return -1;
                                    }
                                    ara::core::Result<ara::ucm::vpkgmgr::OutputTransferData, ara::core::ErrorCode> result = future.GetResult();
                                    if (!result.HasValue()) {
                                        // this would terminate the process if it is not an Error
                                        const ara::core::ErrorCode& error = result.Error();
                                        ErrorL << "TransferData error: " << error;
                                        return -1;
                                    }
                                    else {
                                        const ara::ucm::vpkgmgr::OutputTransferData& out = result.Value();
                                        if (out.error_code != ApplicationErrorType::Ok) {
                                            ErrorL << "TransferData error: " << (int)out.error_code << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
                                            return -1;
                                        }
                                    }
                                    InfoL << "----- blockCounter -----" << blockCounter;
                                }
                                delete[] buf;
                            }

                            /* TransferExit */
                            {
                                InfoL << "Use ServiceInterface TransferExit().";
                                ara::core::Future<ara::ucm::vpkgmgr::OutputTransferExit> future = araproxy->TransferExit(out.transfer_id);
                                // wait_for will return immediately once future is ready
                                if (future.wait_for(std::chrono::seconds(20)) == ara::core::future_status::kTimeout) {
                                    ErrorL << "TransferExit Timeout";
                                    return -1;
                                }
                                ara::core::Result<ara::ucm::vpkgmgr::OutputTransferExit, ara::core::ErrorCode> result = future.GetResult();
                                if (!result.HasValue()) {
                                    // this would terminate the process if it is not an Error
                                    const ara::core::ErrorCode& error = result.Error();
                                    ErrorL << "transferExit error: " << error;
                                    return -1;
                                }
                                else {
                                    const ara::ucm::vpkgmgr::OutputTransferExit& out = result.Value();
                                    if (out.error_code != ApplicationErrorType::Ok) {
                                        InfoL << "TransferExit error: " << (int)out.error_code << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
                                        return -1;
                                    }
                                }
                            }
                        }
                        else if (cmd_line == "2") {
                            ara::core::Future<ara::ucm::vpkgmgr::OutputGetUpgradeResult> future = araproxy->GetUpgradeResult();
                            if (result_type::kReady == future.wait_for(std::chrono::seconds(3))) {
                                ara::core::Result<ara::ucm::vpkgmgr::OutputGetUpgradeResult, ara::core::ErrorCode> result = future.GetResult();
                                if (!result.HasValue()) {
                                    // this would terminate the process if it is not an Error
                                    const ara::core::ErrorCode& error = result.Error();
                                    ErrorL << "GetUpgradeResult error: " << error;
                                }
                                else {
                                    const ara::ucm::vpkgmgr::OutputGetUpgradeResult& out = result.Value();
                                    swupdate::com::UpgradeResultVectorType currentUpgradeVec = cmUpgradeResultVectorType2UpgradeResultVectorType(out.result);
                                    InfoL << currentUpgradeVec;
                                }
                            }
                            else {
                                ErrorL << "Can't GetUpgradeResult";
                            }
                        }
                        else if (cmd_line == "3") {
                            ara::core::Future<ara::ucm::vpkgmgr::OutputRevert> future = araproxy->Revert();
                            // wait_for will return immediately once future is ready
                            if (future.wait_for(std::chrono::seconds(30 * 60)) == ara::core::future_status::kReady) {
                                ara::core::Result<ara::ucm::vpkgmgr::OutputRevert, ara::core::ErrorCode> result = future.GetResult();
                                if (!result.HasValue()) {
                                    // this would terminate the process if it is not an Error
                                    const ara::core::ErrorCode& error = result.Error();
                                    ErrorL << "Revert no value error: " << error;
                                }
                                else {
                                    const ara::ucm::vpkgmgr::OutputRevert& out = result.Value();
                                    if (out.error_code != ApplicationErrorType::Ok) {
                                        ErrorL << " Revert error: " << (int)out.error_code << " " << static_cast<swupdate::com::ErrorCode>(out.error_code);
                                    }
                                    else {
                                        InfoL << "Revert OK";
                                    }
                                }
                            }
                            else {
                                ErrorL << "Revert Timeout(30 minutes)";
                            }
                        }
                        else if (cmd_line == "4") {
                            InfoL << "calling GetCampaignHistory";
                            ara::core::Future<ara::ucm::vpkgmgr::OutputGetCampaignHistory> future = araproxy->GetCampaignHistory(0, 0);
                            // wait_for will return immediately once future is ready
                            if (future.wait_for(std::chrono::seconds(20)) == ara::core::future_status::kTimeout) {
                                ErrorL << __func__ << " Timeout";
                                return -1;
                            }
                            ara::core::Result<ara::ucm::vpkgmgr::OutputGetCampaignHistory, ara::core::ErrorCode> result = future.GetResult();
                            if (result.HasValue()) {
                                InfoL << "GetCampaignHistory has value";
                                const ara::ucm::vpkgmgr::OutputGetCampaignHistory& out = result.Value();
                                swupdate::com::OTACampaignHistoryType history = campaignHistoryTypeConvert(out.CampaignHistory);
                                for (const auto& it : history.HistoryVector.HistoryVector) {
                                    InfoL << "error code: " << static_cast<swupdate::com::ErrorCode>(it.FailureError);
                                }
                            }
                            else {
                                // this would terminate the process if it is not an Error
                                const ara::core::ErrorCode& error = result.Error();
                                swupdate::com::ErrorCode resCode = static_cast<swupdate::com::ErrorCode>(error.Value());
                                ErrorL << "GetCampaignHistory no value error: " << static_cast<UInt16>(resCode) << " " << resCode;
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
