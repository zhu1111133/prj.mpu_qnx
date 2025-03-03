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
#include "bosch/vrte/tsync/tsync-ptp-lib/internal/tsync_data_broker.h"
#include "tsync-utility-lib/SysCalls.h"
#include "tsync-utility-lib/TsyncIdMappingsHandler.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

#include <iostream>
#include <string>
#include <unordered_map>
#include <mutex>

using ara::tsync::TsyncIdMappingsHandler;
using ara::tsync::ITimeBaseAccessor;
using ara::tsync::ITimeBaseReader;
using ara::tsync::ITimeBaseWriter;
using ara::tsync::TimeBaseReaderFactory;
using ara::tsync::TimeBaseWriterFactory;
using ara::tsync::TsyncTimeDomainConfig;
using ara::tsync::OsUmask;
using ara::tsync::OsSemOpen;
using ara::tsync::OsSemClose;
using ara::tsync::OsSemUnlink;


static std::unique_ptr<TsyncIdMappingsHandler> mappings_handler;

/* contains the meta data of a timebase */
TSync_DB_Timebase_Meta_Data tsync_db_timebase_meta_data[TSYNC_DB_MAX_TIMEBASES] = {};

TSync_DB_Result tsync_db_OpenIdMappings(void);
void tsync_db_PrepareTimeBaseMetaData(void);
TSync_DB_Timebase_Meta_Data* tsync_db_GetTimeBaseMetaDataElement(TSync_SynchronizedTimeBaseType timeBaseId);

TSync_DB_Result tsync_db_Open() {
    auto res = tsync_db_OpenIdMappings();
    if(res == TSYNC_DB_RESULT_OK) {
        tsync_db_PrepareTimeBaseMetaData();
    }

    return res;
}

void tsync_db_InitTimeBaseMetaData(TSync_DB_Timebase_Meta_Data& meta_data) {
        meta_data.reader.reset();
        meta_data.writer.reset();
        meta_data.mappingData.timeBaseId = TSYNC_INVALID_TIME_BASE_ID;
        meta_data.mappingData.timeBaseRole = TSYNC_DB_TIMEBASE_ROLE_NONE;
        meta_data.transmitGlobalTime.callback = nullptr;
        meta_data.transmitGlobalTime.semHandle = nullptr;
        meta_data.transmitGlobalTime.threadSignal = TSYNC_DB_THREAD_SIGNAL_NONE;
        meta_data.transmitGlobalTime.threadStatus = TSYNC_DB_THREAD_STATUS_DEAD;
}

void tsync_db_Close() {
    mappings_handler.reset();
    for (uint16_t i = 0; i < TSYNC_DB_MAX_TIMEBASES; ++i) {
        tsync_db_InitTimeBaseMetaData(tsync_db_timebase_meta_data[i]);
    }
}

void tsync_db_ConstructSemaphoreName(ara::core::String& outSemName, ara::core::StringView instanceSpecifierName,
                                     TSync_DB_Timebase_Role timeBaseRole) {
    outSemName = timeBaseRole == TSYNC_DB_TIMEBASE_ROLE_PROVIDER ? "/p_" : "/c_";
    outSemName.append(instanceSpecifierName.data(), instanceSpecifierName.length());
}

// TODO: Make sure that only one Meta_Data element exist for the provider use case.
// TODO: Print error is a provider ID is opened more then once in a process
// TODO: For the consumer use case, multible openTimebase calls will return a
// destinct meta_pointers for the same timeBaseId. Increase the size of tsync_db_timebase_meta_data
// add a is used flag in TSync_DB_Timebase_Meta_Data and initialize all elements with flag set to unused.
// The meta data struct needs to be protected by a mutex. Unique semaphore names for signalling
// are needed, the address of the meta date element can be used in the name (with an offset).


TSync_DB_Timebase_Meta_Data* tsync_db_OpenTimebase(TSync_SynchronizedTimeBaseType timeBaseId) {
    // TODO: Whether a time base has the role of a consumer or a provider will be encoded in the id mappings in the
    // future.
    auto timebase_meta_data = tsync_db_GetTimeBaseMetaDataElement(timeBaseId);
    if (timebase_meta_data == nullptr) {
        std::cerr << "tsync_db_OpenTimebase - timeBaseMetaDataElement == nullptr." << std::endl;
        return nullptr;
    }

    if(timebase_meta_data->reader) {
        return timebase_meta_data;
    }

    auto domain_name = mappings_handler->GetDomainName(timeBaseId);
    if(!domain_name){
        std::cerr << "tsync_db_OpenTimebase - could not determine domain name for timebase " << timeBaseId << std::endl;
        return nullptr;
    }

    bool res = false;
    auto reader = TimeBaseReaderFactory::Create(*domain_name, TSYNC_TIMEBASE_SHMEM_SIZE);
    if(!reader) {
        std::cerr << "tsync_db_OpenTimebase - could not open reader for time domain " << *domain_name << std::endl;
        ara::core::Abort("tsync_db_OpenTimebase - could not open reader for time domain");
    }

    TsyncTimeDomainConfig cfg;
    reader->GetAccessor().Open();
    {
        std::lock_guard<ITimeBaseReader> lock(*reader);
        res = reader->Read(cfg);
    }
    
    if(!res) {
        reader.reset();
        std::cerr << "tsync_db_OpenTimebase - could not read config of time domain " << *domain_name << std::endl;
        ara::core::Abort("tsync_db_OpenTimebase - could not read config of time domain");
    }

    if(!cfg.provider_config.time_master_config.is_valid && 
        !cfg.consumer_config.time_slave_config.is_valid) {
        reader.reset();
        std::cerr << "tsync_db_OpenTimebase - time domain " << *domain_name << " has neither a valid provider nor consumer configuration" << std::endl;
        ara::core::Abort("tsync_db_OpenTimebase - time domain has neither a valid provider nor consumer configuration");
    }

    auto writer = TimeBaseWriterFactory::Create(*domain_name, TSYNC_TIMEBASE_SHMEM_SIZE);

    ara::core::String semaphore_name;
    tsync_db_ConstructSemaphoreName(semaphore_name, *domain_name,
                                    timebase_meta_data->mappingData.timeBaseRole);

    // set required umask bitmask
    mode_t temp_umask = OsUmask(0111);

    // TODO: creating/destroying this semaphore should be handled by tsync daemon
    // TODO: reconsider using named semaphores altogether. On QNX, they rely on the
    // mqueue process running and are supposedly rather slow.
    // see: https://www.mikecramer.com/qnx/qnx_6.1_docs/mig4nto/guide/programming.html#SEMS
    timebase_meta_data->transmitGlobalTime.semHandle =
        OsSemOpen(semaphore_name.c_str(), O_CREAT, S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH, 0);

    // reset umask bitmask
    (void)umask(temp_umask);

    if (timebase_meta_data->transmitGlobalTime.semHandle == SEM_FAILED) {
        reader.reset();
        writer.reset();
        std::perror("tsync_db_OpenTimebase - sem_open failed");
        ara::core::Abort("tsync_db_OpenTimebase - sem_open failed");
    } else {
    }

    timebase_meta_data->reader = std::move(reader);
    timebase_meta_data->writer = std::move(writer);

    return timebase_meta_data;
}

void tsync_db_CloseTimebase(TSync_DB_Timebase_Meta_Data* timeBaseMetaData) {
    if (timeBaseMetaData && mappings_handler) {
        // close semaphore
        // TODO: creating/destroying this semaphore should be handled by tsync daemon
        auto res = OsSemClose(timeBaseMetaData->transmitGlobalTime.semHandle);
        if (res != 0) {
            std::perror("tsync_db_CloseTimebase - sem_close failed.");
            ara::core::Abort("tsync_db_CloseTimebase - sem_close failed.");
        }

        timeBaseMetaData->transmitGlobalTime.semHandle = nullptr;
        auto domain_name = mappings_handler->GetDomainName(timeBaseMetaData->mappingData.timeBaseId);

        if(!domain_name) {
            ara::core::Abort("tsync_db_CloseTimebase - could not determine domain name for timebase.");
        }

        ara::core::String semaphore_name;
        tsync_db_ConstructSemaphoreName(semaphore_name, *domain_name,
                                        timeBaseMetaData->mappingData.timeBaseRole);

        res = OsSemUnlink(semaphore_name.c_str());
        if (res != 0) {
            std::perror("tsync_db_CloseTimebase - OsSemUnlink failed for semaphore");
            // ara::core::Abort("tsync_db_CloseTimebase - OsSemUnlink failed for semaphore");
        } else {
        }

        timeBaseMetaData->reader.reset();
        timeBaseMetaData->writer.reset();

        // check transmitGlobalTime state
        if (timeBaseMetaData->transmitGlobalTime.threadStatus != TSYNC_DB_THREAD_STATUS_DEAD) {
            ara::core::Abort("tsync_db_CloseTimebase - transmitGlobalTime.threadStatus != TSYNC_DB_THREAD_STATUS_DEAD.");
        }
        if (timeBaseMetaData->transmitGlobalTime.threadSignal != TSYNC_DB_THREAD_SIGNAL_NONE) {
            ara::core::Abort("tsync_db_CloseTimebase - failed transmitGlobalTime.threadSignal != TSYNC_DB_THREAD_SIGNAL_NONE.");
        }
        if (timeBaseMetaData->transmitGlobalTime.callback != nullptr) {
            ara::core::Abort("tsync_db_CloseTimebase -  callback != nullptr");
        }
    }
}

TSync_DB_Result tsync_db_OpenIdMappings(void) {
    mappings_handler = std::make_unique<TsyncIdMappingsHandler>();
    auto res = mappings_handler->DoSharedMemoryRead();
    return (res  && !mappings_handler->IsEmpty()) ? TSYNC_DB_RESULT_OK : TSYNC_DB_RESULT_ERR_ACCESS_ID_MAPPINGS;
}

void tsync_db_PrepareTimeBaseMetaData() {
    uint32_t i = 0;

    for (auto it : *mappings_handler) {
        tsync_db_InitTimeBaseMetaData(tsync_db_timebase_meta_data[i]);
        tsync_db_timebase_meta_data[i].mappingData.timeBaseId = static_cast<TSync_SynchronizedTimeBaseType>(it.first);
        tsync_db_timebase_meta_data[i].mappingData.timeBaseRole =
            TSYNC_DB_TIMEBASE_ROLE_PROVIDER;  // TODO: ml->mappings[i].timeBaseRole;
        ++i;
        if(i == TSYNC_DB_MAX_TIMEBASES) {
            break;
        }
    }
}

TSync_DB_Timebase_Meta_Data* tsync_db_GetTimeBaseMetaDataElement(TSync_SynchronizedTimeBaseType timeBaseId) {
    // TODO: Search for free element. One process two consumer use case. See TODOs tsync_db_OpenTimebase.
    TSync_DB_Timebase_Meta_Data* timeBaseMetaDataElement = nullptr;

    for (uint16_t i = 0; i < TSYNC_DB_MAX_TIMEBASES; ++i) {
        if (tsync_db_timebase_meta_data[i].mappingData.timeBaseId == timeBaseId) {
            timeBaseMetaDataElement = &tsync_db_timebase_meta_data[i];
            break;
        }
    }

    return timeBaseMetaDataElement;
}
