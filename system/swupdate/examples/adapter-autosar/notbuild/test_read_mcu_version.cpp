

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

/// @file         examples/adapter-autosar/test_read_mcu_version.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2023
/// @author       XQU7SGH
/// @version
/// @remarks

/* include generated proxy-skeletons and impl_types*/
#include "com/bosch/wave3/einc/eincinterface_proxy.h"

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

constexpr const uint8_t INVALID_VALUE_FF = 0xFFuL;

static constexpr const uint8_t EINC_MSGID_INDEX = 0x00uL;
static constexpr const uint8_t MSG_PAYLOAD_BYTE1 = 0x01uL;
static constexpr const uint8_t MSG_PAYLOAD_BYTE2 = 0x02uL;
static constexpr const uint8_t MSG_PAYLOAD_START_INDEX = 0x01uL;

constexpr const uint8_t NODE_IS_MASTER_SOC = 0x01uL;
constexpr const uint8_t NODE_IS_MASTER_MCU = 0x02uL;
constexpr const uint8_t NODE_IS_SLAVE_SOC = 0x03uL;
constexpr const uint8_t NODE_IS_SLAVE_MCU = 0x04uL;

// msg id
const uint8_t READ_DID_REQUEST = 0;
const uint8_t READ_DID_RESPONSE = 1;
const uint8_t WRITE_DID_REQUEST = 2;
const uint8_t WRITE_DID_RESPONSE = 3;
const uint8_t ROUTINE_START_REQUEST = 4;
const uint8_t ROUTINE_STOP_REQUEST = 5;
const uint8_t ROUTINE_RESULT_REQUEST = 6;
const uint8_t EVENT_STATUS_REPORT = 7;
const uint8_t FID_STATUS_REPORT = 8;
const uint8_t FSI_EVENT_STATUS_REPORT = 9;
const uint8_t FSI_FID_STATUS_REPORT = 10;
const uint8_t ROUTINE_START_RESPONSE = 11;
const uint8_t ROUTINE_STOP_RESPONSE = 12;
const uint8_t ROUTINE_RESULT_RESPONSE = 13;
const uint8_t GENERAL_EVENT_MESSAGE = 14;
const uint8_t RB_SEC_SEED_REQUEST = 16;
const uint8_t RB_SEC_SEED_RESPONSE = 17;
const uint8_t RB_SEC_VERIFY_REQUEST = 18;
const uint8_t RB_SEC_VERIFY_RESPONSE = 19;

enum EINCMsgType : uint8_t
{
    GENERAL_MESSAGE = 0x00uL,
    REQUEST_MESSAGE = 0x01uL,
    RESPONSE_MESSAGE = 0x02uL,
    MESSAGE_TYPE_MAX
};

enum EINCMsgSendType : uint8_t
{
    SEND_SYNC = 0x00uL,
    SEND_ASYNC = 0x01uL,
};

enum EINCMsgID : uint8_t
{
    LCM_COMMON_MSG_CAT_VERSION = 0x01uL,
    LCM_COMMON_MSG_HEART_BEAT = 0x3FuL,
    LCM_MSGID_REQUEST_SHUTDOWN = 0x40uL,   // MCU->soc
    LCM_MSGID_RESPONSE_SHUTDOWN = 0x80uL,  // SOC->MCU
    LCM_MSGID_REQUEST_RESET = 0x43uL,
    LCM_MSGID_REQUEST_ENTRY_BOOT = 0x44uL,
    LCM_MSGID_HANDLE_EVENT_SYNC = 0x4AuL,
    LCM_MSGID_RESPONSE_RESET = 0x83uL,
    LCM_MSGID_RESPONSE_ENTRY_BOOT = 0x84uL,
};

/*
 *const uint8_t TARGET_NODE_MASTER_SOC = 1;
  const uint8_t TARGET_NODE_MASTER_MCU = 2;
  const uint8_t TARGET_NODE_SLAVE_SOC = 3;
  const uint8_t TARGET_NODE_SLAVE_MCU = 4;
 */
enum EINCDomain : int
{
    DOMAIN_MASTER_SOC = 0x01uL,
    DOMAIN_MASTER_MCU = 0x02uL,
    DOMAIN_SLAVE_SOC = 0x03uL,
    DOMAIN_SLAVE_MCU = 0x04uL,
    DOMAIN_RESERVED
};

enum EINCMsgLenDef : uint8_t
{
    EINC_MSG_ID_LEN = 0x01uL,
    EINC_LCM_MAX_PAYLOAD_LEN = 0x16uL,
};

enum EINCMsg_ResetType : uint8_t
{
    UNDEFINED_RESET = 0x00uL,
    HARD_RESET = 0x01uL,
    KEY_OFF_ON_RESET = 0x02uL,
    SOFTWARE_RESET = 0x03uL,
    RESET_RESERVED = 0xFFuL
};

using namespace std;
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
    static_cast<void>(ara::Runtime::GetInstance("test_read_mcu_version"));  // This function initialises COM-Runtime

    ara::com::InstanceIdentifier l_instance("105");
    // Do a onetime shot to find service
    auto serviceHandlesResult = com::bosch::wave3::einc::proxy::EincInterfaceProxy::FindService(l_instance);
    if (serviceHandlesResult.HasValue()) {
        // Take the service that was found first
        auto serviceHandles = serviceHandlesResult.Value();

        if (0 != serviceHandles.size()) {
            InfoL << "Service found size:" << serviceHandles.size() << endl;

            static auto araproxy = std::unique_ptr<com::bosch::wave3::einc::proxy::EincInterfaceProxy>(new com::bosch::wave3::einc::proxy::EincInterfaceProxy(serviceHandles[0U]));
            if (araproxy != nullptr) {
                araproxy->EventIncData.Subscribe(1);
                araproxy->EventIncData.SetReceiveHandler([&]() {
                    auto result = araproxy->EventIncData.GetNewSamples(
                        [&](const ara::com::SamplePtr<const IncData> l_samples) {
                            InfoL << "origin : " << std::to_string(static_cast<std::uint32_t>((*l_samples).origin))
                                  << ", channel : " << (*l_samples).channel
                                  << ", msg_status : " << std::to_string(static_cast<std::uint32_t>((*l_samples).msg_status))
                                  << ", msg_id : " << std::to_string(static_cast<std::uint32_t>((*l_samples).msg_id))
                                  << ", msg size : " << std::to_string(static_cast<std::uint32_t>((*l_samples).msg_data.size()));

                            switch ((*l_samples).msg_id) {
                            case READ_DID_RESPONSE: {
                                uint16_t id = static_cast<uint16_t>(((*l_samples).msg_data[0] << 8) | (*l_samples).msg_data[1]);
                                std::vector<uint8_t> dt((*l_samples).msg_data.begin() + 2, (*l_samples).msg_data.end());
                                DebugL << "id " << id;
                                std::stringstream ss;
                                for (const auto& item : dt) {
                                    ss << item;
                                }
                                DebugL << "data :" << ss.str();

                                break;
                            }
                            case GENERAL_EVENT_MESSAGE: {
                                break;
                            }
                            default:
                                break;
                            }
                        });

                    if (!result.HasValue()) {
                        InfoL << "error: No EINC data received!";
                    }
                });

                araproxy->EventIncStatus.Subscribe(1);
                araproxy->EventIncStatus.SetReceiveHandler([&]() {
                    auto result = araproxy->EventIncStatus.GetNewSamples(
                        [&](const ara::com::SamplePtr<const IncStatus> l_samples) {
                            // log the inc status
                            InfoL << "Received EINC status : " << l_samples->inc_status;
                        });

                    if (!result.HasValue()) {
                        InfoL << "error: No EINC status received!";
                    }
                });

                auto reqMaster_version = [&] {
                    std::vector<uint8_t> send_vector;
                    send_vector.clear();
                    std::uint16_t read_master_mcu_version = 0xFD01;

                    send_vector.push_back((std::uint8_t)(read_master_mcu_version >> 8));
                    send_vector.push_back((std::uint8_t)((read_master_mcu_version & 0xff)));
                    DebugL << "reqMaster_version";
                    araproxy->MethodSendIncDataAsync(DOMAIN_MASTER_MCU, "Diagnostic", READ_DID_REQUEST, std::move(send_vector));
                };

                auto reqSlave_version = [&] {
                    std::vector<uint8_t> send_vector;
                    send_vector.clear();
                    std::uint16_t read_master_mcu_version = 0xFD02;

                    send_vector.push_back((std::uint8_t)(read_master_mcu_version >> 8));
                    send_vector.push_back((std::uint8_t)((read_master_mcu_version & 0xff)));
                    DebugL << "reqSlave_version";
                    araproxy->MethodSendIncDataAsync(DOMAIN_SLAVE_MCU, "Diagnostic", READ_DID_REQUEST, std::move(send_vector));
                };

                std::string cmd_line;
                while (cin.good()) {
                    InfoL << "1.read Master MCU Version" << endl;
                    InfoL << "2.read Slave MCU Version" << endl;
                    InfoL << "0.exit" << endl;

                    DebugL << "> please input action number:" << endl;
                    try {
                        cout << "> ";
                        getline(cin, cmd_line);

                        if (cmd_line == "1") {
                            reqMaster_version();
                        }
                        else if (cmd_line == "2") {
                            reqSlave_version();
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
