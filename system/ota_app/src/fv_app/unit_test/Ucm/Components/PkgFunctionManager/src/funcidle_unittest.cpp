#include <memory>

#include "funcidle.hpp"
#include "message_ucm.hpp"
#include "gtest/gtest.h"

namespace {
using bosch::bsw::ucm::ComponentParameterRef;
using bosch::bsw::ucm::DataMgr;
using bosch::bsw::ucm::FuncId;
using bosch::bsw::ucm::FuncIdle;
using bosch::bsw::ucm::PkgMgr;
using bosch::bsw::ucm::UcmGetUpgradeResultReq;
using bosch::bsw::ucm::UcmTransferStartReq;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::EventId;
using bosch::bsw::swupdate::log::Logger;
using bosch::bsw::swupdate::per::Persistence;

class FuncIdleTest : public ::testing::Test {
protected:
    void SetUp() override {
        logger = std::make_shared<Logger>();
        persistence = std::make_shared<Persistence>();
        dataMgr = std::make_shared<DataMgr>(logger, persistence);
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        pkgMgr = std::make_shared<PkgMgr>(*paraRef);
        func = std::make_unique<FuncIdle>(*paraRef, event, pkgMgr);
    }

    Event event;
    Logger::Ptr logger;
    Persistence::Ptr persistence;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    PkgMgr::Ptr pkgMgr;
    std::unique_ptr<FuncIdle> func;
};

TEST_F(FuncIdleTest, TransferStartSwitchesToCampaign) {
    UcmTransferStartReq req;
    EXPECT_EQ(func->proc(req), FuncId::kCampaign);
}

TEST_F(FuncIdleTest, GetUpgradeResultRepliesUcmProvider) {
    UcmGetUpgradeResultReq req;
    const auto before = event.sentEvents.size();
    EXPECT_EQ(func->proc(req), FuncId::kIdle);
    ASSERT_EQ(event.sentEvents.size(), before + 1U);
    EXPECT_EQ(event.sentEvents.back().eventId, EventId::EventUcmProvider);
}

}  // namespace
