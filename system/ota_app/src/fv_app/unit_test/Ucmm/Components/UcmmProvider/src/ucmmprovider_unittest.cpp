#include "gtest/gtest.h"

#include "ucmmprovider.hpp"
#include "message_vpm.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

class UcmmProviderTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        event = std::make_shared<swupdate::com::Event>();
        logger = std::make_shared<swupdate::log::Logger>();
        persistence = std::make_shared<swupdate::per::Persistence>();
        dataMgr.reset();

        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        provider = std::make_unique<UCMMProvider>(*paraRef,
                                                  event,
                                                  ara::com::InstanceIdentifier("1"),
                                                  ara::com::MethodCallProcessingMode::kEvent);
    }

    swupdate::com::Event::Ptr event;
    swupdate::log::Logger::Ptr logger;
    swupdate::per::Persistence::Ptr persistence;
    DataMgr::Ptr dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::unique_ptr<UCMMProvider> provider;
};

TEST_F(UcmmProviderTest, CanConstructProvider)
{
    ASSERT_NE(provider, nullptr);
}

TEST_F(UcmmProviderTest, StartStopDoesNotThrow)
{
    EXPECT_NO_THROW(provider->start());
    EXPECT_NO_THROW(provider->stop());
}

TEST_F(UcmmProviderTest, SwPackageInventoryReturns)
{
    SwNameVersionVectorType input{};
    auto f = provider->SwPackageInventory(input);
    SUCCEED();
}

TEST_F(UcmmProviderTest, GetSwClusterInfoReturns)
{
    auto f = provider->GetSwClusterInfo();
    SUCCEED();
}

TEST_F(UcmmProviderTest, GetSwPackagesReturns)
{
    auto f = provider->GetSwPackages();
    SUCCEED();
}

TEST_F(UcmmProviderTest, TransferVehiclePackageReturns)
{
    auto f = provider->TransferVehiclePackage(1024U);
    SUCCEED();
}

TEST_F(UcmmProviderTest, TransferStartReturns)
{
    SwNameType name = "TestPkg";
    auto f = provider->TransferStart(name);
    SUCCEED();
}

TEST_F(UcmmProviderTest, TransferDataReturns)
{
    TransferIdType tid{};
    ByteVectorType data{1, 2, 3};
    auto f = provider->TransferData(tid, data, 1U);
    SUCCEED();
}

TEST_F(UcmmProviderTest, TransferExitReturns)
{
    TransferIdType tid{};
    auto f = provider->TransferExit(tid);
    SUCCEED();
}

TEST_F(UcmmProviderTest, DeleteTransferReturns)
{
    TransferIdType tid{};
    auto f = provider->DeleteTransfer(tid);
    SUCCEED();
}

TEST_F(UcmmProviderTest, CancelReturns)
{
    TransferIdType tid{};
    auto f = provider->Cancel(tid);
    SUCCEED();
}

TEST_F(UcmmProviderTest, GetCampaignHistoryReturns)
{
    auto f = provider->GetCampaignHistory(0U, 100U);
    SUCCEED();
}

TEST_F(UcmmProviderTest, AllowCampaignReturns)
{
    auto f = provider->AllowCampaign();
    SUCCEED();
}

TEST_F(UcmmProviderTest, CancelCampaignReturns)
{
    auto f = provider->CancelCampaign(true);
    SUCCEED();
}

TEST_F(UcmmProviderTest, GetUpgradeResultReturns)
{
    auto f = provider->GetUpgradeResult();
    SUCCEED();
}

TEST_F(UcmmProviderTest, ActivateReturns)
{
    auto f = provider->Activate();
    SUCCEED();
}

TEST_F(UcmmProviderTest, FinishReturns)
{
    auto f = provider->Finish();
    SUCCEED();
}

TEST_F(UcmmProviderTest, RevertReturns)
{
    auto f = provider->Revert();
    SUCCEED();
}

TEST_F(UcmmProviderTest, RollbackReturns)
{
    auto f = provider->Rollback();
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResTransferStartViaEvent)
{
    provider->start();
    VpmTransferStartRes res;
    res.setSeqId(1U);
    event->recvQueue.push(std::make_unique<VpmTransferStartRes>(res));
    SUCCEED();
}

TEST_F(UcmmProviderTest, ResTransferVehiclePackageViaEvent)
{
    provider->start();
    VpmTransferVehiclePackageRes res;
    res.setSeqId(2U);
    event->recvQueue.push(std::make_unique<VpmTransferVehiclePackageRes>(res));
    SUCCEED();
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
