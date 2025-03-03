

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

/// @file         tests/SWUP_UT/test_otaclient_daprovider.cpp
/// @brief
/// @copyright    Robert Bosch GmbH 2022
/// @author       XQU7SGH
/// @version
/// @remarks
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wctor-dtor-privacy"
#pragma GCC diagnostic ignored "-Wsign-compare"
#include <gtest/gtest.h>
#pragma GCC diagnostic pop
#include <memory>

#define private public

#include "daprovider.hpp"
#include "typesdefine.hpp"
#include "logger.hpp"
#include "consolechannel.hpp"
#include "logcontextcapturer.hpp"
#include "jsonpersistence.hpp"

namespace bosch
{
namespace bsw
{
namespace swupdate_ut
{
using namespace bosch::bsw::otaclient;
using namespace bosch::bsw::swupdate::log;
using namespace bosch::bsw::swupdate::com;
using namespace bosch::bsw::swupdate::per;

class DaProvider_Test : public ::testing::Test
{
protected:
    virtual void TearDown()
    {
        STUB;
        delete daProvider;
        daProvider = NULL;
    }

    virtual void SetUp()
    {
        STUB;

        ConsoleChannel::Ptr consoleChannel = std::make_unique<ConsoleChannel>(String("ConsoleChannel"), LogLevel::LInfo);
        Logger::Ptr logger = Logger::get();
        logger->add(consoleChannel);
        logger->setLevel(LogLevel::LTrace);

        Persistence::Ptr persistence = std::make_shared<JsonPersistence>(String("./ota.db"));
        DataMgr::Ptr dataMgr = std::make_shared<DataMgr>(logger);
        ComponentParameterRef parameterRef(logger, persistence, dataMgr);
        daProvider = new DaProvider{parameterRef, std::make_unique<Event>(EventId::EventDaProvider)};
    }

    DaProvider* daProvider;
};

TEST_F(DaProvider_Test, daGetReady_ready)
{
    std::thread t([this]() {
        InfoL << "daGetReady Start";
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

TEST_F(DaProvider_Test, daGetReady_not_ready)
{
    std::thread t([this]() {
        InfoL << "daGetReady Start";
        Future<GetReadyOutput> f = daProvider->daGetReady();
        EXPECT_EQ(f.get().status, HTTPStatus::HTTP_INTERNAL_SERVER_ERROR);
    });

    this_thread::sleep_for(chrono::milliseconds(300));
    Message* msg = new DaGetReadyRes{false};
    msg->setSeqId(2);
    daProvider->daGetReadyRes(*msg);
    WarnL << "daGetReadyRes";
    t.detach();
}

TEST_F(DaProvider_Test, daGetReady_timeout)
{
    std::thread t([this]() {
        InfoL << "daGetReady Start";
        Future<GetReadyOutput> f = daProvider->daGetReady();
        EXPECT_EQ(f.get().status, HTTPStatus::HTTP_INTERNAL_SERVER_ERROR);
    });
    this_thread::sleep_for(chrono::seconds(1));

    Message* msg = new DaGetReadyRes{false};
    msg->setSeqId(3);
    daProvider->daGetReadyRes(*msg);
    WarnL << "daGetReadyRes";
    t.detach();
}

}  // namespace swupdate_ut
}  // namespace bsw
}  // namespace bosch
