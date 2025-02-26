// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tsync-ptp-lib_BT.cpp
/// @brief     binary tests - tsync-ptp-lib API
//=============================================================================

///
/// @defgroup tsync-ptp-lib_Tests tsync-ptp-lib Binary Tests
/// @verbatim embed:rst:leading-slashes
///
/// .. test_spec:: TsyncIdMappingsSetupFixture
///     :id: TS_BT_TSYNC-PTP-LIB
///     :status: accepted
///     :satisfied_by: BT_TESTFILE_TSYNC_PTP_LIB
///     :tests: SWS_TSYNC_PTP_LIB_0001, SWS_TSYNC_PTP_LIB_0002, SWS_TSYNC_PTP_LIB_0003, SWS_TSYNC_PTP_LIB_0004,
///             SWS_TSYNC_PTP_LIB_0005, SWS_TSYNC_PTP_LIB_0006, SWS_TSYNC_PTP_LIB_0007, SWS_TSYNC_PTP_LIB_0008,
///             SWS_TSYNC_PTP_LIB_0009, SB_LIBRB_TSYNC_PTP, SC_TSYNC_PTP_LIBRARY
///
///     **Test Scope**
///      Tests the API of tsync-ptp-lib
///
///     **Test Design**
///      The tests use the tsync-ptp-lib API to verify correct functionality and the fulfillment of each defined
///      requirement.
///
/// @endverbatim

#include <bosch/vrte/tsync/tsync_ptp_lib.h>
#include <fcntl.h>
#include <gtest/gtest.h>
#include <sys/mman.h>
#include <sys/stat.h>

#include <chrono>
#include <map>
#include <thread>

class TsyncIdMappingsSetupFixture : public ::testing::Test {
   protected:
    void SetUp() override {
        current_fixture_instance_ = this;
        transmission_callback_triggered = false;
        CreateTimebaseMappingsShMemRegion();
        FillTimebaseIdMappings();
    }

    void TearDown() override {
        current_fixture_instance_ = nullptr;
        DestroyTimebaseMappingsShMemRegion();
    }

   private:
    void CreateTimebaseMappingsShMemRegion() {
        int file_descriptor = shm_open(TSYNC_ID_MAPPING_SHMEM_FILENAME, O_RDWR | O_CREAT, S_IROTH | S_IRWXG | S_IRWXU);
        if (file_descriptor < 0) {
            FAIL() << "TsyncIdMappingsSetupFixture::SetUp(): shm_open failed\n";
            return;
        }

        if (ftruncate(file_descriptor, TSYNC_ID_MAPPING_SHMEM_SIZE) != 0) {
            FAIL() << "TsyncIdMappingsSetupFixture::SetUp(): Unable to set shared memory block size\n";
            return;
        }

        timebase_id_mappings_ptr_ =
            mmap(nullptr, TSYNC_ID_MAPPING_SHMEM_SIZE, PROT_WRITE, MAP_SHARED, file_descriptor, 0);
        close(file_descriptor);
        if (!timebase_id_mappings_ptr_) {
            FAIL() << "TsyncIdMappingsSetupFixture::SetUp(): prepareTimebaseIdMappings() - mmap failed\n";
            return;
        }
    }

    void DestroyTimebaseMappingsShMemRegion() {
        if (timebase_id_mappings_ptr_) {
            munmap(timebase_id_mappings_ptr_, TSYNC_TIMEBASE_SHMEM_SIZE);
            timebase_id_mappings_ptr_ = nullptr;
        }
        int result = shm_unlink(TSYNC_ID_MAPPING_SHMEM_FILENAME);
        if (result) {
            FAIL() << "TsyncIdMappingsSetupFixture::TearDown():  - shm_unlink failed (" << errno << ")\n";
        }
    }

    void FillTimebaseIdMappings(void) {
        TSync_TimeBaseIdentifierMappingLayoutType* m =
            static_cast<TSync_TimeBaseIdentifierMappingLayoutType*>(timebase_id_mappings_ptr_);
        m->numMappings = static_cast<uint16_t>(time_base_mappings_.size());
        TSync_TimeBaseIdentifierMappingType* mappings = &m->mappings[0];

        for (auto const& v : time_base_mappings_) {
            mappings->timeBaseId = v.first;
            strncpy(mappings->instanceSpecifier, v.second.c_str(), sizeof(mappings->instanceSpecifier) - 1);
            mappings++;
        }
    }

    const std::map<TSync_SynchronizedTimeBaseType, std::string> time_base_mappings_ = {{1, "/TestMapping1"},
                                                                                       {2, "/TestMapping2"}};

    void* timebase_id_mappings_ptr_ = nullptr;

   public:
    static TsyncIdMappingsSetupFixture* current_fixture_instance_;
    bool transmission_callback_triggered = false;
};

TsyncIdMappingsSetupFixture* TsyncIdMappingsSetupFixture::current_fixture_instance_ = nullptr;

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

/// @addtogroup tsync-ptp-lib_Tests
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the initialization and deinitialization of `tsync-ptp-lib`.**
///
/// **Tests:** :ref:`SWS_TSYNC_PTP_LIB_0001 <SWS_TSYNC_PTP_LIB_0001.TSync_Open>`
///            :ref:`SWS_TSYNC_PTP_LIB_0002 <SWS_TSYNC_PTP_LIB_0002.TSync_Close>`
///
/// **Expected Result:**
///   All assertions hold.
///
/// @endverbatim
TEST_F(TsyncIdMappingsSetupFixture, InitializeDeinitializeLibrary_Test) {
    TSync_ReturnType res = TSync_Open();
    ASSERT_EQ(E_OK, res);
    TSync_Close();
}

/// @addtogroup tsync-ptp-lib_Tests
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the opening and closing of a single timebase.**
///
/// **Tests:** :ref:`SWS_TSYNC_PTP_LIB_0003 <SWS_TSYNC_PTP_LIB_0003.TSync_OpenTimebase>`
///            :ref:`SWS_TSYNC_PTP_LIB_0004 <SWS_TSYNC_PTP_LIB_0004.TSync_CloseTimebase>`
///
/// **Expected Result:**
///   All assertions hold.
///
/// @endverbatim
TEST_F(TsyncIdMappingsSetupFixture, OpenCloseTimebase_Test) {
    TSync_ReturnType res = TSync_Open();
    ASSERT_EQ(E_OK, res);
    TSync_TimeBaseHandleType handle = TSync_OpenTimebase(1);
    ASSERT_NE(TSYNC_INVALID_HANDLE, handle);
    TSync_CloseTimebase(handle);
    TSync_Close();
}

/// @addtogroup tsync-ptp-lib_Tests
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the writing and reading of a single timebase.**
///
/// **Tests:** :ref:`SWS_TSYNC_PTP_LIB_0005 <SWS_TSYNC_PTP_LIB_0005.TSync_BusSetGlobalTime>`
///            :ref:`SWS_TSYNC_PTP_LIB_0006 <SWS_TSYNC_PTP_LIB_0006.TSync_BusGetGlobalTime>`
///
/// **Expected Result:**
///   All assertions hold.
///
/// @endverbatim
TEST_F(TsyncIdMappingsSetupFixture, BusSetGetGlobalTime_Test) {
    TSync_ReturnType res = TSync_Open();
    ASSERT_EQ(E_OK, res);
    TSync_TimeBaseHandleType handle = TSync_OpenTimebase(2);
    ASSERT_NE(TSYNC_INVALID_HANDLE, handle);
    TSync_TimeStampType ts;
    ts.timeBaseStatus = TIMEBASE_STATUS_BIT_GLOBAL_SYNC;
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
    ASSERT_TRUE(ts == ts_read);
    ASSERT_TRUE(ud == ud_read);
    ASSERT_TRUE(vt == vt_read);
    TSync_CloseTimebase(handle);
    TSync_Close();
}

/// @addtogroup tsync-ptp-lib_Tests
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that a bus transmission can be triggered successfully for a timebase.**
///
/// **Tests:** :ref:`SWS_TSYNC_PTP_LIB_0007 <SWS_TSYNC_PTP_LIB_0007.TSync_TransmitGlobalTime>`
///
/// **Expected Result:**
///   All assertions hold.
///
/// @endverbatim
TEST_F(TsyncIdMappingsSetupFixture, TriggerTransmissionCallback_Test) {
    TSync_ReturnType res = TSync_Open();
    ASSERT_EQ(E_OK, res);
    TSync_TimeBaseHandleType handle = TSync_OpenTimebase(1);
    ASSERT_NE(TSYNC_INVALID_HANDLE, handle);
    res = TSync_RegisterTransmitGlobalTimeCallback(handle, Tsync_TransmissionCallback);
    ASSERT_EQ(E_OK, res);
    ASSERT_FALSE(TsyncIdMappingsSetupFixture::transmission_callback_triggered);
    res = TSync_TransmitGlobalTime(handle);
    ASSERT_EQ(E_OK, res);
    // give the callback triggering thread a chance to run
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    ASSERT_TRUE(TsyncIdMappingsSetupFixture::transmission_callback_triggered);
    TSync_CloseTimebase(handle);
    TSync_Close();
}

/// @addtogroup tsync-ptp-lib_Tests
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that the current virtual local time can be obtained successfully.**
///
/// **Tests:** :ref:`SWS_TSYNC_PTP_LIB_0008 <SWS_TSYNC_PTP_LIB_0008.TSync_GetCurrentVirtualLocalTime>`
///
/// **Expected Result:**
///   All assertions hold.
///
/// @endverbatim
TEST_F(TsyncIdMappingsSetupFixture, GetVirtualLocalTime_Test) {
    TSync_ReturnType res = TSync_Open();
    ASSERT_EQ(E_OK, res);
    TSync_TimeBaseHandleType handle = TSync_OpenTimebase(2);
    ASSERT_NE(TSYNC_INVALID_HANDLE, handle);
    TSync_VirtualLocalTimeType vlt = {};
    res = TSync_GetCurrentVirtualLocalTime(handle, &vlt);
    ASSERT_EQ(E_OK, res);
    TSync_CloseTimebase(handle);
    TSync_Close();
}

/// @addtogroup tsync-ptp-lib_Tests
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that a transmission callback can be registered successfully for a timebase.**
///
/// **Tests:** :ref:`SWS_TSYNC_PTP_LIB_0009 <SWS_TSYNC_PTP_LIB_0009.TSync_RegisterTransmitGlobalTimeCallback>`
///
/// **Expected Result:**
///   All assertions hold.
///
/// @endverbatim
TEST_F(TsyncIdMappingsSetupFixture, RegisterTransmissionCallback_Test) {
    TSync_ReturnType res = TSync_Open();
    ASSERT_EQ(E_OK, res);
    TSync_TimeBaseHandleType handle = TSync_OpenTimebase(1);
    ASSERT_NE(TSYNC_INVALID_HANDLE, handle);
    res = TSync_RegisterTransmitGlobalTimeCallback(handle, Tsync_TransmissionCallback);
    ASSERT_EQ(E_OK, res);
    TSync_CloseTimebase(handle);
    TSync_Close();
}

TSync_ReturnType Tsync_TransmissionCallback(TSync_SynchronizedTimeBaseType) {
    TsyncIdMappingsSetupFixture::current_fixture_instance_->transmission_callback_triggered = true;
    return E_OK;
}