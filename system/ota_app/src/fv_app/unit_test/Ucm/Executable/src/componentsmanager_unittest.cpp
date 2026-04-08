#include "gtest/gtest.h"

#include "componentsmanager.hpp"
#include "timehelper.hpp"

namespace bosch
{
namespace bsw
{
namespace ucm
{

TEST(ComponentsManagerTest, StartShouldStartAllComponentsAndReportRunning)
{
	auto logger = std::make_shared<swupdate::log::Logger>();
	ComponentParameterRef paraRef(logger);

	auto execClient = std::make_unique<ara::exec::ExecutionClient>(true);
	auto* execClientRaw = execClient.get();

	ComponentsManager manager(std::move(execClient), paraRef);

	auto fm = std::make_unique<FunctionManager>();
	auto up = std::make_unique<UCMProvider>();
	auto dp = std::make_unique<DriveUpdaterProvider>();

	auto* fmRaw = fm.get();
	auto* upRaw = up.get();
	auto* dpRaw = dp.get();

	manager.start(std::move(fm), std::move(up), std::move(dp));

	EXPECT_TRUE(fmRaw->started);
	EXPECT_TRUE(upRaw->started);
	EXPECT_TRUE(dpRaw->started);
	EXPECT_EQ(execClientRaw->callCount, 1U);
}

TEST(ComponentsManagerTest, StopShouldStopAllComponentsAndTimeThread)
{
	auto logger = std::make_shared<swupdate::log::Logger>();
	ComponentParameterRef paraRef(logger);

	auto execClient = std::make_unique<ara::exec::ExecutionClient>(false);
	ComponentsManager manager(std::move(execClient), paraRef);

	auto fm = std::make_unique<FunctionManager>();
	auto up = std::make_unique<UCMProvider>();
	auto dp = std::make_unique<DriveUpdaterProvider>();

	auto* fmRaw = fm.get();
	auto* upRaw = up.get();
	auto* dpRaw = dp.get();

	bosch::bsw::swupdate::utl::TimeHelper::Instance().stopped = false;
	manager.start(std::move(fm), std::move(up), std::move(dp));
	manager.stop();

	EXPECT_TRUE(fmRaw->stopped);
	EXPECT_TRUE(upRaw->stopped);
	EXPECT_TRUE(dpRaw->stopped);
	EXPECT_TRUE(bosch::bsw::swupdate::utl::TimeHelper::Instance().stopped);
}

}  // namespace ucm
}  // namespace bsw
}  // namespace bosch
