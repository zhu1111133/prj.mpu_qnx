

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

/// @file         examples/adapter-autosar/test_eth_upgrade.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

/* include generated proxy-skeletons and impl_types*/
#include "com/bosch/wave3/esm/esminterface_proxy.h"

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
#include "typesdefine.hpp"
#include "logcontextcapturer.hpp"
#include "sourcelocation.hpp"
#include "consolechannel.hpp"
#include "oncetoken.hpp"
#include "threadhelper.hpp"
#include "logwrapper.hpp"
#include "filechannel.hpp"

#include <vector>
#include <functional>
#include <string>

using namespace std;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::utl;
using namespace bosch::bsw;
using com::bosch::wave3::esm::OutputGetSwitchFwUpdateState;

inline std::ostringstream& operator<<(std::ostringstream& out, const FwUpdateState& fwUpdateState)
{
    static Map<FwUpdateCode, String> strCodeMap =
        {
            {FwUpdateCode::NORMAL, "NORMAL"},
            {FwUpdateCode::IN_PROGRESS, "IN_PROGRESS"},
            {FwUpdateCode::COMPLETE_WAIT_FOR_REBOOT, "COMPLETE_WAIT_FOR_REBOOT"},
            {FwUpdateCode::FW_FILE_NOT_FOUND, "FW_FILE_NOT_FOUND"},
            {FwUpdateCode::FW_FILE_OPERATION_ERROR, "FW_FILE_OPERATION_ERROR"},
            {FwUpdateCode::FW_FILE_READ_ERROR, "FW_FILE_READ_ERROR"},
            {FwUpdateCode::FW_FILE_SIZE_ERROR, "FW_FILE_SIZE_ERROR"},
            {FwUpdateCode::GENERIC_ERROR, "GENERIC_ERROR"}};
    out << strCodeMap[fwUpdateState.state] << " ";
    out << static_cast<std::uint32_t>(fwUpdateState.percent) << "%";
    return out;
}

int main()
{
    ara::core::Result<void> rt{ara::core::Initialize()};

    if (rt.HasValue() == false) {
        cout << "Initialize failed" << endl;
        return -1;
    }

    LogChannel::Ptr logChannel = make_shared<ConsoleChannel>("aaa", LogLevel::LError);
    FileChannel::Ptr filechannel = make_shared<FileChannel>("filechannel", "./test.log");

    Logger::get()->add(logChannel);
    Logger::get()->add(filechannel);
    Logger::get()->setLevel(LogLevel::LDebug);

    ThreadHelper::setThreadName("test_log");

    ara::exec::ExecutionClient exec_client;
    static_cast<void>(ara::Runtime::GetInstance("test_enter_bootloader"));  // This function initialises COM-Runtime

    ara::com::InstanceIdentifier l_instance("1");
    // Do a onetime shot to find service
    auto serviceHandlesResult = com::bosch::wave3::esm::proxy::EsmInterfaceProxy::FindService(l_instance);
    if (serviceHandlesResult.HasValue()) {
        // Take the service that was found first
        auto serviceHandles = serviceHandlesResult.Value();

        if (0 != serviceHandles.size()) {
            InfoL << "Service found size:" << serviceHandles.size() << endl;

            static auto araproxy = std::unique_ptr<com::bosch::wave3::esm::proxy::EsmInterfaceProxy>(new com::bosch::wave3::esm::proxy::EsmInterfaceProxy(serviceHandles[0U]));
            if (araproxy != nullptr) {
                std::string cmd_line;
                while (std::cin.good()) {
                    InfoL << "1.read ethernet firmware version" << endl;
                    InfoL << "2.read upgrade state" << endl;
                    InfoL << "3.start upgrade" << endl;
                    InfoL << "0.exit" << endl;

                    DebugL << "> please input action number:" << endl;
                    try {
                        std::cout << "> ";
                        getline(std::cin, cmd_line);
                        if (cmd_line == "1") {
                            auto futureVersion = araproxy->GetEsmSwitchFwVersion();
                            if (result_type::kReady == futureVersion.wait_for(std::chrono::seconds(3))) {
                                auto result = futureVersion.GetResult();
                                if (result) {
                                    auto res = result.Value();
                                    InfoL << "GetEsmSwitchFwVersion: " << res.switchFwVer;
                                }
                                else {
                                    InfoL << "Can't GetEsmSwitchFwVersion";
                                }
                            }
                            else {
                                InfoL << "Can't GetEsmSwitchFwVersion";
                            }
                        }
                        else if (cmd_line == "2") {
                            auto futureUpdateState = araproxy->GetSwitchFwUpdateState();
                            if (result_type::kReady == futureUpdateState.wait_for(std::chrono::seconds(3))) {
                                auto result = futureUpdateState.GetResult();
                                if (result) {
                                    auto res = result.Value();
                                    InfoL << "GetSwitchFwUpdateState: " << res.updateState;
                                }
                                else {
                                    InfoL << "Can't GetSwitchFwUpdateState";
                                }
                            }
                            else {
                                InfoL << "Can't GetSwitchFwUpdateState";
                            }
                        }
                        else if (cmd_line == "3") {
                            std::string firmwarepath{""};
                            DebugL << "> please input firmware path:" << endl;
                            std::cout << "> ";
                            getline(std::cin, firmwarepath);
                            araproxy->SwitchFwUpdate(firmwarepath);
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
