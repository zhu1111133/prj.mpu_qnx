#include "gtest/gtest.h"

#include "ucmprovider.hpp"

namespace bosch
{
namespace bsw
{
namespace ucm
{

class UcmProviderTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        event = std::make_shared<swupdate::com::Event>();
        logger = std::make_shared<swupdate::log::Logger>();
        persistence = std::make_shared<swupdate::per::Persistence>();
        dataMgr.reset();
        paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
        provider = std::make_unique<UCMProvider>(*paraRef,
                                                 event,
                                                 ara::com::InstanceIdentifier("1"),
                                                 "UCM1",
                                                 ara::com::MethodCallProcessingMode::kEvent);
    }

    swupdate::com::Event::Ptr event;
    swupdate::log::Logger::Ptr logger;
    swupdate::per::Persistence::Ptr persistence;
    std::shared_ptr<DataMgr> dataMgr;
    std::unique_ptr<ComponentParameterRef> paraRef;
    std::unique_ptr<UCMProvider> provider;
};

TEST_F(UcmProviderTest, GetIdReturnsConfiguredName)
{
    auto future = provider->GetId();
    auto out = future.get();

    EXPECT_EQ(out.id, "UCM1");
}

TEST_F(UcmProviderTest, GetSwProcessProgressDefaultsToZero)
{
    TransferIdType transferId(16U, 0U);
    auto future = provider->GetSwProcessProgress(transferId);
    auto out = future.get();

    EXPECT_EQ(out.progress, 0U);
}

TEST_F(UcmProviderTest, GetHistoryReturnsSingleEntry)
{
    auto future = provider->GetHistory(0U, 1U);
    auto out = future.get();

    ASSERT_EQ(out.history.size(), 1U);
    EXPECT_EQ(out.history[0].FailureError, 0U);
}

TEST_F(UcmProviderTest, StartStopDoesNotCrash)
{
    provider->start();
    provider->stop();

    SUCCEED();
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
