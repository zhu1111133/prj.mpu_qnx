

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

/// @file         examples/adapter-autosar/test_ara_diag_uds_client.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks
#include "ara/runtime.h"
#include "ara/core/initialization.h"
#include "ara/exec/execution_client.h"
#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/servicehandler/servicehandler_proxy.h"

#include <iostream>
#include <fstream>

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
using namespace bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::proxy;
using namespace std;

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
    // 可以统一设置log等级，也可以单独设置log等级
    Logger::get()->setLevel(LogLevel::LDebug);

    ThreadHelper::setThreadName("test_log");

    ara::exec::ExecutionClient exec_client;
    static_cast<void>(ara::Runtime::GetInstance("test_ara_uds_client"));  // This function initialises COM-Runtime

    ara::core::InstanceSpecifier l_instance("Exe_OTAClient/Exe_OTAClient_RootSwComponent/Diag_SWC/PP_Data_Transfer");
    // Do a onetime shot to find service

    auto serviceHandlesResult = ServiceHandlerProxy::FindService(l_instance);
    if (serviceHandlesResult.HasValue()) {
        // Take the service that was found first
        auto serviceHandles = serviceHandlesResult.Value();

        if (0 != serviceHandles.size()) {
            cout << "Service found size:" << serviceHandles.size() << endl;
            std::unique_ptr<ServiceHandlerProxy> araproxy = std::unique_ptr<ServiceHandlerProxy>(new ServiceHandlerProxy(serviceHandles[0]));
            {
                bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ByteVectorType data{0x36, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
                auto type = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType::GenericService;
                bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ByteVectorType data2{};
                bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfoType{1};

                auto result = araproxy->process(data, type, data, metaInfoType);
                auto res = result.get();
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
        }
    }
    return 0;
}
