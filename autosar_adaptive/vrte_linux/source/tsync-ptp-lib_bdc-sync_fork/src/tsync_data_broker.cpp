/***************************************************************************************************
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2021. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of
 * its contents to others without explicit authorization is prohibited. Offenders will be held liable
 * for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 ****************************************************************************************************/

#include <bosch/vrte/tsync/internal/tsync_data_broker.h>
#include <bosch/vrte/tsync/internal/sys_calls.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <string>
#include <iostream>

using namespace bosch::vrte::tsync;

const TSync_DB_Timebase_Meta_Data tsync_db_timebase_meta_data_default = {
    {TSYNC_INVALID_TIME_BASE_ID, TSYNC_DB_TIMEBASE_ROLE_NONE},
    NULL,
    {0, TSYNC_DB_THREAD_SIGNAL_NONE, TSYNC_DB_THREAD_STATUS_DEAD, NULL, NULL}};

/* contains the meta data of a timebase */
TSync_DB_Timebase_Meta_Data tsync_db_timebase_meta_data[TSYNC_DB_MAX_TIMEBASES] = {};

/* shared memory address holding the timeBaseId - instanceSpecifier mappings */
void* tsync_db_addr_id_mappings = NULL;

TSync_TimeBaseIdentifierMappingLayoutType* tsync_db_GetIdMappings(void);

TSync_DB_Result tsync_db_GetInstanceSpecifierForTimebase(TSync_SynchronizedTimeBaseType timeBaseId,
                                                         char* instanceSpecifier, uint32_t instanceSpecifierBufferSize);

TSync_DB_Result tsync_db_OpenIdMappings(void);
void tsync_db_PrepareTimeBaseMetaData(void);
TSync_DB_Timebase_Meta_Data* tsync_db_GetTimeBaseMetaDataElement(TSync_SynchronizedTimeBaseType timeBaseId);

TSync_DB_Result tsync_db_Open() {
    return tsync_db_OpenIdMappings();
}

void tsync_db_Close() {
    if (tsync_db_addr_id_mappings) {
        int res = OsMunmap(tsync_db_addr_id_mappings, TSYNC_ID_MAPPING_SHMEM_SIZE);
        if (res != 0) {
            std::cerr << "tsync_db_Close - munmap failed." << std::endl;
            std::exit(EXIT_FAILURE);
        }
        tsync_db_addr_id_mappings = NULL;

        for (uint16_t i = 0; i < TSYNC_DB_MAX_TIMEBASES; ++i) {
            tsync_db_timebase_meta_data[i] = tsync_db_timebase_meta_data_default;
        }
    }
}

void tsync_db_ConstructSemaphoreName(char* buffer, size_t bufferSize, const char* instanceSpecifierName,
                                     TSync_DB_Timebase_Role timeBaseRole) {
    // TODO: Use metadata element address for name. One process two consumer use case. See TODOs tsync_db_OpenTimebase.
    if (bufferSize < TSYNC_DB_SEMAPHORE_NAME_MAX_SIZE + 1) {
        std::cerr << "tsync_db_ConstructSemaphoreName - failed bufferSize insufficient." << std::endl;
        std::exit(EXIT_FAILURE);
    }
    if (buffer == NULL) {
        std::cerr << "tsync_db_ConstructSemaphoreName - failed  buffer is NULL." << std::endl;
        std::exit(EXIT_FAILURE);
    }
    if (instanceSpecifierName == NULL) {
        std::cerr << "tsync_db_ConstructSemaphoreName - failed instanceSpecifierName is NULL." << std::endl;
        std::exit(EXIT_FAILURE);
    }
    const char* prefix = timeBaseRole == TSYNC_DB_TIMEBASE_ROLE_PROVIDER ? "/p_" : "/c_";
    snprintf(buffer, bufferSize, "%s%s", prefix, instanceSpecifierName + 1);
}

// TODO: Make sure that only one Meta_Data element exist for the provider use case.
// TODO: Print error is a provider ID is opened more then once in a process
// TODO: For the consumer use case, multible openTimebase calls will return a
// destinct meta_pointers for the same timeBaseId. Increase the size of tsync_db_timebase_meta_data
// add a is used flag in TSync_DB_Timebase_Meta_Data and initialize all elements with flag set to unused.
// The meta data struct needs to be protected by a mutex. Unique semaphore names for signalling
// are needed, the address of the meta date element can be used in the name (with an offset).

TSync_DB_Timebase_Meta_Data* tsync_db_OpenTimebase(TSync_SynchronizedTimeBaseType timeBaseId) {
    void* shmemAddr = NULL;
    char instanceSpecifierName[TSYNC_INSTANCE_SPECIFIER_MAX_SIZE + 1];

    TSync_DB_Result result =
        tsync_db_GetInstanceSpecifierForTimebase(timeBaseId, &instanceSpecifierName[0], sizeof(instanceSpecifierName));

    if (result != TSYNC_DB_RESULT_OK) {
        return NULL;
    }

    std::string shm_name = instanceSpecifierName;

    if (shm_name.front() != '/') {
        shm_name = "/" + shm_name;
    }

    int fileDescriptor = OsShmOpen(shm_name.c_str(), O_RDWR | O_CREAT, S_IROTH | S_IRWXG | S_IRWXU);
    if (fileDescriptor > 0) {
        if (OsFtruncate(fileDescriptor, TSYNC_TIMEBASE_SHMEM_SIZE) != 0) {
            return NULL;
        }

        shmemAddr = OsMmap(NULL, TSYNC_TIMEBASE_SHMEM_SIZE, PROT_WRITE, MAP_SHARED, fileDescriptor, 0);
        OsClose(fileDescriptor);
        if (shmemAddr == MAP_FAILED) {
            return NULL;
        }
    } else {
        return NULL;
    }

    TSync_DB_Timebase_Data* tbData = static_cast<TSync_DB_Timebase_Data*>(shmemAddr);

    /* create/init rw lock for timebase data */
    pthread_rwlockattr_t attr;
    int res = OsRwLockInitAttr(&attr);
    if (res != 0) {
        std::cerr << "tsync_db_OpenTimebase - pthread_rwlockattr_init failed." << std::endl;
        std::exit(EXIT_FAILURE);
    }
    res = OsRwLockAttrSetPShared(&attr, PTHREAD_PROCESS_SHARED);
    if (res != 0) {
        std::cerr << "tsync_db_OpenTimebase - pthread_rwlockattr_setpshared failed." << std::endl;
        std::exit(EXIT_FAILURE);
    }
    res = OsRwLockInit(&tbData->rwLock, &attr);
    if (res != 0) {
        std::cerr << "tsync_db_OpenTimebase - pthread_rwlock_init failed." << std::endl;
        std::exit(EXIT_FAILURE);
    }

    // TODO: Whether a time base has the role of a consumer or a provider will be encoded in the id mappings in the
    // future.
    TSync_DB_Timebase_Meta_Data* timeBaseMetaData = tsync_db_GetTimeBaseMetaDataElement(timeBaseId);
    if (timeBaseMetaData == NULL) {
        std::cerr << "tsync_db_OpenTimebase - timeBaseMetaDataElement == NULL." << std::endl;
        std::exit(EXIT_FAILURE);
    }

    timeBaseMetaData->shmemData = tbData;

    char semaphoreName[TSYNC_DB_SEMAPHORE_NAME_MAX_SIZE + 1];
    tsync_db_ConstructSemaphoreName(semaphoreName, sizeof(semaphoreName), instanceSpecifierName,
                                    timeBaseMetaData->mappingData.timeBaseRole);

    timeBaseMetaData->transmitGlobalTime.semHandle =
        OsSemOpen(semaphoreName, O_CREAT, S_IRUSR | S_IWUSR | S_IROTH | S_IWOTH | S_IRGRP | S_IWGRP, 0);
    if (timeBaseMetaData->transmitGlobalTime.semHandle == SEM_FAILED) {
        std::cerr << "tsync_db_OpenTimebase - sem_open failed." << std::endl;
        std::exit(EXIT_FAILURE);
    }

    return timeBaseMetaData;
}

void tsync_db_CloseTimebase(TSync_DB_Timebase_Meta_Data* timeBaseMetaData) {
    if (timeBaseMetaData) {
        // close semaphore
        int res = OsSemClose(timeBaseMetaData->transmitGlobalTime.semHandle);
        if (res != 0) {
            std::cerr << "tsync_db_CloseTimebase - sem_close failed." << std::endl;
            std::exit(EXIT_FAILURE);
        }
        timeBaseMetaData->transmitGlobalTime.semHandle = NULL;

        char instanceSpecifierName[TSYNC_INSTANCE_SPECIFIER_MAX_SIZE + 1];
        TSync_DB_Result result = tsync_db_GetInstanceSpecifierForTimebase(
            timeBaseMetaData->mappingData.timeBaseId, &instanceSpecifierName[0], sizeof(instanceSpecifierName));
        if (result != TSYNC_DB_RESULT_OK) {
            std::cerr << "tsync_db_CloseTimebase - tsync_db_GetInstanceSpecifierForTimebase failed." << std::endl;
            std::exit(EXIT_FAILURE);
        }
        (void)result;

        char semaphoreName[TSYNC_DB_SEMAPHORE_NAME_MAX_SIZE + 1];
        tsync_db_ConstructSemaphoreName(semaphoreName, sizeof(semaphoreName), instanceSpecifierName,
                                        timeBaseMetaData->mappingData.timeBaseRole);

        res = OsSemUnlink(semaphoreName);
        if (res != 0) {
            std::cerr << "tsync_db_CloseTimebase - sem_unlink failed." << std::endl;
            std::exit(EXIT_FAILURE);
        }

        res = OsRwLockWriteLock(&timeBaseMetaData->shmemData->rwLock);
        if (res != 0) {
            std::cerr << "tsync_db_CloseTimebase -  pthread_rwlock_wrlock failed" << std::endl;
            std::exit(EXIT_FAILURE);
        }

        res = OsRwLockUnlock(&timeBaseMetaData->shmemData->rwLock);
        if (res != 0) {
            std::cerr << "tsync_db_CloseTimebase -  pthread_rwlock_unlock failed" << std::endl;
            std::exit(EXIT_FAILURE);
        }

        // destroy rwlock
        res = OsRwLockDestroyLock(&timeBaseMetaData->shmemData->rwLock);
        if (res != 0) {
            std::cerr << "tsync_db_CloseTimebase -  pthread_rwlock_destroy failed" << std::endl;
            std::exit(EXIT_FAILURE);
        }

        res = OsMunmap(timeBaseMetaData->shmemData, TSYNC_TIMEBASE_SHMEM_SIZE);
        if (res != 0) {
            std::cerr << "tsync_db_CloseTimebase - munmap failed." << std::endl;
            std::exit(EXIT_FAILURE);
        }
        timeBaseMetaData->shmemData = NULL;

        // check transmitGlobalTime state
        if (timeBaseMetaData->transmitGlobalTime.threadStatus != TSYNC_DB_THREAD_STATUS_DEAD) {
            std::cerr << "tsync_db_CloseTimebase - transmitGlobalTime.threadStatus != TSYNC_DB_THREAD_STATUS_DEAD." << std::endl;
            std::exit(EXIT_FAILURE);
        }
        if (timeBaseMetaData->transmitGlobalTime.threadSignal != TSYNC_DB_THREAD_SIGNAL_NONE) {
            std::cerr << "tsync_db_CloseTimebase - failed transmitGlobalTime.threadSignal != TSYNC_DB_THREAD_SIGNAL_NONE." << std::endl;
            std::exit(EXIT_FAILURE);
        }
        if (timeBaseMetaData->transmitGlobalTime.callback != NULL) {
            std::cerr << "tsync_db_CloseTimebase -  callback != NULL" << std::endl;
            std::exit(EXIT_FAILURE);
        }
    }
}

TSync_DB_Result tsync_db_OpenIdMappings(void) {
    if (tsync_db_addr_id_mappings) {
        /* allow Open() to be called repeatedly with (almost) no runtime
        penalty */
        return TSYNC_DB_RESULT_OK;
    }

    int fileDescriptor = OsShmOpen(TSYNC_ID_MAPPING_SHMEM_FILENAME, O_RDONLY, S_IROTH | S_IRWXG | S_IRWXU);
    if (fileDescriptor < 0) {
        std::cerr <<  "tsync_db_OpenIdMappings - shm_open failed." << std::endl;

        return TSYNC_DB_RESULT_ERR_ACCESS_ID_MAPPINGS;
    }

    /* map shared mem with readonly access */
    tsync_db_addr_id_mappings = OsMmap(NULL, TSYNC_ID_MAPPING_SHMEM_SIZE, PROT_READ, MAP_SHARED, fileDescriptor, 0);
    OsClose(fileDescriptor);
    if (tsync_db_addr_id_mappings == MAP_FAILED) {
        std::cerr <<  "tsync_db_OpenIdMappings - mmap failed." << std::endl;
        tsync_db_addr_id_mappings = NULL;
        return TSYNC_DB_RESULT_ERR_ACCESS_ID_MAPPINGS;
    }

    tsync_db_PrepareTimeBaseMetaData();

    return TSYNC_DB_RESULT_OK;
}

TSync_DB_Result tsync_db_GetInstanceSpecifierForTimebase(TSync_SynchronizedTimeBaseType timeBaseId,
                                                         char* instanceSpecifier,
                                                         uint32_t instanceSpecifierBufferSize) {
    if (tsync_db_addr_id_mappings == NULL) {
        return TSYNC_DB_RESULT_ERR_ACCESS_ID_MAPPINGS;
    }
    TSync_TimeBaseIdentifierMappingLayoutType* ml = tsync_db_GetIdMappings();

    for (uint16_t i = 0; i < ml->numMappings; ++i) {
        if (timeBaseId == ml->mappings[i].timeBaseId) {
            size_t sLen = strnlen(ml->mappings[i].instanceSpecifier, TSYNC_INSTANCE_SPECIFIER_MAX_SIZE);

            if (sLen > instanceSpecifierBufferSize) {
                return TSYNC_DB_RESULT_ERR_ID_MAPPING_BUFFER_TOO_SMALL;
            }

            strcpy(instanceSpecifier, ml->mappings[i].instanceSpecifier);
            return TSYNC_DB_RESULT_OK;
        }
    }

    return TSYNC_DB_RESULT_ERR_ID_MAPPING_NOT_FOUND;
}

TSync_TimeBaseIdentifierMappingLayoutType* tsync_db_GetIdMappings(void) {
    return (static_cast<TSync_TimeBaseIdentifierMappingLayoutType*>(tsync_db_addr_id_mappings));
}

void tsync_db_PrepareTimeBaseMetaData() {
    TSync_TimeBaseIdentifierMappingLayoutType* ml = tsync_db_GetIdMappings();

    if (ml->numMappings > TSYNC_DB_MAX_TIMEBASES) {
        std::cerr << "tsync_db_PrepareTimeBaseMetaData - failed. Too many time bases." << std::endl;
        std::exit(EXIT_FAILURE);
    }

    for (uint16_t i = 0; i < ml->numMappings; ++i) {
        tsync_db_timebase_meta_data[i] = tsync_db_timebase_meta_data_default;
        tsync_db_timebase_meta_data[i].mappingData.timeBaseId = ml->mappings[i].timeBaseId;
        tsync_db_timebase_meta_data[i].mappingData.timeBaseRole =
            TSYNC_DB_TIMEBASE_ROLE_PROVIDER;  // TODO: ml->mappings[i].timeBaseRole;
    }
}

TSync_DB_Timebase_Meta_Data* tsync_db_GetTimeBaseMetaDataElement(TSync_SynchronizedTimeBaseType timeBaseId) {
    // TODO: Search for free element. One process two consumer use case. See TODOs tsync_db_OpenTimebase.
    TSync_DB_Timebase_Meta_Data* timeBaseMetaDataElement = NULL;

    for (uint16_t i = 0; i < TSYNC_DB_MAX_TIMEBASES; ++i) {
        if (tsync_db_timebase_meta_data[i].mappingData.timeBaseId == timeBaseId) {
            timeBaseMetaDataElement = &tsync_db_timebase_meta_data[i];
            break;
        }
    }

    return timeBaseMetaDataElement;
}
