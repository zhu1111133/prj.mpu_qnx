#define private public
#include "stub/bootchainprovider.hpp"
#undef private

#include "stub/message_fun.hpp"
#include "stub/message_da.hpp"
#include "stub/message_diag.hpp"

#include "gtest/gtest.h"

namespace {

using bosch::bsw::otaclient::BootChainProvider;
using bosch::bsw::otaclient::ComponentParameterRef;
using bosch::bsw::otaclient::DummyDataMgr;
using bosch::bsw::otaclient::DummyPersistence;
using bosch::bsw::otaclient::FuncGetActiveBootChainReq;
using bosch::bsw::otaclient::FuncChangeBootChainReq;
using bosch::bsw::otaclient::FuncRestoreBootChainReq;
using bosch::bsw::otaclient::FuncRestoreBootChainRes;
using bosch::bsw::otaclient::DaGetActiveBootChainReq;
using bosch::bsw::otaclient::DiagGetActiveBootChainReq;
using bosch::bsw::otaclient::DiagChangeBootChainReq;
using bosch::bsw::swupdate::com::Event;
using bosch::bsw::swupdate::com::Message;
using bosch::bsw::swupdate::log::Logger;

static int g_otaGetPartitionCallCount = 0;
static int g_otaGetPartitionFailUntil = 0;
static uint8_t g_otaGetPartitionValue = 0;

static int g_otaSetPartitionCallCount = 0;
static int g_otaSetPartitionFailUntil = 0;

static int g_otaInitLibReturn = 0;

extern "C" {

int otaGetPartition(uint8_t* active)
{
	++g_otaGetPartitionCallCount;
	if (g_otaGetPartitionCallCount <= g_otaGetPartitionFailUntil) {
		return -1;
	}
	if (active != nullptr) {
		*active = g_otaGetPartitionValue;
	}
	return 0;
}

int otaSetPartition(uint8_t)
{
	++g_otaSetPartitionCallCount;
	if (g_otaSetPartitionCallCount <= g_otaSetPartitionFailUntil) {
		return -1;
	}
	return 0;
}

int otaInitLib()
{
	return g_otaInitLibReturn;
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
		g_otaGetPartitionCallCount = 0;
		g_otaGetPartitionFailUntil = 0;
		g_otaGetPartitionValue = 0;
		g_otaSetPartitionCallCount = 0;
		g_otaSetPartitionFailUntil = 0;
		g_otaInitLibReturn = 0;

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

TEST_F(BootChainProviderTest, StartAndStop)
{
	provider->start();
	provider->stop();
}

TEST_F(BootChainProviderTest, FuncGetActiveBootChain_ValidMessage)
{
	g_otaGetPartitionValue = 0;
	FuncGetActiveBootChainReq req;
	provider->funcGetActiveBootChain(req);
	EXPECT_EQ(provider->getActiveBootChain(), "A");
}

TEST_F(BootChainProviderTest, FuncGetActiveBootChain_InvalidMessage)
{
	Message msg;
	provider->funcGetActiveBootChain(msg);
}

TEST_F(BootChainProviderTest, DaGetActiveBootChain_ValidMessage)
{
	g_otaGetPartitionValue = 0;
	DaGetActiveBootChainReq req;
	provider->daGetActiveBootChain(req);
}

TEST_F(BootChainProviderTest, DaGetActiveBootChain_InvalidMessage)
{
	Message msg;
	provider->daGetActiveBootChain(msg);
}

TEST_F(BootChainProviderTest, DiagGetActiveBootChain_ValidMessage)
{
	g_otaGetPartitionValue = 0;
	DiagGetActiveBootChainReq req;
	provider->diagGetActiveBootChain(req);
}

TEST_F(BootChainProviderTest, DiagGetActiveBootChain_InvalidMessage)
{
	Message msg;
	provider->diagGetActiveBootChain(msg);
}

TEST_F(BootChainProviderTest, ChangeBootChain_InvalidMessage)
{
	Message msg;
	provider->changeBootChain(msg);
}

TEST_F(BootChainProviderTest, ChangeBootChain_TryGetFails)
{
	g_otaGetPartitionFailUntil = 3;
	FuncChangeBootChainReq req;
	provider->changeBootChain(req);
}

TEST_F(BootChainProviderTest, ChangeBootChain_ActiveBeyondRange)
{
	g_otaGetPartitionValue = 2;
	FuncChangeBootChainReq req;
	provider->changeBootChain(req);
}

TEST_F(BootChainProviderTest, ChangeBootChain_SuccessActiveA)
{
	g_otaGetPartitionValue = 0;
	FuncChangeBootChainReq req;
	provider->changeBootChain(req);
}

TEST_F(BootChainProviderTest, GetActiveBootChainReturnsB)
{
	g_otaGetPartitionValue = 1;
	EXPECT_EQ(provider->getActiveBootChain(), "B");
}

TEST_F(BootChainProviderTest, ChangeBootChain_InitLibFails)
{
	g_otaGetPartitionValue = 0;
	g_otaInitLibReturn = -1;
	FuncChangeBootChainReq req;
	provider->changeBootChain(req);
}

TEST_F(BootChainProviderTest, ChangeBootChain_SetPartitionRetry)
{
	g_otaGetPartitionValue = 0;
	g_otaSetPartitionFailUntil = 1;
	FuncChangeBootChainReq req;
	provider->changeBootChain(req);
}

TEST_F(BootChainProviderTest, RestoreBootChain_InvalidMessage)
{
	Message msg;
	provider->restoreBootChain(msg);
	EXPECT_TRUE(event->sentEvents.empty());
}

TEST_F(BootChainProviderTest, RestoreBootChain_Success)
{
	g_otaGetPartitionValue = 0;
	FuncRestoreBootChainReq req;
	provider->restoreBootChain(req);
	ASSERT_FALSE(event->sentEvents.empty());
	EXPECT_EQ(event->sentEvents.back().eventId, bosch::bsw::swupdate::com::EventId::EventFunctionManager);
	const auto* const res = dynamic_cast<const FuncRestoreBootChainRes*>(event->sentEvents.back().message.get());
	ASSERT_NE(res, nullptr);
	EXPECT_TRUE(res->getResult());
}

TEST_F(BootChainProviderTest, RestoreBootChain_Failure)
{
	g_otaGetPartitionFailUntil = 3;
	FuncRestoreBootChainReq req;
	provider->restoreBootChain(req);
	ASSERT_FALSE(event->sentEvents.empty());
	EXPECT_EQ(event->sentEvents.back().eventId, bosch::bsw::swupdate::com::EventId::EventFunctionManager);
	const auto* const res = dynamic_cast<const FuncRestoreBootChainRes*>(event->sentEvents.back().message.get());
	ASSERT_NE(res, nullptr);
	EXPECT_FALSE(res->getResult());
}

TEST_F(BootChainProviderTest, DiagChangeBootChain_ValidMessage)
{
	g_otaGetPartitionValue = 0;
	DiagChangeBootChainReq req;
	provider->diagChangeBootChain(req);
	ASSERT_FALSE(event->sentEvents.empty());
	EXPECT_EQ(event->sentEvents.back().eventId, bosch::bsw::swupdate::com::EventId::EventDiagProvider);
}

TEST_F(BootChainProviderTest, DiagChangeBootChain_FailurePath)
{
	g_otaGetPartitionFailUntil = 3;
	DiagChangeBootChainReq req;
	provider->diagChangeBootChain(req);
	EXPECT_FALSE(event->sentEvents.empty());
	EXPECT_EQ(event->sentEvents.back().eventId, bosch::bsw::swupdate::com::EventId::EventDiagProvider);
}

TEST_F(BootChainProviderTest, DiagChangeBootChain_ActiveBootChainB)
{
	g_otaGetPartitionValue = 1;
	DiagChangeBootChainReq req;
	provider->diagChangeBootChain(req);
	EXPECT_FALSE(event->sentEvents.empty());
}

}  // namespace
