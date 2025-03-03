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
#include "tsync-utility-lib/SysCalls.h"
#include "bosch/vrte/tsync/tsync-ptp-lib/internal/tsync_data_broker.h"
#include "bosch/vrte/tsync/tsync-ptp-lib/tsync_ptp_lib.h"
#include "tsync-utility-lib/ITimeBaseReader.h"
#include "tsync-utility-lib/ITimeBaseWriter.h"
#include <errno.h>
#include <fcntl.h>
#include <semaphore.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <iostream>
#include <mutex>

using ara::tsync::ITimeBaseReader;
using ara::tsync::ITimeBaseWriter;
using ara::tsync::AlignedSkip;

using ara::tsync::OsClockGetTime;
using ara::tsync::OsThreadJoin;
using ara::tsync::OsThreadCreate;
using ara::tsync::OsUmask;
using ara::tsync::OsSemPost;
using ara::tsync::OsSemWait;

// inline functions
// Inline function to set a bit in the given variable
inline void TSync_SetBit(uint8_t &variable, uint8_t bit) {
    variable |= static_cast<uint8_t>(1u << bit);
}

// Inline function to check a given bit in the variable
inline bool TSync_CheckBit(uint8_t variable, uint8_t bit) {
    return (0u != ((variable >> bit) & 1u));
}

//Inline function to reset a bit in the given variable
inline void TSync_ResetBit(uint8_t &variable, uint8_t bit) {
    variable &= static_cast<uint8_t>(~(1 << bit));
}

TSync_ReturnType TSync_Open(void) {
    TSync_DB_Result res = tsync_db_Open();

    return (res == TSYNC_DB_RESULT_OK ? E_OK : E_NOT_OK);
}

void TSync_Close(void) {
    tsync_db_Close();
}

TSync_TimeBaseHandleType TSync_OpenTimebase(TSync_SynchronizedTimeBaseType timeBaseId) {
    return static_cast<TSync_TimeBaseHandleType>(tsync_db_OpenTimebase(timeBaseId));
}

void TSync_CloseTimebase(TSync_TimeBaseHandleType timeBaseHandle) {
    TSync_RegisterTransmitGlobalTimeCallback(timeBaseHandle, nullptr);
    tsync_db_CloseTimebase(static_cast<TSync_DB_Timebase_Meta_Data*>(timeBaseHandle));
}

TSync_ReturnType TSync_BusSetGlobalTime(TSync_TimeBaseHandleType timeBaseHandle,
                                        const TSync_TimeStampType* globalTimePtr, 
                                        const TSync_UserDataType* userDataPtr,
                                        const TSync_MeasurementType* measureDataPtr,
                                        const TSync_VirtualLocalTimeType* localTimePtr) {
    (void)measureDataPtr;
    bool res = false;

    if (timeBaseHandle) {
        while(true) {
            // this loop will only run once, so it's okay to do this here
            TSync_DB_Timebase_Meta_Data* timeBaseMetaData = static_cast<TSync_DB_Timebase_Meta_Data*>(timeBaseHandle);
            TSync_TimeBaseStatusType ts_mem;
            {
                // read shared memory to obtain current status
                timeBaseMetaData->reader->GetAccessor().Open();
                std::lock_guard<ITimeBaseReader> r_lock(*(timeBaseMetaData->reader));
                res = timeBaseMetaData->reader->Read(ts_mem);
            }
            
            if(!res) {
                break;
            }

            timeBaseMetaData->writer->GetAccessor().Open();
            std::lock_guard<ITimeBaseWriter> w_lock(*(timeBaseMetaData->writer));

            if (globalTimePtr) {
                TSync_TimeStampType ts = *globalTimePtr;
                ts.timeBaseStatus = ts_mem;

                // Set TIMEBASE_STATUS_BIT_GLOBAL_SYNC (kSynchronized)
                TSync_SetBit(ts.timeBaseStatus, TIMEBASE_STATUS_BIT_GLOBAL_SYNC);


                // Reset the Timeout bit as the TSync_BusSetGlobalTime is called now
                TSync_ResetBit(ts.timeBaseStatus, TIMEBASE_STATUS_BIT_TIMEOUT);

                res = timeBaseMetaData->writer->Write(ts);
            } else {
                res = AlignedSkip<ITimeBaseWriter, TSync_TimeStampType>(*(timeBaseMetaData->writer));
            }

            if(!res) {
                break;
            }

            if (localTimePtr) {
                res = timeBaseMetaData->writer->Write(*localTimePtr);
            } else {
                res = AlignedSkip<ITimeBaseWriter, TSync_VirtualLocalTimeType>(*(timeBaseMetaData->writer));
            }

            if(!res) {
                break;
            }

            if (userDataPtr) {
                res = timeBaseMetaData->writer->Write(*userDataPtr);
            }

            break; 
        }
    }

    return res ? E_OK : E_NOT_OK;
}

TSync_ReturnType TSync_BusGetGlobalTime(TSync_TimeBaseHandleType timeBaseHandle, TSync_TimeStampType* globalTimePtr,
                                        TSync_UserDataType* userDataPtr, TSync_MeasurementType* measureDataPtr,
                                        TSync_VirtualLocalTimeType* localTimePtr) {
    (void)measureDataPtr;
    bool res = false;

    if (timeBaseHandle) {
        while(true) {
            // this loop will only run once, so it's okay to do this here
            TSync_DB_Timebase_Meta_Data* timeBaseMetaData = static_cast<TSync_DB_Timebase_Meta_Data*>(timeBaseHandle);
            timeBaseMetaData->reader->GetAccessor().Open();
            std::lock_guard<ITimeBaseReader> lock(*timeBaseMetaData->reader);

            if (globalTimePtr) {
                res = timeBaseMetaData->reader->Read(*globalTimePtr);
            } else {
                res = AlignedSkip<ITimeBaseReader, TSync_TimeStampType>(*(timeBaseMetaData->reader));
            }

            if(!res) {
                break;
            }

            if (localTimePtr) {
                res = timeBaseMetaData->reader->Read(*localTimePtr);
            } else {
                res = AlignedSkip<ITimeBaseReader, TSync_VirtualLocalTimeType>(*(timeBaseMetaData->reader));
            }

            if(!res) {
                break;
            }

            if (userDataPtr) {
                res = timeBaseMetaData->reader->Read(*userDataPtr);
            }

            break;
        }
    }

    return res ? E_OK : E_NOT_OK;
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
            std::perror("TSync_TransmitGlobalTime() - sem_post() failed.");
            ara::core::Abort("TSync_TransmitGlobalTime() - sem_post() failed.");
        }
        return E_OK;
    }

    return E_NOT_OK;
}

void* TSync_TransmitGlobalTimeRunner(void* arg) {
    TSync_DB_Timebase_Meta_Data* timeBaseMetaData = static_cast<TSync_DB_Timebase_Meta_Data*>(arg);

    while (timeBaseMetaData->transmitGlobalTime.threadSignal.load() != TSYNC_DB_THREAD_SIGNAL_EXIT) {
        int res;
        do {
            res = OsSemWait(timeBaseMetaData->transmitGlobalTime.semHandle);
        } while ((res == -1) && (errno == EINTR));
        if (res != 0) {
            std::perror("TSync_TransmitGlobalTimeRunner - sem_wait() failed");
            ara::core::Abort("TSync_TransmitGlobalTimeRunner - sem_wait() failed.");
        }

        TSync_TransmitGlobalTimeCallback transmitGlobalTimeCallback = timeBaseMetaData->transmitGlobalTime.callback;
        if (transmitGlobalTimeCallback != nullptr &&
            timeBaseMetaData->transmitGlobalTime.threadSignal.load() != TSYNC_DB_THREAD_SIGNAL_EXIT) {
            transmitGlobalTimeCallback(timeBaseMetaData->mappingData.timeBaseId);
        }
    }

    timeBaseMetaData->transmitGlobalTime.threadStatus.store(TSYNC_DB_THREAD_STATUS_DEAD);
    return nullptr;
}

void TSync_HandleCallBackThreadCleanup(TSync_TimeBaseHandleType timeBaseHandle) {
    TSync_DB_Timebase_Meta_Data* timeBaseMetaData = static_cast<TSync_DB_Timebase_Meta_Data*>(timeBaseHandle);

    if (timeBaseMetaData->transmitGlobalTime.threadStatus.load() == TSYNC_DB_THREAD_STATUS_ALIVE) {
        timeBaseMetaData->transmitGlobalTime.threadSignal.store(TSYNC_DB_THREAD_SIGNAL_EXIT);

        int res = OsSemPost(timeBaseMetaData->transmitGlobalTime.semHandle);
        if (res != 0) {
            std::perror("TSync_HandleCallBackThreadCleanup - sem_post failed");
            ara::core::Abort("TSync_HandleCallBackThreadCleanup - sem_post failed");
        }

        res = OsThreadJoin(timeBaseMetaData->transmitGlobalTime.threadHandle, nullptr);
        if (res != 0) {
            std::perror("TSync_HandleCallBackThreadCleanup - pthread_join failed");
            ara::core::Abort("TSync_HandleCallBackThreadCleanup - pthread_join failed");
        }

        timeBaseMetaData->transmitGlobalTime.callback = nullptr;
        timeBaseMetaData->transmitGlobalTime.threadSignal.store(TSYNC_DB_THREAD_SIGNAL_NONE);
    }
}

TSync_ReturnType TSync_RegisterTransmitGlobalTimeCallback(TSync_TimeBaseHandleType timeBaseHandle,
                                                          TSync_TransmitGlobalTimeCallback cb) {
    if (timeBaseHandle != TSYNC_INVALID_HANDLE) {
        TSync_DB_Timebase_Meta_Data* timeBaseMetaData = static_cast<TSync_DB_Timebase_Meta_Data*>(timeBaseHandle);
        // TODO: use mutex for meta data. One process two consumer use case. See TODOs tsync_db_OpenTimebase.
        TSync_TransmitGlobalTimeCallback old_callback = timeBaseMetaData->transmitGlobalTime.callback;

        if (cb == old_callback) {
            return E_OK;
        }

        // TODO: return E_NOT_OK if the same callback is registered twice

        if (cb == nullptr) {
            TSync_HandleCallBackThreadCleanup(timeBaseHandle);
        }

        if (cb != nullptr && old_callback == nullptr) {  // register callback once
            timeBaseMetaData->transmitGlobalTime.callback = cb;
            timeBaseMetaData->transmitGlobalTime.threadStatus.store(TSYNC_DB_THREAD_STATUS_ALIVE);
            int res = OsThreadCreate(&timeBaseMetaData->transmitGlobalTime.threadHandle, nullptr,
                                     &TSync_TransmitGlobalTimeRunner, timeBaseHandle);
            if (res != 0) {
                std::perror("TSync_RegisterTransmitGlobalTimeCallback - pthread_create failed");
                ara::core::Abort("TSync_RegisterTransmitGlobalTimeCallback - pthread_create failed");
            }
            return E_OK;
        }

        return E_OK;
    }

    return E_NOT_OK;
}

TSync_ReturnType TSync_SetTimeoutStatus(TSync_TimeBaseHandleType timeBaseHandle) {
    if (timeBaseHandle) {
        TSync_DB_Timebase_Meta_Data* timeBaseMetaData = static_cast<TSync_DB_Timebase_Meta_Data*>(timeBaseHandle);
        // Timeout bit must be set only when the timebase was synchronized atleast once
        {
            TSync_TimeStampType ts;
            timeBaseMetaData->reader->GetAccessor().Open();
            timeBaseMetaData->reader->lock();
            if(timeBaseMetaData->reader->Read(ts)) {
                timeBaseMetaData->reader->unlock();
                if (TSync_CheckBit(ts.timeBaseStatus, TIMEBASE_STATUS_BIT_GLOBAL_SYNC)) {
                    TSync_SetBit(ts.timeBaseStatus, TIMEBASE_STATUS_BIT_TIMEOUT);
                    timeBaseMetaData->writer->GetAccessor().Open();
                    std::lock_guard<ITimeBaseWriter> lock(*(timeBaseMetaData->writer));
                    timeBaseMetaData->writer->Write(ts);
                }
            } else {
                timeBaseMetaData->reader->unlock();
                ara::core::Abort("TSync_SetTimeoutStatus() - could not read timestamp for timebase");
            }
        }
        return E_OK;
    }
    return E_NOT_OK;
}

