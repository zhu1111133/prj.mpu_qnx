#include "gtest/gtest.h"

#include "datamgr.hpp"

namespace bosch
{
namespace bsw
{
namespace ucmm
{

class DataMgrTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        m_logger = std::make_shared<swupdate::log::Logger>();
        m_mgr = std::make_unique<DataMgr>(m_logger);
    }

    swupdate::log::Logger::Ptr m_logger;
    std::unique_ptr<DataMgr> m_mgr;
};

TEST(DataMgrBasicTest, ConstructorDoesNotThrow)
{
    auto logger = std::make_shared<swupdate::log::Logger>();
    EXPECT_NO_THROW({ DataMgr mgr(logger); });
}

TEST_F(DataMgrTest, SetAndGetReadyDefaultFalse)
{
    EXPECT_FALSE(m_mgr->getReady());
}

TEST_F(DataMgrTest, SetReadyTrueAndGetReady)
{
    m_mgr->setReady(true);
    EXPECT_TRUE(m_mgr->getReady());
}

TEST_F(DataMgrTest, SetReadyFalseAfterTrue)
{
    m_mgr->setReady(true);
    m_mgr->setReady(false);
    EXPECT_FALSE(m_mgr->getReady());
}

TEST_F(DataMgrTest, InitialProgressIsZero)
{
    EXPECT_EQ(m_mgr->getProgress(), 0U);
}

TEST_F(DataMgrTest, SetProgressExtractStep)
{
    m_mgr->setProgress(DataMgr::Step::kExtract, 100);
    EXPECT_GT(m_mgr->getProgress(), 0U);
}

TEST_F(DataMgrTest, SetProgressTransferStep)
{
    m_mgr->setProgress(DataMgr::Step::kTransfer, 100);
    EXPECT_GT(m_mgr->getProgress(), 0U);
}

TEST_F(DataMgrTest, SetProgressUcmmProcessStep)
{
    m_mgr->setProgress(DataMgr::Step::kUcmmProcess, 50);
    EXPECT_GT(m_mgr->getProgress(), 0U);
}

TEST_F(DataMgrTest, SetProgressClampedTo100)
{
    m_mgr->setProgress(DataMgr::Step::kExtract, 200);
    Percent p1 = m_mgr->getProgress();

    DataMgr mgr2(m_logger);
    mgr2.setProgress(DataMgr::Step::kExtract, 100);
    Percent p2 = mgr2.getProgress();

    EXPECT_EQ(p1, p2);
}

TEST_F(DataMgrTest, AllStepsDone100Percent)
{
    m_mgr->setProgress(DataMgr::Step::kExtract, 100);
    m_mgr->setProgress(DataMgr::Step::kTransfer, 100);
    m_mgr->setProgress(DataMgr::Step::kUcmmProcess, 100);
    EXPECT_EQ(m_mgr->getProgress(), 100U);
}

TEST_F(DataMgrTest, SetProgressUnknownStepContributesZero)
{
    m_mgr->setProgress(DataMgr::Step::kUnknown, 100);
    EXPECT_EQ(m_mgr->getProgress(), 0U);
}

TEST_F(DataMgrTest, IncProgressUpdatesWhenLarger)
{
    m_mgr->setProgress(DataMgr::Step::kUcmmProcess, 30);
    Percent before = m_mgr->getProgress();

    m_mgr->incProgress(DataMgr::Step::kUcmmProcess, 50);
    Percent after = m_mgr->getProgress();

    EXPECT_GT(after, before);
}

TEST_F(DataMgrTest, IncProgressIgnoredWhenSmaller)
{
    m_mgr->setProgress(DataMgr::Step::kUcmmProcess, 60);
    Percent before = m_mgr->getProgress();

    m_mgr->incProgress(DataMgr::Step::kUcmmProcess, 30);
    Percent after = m_mgr->getProgress();

    EXPECT_EQ(after, before);
}

TEST_F(DataMgrTest, IncProgressClampedTo100)
{
    m_mgr->incProgress(DataMgr::Step::kUcmmProcess, 200);
    m_mgr->setProgress(DataMgr::Step::kExtract, 100);
    m_mgr->setProgress(DataMgr::Step::kTransfer, 100);
    EXPECT_EQ(m_mgr->getProgress(), 100U);
}

TEST_F(DataMgrTest, IncProgressExactEqual)
{
    m_mgr->setProgress(DataMgr::Step::kUcmmProcess, 50);
    Percent before = m_mgr->getProgress();

    m_mgr->incProgress(DataMgr::Step::kUcmmProcess, 50);
    Percent after = m_mgr->getProgress();

    EXPECT_EQ(after, before);
}

TEST_F(DataMgrTest, ResetClearsProgress)
{
    m_mgr->setProgress(DataMgr::Step::kExtract, 100);
    m_mgr->setProgress(DataMgr::Step::kTransfer, 100);
    m_mgr->setProgress(DataMgr::Step::kUcmmProcess, 100);
    EXPECT_EQ(m_mgr->getProgress(), 100U);

    m_mgr->reset();
    EXPECT_EQ(m_mgr->getProgress(), 0U);
}

TEST_F(DataMgrTest, ResetClearsReady)
{
    m_mgr->setReady(true);
    m_mgr->reset();
    EXPECT_FALSE(m_mgr->getReady());
}

TEST_F(DataMgrTest, VehicleConditionEqualOperatorPass)
{
    m_mgr->setVehicleSafeCondition("Gear", "P", "=", 0x05);
    m_mgr->updateVehicleStatus("Gear", "P");
    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x00);
}

TEST_F(DataMgrTest, VehicleConditionEqualOperatorFail)
{
    m_mgr->setVehicleSafeCondition("Gear", "P", "=", 0x05);
    m_mgr->updateVehicleStatus("Gear", "D");
    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x05);
}

TEST_F(DataMgrTest, VehicleConditionLessThanOperatorPass)
{
    m_mgr->setVehicleSafeCondition("Speed", "3", "<", 0x02);
    m_mgr->updateVehicleStatus("Speed", "1.5");
    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x00);
}

TEST_F(DataMgrTest, VehicleConditionLessThanOperatorFail)
{
    m_mgr->setVehicleSafeCondition("Speed", "3", "<", 0x02);
    m_mgr->updateVehicleStatus("Speed", "5.0");
    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x02);
}

TEST_F(DataMgrTest, VehicleConditionLessThanBoundary)
{
    m_mgr->setVehicleSafeCondition("Speed", "3", "<", 0x02);
    m_mgr->updateVehicleStatus("Speed", "3.0");
    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x02);
}

TEST_F(DataMgrTest, VehicleConditionLessEqualOperatorPass)
{
    m_mgr->setVehicleSafeCondition("Voltage", "16500", "<=", 0x04);
    m_mgr->updateVehicleStatus("Voltage", "12000");
    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x00);
}

TEST_F(DataMgrTest, VehicleConditionLessEqualOperatorBoundary)
{
    m_mgr->setVehicleSafeCondition("Voltage", "16500", "<=", 0x04);
    m_mgr->updateVehicleStatus("Voltage", "16500");
    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x00);
}

TEST_F(DataMgrTest, VehicleConditionLessEqualOperatorFail)
{
    m_mgr->setVehicleSafeCondition("Voltage", "16500", "<=", 0x04);
    m_mgr->updateVehicleStatus("Voltage", "17000");
    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x04);
}

TEST_F(DataMgrTest, VehicleConditionGreaterThanOperatorPass)
{
    m_mgr->setVehicleSafeCondition("Voltage", "8500", ">=", 0x03);
    m_mgr->updateVehicleStatus("Voltage", "12000");
    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x00);
}

TEST_F(DataMgrTest, VehicleConditionGreaterThanOperatorFail)
{
    m_mgr->setVehicleSafeCondition("Voltage", "8500", ">=", 0x03);
    m_mgr->updateVehicleStatus("Voltage", "5000");
    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x03);
}

TEST_F(DataMgrTest, VehicleConditionGreaterThanBoundary)
{
    m_mgr->setVehicleSafeCondition("Voltage", "8500", ">=", 0x03);
    m_mgr->updateVehicleStatus("Voltage", "8500");
    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x03);
}

TEST_F(DataMgrTest, VehicleConditionDefaultGtOperator)
{
    m_mgr->setVehicleSafeCondition("Value", "10", "??", 0x01);
    m_mgr->updateVehicleStatus("Value", "20");
    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x00);
}

TEST_F(DataMgrTest, VehicleConditionMissingVehicleData)
{
    m_mgr->setVehicleSafeCondition("Speed", "3", "<", 0x02);
    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x02);
}

TEST_F(DataMgrTest, VehicleConditionNullCheckFunction)
{
    m_mgr->updateVehicleStatus("NullKey", "5");
    m_mgr->m_vehicleConditionVec.push_back(VehicleCondition{"NullKey", "10", "<", nullptr, 0x0A});

    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x0A);
}

TEST_F(DataMgrTest, MultipleConditionsAllPass)
{
    m_mgr->setVehicleSafeCondition("Speed", "3", "<", 0x02);
    m_mgr->setVehicleSafeCondition("Gear", "P", "=", 0x05);
    m_mgr->setVehicleSafeCondition("Voltage", "8500", ">=", 0x03);
    m_mgr->setVehicleSafeCondition("Voltage", "16500", "<=", 0x04);

    m_mgr->updateVehicleStatus("Speed", "1.0");
    m_mgr->updateVehicleStatus("Gear", "P");
    m_mgr->updateVehicleStatus("Voltage", "12000");

    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x00);
}

TEST_F(DataMgrTest, MultipleConditionsFirstFails)
{
    m_mgr->setVehicleSafeCondition("Speed", "3", "<", 0x02);
    m_mgr->setVehicleSafeCondition("Gear", "P", "=", 0x05);

    m_mgr->updateVehicleStatus("Speed", "10.0");
    m_mgr->updateVehicleStatus("Gear", "P");

    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x02);
}

TEST_F(DataMgrTest, MultipleConditionsSecondFails)
{
    m_mgr->setVehicleSafeCondition("Speed", "3", "<", 0x02);
    m_mgr->setVehicleSafeCondition("Gear", "P", "=", 0x05);

    m_mgr->updateVehicleStatus("Speed", "1.0");
    m_mgr->updateVehicleStatus("Gear", "D");

    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x05);
}

TEST_F(DataMgrTest, NoConditionsReturnsOk)
{
    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x00);
}

TEST_F(DataMgrTest, UpdateVehicleStatusOverwritesPreviousValue)
{
    m_mgr->setVehicleSafeCondition("Speed", "3", "<", 0x02);

    m_mgr->updateVehicleStatus("Speed", "10.0");
    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x02);

    m_mgr->updateVehicleStatus("Speed", "1.0");
    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x00);
}

TEST_F(DataMgrTest, StepStreamOperatorUnknown)
{
    std::ostringstream oss;
    oss << DataMgr::Step::kUnknown;
    EXPECT_NE(oss.str().find("kUnknown"), String::npos);
}

TEST_F(DataMgrTest, StepStreamOperatorExtract)
{
    std::ostringstream oss;
    oss << DataMgr::Step::kExtract;
    EXPECT_NE(oss.str().find("kExtract"), String::npos);
}

TEST_F(DataMgrTest, StepStreamOperatorTransfer)
{
    std::ostringstream oss;
    oss << DataMgr::Step::kTransfer;
    EXPECT_NE(oss.str().find("kTransfer"), String::npos);
}

TEST_F(DataMgrTest, StepStreamOperatorUcmmProcess)
{
    std::ostringstream oss;
    oss << DataMgr::Step::kUcmmProcess;
    EXPECT_NE(oss.str().find("kUcmmProcess"), String::npos);
}

TEST_F(DataMgrTest, StepStreamOperatorDefault)
{
    auto unknownStep = static_cast<DataMgr::Step>(255);
    std::ostringstream oss;
    oss << unknownStep;
    EXPECT_NE(oss.str().find("Unknown"), String::npos);
}

TEST_F(DataMgrTest, ProgressWeightDistribution)
{
    m_mgr->setProgress(DataMgr::Step::kExtract, 100);
    Percent extractDone = m_mgr->getProgress();

    DataMgr mgr2(m_logger);
    mgr2.setProgress(DataMgr::Step::kUcmmProcess, 100);
    Percent ucmmDone = mgr2.getProgress();

    EXPECT_GT(ucmmDone, extractDone);
}

TEST_F(DataMgrTest, IncProgressFromZero)
{
    m_mgr->incProgress(DataMgr::Step::kExtract, 50);
    EXPECT_GT(m_mgr->getProgress(), 0U);
}

TEST_F(DataMgrTest, IncProgressOnUnknownStep)
{
    m_mgr->incProgress(DataMgr::Step::kUnknown, 50);
    EXPECT_EQ(m_mgr->getProgress(), 0U);
}

TEST_F(DataMgrTest, ResetThenSetProgress)
{
    m_mgr->setProgress(DataMgr::Step::kExtract, 100);
    m_mgr->reset();
    EXPECT_EQ(m_mgr->getProgress(), 0U);

    m_mgr->setProgress(DataMgr::Step::kExtract, 50);
    EXPECT_GT(m_mgr->getProgress(), 0U);
}

TEST_F(DataMgrTest, LtWithInvalidStringCatchesException)
{
    m_mgr->setVehicleSafeCondition("Speed", "abc", "<", 0x02);
    m_mgr->updateVehicleStatus("Speed", "xyz");
    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x02);
}

TEST_F(DataMgrTest, LeqWithInvalidStringCatchesException)
{
    m_mgr->setVehicleSafeCondition("Speed", "abc", "<=", 0x02);
    m_mgr->updateVehicleStatus("Speed", "xyz");
    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x02);
}

TEST_F(DataMgrTest, GtWithInvalidStringCatchesException)
{
    m_mgr->setVehicleSafeCondition("Speed", "abc", ">=", 0x02);
    m_mgr->updateVehicleStatus("Speed", "xyz");
    EXPECT_EQ(m_mgr->checkVehicleConditions(), 0x02);
}

TEST_F(DataMgrTest, GetStepWeightDefaultForInvalidStep)
{
    auto step = static_cast<DataMgr::Step>(255);
    m_mgr->setProgress(step, 50U);
    EXPECT_EQ(m_mgr->getProgress(), 0U);
}

}  // namespace ucmm
}  // namespace bsw
}  // namespace bosch
