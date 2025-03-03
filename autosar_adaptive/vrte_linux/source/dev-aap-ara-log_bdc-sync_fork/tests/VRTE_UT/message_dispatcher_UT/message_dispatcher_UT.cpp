//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "dlt/dlt_user_shared.h"

#define private public
#include "ipc/message_dispatcher.h"
#undef private

#include "ipc/mocks/i_log_transport_mock.h"
#include "mocks/i_message_handler_mock.h"

using bosch::vrte::log::IMessageHandler;
using bosch::vrte::log::MessageHandlerMock;
using bosch::vrte::log::dlt::ILogTransportAppCtrl;
using bosch::vrte::log::dlt::LogTransportMock;
using bosch::vrte::log::dlt::MessageDispatcher;

using testing::_;
using testing::DoAll;
using testing::HasSubstr;
using testing::Return;
using testing::internal::CaptureStderr;
using testing::internal::GetCapturedStderr;

bool g_keep_running = true;
bool g_abort = false;

TEST(MessageDispatcher_UT, Ctor_DefaultConstruction_Succeeds) {
    MessageDispatcher md{};
    std::ignore = md;
    SUCCEED();
}

TEST(MessageDispatcher, RegisterHandler_Succeeds) {
    MessageDispatcher md{};
    auto mh = new MessageHandlerMock{};
    auto umh = std::unique_ptr<IMessageHandler>(mh);
    md.RegisterHandler(5, std::move(umh));
    EXPECT_EQ(md.handler_.size(), 1);
}

ACTION(SetId) {
    auto msg = static_cast<std::uint32_t*>(arg0);
    *msg = 7;
}

TEST(MessageDispatcher, Dispatch_WithValidTransportAndHandler_Succeeds) {
    testing::internal::CaptureStderr();
    MessageDispatcher md{};
    auto mh = new MessageHandlerMock{};
    md.handler_.emplace(7, std::unique_ptr<IMessageHandler>(mh));

    LogTransportMock lt{};
    EXPECT_CALL(lt, Read(_, sizeof(std::uint32_t), _))
        .WillOnce(DoAll(SetId(), Return(ILogTransportAppCtrl::State::ACQUIRED)));
    EXPECT_CALL(*mh, Handle(_, _));
    md.Dispatch(&lt, g_keep_running);
    std::string capture = testing::internal::GetCapturedStderr();
    ASSERT_TRUE(capture.find("transport is nullptr!") == std::string::npos);
    ASSERT_TRUE(capture.find("No handler for  DLT User Control Message with ID") == std::string::npos);
}

TEST(MessageDispatcher, Dispatch_no_assoc_id) {
    MessageDispatcher md{};
    LogTransportMock lt{};
    EXPECT_CALL(lt, Read(_, sizeof(std::uint32_t), _))
        .WillOnce(DoAll(SetId(), Return(ILogTransportAppCtrl::State::ACQUIRED)));
    md.Dispatch(&lt, g_keep_running);
}

TEST(MessageDispatcher, Dispatch_abort) {
    MessageDispatcher md{};
    auto mh = new MessageHandlerMock{};
    md.handler_.emplace(7, std::unique_ptr<IMessageHandler>(mh));

    LogTransportMock lt{};
    EXPECT_CALL(lt, Read(_, sizeof(std::uint32_t), _))
        .WillOnce(DoAll(SetId(), Return(ILogTransportAppCtrl::State::ACQUIRED)));
    md.Dispatch(&lt, g_abort);
    SUCCEED();
}

TEST(MessageDispatcher, Dispatch_WithInvalidTransport_LogsError) {
    testing::internal::CaptureStderr();
    MessageDispatcher md{};
    bool keep_running = false;
    md.Dispatch(nullptr, keep_running);
    ASSERT_TRUE(testing::internal::GetCapturedStderr().find("transport is nullptr!") != std::string::npos);
}

TEST(MessageDispatcher, Dispatch_ReportsError_TransportIsNullPtr) {
    // Arrange
    MessageDispatcher md{};
    CaptureStderr();

    // Act
    md.Dispatch(nullptr, g_keep_running);

    // Assert
    EXPECT_THAT(GetCapturedStderr(), HasSubstr("transport is nullptr"));
}
