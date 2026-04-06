#include <memory>

#include "funcidle.hpp"
#include "message_vpm.hpp"
#include "gtest/gtest.h"

namespace {
using bosch::bsw::ucmm::ComponentParameterRef;
using bosch::bsw::ucmm::FuncId;
using bosch::bsw::ucmm::FuncIdle;
using bosch::bsw::ucmm::PkgMgr;
using bosch::bsw::ucmm::VpmDeleteTransferReq;
using bosch::bsw::ucmm::VpmTransferVehiclePackageReq;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::log::Logger;

class FuncIdleTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        logger = std::make_shared<Logger>();
        paraRef = std::make_unique<ComponentParameterRef>(logger);
        pkgMgr = std::make_shared<PkgMgr>(*paraRef);
        func = std::make_unique<FuncIdle>(*paraRef, event, pkgMgr);
    }

    Event event;
    Logger::Ptr logger;
    std::unique_ptr<ComponentParameterRef> paraRef;
    PkgMgr::Ptr pkgMgr;
    std::unique_ptr<FuncIdle> func;
};

TEST_F(FuncIdleTest, TransferVehiclePackageSwitchesToCampaign)
{
    VpmTransferVehiclePackageReq req;
    EXPECT_EQ(func->proc(req), FuncId::kCampaign);
}

TEST_F(FuncIdleTest, DeleteTransferSwitchesToDeletePackage)
{
    VpmDeleteTransferReq req;
    EXPECT_EQ(func->proc(req), FuncId::kDelPkg);
}

TEST_F(FuncIdleTest, ActivateSwitchesToCampaign)
{
    bosch::bsw::swupdate::com::Message req(bosch::bsw::swupdate::com::MsgId::kVpmActivate, 10U);
    EXPECT_EQ(func->proc(req), FuncId::kCampaign);
}

TEST_F(FuncIdleTest, RevertSwitchesToCampaign)
{
    bosch::bsw::swupdate::com::Message req(bosch::bsw::swupdate::com::MsgId::kVpmRevert, 11U);
    EXPECT_EQ(func->proc(req), FuncId::kCampaign);
}

TEST_F(FuncIdleTest, CancelSwitchesToCampaign)
{
    bosch::bsw::swupdate::com::Message req(bosch::bsw::swupdate::com::MsgId::kVpmCancel, 12U);
    EXPECT_EQ(func->proc(req), FuncId::kCampaign);
}

TEST_F(FuncIdleTest, GetCampaignHistorySwitchesToHistory)
{
    bosch::bsw::swupdate::com::Message req(bosch::bsw::swupdate::com::MsgId::kVpmGetCampaignHistory, 13U);
    EXPECT_EQ(func->proc(req), FuncId::kHistory);
}

TEST_F(FuncIdleTest, SwPackageInventorySwitchesToSync)
{
    bosch::bsw::swupdate::com::Message req(bosch::bsw::swupdate::com::MsgId::kVpmSwPackageInventory, 14U);
    EXPECT_EQ(func->proc(req), FuncId::kSync);
}

TEST_F(FuncIdleTest, GetSwClusterInfoSwitchesToSync)
{
    bosch::bsw::swupdate::com::Message req(bosch::bsw::swupdate::com::MsgId::kVpmGetSwClusterInfo, 15U);
    EXPECT_EQ(func->proc(req), FuncId::kSync);
}

TEST_F(FuncIdleTest, UnknownMessageFallsBackToError)
{
    bosch::bsw::swupdate::com::Message req(bosch::bsw::swupdate::com::MsgId::kPmActivate, 16U);
    const auto result = func->proc(req);
    EXPECT_EQ(result, FuncId::kError);
}

}  // namespace
