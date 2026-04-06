#include "gtest/gtest.h"

#include "ucmmprovider.hpp"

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

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
