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

}  // namespace
