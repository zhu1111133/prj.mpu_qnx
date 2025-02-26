// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
// (c) [2021-2024] by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// =============================================================================
#include <bosch/vrte/tsync/tsync-ptp-lib/tsync_ptp_lib.h>
#include <fcntl.h>
#include <gtest/gtest.h>
#include <sys/mman.h>
#include <sys/stat.h>

#include <chrono>
#include <map>
#include <thread>
#include <atomic>


#include <ara/core/string_view.h>

namespace tsync_ptp_lib_result_bt {

/// @brief Component/Binary Tests of Tsync PTP Library
///
/// @page TsyncPTPLibBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
///
///  .. test_spec:: TsyncBtFixture
///      :id: TS_CT_TS_BT_TSYNC-PTP-LIB
///      :status: accepted
///      :satisfied_by: BT_CT_TESTFILE_TSYNC_PTP_LIB
///      :tests: SWS_TSYNC_PTP_LIB_0001, SWS_TSYNC_PTP_LIB_0002, SWS_TSYNC_PTP_LIB_0003, SWS_TSYNC_PTP_LIB_0004,
///              SWS_TSYNC_PTP_LIB_0005, SWS_TSYNC_PTP_LIB_0006, SWS_TSYNC_PTP_LIB_0007, SWS_TSYNC_PTP_LIB_0008,
///              SWS_TSYNC_PTP_LIB_0009, SWS_TSYNC_PTP_LIB_0010, SWS_TSYNC_PTP_LIB_0011, SC_TSYNC_PTP_LIBRARY, SB_LIBRB_TSYNC_PTP
///      :tags: test_req_based, test_interface
///
///      **Test Scope:**
///
///          This test acts as both a Component & Binary test, to verify the -
///
///          - Single modelled logical component :need:`SC_TSYNC_PTP_LIBRARY`
///          - Public APIs offered by :need:`SB_LIBRB_TSYNC_PTP`
///
///      **Test Design:**
///
///          The tests use the tsync-ptp-lib APIs to verify correct functionality and the verification criteria of each
///          fulufilled requirement. The GoogleTest Framework is used to first setup the test-fixture, followed by the
///          validation of the test expectations/assertions for each test-case. The test-binary is copied over onto the
///          test-image consisting of the base BSP image for the variant-under-test together with its dependencies (in
///          this case, the GoogleTest libraries), and the pytatoo testing framework is used to execute the tests remotely
///          on the target image and copy the result files back onto the Host PC, which are generated into the HTML docs.
///
///      **Test Cases:**
///
///          .. doxygenpage:: tsync_ptp_lib_binary_tests_case_doxypage
///              :project: tsync-ptp-lib
///
/// @endverbatim
/// @}

class TsyncBtFixture : public ::testing::Test {
   protected:
    void SetUp() override {
        transmission_callback_triggered.store(false);
        current_fixture_instance_ = this;
    }

    void TearDown() override {
        current_fixture_instance_ = nullptr;
    }

   public:
    static TsyncBtFixture* current_fixture_instance_;
    std::atomic<bool> transmission_callback_triggered;
};

TsyncBtFixture* TsyncBtFixture::current_fixture_instance_ = nullptr;

// forward declarations
TSync_ReturnType Tsync_TransmissionCallback(TSync_SynchronizedTimeBaseType handle);

bool operator==(const TSync_TimeStampType& lhs, const TSync_TimeStampType& rhs) {
    return (lhs.timeBaseStatus == rhs.timeBaseStatus && lhs.nanoseconds == rhs.nanoseconds &&
            lhs.seconds == rhs.seconds && lhs.secondsHi == rhs.secondsHi);
}

bool operator==(const TSync_UserDataType& lhs, const TSync_UserDataType& rhs) {
    if (lhs.userDataLength != rhs.userDataLength) {
        return false;
    }

    switch (lhs.userDataLength) {
        case 0:
            return true;
        case 1:
            return (lhs.userByte0 == rhs.userByte0);
        case 2:
            return (lhs.userByte0 == rhs.userByte0 && lhs.userByte1 == rhs.userByte1);
        case 3:
            return (lhs.userByte0 == rhs.userByte0 && lhs.userByte1 == rhs.userByte1 && lhs.userByte2 == rhs.userByte2);
        default:
            return false;
    }
}

bool operator==(const TSync_VirtualLocalTimeType& lhs, const TSync_VirtualLocalTimeType& rhs) {
    return (lhs.nanosecondsHi == rhs.nanosecondsHi && lhs.nanosecondsLo == rhs.nanosecondsLo);
}

TSync_ReturnType Tsync_TransmissionCallback(TSync_SynchronizedTimeBaseType timebase_id) {
    std::cerr << "Tsync_TransmissionCallback() with timebase id " << timebase_id << std::endl;

    if(TsyncBtFixture::current_fixture_instance_ == nullptr) {
        std::cerr << "TsyncBtFixture::current_fixture_instance_ is nullptr" << std::endl;
        return E_NOT_OK;
    }

    TsyncBtFixture::current_fixture_instance_->transmission_callback_triggered.store(true);
    return E_OK;
}

/// @page tsync_ptp_lib_binary_tests_case_doxypage
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the initialization and deinitialization of `tsync-ptp-lib`.**
///
/// **Verifies:** :need:`SWS_TSYNC_PTP_LIB_0001` and :need:`SWS_TSYNC_PTP_LIB_0002`
///
/// **Expected Result:**
///   All assertions hold.
///
/// @endverbatim
/// @}

TEST_F(TsyncBtFixture, InitializeDeinitializeLibrary_Test) {
    TSync_ReturnType res = TSync_Open();
    ASSERT_EQ(E_OK, res);
    TSync_Close();
}

/// @page tsync_ptp_lib_binary_tests_case_doxypage
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the opening and closing of a single timebase.**
///
/// **Verifies:** :need:`SWS_TSYNC_PTP_LIB_0003` and :need:`SWS_TSYNC_PTP_LIB_0004`
///
/// **Expected Result:**
///   All assertions hold.
///
/// @endverbatim
/// @}
TEST_F(TsyncBtFixture, OpenCloseTimebase_Test) {
    TSync_ReturnType res = TSync_Open();
    ASSERT_EQ(E_OK, res);
    TSync_TimeBaseHandleType handle = TSync_OpenTimebase(1);
    ASSERT_NE(TSYNC_INVALID_HANDLE, handle);
    TSync_CloseTimebase(handle);
    TSync_Close();
}

/// @page tsync_ptp_lib_binary_tests_case_doxypage
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the writing and reading of a single timebase.**
///
/// **Verifies:** :need:`SWS_TSYNC_PTP_LIB_0005` and :need:`SWS_TSYNC_PTP_LIB_0006`
///
/// **Expected Result:**
///   All assertions hold.
///
/// @endverbatim
/// @}
TEST_F(TsyncBtFixture, BusSetGetGlobalTime_Test) {
    TSync_ReturnType res = TSync_Open();
    ASSERT_EQ(E_OK, res);
    TSync_TimeBaseHandleType handle = TSync_OpenTimebase(1);
    ASSERT_NE(TSYNC_INVALID_HANDLE, handle);
    TSync_TimeStampType ts;
    ts.timeBaseStatus = 0u;
    ts.nanoseconds = 11;
    ts.seconds = 22;
    ts.secondsHi = 33;
    TSync_UserDataType ud;
    ud.userDataLength = 3;
    ud.userByte0 = 1;
    ud.userByte1 = 2;
    ud.userByte2 = 3;
    TSync_VirtualLocalTimeType vt;
    vt.nanosecondsHi = 4711;
    vt.nanosecondsLo = 3812;
    // NOTE: measureDataPtr is currently being ignored
    res = TSync_BusSetGlobalTime(handle, &ts, &ud, nullptr, &vt);
    ASSERT_EQ(E_OK, res);
    TSync_TimeStampType ts_read = {};
    TSync_UserDataType ud_read = {};
    TSync_VirtualLocalTimeType vt_read = {};
    res = TSync_BusGetGlobalTime(handle, &ts_read, &ud_read, nullptr, &vt_read);
    ASSERT_EQ(E_OK, res);

    // Sync status after first TSync_BusSetGlobalTime must be 8
    TSync_TimeBaseStatusType status_expected = 1<<TIMEBASE_STATUS_BIT_GLOBAL_SYNC;

    ASSERT_EQ(status_expected, ts_read.timeBaseStatus);
    ASSERT_TRUE(ts.nanoseconds == ts_read.nanoseconds);
    ASSERT_TRUE(ts.seconds == ts_read.seconds);
    ASSERT_TRUE(ts.secondsHi == ts_read.secondsHi);

    ASSERT_TRUE(ud == ud_read);
    ASSERT_TRUE(vt == vt_read);
    TSync_CloseTimebase(handle);
    TSync_Close();
}

/// @page tsync_ptp_lib_binary_tests_case_doxypage
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Check that a bus transmission can be triggered successfully for a timebase.
///
/// **Verifies:** :need:`SWS_TSYNC_PTP_LIB_0007`
///
/// **Expected Result:** All assertions hold.
///
/// @endverbatim
/// @}
TEST_F(TsyncBtFixture, TriggerTransmissionCallback_Test) {
    // currently regularly aborts with
    // "tsync_db_CloseTimebase - OsSemUnlink failed for semaphore /p_sysclock (2)."
    TSync_ReturnType res = TSync_Open();
    ASSERT_EQ(E_OK, res);
    TSync_TimeBaseHandleType handle = TSync_OpenTimebase(1);
    ASSERT_NE(TSYNC_INVALID_HANDLE, handle);
    // register the callback (normally done by ptpd)
    res = TSync_RegisterTransmitGlobalTimeCallback(handle, Tsync_TransmissionCallback);
    ASSERT_EQ(E_OK, res);
    ASSERT_FALSE(TsyncBtFixture::transmission_callback_triggered.load());
    // trigger immediate transmission
    res = TSync_TransmitGlobalTime(handle);
    ASSERT_EQ(E_OK, res);
    // give the callback triggering thread a chance to run
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    ASSERT_TRUE(TsyncBtFixture::transmission_callback_triggered.load());
    TSync_CloseTimebase(handle);
    TSync_Close();
}

/// @page tsync_ptp_lib_binary_tests_case_doxypage
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:**Check that the current virtual local time can be obtained successfully.
///
/// **Verifies:** :need:`SWS_TSYNC_PTP_LIB_0008`
///
/// **Expected Result:** All assertions hold.
///
/// @endverbatim
/// @}
TEST_F(TsyncBtFixture, GetVirtualLocalTime_Test) {
    TSync_ReturnType res = TSync_Open();
    ASSERT_EQ(E_OK, res);
    TSync_TimeBaseHandleType handle = TSync_OpenTimebase(1);
    ASSERT_NE(TSYNC_INVALID_HANDLE, handle);
    TSync_VirtualLocalTimeType vlt = {};
    res = TSync_GetCurrentVirtualLocalTime(handle, &vlt);
    ASSERT_EQ(E_OK, res);
    TSync_CloseTimebase(handle);
    TSync_Close();
}

/// @page tsync_ptp_lib_binary_tests_case_doxypage
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Check that a transmission callback can be registered successfully for a timebase.
///
/// **Verifies:** :need:`SWS_TSYNC_PTP_LIB_0009`
///
/// **Expected Result:** All assertions hold.
///
/// @endverbatim
/// @}
TEST_F(TsyncBtFixture, RegisterTransmissionCallback_Test) {
    TSync_ReturnType res = TSync_Open();
    ASSERT_EQ(E_OK, res);
    TSync_TimeBaseHandleType handle = TSync_OpenTimebase(1);
    ASSERT_NE(TSYNC_INVALID_HANDLE, handle);
    res = TSync_RegisterTransmitGlobalTimeCallback(handle, Tsync_TransmissionCallback);
    ASSERT_EQ(E_OK, res);
    TSync_CloseTimebase(handle);
    TSync_Close();
}

/// @page tsync_ptp_lib_binary_tests_case_doxypage
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Check the Timeout status set for the referenced Time Base.
///
/// **Verifies:** :need:`SWS_TSYNC_PTP_LIB_0010`
///
/// **Expected Result:** All assertions hold.
///
/// @endverbatim
/// @}
TEST_F(TsyncBtFixture, TSync_SetTimeoutStatus_Test) {

    TSync_ReturnType result = TSync_Open();
    ASSERT_EQ(result, E_OK);

    TSync_TimeBaseHandleType handle = TSync_OpenTimebase(1);
    ASSERT_NE(handle, TSYNC_INVALID_HANDLE);

    TSync_TimeStampType ts;
    ts.timeBaseStatus = 0u;
    TSync_UserDataType ud;
    TSync_VirtualLocalTimeType vt;

    // Call TSync_BusSetGlobalTime before setting timeout bit
    // Status will be 8
    result = TSync_BusSetGlobalTime(handle, &ts, nullptr, nullptr, &vt);
    ASSERT_EQ(result, E_OK);

    // Read out the time back
    result = TSync_BusGetGlobalTime(handle, &ts, &ud, nullptr, &vt);
    ASSERT_EQ(result, E_OK);

    // Status has only 1 bit set for the first time- Sync bit - 0000 1000
    TSync_TimeBaseStatusType status_expected = 1<<TIMEBASE_STATUS_BIT_GLOBAL_SYNC;
    ASSERT_EQ(status_expected, ts.timeBaseStatus);

    // Set timeout
    result = TSync_SetTimeoutStatus(handle);
    ASSERT_EQ(result, E_OK);

    // Read out the time back
    result = TSync_BusGetGlobalTime(handle, &ts, &ud, nullptr, &vt);
    ASSERT_EQ(result, E_OK);

    // Status must have 2 bits set - Timeout bit and Sync bit - 0000 1001
    status_expected = (1<<TIMEBASE_STATUS_BIT_GLOBAL_SYNC | 1<<TIMEBASE_STATUS_BIT_TIMEOUT);

    // Call TSync_BusSetGlobalTime again to check if Timeout bit resets
    result = TSync_BusSetGlobalTime(handle, &ts, nullptr, nullptr, &vt);
    ASSERT_EQ(result, E_OK);

    // Read out the time back
    result = TSync_BusGetGlobalTime(handle, &ts, &ud, nullptr, &vt);
    ASSERT_EQ(result, E_OK);

    // TSync_BusSetGlobalTime must reset the Timeout bit
    // Status has only 1 bit set - Sync bit - 0000 1000
    status_expected = 1 << TIMEBASE_STATUS_BIT_GLOBAL_SYNC;
    ASSERT_EQ(status_expected, ts.timeBaseStatus);
    TSync_CloseTimebase(handle);
    TSync_Close();
}

/// @page tsync_ptp_lib_binary_tests_case_doxypage
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Check that the timebase configuration can be correctly consumed
///
/// **Verifies:** :need:`SWS_TSYNC_PTP_LIB_0011`
///
/// **Expected Result:** All assertions hold.
///
/// @endverbatim
/// @}
TEST_F(TsyncBtFixture, TSync_GetTimebaseConfiguration_Test) {
    TSync_ReturnType result = TSync_Open();
    ASSERT_EQ(result, E_OK);

    TSync_TimeBaseHandleType handle = TSync_OpenTimebase(1);
    ASSERT_NE(handle, TSYNC_INVALID_HANDLE);

    TSync_TimeBaseConfiguration cfg;

    result = TSync_GetTimebaseConfiguration(handle, &cfg);
    ASSERT_EQ(result, E_OK);

    // just do some spot checks here for now
    ASSERT_EQ(cfg.crcSupport, TSYNC_CRC_SUPPORTED);
    ASSERT_EQ(cfg.messageCompliance, TSYNC_MC_IEEE8021AS_AUTOSAR);
    ASSERT_EQ(cfg.crcValidation, TSYNC_CRC_VALIDATED);
    ASSERT_EQ(cfg.subTlvConfig.followUpStatusSubTLV, TSYNC_SUBTLV_NOT_SUPPORTED);
    ASSERT_EQ(cfg.subTlvConfig.followUpTimeSubTLV, TSYNC_SUBTLV_SUPPORTED);
    ASSERT_EQ(cfg.subTlvConfig.followUpUserDataSubTLV, TSYNC_SUBTLV_SUPPORTED);

    ASSERT_EQ(cfg.numFupDataIdEntries, 16U);
    int i = 1;
    for(auto v : cfg.fupDataIdList) {
        ASSERT_EQ(v, i++);
    }
    ASSERT_EQ(cfg.vLanPriority, 2U);

    TSync_CloseTimebase(handle);
    TSync_Close();
}

} // tsync_ptp_lib_result_bt
