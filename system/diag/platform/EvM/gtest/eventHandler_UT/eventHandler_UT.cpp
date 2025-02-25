#include <iostream>
#include <tuple>
#include <vector>
#include <map>

#include "ara/core/promise.h"

#include "gtest/gtest.h"
#include "evmDispacther.h"
#include "eventHandler.h"
#include "DiagOSMStateClient.h"
// #include "eventConfig.h"
#include "Dem_Cfg_EventId.h"
#include "gtest/gtest.h"
#include "gmock/gmock.h"

using ::testing::AllArgs;
using ::testing::Eq;
using namespace Diag::EvM;

enum TimerType : uint8_t
{
    TIMER_TYPE_ONCE = 0,
    TIMER_TYPE_INFINITY
};

class MockTimer {
public:
    MOCK_METHOD(void, start, (int, std::function<void()>, TimerType), ());
};

class Mock_EventHandler
{
public:
    MOCK_METHOD(bool, matureEvtObserver, (uint16_t event, EVENT_STATUS status));
};

const std::map<EventID_type, uint16_t> evtSoc2McuMap
{
    // A CORE NETCOM
    {EventID_type::FAULT_FRL_LCR_Hdr_BlockCount,        DemConf_DemEventParameter_FAULT_FRL_LCR_Hdr_BlockCount},
    {EventID_type::FAULT_FRR_RCR_Hdr_BlockCount,        DemConf_DemEventParameter_FAULT_FRR_RCR_Hdr_BlockCount},
    {EventID_type::FAULT_RFC_LocHdr_BlockCounter,        DemConf_DemEventParameter_FAULT_RFC_LocHdr_BlockCounter},
    {EventID_type::FAULT_RFC_ObjHdr_BlockCounter,        DemConf_DemEventParameter_FAULT_RFC_ObjHdr_BlockCounter},
    {EventID_type::FAULT_RRL_LCR_Hdr_BlockCount,        DemConf_DemEventParameter_FAULT_RRL_LCR_Hdr_BlockCount},
    {EventID_type::FAULT_RRR_RCR_Hdr_BlockCount,        DemConf_DemEventParameter_FAULT_RRR_RCR_Hdr_BlockCount},
    {EventID_type::Fault_CAN2AOS_netcom_PublicCAN_Out_E2E_Error,        DemConf_DemEventParameter_Fault_CAN2AOS_netcom_PublicCAN_Out_E2E_Error},
    {EventID_type::Fault_DADDY2AOS_netcom_FctSafetyEnvInfo_Out_E2E_Error,        DemConf_DemEventParameter_Fault_DADDY2AOS_netcom_FctSafetyEnvInfo_Out_E2E_Error},
    {EventID_type::Fault_DADDY2AOS_netcom_HvmData_Out_E2E_Error,        DemConf_DemEventParameter_Fault_DADDY2AOS_netcom_HvmData_Out_E2E_Error},
    {EventID_type::Fault_DADDY2AOS_netcom_McuToSocFunctionState_Out_E2E_Error,        DemConf_DemEventParameter_Fault_DADDY2AOS_netcom_McuToSocFunctionState_Out_E2E_Error},
    {EventID_type::Fault_DADDY2AOS_netcom_RcoreUssMp_Out_E2E_Error,        DemConf_DemEventParameter_Fault_DADDY2AOS_netcom_RcoreUssMp_Out_E2E_Error},
    // A CORE VALIN
    {EventID_type::FAULT_ASU_1_ASUSysFailrSts,        DemConf_DemEventParameter_FAULT_ASU_1_ASUSysFailrSts},
    {EventID_type::FAULT_BNCM_4_BLEErrStatus,        DemConf_DemEventParameter_FAULT_BNCM_4_BLEErrStatus},
    {EventID_type::FAULT_FRL_LCR_Hdr_Radar_status,        DemConf_DemEventParameter_FAULT_FRL_LCR_Hdr_Radar_status},
    {EventID_type::FAULT_FRL_LCR_Hdr_TimeStampStatus,        DemConf_DemEventParameter_FAULT_FRL_LCR_Hdr_TimeStampStatus},
    {EventID_type::FAULT_FRR_RCR_Hdr_Radar_status,        DemConf_DemEventParameter_FAULT_FRR_RCR_Hdr_Radar_status},
    {EventID_type::FAULT_FRR_RCR_Hdr_TimeStampStatus,        DemConf_DemEventParameter_FAULT_FRR_RCR_Hdr_TimeStampStatus},
    {EventID_type::FAULT_FrontLeft_Radar_Timesync_Error,        DemConf_DemEventParameter_FAULT_FrontLeft_Radar_Timesync_Error},
    {EventID_type::FAULT_FrontRight_Radar_Timesync_Error,        DemConf_DemEventParameter_FAULT_FrontRight_Radar_Timesync_Error},
    {EventID_type::FAULT_Front_Radar_Timesync_Error,        DemConf_DemEventParameter_FAULT_Front_Radar_Timesync_Error},
    {EventID_type::FAULT_LHFPulseCounterFailSts,        DemConf_DemEventParameter_FAULT_LHFPulseCounterFailSts},
    {EventID_type::FAULT_LHRPulseCounterFailSts,        DemConf_DemEventParameter_FAULT_LHRPulseCounterFailSts},
    {EventID_type::FAULT_RFC_LocHdr_TimeStampStatus,        DemConf_DemEventParameter_FAULT_RFC_LocHdr_TimeStampStatus},
    {EventID_type::FAULT_RFC_ObjHdr_TimeStampStatus,        DemConf_DemEventParameter_FAULT_RFC_ObjHdr_TimeStampStatus},
    {EventID_type::FAULT_RFC_Status_ModulationStatus,        DemConf_DemEventParameter_FAULT_RFC_Status_ModulationStatus},
    {EventID_type::FAULT_RFC_Status_SensorState,        DemConf_DemEventParameter_FAULT_RFC_Status_SensorState},
    {EventID_type::FAULT_RHFPulseCounterFailSts,        DemConf_DemEventParameter_FAULT_RHFPulseCounterFailSts},
    {EventID_type::FAULT_RHRPulseCounterFailSts,        DemConf_DemEventParameter_FAULT_RHRPulseCounterFailSts},
    {EventID_type::FAULT_RRL_LCR_Hdr_Radar_status,        DemConf_DemEventParameter_FAULT_RRL_LCR_Hdr_Radar_status},
    {EventID_type::FAULT_RRL_LCR_Hdr_TimeStampStatus,        DemConf_DemEventParameter_FAULT_RRL_LCR_Hdr_TimeStampStatus},
    {EventID_type::FAULT_RRR_RCR_Hdr_Radar_status,        DemConf_DemEventParameter_FAULT_RRR_RCR_Hdr_Radar_status},
    {EventID_type::FAULT_RRR_RCR_Hdr_TimeStampStatus,        DemConf_DemEventParameter_FAULT_RRR_RCR_Hdr_TimeStampStatus},
    {EventID_type::FAULT_RearLeft_Radar_Timesync_Error,        DemConf_DemEventParameter_FAULT_RearLeft_Radar_Timesync_Error},
    {EventID_type::FAULT_RearRight_Radar_Timesync_Error,        DemConf_DemEventParameter_FAULT_RearRight_Radar_Timesync_Error},
    {EventID_type::FAULT_TosionBarTorqueValid,        DemConf_DemEventParameter_FAULT_TosionBarTorqueValid},
    // ESME
    {EventID_type::FAULT_AraCom_Gateway_Error,        DemConf_DemEventParameter_FAULT_AraCom_Gateway_Error},
    {EventID_type::FAULT_Dynamic_Fusion_Activity_Error,        DemConf_DemEventParameter_FAULT_Dynamic_Fusion_Activity_Error},
    {EventID_type::FAULT_Fct_Activity_Error,        DemConf_DemEventParameter_FAULT_Fct_Activity_Error},
    {EventID_type::FAULT_GNSS_Activity_Error,        DemConf_DemEventParameter_FAULT_GNSS_Activity_Error},
    {EventID_type::FAULT_Hdmapsrv_Activity_Error,        DemConf_DemEventParameter_FAULT_Hdmapsrv_Activity_Error},
    {EventID_type::FAULT_Hpa_Map_Service_Activity_Error,        DemConf_DemEventParameter_FAULT_Hpa_Map_Service_Activity_Error},
    {EventID_type::FAULT_IMU_Activity_Error,        DemConf_DemEventParameter_FAULT_IMU_Activity_Error},
    {EventID_type::FAULT_IMU_Calibration_Activity_Error,        DemConf_DemEventParameter_FAULT_IMU_Calibration_Activity_Error},
    {EventID_type::FAULT_IMU_Gateway_Error,        DemConf_DemEventParameter_FAULT_IMU_Gateway_Error},
    {EventID_type::FAULT_Local_Mapping_Gateway_Error,        DemConf_DemEventParameter_FAULT_Local_Mapping_Gateway_Error},
    {EventID_type::FAULT_Local_Msf_Activity_Error,        DemConf_DemEventParameter_FAULT_Local_Msf_Activity_Error},
    {EventID_type::FAULT_Map_Enhancement_Activity_Error,        DemConf_DemEventParameter_FAULT_Map_Enhancement_Activity_Error},
    {EventID_type::FAULT_Map_Loc_Provider_Gateway_Error,        DemConf_DemEventParameter_FAULT_Map_Loc_Provider_Gateway_Error},
    {EventID_type::FAULT_Motion_Control_Activity_Error,        DemConf_DemEventParameter_FAULT_Motion_Control_Activity_Error},
    {EventID_type::FAULT_NetCom_Gateway_Error,        DemConf_DemEventParameter_FAULT_NetCom_Gateway_Error},
    {EventID_type::FAULT_Offline_Calibration_Activity_Error,        DemConf_DemEventParameter_FAULT_Offline_Calibration_Activity_Error},
    {EventID_type::FAULT_Onboard_Mapping_Gateway_Error,        DemConf_DemEventParameter_FAULT_Onboard_Mapping_Gateway_Error},
    {EventID_type::FAULT_Online_Calibration_Activity_Error,        DemConf_DemEventParameter_FAULT_Online_Calibration_Activity_Error},
    {EventID_type::FAULT_Planning_Driving_Activity_Error,        DemConf_DemEventParameter_FAULT_Planning_Driving_Activity_Error},
    {EventID_type::FAULT_Planning_Hpa_Activity_Error,        DemConf_DemEventParameter_FAULT_Planning_Hpa_Activity_Error},
    {EventID_type::FAULT_RaPathRecorder_Gateway_Error,        DemConf_DemEventParameter_FAULT_RaPathRecorder_Gateway_Error},
    {EventID_type::FAULT_Rbp_Apa_Fct_Activity_Error,        DemConf_DemEventParameter_FAULT_Rbp_Apa_Fct_Activity_Error},
    {EventID_type::FAULT_Rbp_Env_Per_Activity_Error,        DemConf_DemEventParameter_FAULT_Rbp_Env_Per_Activity_Error},
    {EventID_type::FAULT_Rbp_Infra_Activity_Error,        DemConf_DemEventParameter_FAULT_Rbp_Infra_Activity_Error},
    {EventID_type::FAULT_Rbp_Infra_Gateway_Error,        DemConf_DemEventParameter_FAULT_Rbp_Infra_Gateway_Error},
    {EventID_type::FAULT_Rbp_Mca_Activity_Error,        DemConf_DemEventParameter_FAULT_Rbp_Mca_Activity_Error},
    {EventID_type::FAULT_Rbp_Mot_Core_Instance_Activity_Error,        DemConf_DemEventParameter_FAULT_Rbp_Mot_Core_Instance_Activity_Error},
    {EventID_type::FAULT_Rbp_Pmp_Psd_Ccp_Activity_Error,        DemConf_DemEventParameter_FAULT_Rbp_Pmp_Psd_Ccp_Activity_Error},
    {EventID_type::FAULT_Shadow_Record_Gateway_Error,        DemConf_DemEventParameter_FAULT_Shadow_Record_Gateway_Error},
    {EventID_type::FAULT_Someip_Gateway_Error,        DemConf_DemEventParameter_FAULT_Someip_Gateway_Error},
    {EventID_type::FAULT_VMPS_Gateway_Error,        DemConf_DemEventParameter_FAULT_VMPS_Gateway_Error},
    {EventID_type::FAULT_Viper_Driving_Activity_Error,        DemConf_DemEventParameter_FAULT_Viper_Driving_Activity_Error},
    {EventID_type::FAULT_Viper_Parking_Activity_Error,        DemConf_DemEventParameter_FAULT_Viper_Parking_Activity_Error}
};

class EventHandlerTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Initialize any preconditions
        eventHandler::mInstance = nullptr;
        std::cout << "SetUp runs before each case." << std::endl;
    }

    void TearDown() override {
        // Cleanup resources
        std::cout << "TearDown runs after each case." << std::endl;
    }
};

TEST_F(EventHandlerTest, SingletonBehavior) {
    // Create an instance
    eventHandler::createInstance(evtSoc2McuMap);

    // Verify that the same instance is returned
    eventHandler& instance1 = eventHandler::getInstance();
    eventHandler& instance2 = eventHandler::getInstance();
    EXPECT_EQ(&instance1, &instance2);

    // Attempt to create another instance should log an error
    eventHandler::createInstance(evtSoc2McuMap);
}

// Test case for getInstance without calling createInstance
TEST_F(EventHandlerTest, GetInstance_WithoutCreateInstance_ShouldThrow) {
    // Ensure getInstance throws an error if createInstance hasn't been called
    EXPECT_THROW(eventHandler::getInstance(), std::runtime_error);
}

TEST_F(EventHandlerTest, addEventList)
{
    eventHandler::createInstance(evtSoc2McuMap);
    eventHandler& mpTestee = eventHandler::getInstance();
    mpTestee.mMatureEvtList.clear();
    std::vector<uint8_t> expect_result;
    expect_result.push_back(0x00);
    expect_result.push_back(0x01);
    expect_result.push_back(0x00);
    EXPECT_TRUE(mpTestee.addEventList(0x0001, EVENT_STATUS::PASSED));
    EXPECT_EQ(expect_result.size(), mpTestee.mMatureEvtList.size());
    for(int i = 0; i < expect_result.size(); i++)
    {
        EXPECT_EQ(expect_result[i], mpTestee.mMatureEvtList[i]);
    }
    expect_result.push_back(0x00);
    expect_result.push_back(0x01);
    expect_result.push_back(0x00);
    EXPECT_TRUE(mpTestee.addEventList(0x0001, EVENT_STATUS::PASSED));
    EXPECT_EQ(expect_result.size(), mpTestee.mMatureEvtList.size());
    for(int i = 0; i < expect_result.size(); i++)
    {
        EXPECT_EQ(expect_result[i], mpTestee.mMatureEvtList[i]);
    }

}

TEST_F(EventHandlerTest, test_helper)
{
    eventHandler::createInstance(evtSoc2McuMap);
    eventHandler& mpTestee = eventHandler::getInstance();

    EXPECT_FALSE(mpTestee.isEventValid(EventID_type::EVNET_MAXVALUE));
    EXPECT_TRUE(mpTestee.isEventValid(EventID_type::FAULT_ASU_1_ASUSysFailrSts));

    EXPECT_FALSE(mpTestee.isEventStatusValid(EventStatus_type::FAULT_STATUS_MAXVALUE));
    EXPECT_TRUE(mpTestee.isEventStatusValid(EventStatus_type::FAULT_STATUS_PASSED));

    for(const auto c : mpTestee.mMpEventStatus)
    {
        EXPECT_EQ(c.first, mpTestee.convert(c.second));
        EXPECT_EQ(c.second, mpTestee.convert(c.first));
    }

    EXPECT_EQ(EventStatus_type::FAULT_STATUS_MAXVALUE, mpTestee.convert(EVENT_STATUS::INVALID));
    EXPECT_EQ(EVENT_STATUS::INVALID, mpTestee.convert(EventStatus_type::FAULT_STATUS_MAXVALUE));

    // mpTestee->stop();

    EXPECT_CALL(evmDispacther::getInstance(), sendIncMsg).Times(1);
    mpTestee.mMatureEvtList.clear();
    std::vector<uint8_t> v1{1,2,3};
    mpTestee.mMatureEvtList.push(v1);
    mpTestee.mMatureEvtList.push(v1.data(), v1.size());
    mpTestee.sendEvtToMcu();
}

TEST_F(EventHandlerTest, setEventStatus)
{
    eventHandler::createInstance(evtSoc2McuMap);
    eventHandler& mpTestee = eventHandler::getInstance();
    EXPECT_CALL(evmDebounce::getInstance(), setEventStatus(Eq(DemConf_DemEventParameter_FAULT_ASU_1_ASUSysFailrSts), Eq(EVENT_STATUS::PASSED))).Times(2);
    mpTestee.setEventStatus(EventID_type::FAULT_ASU_1_ASUSysFailrSts, EventStatus_type::FAULT_STATUS_PASSED);
    mpTestee.setEventStatus(EventID_type::FAULT_ASU_1_ASUSysFailrSts, EventStatus_type::FAULT_STATUS_PASSED);
    EXPECT_CALL(evmDebounce::getInstance(), getEventStatus).Times(1);
    mpTestee.getEventStatus(EventID_type::FAULT_ASU_1_ASUSysFailrSts);
    mpTestee.setEventStatus(EventID_type::FAULT_ASU_1_ASUSysFailrSts, static_cast<EventStatus_type>(10));
}

TEST_F(EventHandlerTest, setEventStatusVector)
{
    eventHandler::createInstance(evtSoc2McuMap);
    eventHandler& mpTestee = eventHandler::getInstance();
    Vector_EventListItem faults{
        {.EVENT_ID = EventID_type::FAULT_ASU_1_ASUSysFailrSts, .EVENT_STATUS = EventStatus_type::FAULT_STATUS_PASSED},
        {.EVENT_ID = EventID_type::FAULT_ASU_1_ASUSysFailrSts, .EVENT_STATUS = EventStatus_type::FAULT_STATUS_MAXVALUE},
        {.EVENT_ID = EventID_type::EVNET_MAXVALUE, .EVENT_STATUS = EventStatus_type::FAULT_STATUS_MAXVALUE}
    };

    // EXPECT_CALL(evmDebounce::getInstance(), setEventStatus(Eq(DemConf_DemEventParameter_FAULT_Front_Wide_STG), Eq(EVENT_STATUS::PASSED))).Times(2);
    VFaultEvent v_params = {{DemConf_DemEventParameter_FAULT_ASU_1_ASUSysFailrSts, EVENT_STATUS::PASSED}};
    EXPECT_CALL(evmDebounce::getInstance(), setEventStatus(Eq(v_params))).Times(1);

    mpTestee.setEventStatusVector(faults);
    mpTestee.mEvtSoc2Mcu.clear();
    mpTestee.setEventStatusVector(faults);

}

TEST_F(EventHandlerTest, setEventStatusVector_long)
{
    eventHandler::createInstance(evtSoc2McuMap);
    eventHandler& mpTestee = eventHandler::getInstance();
    Vector_EventListItem faults{
        {.EVENT_ID = EventID_type::FAULT_FRL_LCR_Hdr_BlockCount, .EVENT_STATUS = EventStatus_type::FAULT_STATUS_PASSED},
        {.EVENT_ID = EventID_type::FAULT_FRR_RCR_Hdr_BlockCount, .EVENT_STATUS = EventStatus_type::FAULT_STATUS_PASSED},
        {.EVENT_ID = EventID_type::FAULT_RFC_LocHdr_BlockCounter, .EVENT_STATUS = EventStatus_type::FAULT_STATUS_PASSED},
        {.EVENT_ID = EventID_type::FAULT_RFC_ObjHdr_BlockCounter, .EVENT_STATUS = EventStatus_type::FAULT_STATUS_PASSED},
        {.EVENT_ID = EventID_type::FAULT_RRL_LCR_Hdr_BlockCount, .EVENT_STATUS = EventStatus_type::FAULT_STATUS_PASSED},
        {.EVENT_ID = EventID_type::FAULT_RRR_RCR_Hdr_BlockCount, .EVENT_STATUS = EventStatus_type::FAULT_STATUS_PASSED},
        {.EVENT_ID = EventID_type::Fault_CAN2AOS_netcom_PublicCAN_Out_E2E_Error, .EVENT_STATUS = EventStatus_type::FAULT_STATUS_PASSED},
        {.EVENT_ID = EventID_type::Fault_DADDY2AOS_netcom_FctSafetyEnvInfo_Out_E2E_Error, .EVENT_STATUS = EventStatus_type::FAULT_STATUS_PASSED},
        {.EVENT_ID = EventID_type::Fault_DADDY2AOS_netcom_HvmData_Out_E2E_Error, .EVENT_STATUS = EventStatus_type::FAULT_STATUS_PASSED},
        {.EVENT_ID = EventID_type::Fault_DADDY2AOS_netcom_McuToSocFunctionState_Out_E2E_Error, .EVENT_STATUS = EventStatus_type::FAULT_STATUS_PASSED},
        {.EVENT_ID = EventID_type::Fault_DADDY2AOS_netcom_RcoreUssMp_Out_E2E_Error, .EVENT_STATUS = EventStatus_type::FAULT_STATUS_PASSED}
    };

    // EXPECT_CALL(evmDebounce::getInstance(), setEventStatus(Eq(DemConf_DemEventParameter_FAULT_Front_Wide_STG), Eq(EVENT_STATUS::PASSED))).Times(2);
    VFaultEvent v_params = 
    {
        {DemConf_DemEventParameter_FAULT_FRL_LCR_Hdr_BlockCount, EVENT_STATUS::PASSED},
        {DemConf_DemEventParameter_FAULT_FRR_RCR_Hdr_BlockCount, EVENT_STATUS::PASSED},
        {DemConf_DemEventParameter_FAULT_RFC_LocHdr_BlockCounter, EVENT_STATUS::PASSED},
        {DemConf_DemEventParameter_FAULT_RFC_ObjHdr_BlockCounter, EVENT_STATUS::PASSED},
        {DemConf_DemEventParameter_FAULT_RRL_LCR_Hdr_BlockCount, EVENT_STATUS::PASSED},
        {DemConf_DemEventParameter_FAULT_RRR_RCR_Hdr_BlockCount, EVENT_STATUS::PASSED},
        {DemConf_DemEventParameter_Fault_CAN2AOS_netcom_PublicCAN_Out_E2E_Error, EVENT_STATUS::PASSED},
        {DemConf_DemEventParameter_Fault_DADDY2AOS_netcom_FctSafetyEnvInfo_Out_E2E_Error, EVENT_STATUS::PASSED},
        {DemConf_DemEventParameter_Fault_DADDY2AOS_netcom_HvmData_Out_E2E_Error, EVENT_STATUS::PASSED},
        {DemConf_DemEventParameter_Fault_DADDY2AOS_netcom_McuToSocFunctionState_Out_E2E_Error, EVENT_STATUS::PASSED},
        {DemConf_DemEventParameter_Fault_DADDY2AOS_netcom_RcoreUssMp_Out_E2E_Error, EVENT_STATUS::PASSED}
    };
    EXPECT_CALL(evmDebounce::getInstance(), setEventStatus(Eq(v_params))).Times(1);

    mpTestee.setEventStatusVector(faults);
    mpTestee.mEvtSoc2Mcu.clear();
    mpTestee.setEventStatusVector(faults);

}

TEST_F(EventHandlerTest, getEventStatus_invalid)
{
    eventHandler::createInstance(evtSoc2McuMap);
    eventHandler& mpTestee = eventHandler::getInstance();
    mpTestee.getEventStatus(EventID_type::EVNET_MAXVALUE);
}

TEST_F(EventHandlerTest, setEventStatus_not_configured)
{
    eventHandler::createInstance(evtSoc2McuMap);
    eventHandler& mpTestee = eventHandler::getInstance();
    mpTestee.mEvtSoc2Mcu.clear();
    mpTestee.setEventStatus(EventID_type::FAULT_FRL_LCR_Hdr_BlockCount, EventStatus_type::FAULT_STATUS_PASSED);
}

TEST_F(EventHandlerTest, safeVector)
{
    safeVector<uint8_t> safe_vector;
    uint8_t *array = nullptr;
    size_t size = 0;
    safe_vector.push(array, size);
}


TEST_F(EventHandlerTest, test_helper2)
{
    eventHandler::createInstance(evtSoc2McuMap);
    eventHandler& mpTestee = eventHandler::getInstance();
    EXPECT_CALL(evmDispacther::getInstance(), sendIncMsg).Times(3);
    mpTestee.mMatureEvtList.clear();
    std::vector<uint8_t> v;
    v.assign(60,1);
    mpTestee.mMatureEvtList.push(v.data(), v.size());
    mpTestee.sendEvtToMcu();
}

// // test static functions to increase coverage of UT
// // these tests must be then end of UT to avoid effect other tests
// TEST_F(eventHandlerTest, static_functions)
// {
//     eventHandler::getInstance();

//     std::this_thread::sleep_for(std::chrono::milliseconds(200));
// }
