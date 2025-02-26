// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include <bosch/vrte/tsync/internal/sys_calls.h>
#include <bosch/vrte/tsync/internal/tsync_data_broker.h>
#include <bosch/vrte/tsync/tsync_ptp_lib.h>
#include <errno.h>
#include <fcntl.h>
#include <semaphore.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <iostream>

using namespace bosch::vrte::tsync;


TSync_ReturnType TSync_Open(void) {
    TSync_DB_Result res = tsync_db_Open();

    if (res == TSYNC_DB_RESULT_OK) {
        return E_OK;
    }

    return E_NOT_OK;
}

void TSync_Close(void) {
    tsync_db_Close();
}

TSync_TimeBaseHandleType TSync_OpenTimebase(TSync_SynchronizedTimeBaseType timeBaseId) {
    return static_cast<TSync_TimeBaseHandleType>(tsync_db_OpenTimebase(timeBaseId));
}

void TSync_CloseTimebase(TSync_TimeBaseHandleType timeBaseHandle) {
    TSync_RegisterTransmitGlobalTimeCallback(timeBaseHandle, NULL);
    tsync_db_CloseTimebase(static_cast<TSync_DB_Timebase_Meta_Data*>(timeBaseHandle));
}

TSync_ReturnType TSync_BusSetGlobalTime(TSync_TimeBaseHandleType timeBaseHandle,
                                        const TSync_TimeStampType* globalTimePtr, const TSync_UserDataType* userDataPtr,
                                        const TSync_MeasurementType* measureDataPtr,
                                        const TSync_VirtualLocalTimeType* localTimePtr) {
    (void)measureDataPtr;

    if (timeBaseHandle) {
        TSync_DB_Timebase_Meta_Data* timeBaseMetaData = static_cast<TSync_DB_Timebase_Meta_Data*>(timeBaseHandle);
        int res = OsRwLockWriteLock(&timeBaseMetaData->shmemData->rwLock);
        if (res != 0) {
            std::cerr << "TSync_BusSetGlobalTime() - pthread_rwlock_wrlock failed." << std::endl;
            std::exit(EXIT_FAILURE);
        }

        if (globalTimePtr) {
            memcpy(&timeBaseMetaData->shmemData->timeStamp, globalTimePtr, sizeof(TSync_TimeStampType));
        }

        if (localTimePtr) {
            memcpy(&timeBaseMetaData->shmemData->virtualLocalTime, localTimePtr, sizeof(TSync_VirtualLocalTimeType));
        }

        if (userDataPtr) {
            memcpy(&timeBaseMetaData->shmemData->userData, userDataPtr, sizeof(TSync_UserDataType));
        }

        res = OsRwLockUnlock(&timeBaseMetaData->shmemData->rwLock);
        if (res != 0) {
            std::cerr << "TSync_BusSetGlobalTime() - pthread_rwlock_unlock() failed." << std::endl;
            std::exit(EXIT_FAILURE);
        }

        return E_OK;
    }

    return E_NOT_OK;
}

TSync_ReturnType TSync_BusGetGlobalTime(TSync_TimeBaseHandleType timeBaseHandle, TSync_TimeStampType* globalTimePtr,
                                        TSync_UserDataType* userDataPtr, TSync_MeasurementType* measureDataPtr,
                                        TSync_VirtualLocalTimeType* localTimePtr) {
    (void)measureDataPtr;
    if (timeBaseHandle) {
        TSync_DB_Timebase_Meta_Data* timeBaseMetaData = static_cast<TSync_DB_Timebase_Meta_Data*>(timeBaseHandle);
        int res = OsRwLockReadLock(&timeBaseMetaData->shmemData->rwLock);
        if (res != 0) {
            std::cerr << "TSync_BusGetGlobalTime() - pthread_rwlock_wrlock failed." << std::endl;
            std::exit(EXIT_FAILURE);
        }

        if (globalTimePtr) {
            memcpy(globalTimePtr, &timeBaseMetaData->shmemData->timeStamp, sizeof(TSync_TimeStampType));
        }

        if (localTimePtr) {
            memcpy(localTimePtr, &timeBaseMetaData->shmemData->virtualLocalTime, sizeof(TSync_VirtualLocalTimeType));
        }

        if (userDataPtr) {
            memcpy(userDataPtr, &timeBaseMetaData->shmemData->userData, sizeof(TSync_UserDataType));
        }

        res = OsRwLockUnlock(&timeBaseMetaData->shmemData->rwLock);
        if (res != 0) {
            std::cerr << "TSync_BusGetGlobalTime() - pthread_rwlock_unlock() failed." << std::endl;
            std::exit(EXIT_FAILURE);
        }

        return E_OK;
    }

    return E_NOT_OK;
}

TSync_ReturnType TSync_GetCurrentVirtualLocalTime(TSync_TimeBaseHandleType timeBaseHandle,
                                                  TSync_VirtualLocalTimeType* localTimePtr) {
    if (timeBaseHandle && localTimePtr) {
        struct timespec ts;
        if (OsClockGetTime(CLOCK_MONOTONIC, &ts) == -1) {
            return E_NOT_OK;
        }

        uint64_t nsSum = static_cast<uint64_t>(ts.tv_sec);
        nsSum = nsSum * 1000000000;
        nsSum = nsSum + static_cast<uint64_t>(ts.tv_nsec);

        localTimePtr->nanosecondsLo = static_cast<uint32_t>(nsSum & 0xffffffff);
        localTimePtr->nanosecondsHi = static_cast<uint32_t>(nsSum >> 32);

        return E_OK;
    }

    return E_NOT_OK;
}

TSync_ReturnType TSync_TransmitGlobalTime(TSync_TimeBaseHandleType timeBaseHandle) {
    if (timeBaseHandle != TSYNC_INVALID_HANDLE) {
        TSync_DB_Timebase_Meta_Data* timeBaseMetaData = static_cast<TSync_DB_Timebase_Meta_Data*>(timeBaseHandle);

        int res = OsSemPost(timeBaseMetaData->transmitGlobalTime.semHandle);

        if (res != 0) {
            std::cerr << "TSync_TransmitGlobalTime() - sem_post() failed." << std::endl;
            std::exit(EXIT_FAILURE);
        }
        if (res == 0) {
            return E_OK;
        }
    }

    return E_NOT_OK;
}

void* TSync_TransmitGlobalTimeRunner(void* arg) {
    TSync_DB_Timebase_Meta_Data* timeBaseMetaData = static_cast<TSync_DB_Timebase_Meta_Data*>(arg);

    while (timeBaseMetaData->transmitGlobalTime.threadSignal != TSYNC_DB_THREAD_SIGNAL_EXIT) {
        int res;
        do {
            res = OsSemWait(timeBaseMetaData->transmitGlobalTime.semHandle);
        } while (res == -1 && errno == EINTR);
        if (res != 0) {
            std::cerr << "TSync_TransmitGlobalTimeRunner - sem_wait() failed." << std::endl;
            std::exit(EXIT_FAILURE);
        }

        TSync_TransmitGlobalTimeCallback transmitGlobalTimeCallback = timeBaseMetaData->transmitGlobalTime.callback;
        if (transmitGlobalTimeCallback != NULL &&
            timeBaseMetaData->transmitGlobalTime.threadSignal != TSYNC_DB_THREAD_SIGNAL_EXIT) {
            transmitGlobalTimeCallback(timeBaseMetaData->mappingData.timeBaseId);
        }
    }

    timeBaseMetaData->transmitGlobalTime.threadStatus = TSYNC_DB_THREAD_STATUS_DEAD;

    return NULL;
}

void TSync_HandleCallBackThreadCleanup(TSync_TimeBaseHandleType timeBaseHandle) {
    TSync_DB_Timebase_Meta_Data* timeBaseMetaData = static_cast<TSync_DB_Timebase_Meta_Data*>(timeBaseHandle);

    if (timeBaseMetaData->transmitGlobalTime.threadStatus == TSYNC_DB_THREAD_STATUS_ALIVE) {
        timeBaseMetaData->transmitGlobalTime.threadSignal = TSYNC_DB_THREAD_SIGNAL_EXIT;

        int res = OsSemPost(timeBaseMetaData->transmitGlobalTime.semHandle);
        if (res != 0) {
            std::cerr << "TSync_HandleCallBackThreadCleanup - sem_post failed" << std::endl;
            std::exit(EXIT_FAILURE);
        }

        res = OsThreadJoin(timeBaseMetaData->transmitGlobalTime.threadHandle, NULL);
        if (res != 0) {
            std::cerr << "TSync_HandleCallBackThreadCleanup - pthread_join failed" << std::endl;
            std::exit(EXIT_FAILURE);
        }

        timeBaseMetaData->transmitGlobalTime.callback = NULL;
        timeBaseMetaData->transmitGlobalTime.threadSignal = TSYNC_DB_THREAD_SIGNAL_NONE;
    }
}

TSync_ReturnType TSync_RegisterTransmitGlobalTimeCallback(TSync_TimeBaseHandleType timeBaseHandle,
                                                          TSync_TransmitGlobalTimeCallback cb) {
    if (timeBaseHandle != TSYNC_INVALID_HANDLE) {
        TSync_DB_Timebase_Meta_Data* timeBaseMetaData = static_cast<TSync_DB_Timebase_Meta_Data*>(timeBaseHandle);
        // TODO: use mutex for meta data. One process two consumer use case. See TODOs tsync_db_OpenTimebase.
        TSync_TransmitGlobalTimeCallback callback = timeBaseMetaData->transmitGlobalTime.callback;

        if (cb == callback) {
            return E_OK;
        }

        // TODO: retrun E_NOT_OK if the same callback is registered twice

        if (cb == NULL) {
            TSync_HandleCallBackThreadCleanup(timeBaseHandle);
        }

        if (cb != NULL && callback == NULL) {  // register callback once
            timeBaseMetaData->transmitGlobalTime.callback = cb;
            timeBaseMetaData->transmitGlobalTime.threadStatus = TSYNC_DB_THREAD_STATUS_ALIVE;
            int res = OsThreadCreate(&timeBaseMetaData->transmitGlobalTime.threadHandle, NULL,
                                     &TSync_TransmitGlobalTimeRunner, timeBaseHandle);
            if (res != 0) {
                std::cerr << "TSync_RegisterTransmitGlobalTimeCallback - pthread_create failed" << std::endl;
                std::exit(EXIT_FAILURE);
            }
            return E_OK;
        }

        return E_OK;
    }

    return E_NOT_OK;
}
