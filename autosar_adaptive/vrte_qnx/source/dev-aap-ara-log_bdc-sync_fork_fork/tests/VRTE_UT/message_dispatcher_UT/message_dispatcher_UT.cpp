//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2022-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================
#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "ipc/mocks/i_log_transport_mock.h"
#include "mocks/i_message_handler_mock.h"
#include "dlt/dlt_user_shared.h"
EXCLUDE_COVERAGE_END


#define private public
#include "ipc/message_dispatcher.h"
#undef private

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

std::shared_ptr<std::atomic_bool> g_keep_running = std::make_shared<std::atomic_bool>(true);
std::shared_ptr<std::atomic_bool> g_abort = std::make_shared<std::atomic_bool>(false);

/// @brief MessageDispatcher class Unit-Tests
///
/// @page MessageDispatcherUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: MessageDispatcher_UT
///    :id: TS_UT_MessageDispatcher
///    :status: accepted
///    :tests: SC_LOG_DLT_MGR
///    :satisfied_by: UT_TESTFILE_MESSAGE_DISPATCHER
///    :tags: test_interface, test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:class:`bosch::vrte::log::dlt::MessageDispatcher` class and its members are validated for the logical correctness of their implementation.
///    - Create instance of MessageDispatcher and attach the IMessageHandler to it. check for the validity of the handler.
///
///    .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///       :project: dev-aap-ara-log
///
///    Justification for unused test strategies
///    """"""""""""""""""""""""""""""""""""""""
///
///    1. There is no different group of inputs and all threads execute the same logic, so there is no need for equivalence class test strategy.
///    2. The requirements-based tests are performed on SWE.6 i.e Binary test level, and hence excluded from this unit-test.
///
///@endverbatim

class MessageDispatcher_UT : public ::testing::Test {
   public:
};

namespace messagedispatcher_ut {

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
    md.Dispatch(lt, g_keep_running.get());
    std::string capture = testing::internal::GetCapturedStderr();
    ASSERT_TRUE(capture.find("Pointer of transport class is nullptr!") == std::string::npos);
    ASSERT_TRUE(capture.find("No handler for  DLT User Control Message with ID") == std::string::npos);
}

TEST(MessageDispatcher, Dispatch_no_assoc_id) {
    MessageDispatcher md{};
    LogTransportMock lt{};
    EXPECT_CALL(lt, Read(_, sizeof(std::uint32_t), _))
        .WillOnce(DoAll(SetId(), Return(ILogTransportAppCtrl::State::ACQUIRED)));
    md.Dispatch(lt, g_keep_running.get());
}

TEST(MessageDispatcher, Dispatch_abort) {
    MessageDispatcher md{};
    auto mh = new MessageHandlerMock{};
    md.handler_.emplace(7, std::unique_ptr<IMessageHandler>(mh));

    LogTransportMock lt{};
    EXPECT_CALL(lt, Read(_, sizeof(std::uint32_t), _))
        .WillOnce(DoAll(SetId(), Return(ILogTransportAppCtrl::State::ACQUIRED)));
    md.Dispatch(lt, g_abort.get());
    SUCCEED();
}

TEST(MessageDispatcher, Dispatch_WithNullptrRunningFlag_Return) {
    testing::internal::CaptureStderr();
    MessageDispatcher md{};
    auto mh = new MessageHandlerMock{};
    md.handler_.emplace(7, std::unique_ptr<IMessageHandler>(mh));

    LogTransportMock lt{};
    EXPECT_CALL(lt, Read(_, sizeof(std::uint32_t), _)).Times(0);
    EXPECT_CALL(*mh, Handle(_, _)).Times(0);
    md.Dispatch(lt, nullptr);
    std::string capture = testing::internal::GetCapturedStderr();
}

}// namespace messagedispatcher_ut
