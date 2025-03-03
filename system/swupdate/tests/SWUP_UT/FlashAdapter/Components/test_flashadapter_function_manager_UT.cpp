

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

#include <thread>
#include <chrono>
#include "typesdefine.hpp"
#include "logger.hpp"
#include "consolechannel.hpp"
#include "logcontextcapturer.hpp"
#include "functionmanager.hpp"
#include "message_fun.hpp"
#include "monkey.hpp"
#include "common_type.hpp"
#include "message_eth.hpp"
#include "componentParameterRef.hpp"
#include "com/bosch/wave3/esm/esminterface_proxy.h"
#include "jsonpersistence.hpp"

using namespace bosch::bsw::flashadapter;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::com;
using namespace bosch::bsw::swupdate::per;

class EsmTester : public EventService
{
public:
    using Ptr = std::unique_ptr<EsmTester>;

    EsmTester(ComponentParameterRef& paraRef, Event::Ptr eventPtr)
        : EventService(std::move(eventPtr))
        , m_paraRef{paraRef}
    {
        registerEventCallback(MsgId::kEthFWStartUpdate,
                              [this](Message& msg) {
                                  WarnL << "kEthFWStartUpdate : ";
                              });

        registerEventCallback(MsgId::kEthFWResultRead,
                              [this](Message& msg) {
                                  WarnL << "kEthFWResultRead : ";
                                  getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager,
                                                       std::make_unique<EthFWResultReadRes>(static_cast<EthFWResultReadRes::UpdateCode>(m_UpdateState.state), m_UpdateState.percent));
                              });

        registerEventCallback(MsgId::kFuncEthEfuseStsReadReq,
                              [this](Message& msg) {
                                  WarnL << "kFuncEthEfuseStsReadReq : ";
                                  getEvent().sendEvent(kNewSeqId, EventId::EventFunctionManager,
                                                       std::make_unique<EthFuseStatusReadRes>(static_cast<bosch::bsw::flashadapter::EfuseStatus>(m_efuseStatus), true));
                              });
    }

    FwUpdateState m_UpdateState;
    bosch::bsw::flashadapter::EfuseStatus m_efuseStatus;

private:
    ComponentParameterRef& m_paraRef;
};

class FunctionManager_Test : public ::testing::Test
{
public:
    virtual void TearDown()
    {
        STUB;

        functionManager->stop();
        functionManager.reset();

        esmtester->stop();
        esmtester.reset();

        delete parameterRef;
    }

    virtual void SetUp()
    {
        STUB;
        ConsoleChannel::Ptr consoleChannel = std::make_unique<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
        logger = Logger::get();
        logger->add(consoleChannel);
        logger->setLevel(LogLevel::LTrace);

        persistence = std::make_shared<JsonPersistence>(String("./fla.db"));
        dataMgr = std::make_shared<DataMgr>(logger);
        parameterRef = new ComponentParameterRef{logger, persistence, dataMgr};

        esmtester = std::make_unique<EsmTester>(*parameterRef, std::make_unique<Event>(EventId::EventEsmRequester));
        esmtester->start();

        functionManager = std::make_unique<FunctionManager>(*parameterRef, std::make_unique<Event>(EventId::EventFunctionManager));
        functionManager->start();

    }
    ComponentParameterRef* parameterRef{nullptr};
    Logger::Ptr logger{nullptr};
    FunctionManager::Ptr functionManager{nullptr};
    EsmTester::Ptr esmtester{nullptr};
    DataMgr::Ptr dataMgr{nullptr};
    Persistence::Ptr persistence;
};