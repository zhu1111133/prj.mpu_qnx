#include <gtest/gtest.h>
#include <gmock/gmock.h>

//#include "SystemWrap_priv.h"
#include "hwmonitor_diag_proxy.hpp"
#include "rb/diag/svi_soceventdata_proxy.h"

//#include "SystemTypes.h"
//#include "mockcpp.hpp"

using namespace testing;
using namespace bosch::hwmonitor;
using namespace ara::com;

//#define CPU_CORE_NUM 12
class CommuClient_UT : public ::testing::Test
{
public:
    CommuClient_UT() {};
    ~CommuClient_UT() override {};
    void SetUp() override {
    }

    void TearDown() override {

    }

};

TEST_F(CommuClient_UT, setEventStatus_TEST)
{
    CommuClient mm;
    mm.m_SocEventData_Proxy = nullptr;
    mm.setEventStatus(EventID_type::FAULT_Main_SOC_Load_High,EventStatus_type::FAULT_STATUS_PASSED);
}






