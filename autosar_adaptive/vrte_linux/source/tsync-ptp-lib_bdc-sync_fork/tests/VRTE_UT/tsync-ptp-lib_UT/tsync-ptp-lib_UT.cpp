// **************************************************************************************************
// COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
// The reproduction, distribution and utilization of this document as well as the communication of
// its contents to others without explicit authorization is prohibited. Offenders will be held liable
// for the payment of damages.
// All rights reserved in the event of the grant of a patent, utility model or design.
// **************************************************************************************************

#include <bosch/vrte/tsync/internal/tsync_data_broker.h>
#include <bosch/vrte/tsync/tsync_ptp_lib.h>
#include <fcntl.h>
#include <gtest/gtest.h>
#include <sys/mman.h>
#include <sys/stat.h>

#include <iostream>
#include <string>
#include <thread>

#include "mocks/include/SysCallsNamedSemMock.h"
#include "mocks/include/SysCallsReadWriteLockMock.h"
#include "mocks/include/SysCallsShMemMock.h"
#include "mocks/include/SysCallsThreadMock.h"
#include "mocks/include/SysCallsTimeMock.h"

#define NUM_FAKE_TIMEBASE_ID_MAPPINGS 3

// TODO: move to std::map?
#define FAKE_TIMEBASE_ID_0 0x1234
#define FAKE_TIMEBASE_ID_1 0x4321
#define FAKE_TIMEBASE_ID_2 0x5678
#define FAKE_INSTANCE_SPECIFIER_0 "/fakeId0"
#define FAKE_INSTANCE_SPECIFIER_1 "/fakeId1"
#define FAKE_INSTANCE_SPECIFIER_2 "fakeId3"

extern TSync_DB_Result tsync_db_GetInstanceSpecifierForTimebase(TSync_SynchronizedTimeBaseType timeBaseId,
                                                                char* instanceSpecifier,
                                                                uint32_t instanceSpecifierBufferSize);
extern TSync_DB_Result tsync_db_OpenIdMappings(void);

int munmap_result = 0;

using bosch::vrte::tsync::named_semaphore_mock;
using bosch::vrte::tsync::shared_mem_mock;
using bosch::vrte::tsync::rw_lock_mock;
using bosch::vrte::tsync::thread_mock;
using bosch::vrte::tsync::time_mock;
std::unique_ptr<bosch::vrte::tsync::SysCallsNamedSemMock> bosch::vrte::tsync::named_semaphore_mock;
std::unique_ptr<bosch::vrte::tsync::SysCallsReadWriteLockMock> bosch::vrte::tsync::rw_lock_mock;
std::unique_ptr<bosch::vrte::tsync::SysCallsShMemMock> bosch::vrte::tsync::shared_mem_mock;
std::unique_ptr<bosch::vrte::tsync::SysCallsThreadMock> bosch::vrte::tsync::thread_mock;
std::unique_ptr<bosch::vrte::tsync::SysCallsTimeMock> bosch::vrte::tsync::time_mock;

int CreateThreadFake(pthread_t* thread,
                    const pthread_attr_t* attr,
                    void *(*start_routine)(void *),
                    void* arg) {
    return pthread_create(thread, attr, start_routine, arg);
}

sem_t* SemOpenFake(const char* name, int oflag,  mode_t mode, unsigned int value) {
    return sem_open(name, oflag, mode, value);
}

int SemWaitFake(sem_t* sem) {
    return sem_wait(sem);
}

int SemPostFake(sem_t* sem) {
    return sem_post(sem);
}

int ThreadJoinFake(pthread_t thread, void** retval) {
    return pthread_join(thread, retval);
}

class PtpLibTestFixture : public testing::Test {
   public:
    void SetUp() override {
        // Setup default expectations for success cases

        // Named semaphore mock
        named_semaphore_mock = std::make_unique<bosch::vrte::tsync::SysCallsNamedSemMock>();
        ON_CALL(*named_semaphore_mock, OsSemOpen(::testing::_, ::testing::_, ::testing::_, ::testing::_))
            .WillByDefault(::testing::Invoke(SemOpenFake));
        ON_CALL(*named_semaphore_mock, OsSemWait(::testing::_))
            .WillByDefault(::testing::Invoke(SemWaitFake));
        ON_CALL(*named_semaphore_mock, OsSemPost(::testing::_))
            .WillByDefault(::testing::Invoke(SemPostFake));
        
        // Shared memory mock
        shared_mem_mock = std::make_unique<bosch::vrte::tsync::SysCallsShMemMock>();
        ON_CALL(*shared_mem_mock, OsShmOpen(::testing::_, ::testing::_, ::testing::_))
            .WillByDefault(::testing::Return(32768));
        ON_CALL(*shared_mem_mock, OsShmUnlink(::testing::_))
            .WillByDefault(::testing::Return(0));
        ON_CALL(*shared_mem_mock, OsFtruncate(::testing::_, ::testing::_)).WillByDefault(::testing::Return(0));
        ON_CALL(*shared_mem_mock,
            OsMmap(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
            .WillByDefault(::testing::DoAll([this]() { this->id_mappings = &this->mapping;}, ::testing::ReturnPointee(&id_mappings)));
        ON_CALL(*shared_mem_mock,
            OsMunmap(::testing::_, ::testing::_))
            .WillByDefault(::testing::DoAll([this]() { this->id_mappings = NULL;}, ::testing::Return(0)));
        ON_CALL(*shared_mem_mock, OsClose(::testing::_)).WillByDefault(::testing::Return(0));

        // Read Write lock mock 
        rw_lock_mock = std::make_unique<bosch::vrte::tsync::SysCallsReadWriteLockMock>();
        ON_CALL(*rw_lock_mock, OsRwLockInitAttr(::testing::_))
            .WillByDefault(::testing::Return(0));
        ON_CALL(*rw_lock_mock, OsRwLockDestroyAttr(::testing::_))
            .WillByDefault(::testing::Return(0));
        ON_CALL(*rw_lock_mock, OsRwLockAttrSetPShared(::testing::_, ::testing::_))
            .WillByDefault(::testing::Return(0));
        ON_CALL(*rw_lock_mock, OsRwLockInit(::testing::_, ::testing::_))
            .WillByDefault(::testing::Return(0));
        ON_CALL(*rw_lock_mock, OsRwLockTryReadLock(::testing::_))
            .WillByDefault(::testing::Return(0));
        ON_CALL(*rw_lock_mock, OsRwLockReadLock(::testing::_))
            .WillByDefault(::testing::Return(0));
        ON_CALL(*rw_lock_mock, OsRwLockTryWriteLock(::testing::_))
            .WillByDefault(::testing::Return(0));
        ON_CALL(*rw_lock_mock, OsRwLockUnlock(::testing::_))
            .WillByDefault(::testing::Return(0));
        ON_CALL(*rw_lock_mock, OsRwLockDestroyLock(::testing::_))
            .WillByDefault(::testing::Return(0));

        // Time relevent mock
        time_mock = std::make_unique<bosch::vrte::tsync::SysCallsTimeMock>();
        ON_CALL(*time_mock, OsClockGetTime(::testing::_, ::testing::_))
            .WillByDefault(::testing::Return(0));

        // Thread relevent mock
        thread_mock = std::make_unique<bosch::vrte::tsync::SysCallsThreadMock>();
        ON_CALL(*thread_mock, OsThreadCreate(::testing::_, ::testing::_, ::testing::_, ::testing::_))
            .WillByDefault(::testing::Invoke(CreateThreadFake));
        ON_CALL(*thread_mock, OsThreadJoin(::testing::_, ::testing::_))
            .WillByDefault(::testing::Invoke(ThreadJoinFake));

        
        ::testing::Mock::AllowLeak(named_semaphore_mock.get());
        ::testing::Mock::AllowLeak(shared_mem_mock.get());
        ::testing::Mock::AllowLeak(rw_lock_mock.get());
        ::testing::Mock::AllowLeak(time_mock.get());
        ::testing::Mock::AllowLeak(thread_mock.get());
        munmap_result = 0;
        FillTimebaseIdMappings();
        _ts.timeBaseStatus = TIMEBASE_STATUS_BIT_GLOBAL_SYNC;
        _ts.seconds = 0x98765432;
        _ts.secondsHi = 0x9199;
        _ts.nanoseconds = 0xbbaaccdd;

        _vt.nanosecondsHi = 0x1234;
        _vt.nanosecondsLo = 0x5678;

        _ud.userDataLength = 3;
        _ud.userByte0 = 1;
        _ud.userByte1 = 2;
        _ud.userByte2 = 3;
        
        std::atexit(ExitHandler);
    }

    void TearDown() override {
        // As we use here singleton mock object, clear expectations after each test
        named_semaphore_mock.reset(nullptr);
        rw_lock_mock.reset(nullptr);
        shared_mem_mock.reset(nullptr);
        thread_mock.reset(nullptr);
        time_mock.reset(nullptr);
    }

    static void ExitHandler() {
        // the mock has to be reset here, otherwise the expectations for our death tests
        // will never be met/evaluated.
        named_semaphore_mock.reset(nullptr);
        rw_lock_mock.reset(nullptr);
        shared_mem_mock.reset(nullptr);
        thread_mock.reset(nullptr);
        time_mock.reset(nullptr);
    }

    void SetIncorrectValueToNumMappings() {
        mapping.layoutType.numMappings = TSYNC_DB_MAX_TIMEBASES + 1;
        id_mappings = &mapping;
    }

    TSync_TimeStampType _ts;
    TSync_VirtualLocalTimeType _vt;
    TSync_UserDataType _ud;

    protected:
    void* id_mappings = NULL;

    private:
    /* This is a union to prepare the memory instead of shared memory.
       This union has the memory for the number of NUM_FAKE_TIMEBASE_ID_MAPPINGS. */
    typedef union {
            TSync_TimeBaseIdentifierMappingLayoutType layoutType;
            struct {
                uint16_t padding;
                TSync_TimeBaseIdentifierMappingType mappingType[NUM_FAKE_TIMEBASE_ID_MAPPINGS];
            } TimeBaseIdentifierMappingDummy;
    } TimeBaseVerifiedDummyData;

    void FillTimebaseIdMappings(void) {
        void* map = &mapping;
        TSync_TimeBaseIdentifierMappingLayoutType* m =
            static_cast<TSync_TimeBaseIdentifierMappingLayoutType*>(map);

        m->numMappings = NUM_FAKE_TIMEBASE_ID_MAPPINGS;
        TSync_TimeBaseIdentifierMappingType* mappings = &m->mappings[0];
        mappings[0].timeBaseId = FAKE_TIMEBASE_ID_0;
        strcpy(mappings[0].instanceSpecifier, FAKE_INSTANCE_SPECIFIER_0);
        mappings[1].timeBaseId = FAKE_TIMEBASE_ID_1;
        strcpy(mappings[1].instanceSpecifier, FAKE_INSTANCE_SPECIFIER_1);
        mappings[2].timeBaseId = FAKE_TIMEBASE_ID_2;
        strcpy(mappings[2].instanceSpecifier, FAKE_INSTANCE_SPECIFIER_2);
    }

    TimeBaseVerifiedDummyData mapping;
};

TEST_F(PtpLibTestFixture, Tsync_Open_SharedMemUnavailable_ReturnErrorCode) {
    // arrange
    EXPECT_CALL(*shared_mem_mock, OsShmOpen(::testing::_, ::testing::_, ::testing::_))
                .WillOnce(::testing::Return(-1));
    // act
    TSync_ReturnType res = TSync_Open();
    
    ASSERT_EQ(res, E_NOT_OK);
}

TEST_F(PtpLibTestFixture, Tsync_Open_MmapUnavailable_ReturnErrorCode) {
    // arrange
    EXPECT_CALL(*shared_mem_mock,
                OsMmap(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
                .WillOnce(::testing::Return(MAP_FAILED));
    // act
    TSync_ReturnType res = TSync_Open();
    ASSERT_EQ(res, E_NOT_OK);
}

TEST_F(PtpLibTestFixture, Tsync_DB_GetInstanceSpecifierForTimebase_NullAddress_ReturnsError) {
    // no arrange
    // act
    char instanceSpecifier[2];
    TSync_DB_Result result_db;

    result_db =
        tsync_db_GetInstanceSpecifierForTimebase(FAKE_TIMEBASE_ID_0, instanceSpecifier, sizeof(instanceSpecifier));
    ASSERT_EQ(result_db, TSYNC_DB_RESULT_ERR_ACCESS_ID_MAPPINGS);
}

TEST_F(PtpLibTestFixture, Tsync_Open_Success) {
    // no arrange
    // act and assert (various steps)
    TSync_ReturnType result = TSync_Open();
    ASSERT_EQ(result, E_OK);
    TSync_Close();
}

TEST_F(PtpLibTestFixture, Tsync_OpenTimebase_Failure) {
    // no arrange
    // act and assert (various steps)
    TSync_ReturnType result = TSync_Open();
    ASSERT_EQ(result, E_OK);
    TSync_TimeBaseHandleType h = TSync_OpenTimebase(TSYNC_INVALID_TIME_BASE_ID);
    ASSERT_EQ(h, TSYNC_INVALID_HANDLE);
    TSync_Close();
}

TEST_F(PtpLibTestFixture, Tsync_OpenTimebase_OsShmOpen_Failure) {
    // arrange
    EXPECT_CALL(*shared_mem_mock, OsShmOpen(::testing::_, ::testing::_, ::testing::_))
                .WillOnce(::testing::DoDefault()).WillOnce(::testing::Return(-1));
    // act and assert (various steps)
    TSync_ReturnType result = TSync_Open();
    ASSERT_EQ(result, E_OK);
    TSync_TimeBaseHandleType h = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
    ASSERT_EQ(h, TSYNC_INVALID_HANDLE);
    TSync_Close();
}

TEST_F(PtpLibTestFixture, Tsync_OpenTimebase_OsFtruncate_Failure) {
    // arrange
    EXPECT_CALL(*shared_mem_mock, OsFtruncate(::testing::_, ::testing::_))
                .WillOnce(::testing::Return(-1));
    // act and assert (various steps)
    TSync_ReturnType result = TSync_Open();
    ASSERT_EQ(result, E_OK);
    TSync_TimeBaseHandleType h = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
    ASSERT_EQ(h, TSYNC_INVALID_HANDLE);
    TSync_Close();
}

TEST_F(PtpLibTestFixture, Tsync_OpenTimebase_OsMmap_Failure) {
    // arrange
    EXPECT_CALL(*shared_mem_mock,
                OsMmap(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
                .WillOnce(::testing::DoDefault()).WillOnce(::testing::Return(MAP_FAILED));
    // act and assert (various steps)
    TSync_ReturnType result = TSync_Open();
    ASSERT_EQ(result, E_OK);
    TSync_TimeBaseHandleType h = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
    ASSERT_EQ(h, TSYNC_INVALID_HANDLE);
    TSync_Close();
}

TEST_F(PtpLibTestFixture, Tsync_OpenTimebase_Success) {
    // no arrange
    // act and assert (various steps)
    TSync_ReturnType result = TSync_Open();
    ASSERT_EQ(result, E_OK);
    TSync_TimeBaseHandleType h = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
    ASSERT_NE(h, TSYNC_INVALID_HANDLE);
    TSync_CloseTimebase(h);
    TSync_Close();
}

TEST_F(PtpLibTestFixture, Tsync_OpenTimebase_WithoutSlash_Success) {
    // no arrange
    // act and assert (various steps)
    TSync_ReturnType result = TSync_Open();
    ASSERT_EQ(result, E_OK);
    TSync_TimeBaseHandleType h = TSync_OpenTimebase(FAKE_TIMEBASE_ID_2);
    ASSERT_NE(h, TSYNC_INVALID_HANDLE);
    TSync_CloseTimebase(h);
    TSync_Close();
}

TEST(TSync_PTP_Lib, TSync_BusSetGlobalTime_Failure) {
    // no arrange
    // act
    TSync_ReturnType result = TSync_BusSetGlobalTime(TSYNC_INVALID_HANDLE, NULL, NULL, NULL, NULL);
    // assert
    ASSERT_EQ(result, E_NOT_OK);
}

TEST_F(PtpLibTestFixture, TSync_BusSetGlobalTime_Success) {
    // no arrange
    // act and assert (various steps)
    TSync_ReturnType result = TSync_Open();
    ASSERT_EQ(result, E_OK);
    TSync_TimeBaseHandleType h = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
    ASSERT_NE(h, TSYNC_INVALID_HANDLE);

    result = TSync_BusSetGlobalTime(h, &_ts, NULL, NULL, &_vt);
    ASSERT_EQ(result, E_OK);

    TSync_CloseTimebase(h);
    TSync_Close();
}

TEST_F(PtpLibTestFixture, TSync_BusGetGlobalTime_Failure) {
    // no arrange
    // act
    TSync_ReturnType result = TSync_BusGetGlobalTime(TSYNC_INVALID_HANDLE, NULL, NULL, NULL, NULL);
    // assert
    ASSERT_EQ(result, E_NOT_OK);
}

TEST_F(PtpLibTestFixture, TSync_BusGetGlobalTime_Success) {
    // no arrange
    // act and assert (various steps)
    TSync_ReturnType result = TSync_Open();
    ASSERT_EQ(result, E_OK);
    TSync_TimeBaseHandleType h = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
    ASSERT_NE(h, TSYNC_INVALID_HANDLE);

    TSync_TimeStampType ts;
    TSync_VirtualLocalTimeType vt;
    TSync_UserDataType ud;

    result = TSync_BusSetGlobalTime(h, &_ts, &_ud, NULL, &_vt);

    ASSERT_EQ(result, E_OK);

    result = TSync_BusGetGlobalTime(h, &ts, &ud, NULL, &vt);

    ASSERT_EQ(result, E_OK);

    ASSERT_EQ(ts.timeBaseStatus, _ts.timeBaseStatus);
    ASSERT_EQ(ts.seconds, _ts.seconds);
    ASSERT_EQ(ts.secondsHi, _ts.secondsHi);
    ASSERT_EQ(ts.nanoseconds, _ts.nanoseconds);
    ASSERT_EQ(vt.nanosecondsHi, _vt.nanosecondsHi);
    ASSERT_EQ(vt.nanosecondsLo, _vt.nanosecondsLo);
    ASSERT_EQ(ud.userDataLength, _ud.userDataLength);
    ASSERT_EQ(ud.userByte0, _ud.userByte0);
    ASSERT_EQ(ud.userByte1, _ud.userByte1);
    ASSERT_EQ(ud.userByte2, _ud.userByte2);

    TSync_CloseTimebase(h);
    TSync_Close();
}

TEST_F(PtpLibTestFixture, TSync_GetCurrentVirtualLocalTime_Failure) {
    // no arrange
    // act
    TSync_TimeBaseHandleType h = TSYNC_INVALID_HANDLE;

    TSync_ReturnType result = TSync_GetCurrentVirtualLocalTime(h, NULL);
    // assert
    ASSERT_EQ(result, E_NOT_OK);
}
TEST_F(PtpLibTestFixture, TSync_GetCurrentVirtualLocalTime_ClockGettime_Failure) {
    // arrange
    EXPECT_CALL(*time_mock, OsClockGetTime(::testing::_, ::testing::_))
                .WillOnce(::testing::Return(-1));
    // act and assert (various steps)
    TSync_ReturnType result = TSync_Open();
    ASSERT_EQ(result, E_OK);
    TSync_TimeBaseHandleType h = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
    ASSERT_NE(h, TSYNC_INVALID_HANDLE);

    TSync_VirtualLocalTimeType vt;

    result = TSync_GetCurrentVirtualLocalTime(h, &vt);
    ASSERT_EQ(result, E_NOT_OK);

    TSync_CloseTimebase(h);
    TSync_Close();
}

TEST_F(PtpLibTestFixture, TSync_GetCurrentVirtualLocalTime_Success) {
    // no arrange
    // act and assert (various steps)
    TSync_ReturnType result = TSync_Open();
    ASSERT_EQ(result, E_OK);
    TSync_TimeBaseHandleType h = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
    ASSERT_NE(h, TSYNC_INVALID_HANDLE);

    TSync_VirtualLocalTimeType vt;

    result = TSync_GetCurrentVirtualLocalTime(h, &vt);
    ASSERT_EQ(result, E_OK);

    TSync_CloseTimebase(h);
    TSync_Close();
}

TSync_ReturnType ptpds_TransmitGlobalTime(TSync_SynchronizedTimeBaseType tb) {
    (void)tb;
    printf("\n%s\n", __func__);
    return E_OK;
}

TEST_F(PtpLibTestFixture, TSync_TransmitGlobalTime_CallbackNotRegistered_Failure) {
    // no arrange
    // act
    TSync_TimeBaseHandleType h = TSYNC_INVALID_HANDLE;
    TSync_ReturnType result = TSync_TransmitGlobalTime(h);
    // assert
    ASSERT_EQ(result, E_NOT_OK);
}

TEST_F(PtpLibTestFixture, TSync_TransmitGlobalTime_InvalidHandle_Failure) {
    // no arrange
    // act
    TSync_RegisterTransmitGlobalTimeCallback(TSYNC_INVALID_HANDLE, ptpds_TransmitGlobalTime);
    TSync_TimeBaseHandleType h = TSYNC_INVALID_HANDLE;
    TSync_ReturnType result = TSync_TransmitGlobalTime(h);
    // assert
    ASSERT_EQ(result, E_NOT_OK);
    TSync_RegisterTransmitGlobalTimeCallback(TSYNC_INVALID_HANDLE, NULL);
}

pthread_mutex_t mutex;
int ptpds_TransmitGlobalTimeCounter = 0;
TSync_ReturnType ptpds_TransmitGlobalTimeCounterFunction(TSync_SynchronizedTimeBaseType tb) {
    (void)tb;
    pthread_mutex_lock(&mutex);
    ++ptpds_TransmitGlobalTimeCounter;
    pthread_mutex_unlock(&mutex);
    return E_OK;
}

TEST_F(PtpLibTestFixture, TSync_TransmitGlobalTime_SemWaitError_Success) {
    // arrange
    EXPECT_CALL(*named_semaphore_mock, OsSemPost(::testing::_))
                .WillOnce(::testing::Return(0))
                .WillOnce(::testing::DoDefault());
    EXPECT_CALL(*named_semaphore_mock, OsSemWait(::testing::_))
                .Times(::testing::AtLeast(2))
                .WillOnce(::testing::DoAll(::testing::SetErrnoAndReturn(EINTR, -1)))
                .WillOnce(::testing::DoAll(::testing::SetErrnoAndReturn(0, 0)));
    // act and assert (various steps)
    TSync_ReturnType result = TSync_Open();

    ASSERT_EQ(result, E_OK);
    TSync_TimeBaseHandleType h = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
    ASSERT_NE(h, TSYNC_INVALID_HANDLE);

    result = TSync_RegisterTransmitGlobalTimeCallback(h, ptpds_TransmitGlobalTime);
    ASSERT_EQ(result, E_OK);

    // compensates the time that transmitGlobalTimeRunner needs for spawning the transmitGlobalTimeRunner thread
    // ptpd should be running and register the callback before a provider application
    // triggers a transmission on the bus
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    result = TSync_TransmitGlobalTime(h);
    ASSERT_EQ(result, E_OK);
    
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    TSync_CloseTimebase(h);
    TSync_Close();
}

TEST_F(PtpLibTestFixture, TSync_TransmitGlobalTime_Success) {
    // no arrange
    // act and assert (various steps)
    int res = pthread_mutex_init(&mutex, NULL);
    if(res != 0) {
        FAIL() << "pthread_mutex_init - failed.";
    }

    TSync_ReturnType result = TSync_Open();
    ASSERT_EQ(result, E_OK);
    TSync_TimeBaseHandleType h1 = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
    ASSERT_NE(h1, TSYNC_INVALID_HANDLE);

    TSync_TimeBaseHandleType h2 = TSync_OpenTimebase(FAKE_TIMEBASE_ID_1);
    ASSERT_NE(h2, TSYNC_INVALID_HANDLE);

    result = TSync_RegisterTransmitGlobalTimeCallback(
        h1, ptpds_TransmitGlobalTimeCounterFunction);  // spawns transmitGlobalTimeRunner
    ASSERT_EQ(result, E_OK);
    result = TSync_RegisterTransmitGlobalTimeCallback(h2, ptpds_TransmitGlobalTimeCounterFunction);
    ASSERT_EQ(result, E_OK);

    // compensates the time that transmitGlobalTimeRunner needs for spawning the transmitGlobalTimeRunner thread
    // ptpd should be running and register the callback before a provider application
    // triggers a transmission on the bus
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    int counter = 0;
    for (; counter < 100; ++counter) {
        result = TSync_TransmitGlobalTime(h1);
        ASSERT_EQ(result, E_OK);
        result = TSync_TransmitGlobalTime(h2);
        ASSERT_EQ(result, E_OK);
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    ASSERT_EQ(ptpds_TransmitGlobalTimeCounter, 2 * counter);
    TSync_CloseTimebase(h1);
    TSync_CloseTimebase(h2);
    TSync_Close();
}

TEST_F(PtpLibTestFixture, TSync_RegisterTransmitGlobalTimeCallback_Success) {
    // no arrange
    // act and assert (various steps)
    TSync_ReturnType result = TSync_Open();

    ASSERT_EQ(result, E_OK);
    TSync_TimeBaseHandleType h = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
    ASSERT_NE(h, TSYNC_INVALID_HANDLE);

    result = TSync_RegisterTransmitGlobalTimeCallback(h, ptpds_TransmitGlobalTime);
    ASSERT_EQ(result, E_OK);

    result = TSync_RegisterTransmitGlobalTimeCallback(h, ptpds_TransmitGlobalTime);
    ASSERT_EQ(result, E_OK);

    // compensates the time that transmitGlobalTimeRunner needs for spawning the transmitGlobalTimeRunner thread
    // ptpd should be running and register the callback before a provider application
    // triggers a transmission on the bus
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    result = TSync_RegisterTransmitGlobalTimeCallback(h, NULL);
    ASSERT_EQ(result, E_OK);

    result = TSync_RegisterTransmitGlobalTimeCallback(h, NULL);  // unregistering a callback twice is not possible
    ASSERT_EQ(result, E_OK);

    TSync_CloseTimebase(h);
    TSync_Close();
}
TEST_F(PtpLibTestFixture, TSync_DB_OpenTwice_Success) {
    // no arrange
    // act and assert (various steps)
    TSync_ReturnType result = TSync_Open();
    ASSERT_EQ(result, E_OK);

    TSync_ReturnType result_ = TSync_Open();
    ASSERT_EQ(result_, E_OK);

    TSync_Close();
}

TEST_F(PtpLibTestFixture, TSync_DB_GetInstanceSpecifierForTimebase_ReturnsErr) {
    // no arrange
    // act and assert (various steps)
    TSync_ReturnType result = TSync_Open();
    ASSERT_EQ(result, E_OK);

    char instanceSpecifier[2];
    TSync_DB_Result result_db;

    result_db =
        tsync_db_GetInstanceSpecifierForTimebase(FAKE_TIMEBASE_ID_0, instanceSpecifier, sizeof(instanceSpecifier));
    ASSERT_EQ(result_db, TSYNC_DB_RESULT_ERR_ID_MAPPING_BUFFER_TOO_SMALL);

    TSync_Close();
}

TSync_ReturnType Tsync_Test_TransmissionCallback(TSync_SynchronizedTimeBaseType) {
    return E_OK;
}

TEST_F(PtpLibTestFixture, TSync_RegisterTransmitGlobalTimeRunner_ValidCallback_Success) {
    // no arrange
    // act and assert (various steps)
    TSync_ReturnType result = TSync_Open();
    ASSERT_EQ(result, E_OK);

    TSync_DB_Result result_db;
    TSync_TimeBaseHandleType timeBaseHandle = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
    ASSERT_NE(timeBaseHandle, TSYNC_INVALID_HANDLE);

    result_db = TSync_RegisterTransmitGlobalTimeCallback(timeBaseHandle, Tsync_Test_TransmissionCallback);
    ASSERT_EQ(result_db, E_OK);

    // compensates the time that transmitGlobalTimeRunner needs for spawning the transmitGlobalTimeRunner thread
    // ptpd should be running and register the callback before a provider application
    // triggers a transmission on the bus
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    result_db = TSync_RegisterTransmitGlobalTimeCallback(timeBaseHandle, nullptr);
    ASSERT_EQ(result_db, E_OK);

    TSync_CloseTimebase(timeBaseHandle);
    TSync_Close();
}

TEST_F(PtpLibTestFixture, TSync_CloseTwice_Nullptr_Success) {
    // no arrange
    // act and assert (various steps)
    TSync_ReturnType result = TSync_Open();
    ASSERT_EQ(result, E_OK);

    TSync_Close();
    TSync_Close();
}

TEST_F(PtpLibTestFixture, TSync_BusGetGlobalTime_NullPtr_Success) {
    // no arrange
    // act and assert (various steps)
    TSync_ReturnType result = TSync_Open();
    ASSERT_EQ(result, E_OK);
    TSync_TimeBaseHandleType timeBaseHandle = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
    ASSERT_NE(timeBaseHandle, TSYNC_INVALID_HANDLE);

    result = TSync_BusGetGlobalTime(timeBaseHandle, NULL, NULL, NULL, NULL);
    ASSERT_EQ(result, E_OK);

    TSync_CloseTimebase(timeBaseHandle);
    TSync_Close();
}

TEST_F(PtpLibTestFixture, TSync_BusSetGlobalTime_NullPtr_Success) {
    // no arrange
    // act and assert (various steps)
    TSync_ReturnType result = TSync_Open();
    ASSERT_EQ(result, E_OK);
    TSync_TimeBaseHandleType timeBaseHandle = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
    ASSERT_NE(timeBaseHandle, TSYNC_INVALID_HANDLE);

    result = TSync_BusSetGlobalTime(timeBaseHandle, NULL, NULL, NULL, NULL);
    ASSERT_EQ(result, E_OK);

    TSync_CloseTimebase(timeBaseHandle);
    TSync_Close();
}

TEST_F(PtpLibTestFixture, TSync_DB_CloseTimebaseIdMappings_NullPtr_Success) {
    // no arrange
    // act and assert (various steps)
    TSync_ReturnType result = TSync_Open();
    ASSERT_EQ(result, E_OK);
    TSync_TimeBaseHandleType timeBaseHandle = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
    ASSERT_NE(timeBaseHandle, TSYNC_INVALID_HANDLE);

    TSync_CloseTimebase(NULL);
    TSync_Close();
}

typedef PtpLibTestFixture PtpLibDeathTestFixture;

TEST_F(PtpLibDeathTestFixture, TSync_Open_OverMaxTimeBaseNum_Exit) {
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*shared_mem_mock,
                OsMmap(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
                .WillOnce(::testing::DoAll(
                                [this]() { this->SetIncorrectValueToNumMappings();},
                                ::testing::ReturnPointee(&id_mappings)));
            EXPECT_CALL(*shared_mem_mock, OsClose(::testing::_))
                .Times(1);

            // act
            TSync_Open();
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_OpenTimebase_RwLockInitAttrFailure_Exit) {
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*rw_lock_mock, OsRwLockInitAttr(::testing::_))
                .WillOnce(::testing::Return(-1));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_OpenTimebase_RwLockAttrSetPSharedFailure_Exit) {
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*rw_lock_mock, OsRwLockAttrSetPShared(::testing::_, ::testing::_))
                .WillOnce(::testing::Return(-1));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_OpenTimebase_RwLockInitFailure_Exit) {
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*rw_lock_mock, OsRwLockInit(::testing::_, ::testing::_))
                .WillOnce(::testing::Return(-1));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_OpenTimebase_SemOpenFailure_Exit) {
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*named_semaphore_mock, OsSemOpen(::testing::_, ::testing::_, ::testing::_, ::testing::_))
                .WillOnce(::testing::Return(SEM_FAILED));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_RegisterTransmitGlobalTimeCallback_SemPostFailure_Exit) {
    
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*named_semaphore_mock, OsSemPost(::testing::_))
                .WillOnce(::testing::Return(-1));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            TSync_TimeBaseHandleType timeBaseHandle = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
            ASSERT_NE(timeBaseHandle, TSYNC_INVALID_HANDLE);

            result = TSync_RegisterTransmitGlobalTimeCallback(timeBaseHandle, ptpds_TransmitGlobalTime);
            ASSERT_EQ(result, E_OK);

            std::this_thread::sleep_for(std::chrono::milliseconds(100));

            TSync_CloseTimebase(timeBaseHandle);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_RegisterTransmitGlobalTimeCallback_ThreadCreateFailure_Exit) {
    
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*thread_mock, OsThreadCreate(::testing::_, ::testing::_, ::testing::_, ::testing::_))
                .WillOnce(::testing::Return(-1));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            TSync_TimeBaseHandleType timeBaseHandle = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
            ASSERT_NE(timeBaseHandle, TSYNC_INVALID_HANDLE);

            result = TSync_RegisterTransmitGlobalTimeCallback(timeBaseHandle, ptpds_TransmitGlobalTime);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_RegisterTransmitGlobalTimeCallback_ThreadJoinFailure_Exit) {
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*thread_mock, OsThreadJoin(::testing::_, ::testing::_))
                .WillOnce(::testing::Return(-1));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            TSync_TimeBaseHandleType timeBaseHandle = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
            ASSERT_NE(timeBaseHandle, TSYNC_INVALID_HANDLE);

            result = TSync_RegisterTransmitGlobalTimeCallback(timeBaseHandle, ptpds_TransmitGlobalTime);
            ASSERT_EQ(result, E_OK);

            TSync_CloseTimebase(timeBaseHandle);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_TransmitGlobalTime_SemPostFailure_Exit) {
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*named_semaphore_mock, OsSemPost(::testing::_))
                .WillOnce(::testing::Return(-1));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            TSync_TimeBaseHandleType timeBaseHandle = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
            ASSERT_NE(timeBaseHandle, TSYNC_INVALID_HANDLE);

            TSync_TransmitGlobalTime(timeBaseHandle);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_BusSetGlobalTime_RwLockWriteLockFailure_Exit) {
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*rw_lock_mock, OsRwLockWriteLock(::testing::_))
                .WillOnce(::testing::Return(-1));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            TSync_TimeBaseHandleType timeBaseHandle = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
            ASSERT_NE(timeBaseHandle, TSYNC_INVALID_HANDLE);

            result = TSync_BusSetGlobalTime(timeBaseHandle, NULL, NULL, NULL, NULL);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_BusSetGlobalTime_RwLockUnlockFailure_Exit) {
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*rw_lock_mock, OsRwLockUnlock(::testing::_))
                .WillOnce(::testing::Return(-1));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            TSync_TimeBaseHandleType timeBaseHandle = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
            ASSERT_NE(timeBaseHandle, TSYNC_INVALID_HANDLE);

            result = TSync_BusSetGlobalTime(timeBaseHandle, NULL, NULL, NULL, NULL);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_TSync_BusGetGlobalTime_RwLockReadLockFailure_Exit) {
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*rw_lock_mock, OsRwLockReadLock(::testing::_))
                .WillOnce(::testing::Return(-1));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            TSync_TimeBaseHandleType timeBaseHandle = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
            ASSERT_NE(timeBaseHandle, TSYNC_INVALID_HANDLE);

            TSync_BusGetGlobalTime(timeBaseHandle, NULL, NULL, NULL, NULL);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_BusGetGlobalTime_RwLockUnlockFailure_Exit) {
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*rw_lock_mock, OsRwLockUnlock(::testing::_))
                .WillOnce(::testing::Return(-1));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            TSync_TimeBaseHandleType timeBaseHandle = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
            ASSERT_NE(timeBaseHandle, TSYNC_INVALID_HANDLE);

            TSync_BusGetGlobalTime(timeBaseHandle, NULL, NULL, NULL, NULL);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_tsync_db_OpenTimebase_RwLockInitAttrFailure_Exit) {
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*rw_lock_mock, OsRwLockInitAttr(::testing::_))
                .WillOnce(::testing::Return(-1));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_tsync_db_OpenTimebase_RwLockAttrSetPSharedFailure_Exit) {
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*rw_lock_mock, OsRwLockAttrSetPShared(::testing::_, ::testing::_))
                .WillOnce(::testing::Return(-1));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_tsync_db_OpenTimebase_RwLockInitFailure_Exit) {
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*rw_lock_mock, OsRwLockInit(::testing::_, ::testing::_))
                .WillOnce(::testing::Return(-1));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_tsync_db_OpenTimebase_SemOpenFailure_Exit) {
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*named_semaphore_mock, OsSemOpen(::testing::_, ::testing::_, ::testing::_, ::testing::_))
                .WillOnce(::testing::Return(SEM_FAILED));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_tsync_db_Close_MunmapFailure_Exit) {
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*shared_mem_mock, OsMunmap(::testing::_, ::testing::_))
                .WillOnce(::testing::Return(-1));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            
            TSync_Close();
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_tsync_db_CloseTimebase_SemCloseFailure_Exit) {
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*named_semaphore_mock, OsSemClose(::testing::_))
                .WillOnce(::testing::Return(-1));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            TSync_TimeBaseHandleType timeBaseHandle = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
            ASSERT_NE(timeBaseHandle, TSYNC_INVALID_HANDLE);

            TSync_CloseTimebase(timeBaseHandle);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_tsync_db_CloseTimebase_SemUnlinkFailure_Exit) {
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*named_semaphore_mock, OsSemUnlink(::testing::_))
                .WillOnce(::testing::Return(-1));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            TSync_TimeBaseHandleType timeBaseHandle = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
            ASSERT_NE(timeBaseHandle, TSYNC_INVALID_HANDLE);

            TSync_CloseTimebase(timeBaseHandle);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_tsync_db_CloseTimebase_RwLockWriteLockFailure_Exit) {
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*rw_lock_mock, OsRwLockWriteLock(::testing::_))
                .WillOnce(::testing::Return(-1));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            TSync_TimeBaseHandleType timeBaseHandle = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
            ASSERT_NE(timeBaseHandle, TSYNC_INVALID_HANDLE);

            TSync_CloseTimebase(timeBaseHandle);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_tsync_db_CloseTimebase_RwLockUnlockFailure_Exit) {
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*rw_lock_mock, OsRwLockUnlock(::testing::_))
                .WillOnce(::testing::Return(-1));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            TSync_TimeBaseHandleType timeBaseHandle = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
            ASSERT_NE(timeBaseHandle, TSYNC_INVALID_HANDLE);

            TSync_CloseTimebase(timeBaseHandle);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_tsync_db_CloseTimebase_RwLockDestroyLockFailure_Exit) {
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*rw_lock_mock, OsRwLockDestroyLock(::testing::_))
                .WillOnce(::testing::Return(-1));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            TSync_TimeBaseHandleType timeBaseHandle = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
            ASSERT_NE(timeBaseHandle, TSYNC_INVALID_HANDLE);

            TSync_CloseTimebase(timeBaseHandle);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}

TEST_F(PtpLibDeathTestFixture, TSync_tsync_db_CloseTimebase_MunmapFailure_Exit) {
    ASSERT_EXIT(
        {
            // arrange
            EXPECT_CALL(*shared_mem_mock, OsMunmap(::testing::_, ::testing::_))
                .WillOnce(::testing::Return(-1));

            // act and assert
            TSync_ReturnType result = TSync_Open();
            ASSERT_EQ(result, E_OK);
            TSync_TimeBaseHandleType timeBaseHandle = TSync_OpenTimebase(FAKE_TIMEBASE_ID_0);
            ASSERT_NE(timeBaseHandle, TSYNC_INVALID_HANDLE);

            TSync_CloseTimebase(timeBaseHandle);
        },
        ::testing::ExitedWithCode(EXIT_FAILURE), ".*");
}