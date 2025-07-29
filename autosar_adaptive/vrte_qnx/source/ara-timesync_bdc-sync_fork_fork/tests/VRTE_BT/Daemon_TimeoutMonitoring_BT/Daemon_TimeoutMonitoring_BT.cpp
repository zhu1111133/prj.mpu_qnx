//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

// TODO: at ":tests:"": add arch elements for linkage (not modeled yet)

/// @brief TimeoutMonitoring Binary Tests
///
/// @page TimeoutMonitoringBinaryTests
/// @{
/// @verbatim embed:rst:leading-slashes
///
/// .. test_spec:: DaemonTimeoutMonitoringTestFixture
///     :id: TS_CT_DAEMON_TIMEOUTMONITORING
///     :status: accepted
///     :satisfied_by: BT_TESTFILE_DAEMON_TIMEOUTMONITORING
///     :tests: SWS_TS_00032, SWS_AUTOSAR_TS_EXT_000001, SC_TSYNC_DAEMON, SB_TSYNC_DAEMON, PUB_TSYNC_TIMEBASESTATUS_INTERFACE
///     :tags: test_req_based, test_interface
///
///     **Test Scope:**
///
///         Tsync daemons timeout monitoring for the managed time bases.
///
///     **Test Design:**
///
///         Tsync daemon is launched with a valid timebase consumer configuration via the python tooling.
///         The binary test setup sets the timebase sync status to synchronized on startup. The test then
///         waits for the sync status to switch to the timeout state. This will happen since the ptp daemon
///         is not launched in this setup, so no timebase updates will be received.
///
///     **Test Cases:**
///
///         .. doxygengroup:: Daemon_TimeoutMonitoring_BT_Test_Cases
///            :project: tsync
///
/// @endverbatim
/// @}

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <mutex>
#include <thread>

#include "ara/core/instance_specifier.h"
#include "ara/tsync/synchronized_time_base_consumer.h"
#include "bosch/vrte/tsync/tsync-ptp-lib/tsync_ptp_lib_types.h"
#include "tsync-utility-lib/SharedMemTimeBaseWriter.h"
#include "tsync-utility-lib/TsyncIdMappingsHandler.h"

using namespace ara::tsync;
using ara::core::InstanceSpecifier;
using ara::core::StringView;

class DaemonTimeoutMonitoringTestFixture : public ::testing::Test {
   public:
    void SetUp() override {
        auto tb_name_opt = mappings_handler_.GetDomainName(12u);
        ASSERT_TRUE(tb_name_opt);
        auto tb_name = *tb_name_opt;
        SharedMemTimeBaseWriter writer(tb_name, false);
        writer.Open();
        std::lock_guard<SharedMemTimeBaseWriter> lock(writer);
        uint8_t status = static_cast<uint8_t>(1 << TIMEBASE_STATUS_BIT_GLOBAL_SYNC);
        writer.Write(status);
    }

    void TearDown() override {
    }

    TsyncIdMappingsHandler mappings_handler_;
};

/// @addtogroup Daemon_TimeoutMonitoring_BT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:** Check that the timeout state for the configured timebase is reached.
///
/// **Tests:** :need:`SWS_TS_00032`  :need:`SWS_AUTOSAR_TS_EXT_000001`
///
/// **Expected Result:** All assertions hold.
///
/// @endverbatim
TEST_F(DaemonTimeoutMonitoringTestFixture, GetTimeWithStatus_WillReportTimeout_Success) {
    SynchronizedTimeBaseConsumer consumer(InstanceSpecifier("gnssclock_consumer"));

    // Max number of runs through the loop
    constexpr uint32_t kMaxRuns = 10;
    bool success_flag = false;

    for (uint32_t i = 0; i < kMaxRuns; ++i) {
        auto status = consumer.GetTimeWithStatus();
        // tsync daemon will eventual set the timeout flag. We're not launching
        // ptpd for this test, so we'll never receive updates for this timebase
        success_flag = (status.GetSynchronizationStatus() == SynchronizationStatus::kTimeOut);
        if (!success_flag) {
            std::this_thread::sleep_for(std::chrono::seconds(1));
        } else {
            break;
        }
    }

    ASSERT_TRUE(success_flag);
}
