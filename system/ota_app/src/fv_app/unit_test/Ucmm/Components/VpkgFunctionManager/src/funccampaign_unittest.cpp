#include <memory>

#include "funccampaign.hpp"
#include "message_vpm.hpp"
#include "gtest/gtest.h"

namespace {
using bosch::bsw::ucmm::ComponentParameterRef;
using bosch::bsw::ucmm::FuncCampaign;
using bosch::bsw::ucmm::FuncId;
using bosch::bsw::ucmm::PkgMgr;
using bosch::bsw::ucmm::VpmActivateReq;
using bosch::bsw::ucmm::VpmCancelReq;
using bosch::bsw::ucmm::ARATypes::TransferIdType;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::log::Logger;

class FuncCampaignTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        logger = std::make_shared<Logger>();
        paraRef = std::make_unique<ComponentParameterRef>(logger);
        pkgMgr = std::make_shared<PkgMgr>(*paraRef);
        func = std::make_unique<FuncCampaign>(*paraRef, event, pkgMgr);
    }

    Event event;
    Logger::Ptr logger;
    std::unique_ptr<ComponentParameterRef> paraRef;
    PkgMgr::Ptr pkgMgr;
    std::unique_ptr<FuncCampaign> func;
};

TEST_F(FuncCampaignTest, ActivateIsForwardedByInitialVpPhase)
{
    VpmActivateReq req;
    req.setSeqId(11U);

    EXPECT_EQ(func->proc(req), FuncId::kCampaign);
    ASSERT_FALSE(event.sentEvents.empty());
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventFunctionManager);
}

TEST_F(FuncCampaignTest, CancelIsForwardedByInitialVpPhase)
{
    TransferIdType id{};
    id[0] = 'A';
    VpmCancelReq req(id);
    req.setSeqId(12U);

    EXPECT_EQ(func->proc(req), FuncId::kCampaign);
    ASSERT_FALSE(event.sentEvents.empty());
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventFunctionManager);
}

}  // namespace
