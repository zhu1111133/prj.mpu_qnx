#define private public
#include "stub/bootchainprovider.hpp"
#undef private

#include "gtest/gtest.h"

namespace {

using bosch::bsw::otaclient::BootChainProvider;
using bosch::bsw::otaclient::ComponentParameterRef;
using bosch::bsw::otaclient::DummyDataMgr;
using bosch::bsw::otaclient::DummyPersistence;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::log::Logger;

extern "C" {

int otaGetPartition(std::uint8_t* active)
{
	if (active == nullptr) {
		return -1;
	}
	*active = 0;
	return 0;
}

int otaSetPartition(std::uint8_t)
{
	return 0;
}

int otaInitLib()
{
	return 0;
}

int otaDeinitLib()
{
	return 0;
}

}  // extern "C"

class BootChainProviderTest : public ::testing::Test
{
protected:
	void SetUp() override
	{
		logger = std::make_shared<Logger>();
		persistence = std::make_shared<DummyPersistence>();
		dataMgr = std::make_shared<DummyDataMgr>();
		paraRef = std::make_unique<ComponentParameterRef>(logger, persistence, dataMgr);
		event = std::make_shared<Event>();
		provider = std::make_unique<BootChainProvider>(*paraRef, event);
	}

	Logger::Ptr logger;
	DummyPersistence::Ptr persistence;
	DummyDataMgr::Ptr dataMgr;
	std::unique_ptr<ComponentParameterRef> paraRef;
	Event::Ptr event;
	std::unique_ptr<BootChainProvider> provider;
};

TEST_F(BootChainProviderTest, GetActiveBootChainReturnsAWhenPartitionIsA)
{
	EXPECT_EQ(provider->getActiveBootChain(), "A");
}

}  // namespace
