#include <memory>

#include "functionbase.hpp"
#include "gtest/gtest.h"

namespace {
using bosch::bsw::ucmm::ComponentParameterRef;
using bosch::bsw::ucmm::FuncId;
using bosch::bsw::ucmm::FunctionBase;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::Message;
using bosch::bsw::swupdate::com::MessageInfo;
using bosch::bsw::swupdate::com::MsgId;
using bosch::bsw::swupdate::com::MsgType;
using bosch::bsw::swupdate::com::ErrorCode;
using bosch::bsw::swupdate::log::Logger;

class FunctionBaseProbe : public FunctionBase
{
public:
    FunctionBaseProbe(ComponentParameterRef& paraRef, Event& event)
        : FunctionBase(paraRef, FuncId::kCampaign, event)
    {
    }

    FuncId proc(Message& msg) override { return Error(msg); }
};

TEST(FunctionBaseTest, ErrorOnRequestFromProviderSendsResponse)
{
    auto logger = std::make_shared<Logger>();
    ComponentParameterRef paraRef(logger);
    Event event;
    FunctionBaseProbe probe(paraRef, event);

    Message req(MessageInfo(MsgType::kPrcReq, MsgId::kPmActivate), ErrorCode::Ok, EventId::EventUcmProvider, 12U);

    EXPECT_EQ(probe.proc(req), FuncId::kError);
    ASSERT_FALSE(event.sentEvents.empty());
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventUcmProvider);
}

TEST(FunctionBaseTest, ErrorFromFunctionManagerDoesNotSendResponse)
{
    auto logger = std::make_shared<Logger>();
    ComponentParameterRef paraRef(logger);
    Event event;
    FunctionBaseProbe probe(paraRef, event);

    Message req(MessageInfo(MsgType::kPrcReq, MsgId::kPmActivate), ErrorCode::Ok, EventId::EventFunctionManager, 13U);

    EXPECT_EQ(probe.proc(req), FuncId::kError);
    EXPECT_TRUE(event.sentEvents.empty());
}

TEST(FunctionBaseTest, ErrorOnNonRequestDoesNotSendResponse)
{
    auto logger = std::make_shared<Logger>();
    ComponentParameterRef paraRef(logger);
    Event event;
    FunctionBaseProbe probe(paraRef, event);

    Message req(MessageInfo(MsgType::kPrcRes, MsgId::kPmActivate), ErrorCode::Ok, EventId::EventUcmProvider, 14U);

    EXPECT_EQ(probe.proc(req), FuncId::kError);
    EXPECT_TRUE(event.sentEvents.empty());
}

TEST(FunctionBaseTest, GetFuncIdReturnsAssignedId)
{
    auto logger = std::make_shared<Logger>();
    ComponentParameterRef paraRef(logger);
    Event event;
    FunctionBaseProbe probe(paraRef, event);

    EXPECT_EQ(probe.getFuncId(), FuncId::kCampaign);
}

}  // namespace
