#include <memory>

#include "functionbase.hpp"
#include "gtest/gtest.h"

namespace {
using bosch::bsw::ucm::ComponentParameterRef;
using bosch::bsw::ucm::DataMgr;
using bosch::bsw::ucm::FuncId;
using bosch::bsw::ucm::FunctionBase;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::com::Message;
using bosch::bsw::swupdate::com::MsgId;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::per::Persistence;

class FunctionBaseProbe : public FunctionBase {
public:
    FunctionBaseProbe(ComponentParameterRef& paraRef, Event& event)
        : FunctionBase(paraRef, FuncId::kCampaign, event) {}
    FuncId proc(Message& msg) override { return Error(msg); }
};

TEST(FunctionBaseTest, ErrorOnRequestFromProviderSendsResponse) {
    auto logger = std::make_shared<Logger>();
    auto persistence = std::make_shared<Persistence>();
    auto dataMgr = std::make_shared<DataMgr>(logger, persistence);
    ComponentParameterRef paraRef(logger, persistence, dataMgr);
    Event event;
    FunctionBaseProbe probe(paraRef, event);

    Message req(
        bosch::bsw::swupdate::com::MessageInfo(
            bosch::bsw::swupdate::com::MsgType::kPrcReq,
            MsgId::kPmActivate),
        bosch::bsw::swupdate::com::ErrorCode::Ok,
        EventId::EventUcmProvider,
        12U);

    EXPECT_EQ(probe.proc(req), FuncId::kError);
}

}  // namespace
