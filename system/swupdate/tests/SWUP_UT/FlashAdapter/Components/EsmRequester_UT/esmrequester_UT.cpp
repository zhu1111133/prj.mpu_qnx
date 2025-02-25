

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

/// @file         tests/SWUP_IT/otaclient/Components/test_otaclient_function_manager_IT.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       HHI2SGH
/// @version
/// @remarks

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#pragma GCC diagnostic ignored "-Wsign-compare"
#include <gtest/gtest.h>
#pragma GCC diagnostic pop
#include <memory>

#define private public

#include "typesdefine.hpp"
#include "logger.hpp"
#include "consolechannel.hpp"
#include "logcontextcapturer.hpp"
#include "functionmanager.hpp"
#include "message_fun.hpp"
#include "monkey.hpp"
#include "message_security.hpp"
#include "message_ucmm.hpp"
#include "esminterface_proxy.h"
#include "esmrequester.hpp"
#include "jsonpersistence.hpp"

using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::com;
using namespace bosch::bsw::swupdate::per;

namespace com
{
namespace bosch
{
namespace wave3
{
namespace esm
{
namespace proxy
{
std::shared_ptr<EsmInterfaceProxy> EsmInterfaceProxy::m_proxyInstance = nullptr;
}
}
}
}
}

class EsmRequester_Test : public ::testing::Test
{
protected:
    virtual void TearDown()
    {
        STUB;
        delete EsmRequesterTest;
        esmRequesterTest = nullptr;
        m_proxyInstance = nullptr;
    }

    virtual void SetUp()
    {
        STUB;

        ConsoleChannel::Ptr consoleChannel = std::make_unique<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
        Logger::Ptr logger = Logger::get();
        logger->add(consoleChannel);
        logger->setLevel(LogLevel::LTrace);

        Persistence::Ptr persistence = std::make_shared<JsonPersistence>(String("/cache/update/bsw/persist/fla.db"));
        DataMgr::Ptr dataMgr = std::make_shared<DataMgr>(logger);
        ComponentParameterRef parameterRef(logger, persistence, dataMgr);
        esmRequester = new EsmRequester{parameterRef, std::make_unique<Event>(EventId::EventEsmRequester)};

        com::bosch::wave3::esm::proxy::EsmInterfaceProxy::m_proxyInstance =
            std::make_shared<com::bosch::wave3::esm::proxy::EsmInterfaceProxy>();
    }

    // Setting common expected calls
    /// @brief : Defines expected calls for FindService
    void SetExpectationOnFindService(bool f_status = true)
    {
        ara::com::InstanceIdentifier instanceID("1");
        ara::core::Result<std::vector<HandleType>> handles_result{};
        if (f_status)  // expectation set with return value success
        {
            std::vector<HandleType> handlers{HandleType(instanceID)};
            handles_result = std::move(handlers);
            EXPECT_CALL((*com::bosch::wave3::esm::proxy::EsmInterfaceProxy::m_proxyInstance),
                        FindService(instanceID))
                .Times(1)
                .WillOnce(Return(handles_result));
        }
        else  // expectation set with error code
        {
            EXPECT_CALL((*com::bosch::wave3::esm::proxy::EsmInterfaceProxy::m_proxyInstance),
                        FindService(instanceID))
                .Times(1)
                .WillOnce(Return(handles_result));
        }
    }

    EsmRequester* esmRequester;
}

TEST_F(EsmRequester_Test, findService_returnsOneInstance_funcSwitchFwUpdateReq_recvReq)
{
    // set expectation on FindService
    SetExpectationOnFindService();

    std::thread t([this]() {
        InfoL << "funcSwitchFwUpdateReq Start";
        Future<GetReadyOutput> f = daProvider->daGetReady();
        EXPECT_EQ(f.get().status, HTTPStatus::HTTP_OK);
    });

    this_thread::sleep_for(chrono::milliseconds(300));

    Message* msg = new DaGetReadyRes{true};
    msg->setSeqId(1);
    daProvider->daGetReadyRes(*msg);
    WarnL << "daGetReadyRes";
    t.detach();
}