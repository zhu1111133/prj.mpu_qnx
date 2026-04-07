#include "gtest/gtest.h"

#include "componentsmanager.hpp"
#include "timehelper.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

TEST(UcmmComponentsManagerTest, StartWithSuccessfulReportingAndStop)
{
	auto logger = std::make_shared<swupdate::log::Logger>();
	ComponentParameterRef paraRef(logger);

	auto execClient = std::make_unique<ara::exec::ExecutionClient>(true);
	auto* execClientRaw = execClient.get();

	ComponentsManager manager(std::move(execClient), paraRef);

	auto fm = std::make_unique<FunctionManager>();
	auto ucmmProv = std::make_unique<UCMMProvider>();
	auto vdaProv = std::make_unique<VdaProvider>();
	auto vsmProv = std::make_unique<VsmProvider>();
	auto ucmReqMgr = std::make_unique<UCMRequesterMgr>();

	auto* fmRaw = fm.get();
	auto* ucmmProvRaw = ucmmProv.get();
	auto* vdaProvRaw = vdaProv.get();
	auto* vsmProvRaw = vsmProv.get();
	auto* ucmReqMgrRaw = ucmReqMgr.get();

	manager.start(std::move(fm), std::move(ucmmProv), std::move(vdaProv),
	              std::move(vsmProv), std::move(ucmReqMgr));

	EXPECT_TRUE(fmRaw->started);
	EXPECT_TRUE(ucmmProvRaw->started);
	EXPECT_TRUE(vdaProvRaw->started);
	EXPECT_TRUE(vsmProvRaw->started);
	EXPECT_TRUE(ucmReqMgrRaw->started);
	EXPECT_EQ(execClientRaw->callCount, 1U);

	bosch::bsw::swupdate::utl::TimeHelper::Instance().stopped = false;
	manager.stop();

	EXPECT_TRUE(fmRaw->stopped);
	EXPECT_TRUE(ucmmProvRaw->stopped);
	EXPECT_TRUE(vdaProvRaw->stopped);
	EXPECT_TRUE(vsmProvRaw->stopped);
	EXPECT_TRUE(ucmReqMgrRaw->stopped);
	EXPECT_TRUE(bosch::bsw::swupdate::utl::TimeHelper::Instance().stopped);
}

TEST(UcmmComponentsManagerTest, StartWithFailedReporting)
{
	auto logger = std::make_shared<swupdate::log::Logger>();
	ComponentParameterRef paraRef(logger);

	auto execClient = std::make_unique<ara::exec::ExecutionClient>(false);
	ComponentsManager manager(std::move(execClient), paraRef);

	auto fm = std::make_unique<FunctionManager>();
	auto ucmmProv = std::make_unique<UCMMProvider>();
	auto vdaProv = std::make_unique<VdaProvider>();
	auto vsmProv = std::make_unique<VsmProvider>();
	auto ucmReqMgr = std::make_unique<UCMRequesterMgr>();

	manager.start(std::move(fm), std::move(ucmmProv), std::move(vdaProv),
	              std::move(vsmProv), std::move(ucmReqMgr));
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
