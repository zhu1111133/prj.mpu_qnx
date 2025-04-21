#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "SystemWrap_priv.h"

#include "EplReporter.h"

using namespace testing;
using namespace bosch::hwmonitor::utils;
using namespace bosch::hwmonitor::common;
using namespace bosch::hwmonitor::dosinterface;


class EPLReporter_UT : public ::testing::Test
{
public:
    EPLReporter_UT() {};
    ~EPLReporter_UT() override {};
    void SetUp() override {
    }

    void TearDown() override {

    }

};

TEST_F(EPLReporter_UT, report_success)
{
    EXPECT_CALL(wrapper->_epl, w_NvEpl_ReportError(_)).Times(1)
        .WillRepeatedly(Invoke([](const SS_ErrorReportFrame_t err)->SS_ReturnType_t {
            EXPECT_EQ(0xa001, err.ReporterId);
            EXPECT_EQ(0xb002, err.ErrorCode);
            EXPECT_EQ(0xc003, err.Error_Attribute);

            return SS_ReturnType_t::SS_E_OK;
        }));

    EXPECT_CALL(wrapper->_system, w_ClockCycles()).Times(1).WillRepeatedly(Return(~0));

    uint16_t reportId = 0xa001;
    uint32_t code = 0xb002;
    uint32_t attr = 0xc003;

    EPLReporter reporter(reportId);
    EXPECT_EQ(static_cast<int32_t>(SS_ReturnType_t::SS_E_OK), reporter.report(code, attr));

}

TEST_F(EPLReporter_UT, report_id_code_attr_not_eq)
{
    EXPECT_CALL(wrapper->_epl, w_NvEpl_ReportError(_)).Times(1)
        .WillRepeatedly(Invoke([](const SS_ErrorReportFrame_t err)->SS_ReturnType_t {
            EXPECT_NE(0xa001, err.ReporterId);
            EXPECT_NE(0xb002, err.ErrorCode);
            EXPECT_NE(0xc003, err.Error_Attribute);

            return SS_ReturnType_t::SS_E_OK;
        }));

    EXPECT_CALL(wrapper->_system, w_ClockCycles()).Times(1).WillRepeatedly(Return(~0));

    uint16_t reportId = 0xa002;
    uint32_t code = 0xb003;
    uint32_t attr = 0xc004;

    EPLReporter reporter(reportId);
    EXPECT_EQ(static_cast<int32_t>(SS_ReturnType_t::SS_E_OK), reporter.report(code, attr));

}


TEST_F(EPLReporter_UT, report_SS_E_NOK)
{
    EXPECT_CALL(wrapper->_epl, w_NvEpl_ReportError(_)).Times(1)
        .WillRepeatedly(Return(SS_ReturnType_t::SS_E_NOK));

    EXPECT_CALL(wrapper->_system, w_ClockCycles()).Times(1).WillRepeatedly(Return(~0));

    uint16_t reportId = 0xa002;
    uint32_t code = 0xb003;
    uint32_t attr = 0xc004;

    EPLReporter reporter(reportId);
    EXPECT_EQ(static_cast<int32_t>(SS_ReturnType_t::SS_E_NOK), reporter.report(code, attr));

}

TEST_F(EPLReporter_UT, report_SS_E_PRECON)
{
    EXPECT_CALL(wrapper->_epl, w_NvEpl_ReportError(_)).Times(1)
        .WillRepeatedly(Return(SS_ReturnType_t::SS_E_PRECON));

    EXPECT_CALL(wrapper->_system, w_ClockCycles()).Times(1).WillRepeatedly(Return(~0));

    uint16_t reportId = 0xa002;
    uint32_t code = 0xb003;
    uint32_t attr = 0xc004;

    EPLReporter reporter(reportId);
    EXPECT_EQ(static_cast<int32_t>(SS_ReturnType_t::SS_E_PRECON), reporter.report(code, attr));

}


TEST_F(EPLReporter_UT, report_invalid_return_value)
{
    EXPECT_CALL(wrapper->_epl, w_NvEpl_ReportError(_)).Times(3)
        .WillRepeatedly(Return(SS_ReturnType_t(-3)));

    EXPECT_CALL(wrapper->_system, w_ClockCycles()).Times(3).WillRepeatedly(Return(~0));

    uint16_t reportId = 0xa002;
    uint32_t code = 0xb003;
    uint32_t attr = 0xc004;

    EPLReporter reporter(reportId);
    EXPECT_NE(static_cast<int32_t>(SS_ReturnType_t::SS_E_OK), reporter.report(code, attr));
    EXPECT_NE(static_cast<int32_t>(SS_ReturnType_t::SS_E_NOK), reporter.report(code, attr));
    EXPECT_NE(static_cast<int32_t>(SS_ReturnType_t::SS_E_PRECON), reporter.report(code, attr));

}
