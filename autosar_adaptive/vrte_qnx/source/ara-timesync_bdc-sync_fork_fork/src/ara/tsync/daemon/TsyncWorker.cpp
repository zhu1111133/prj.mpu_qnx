// =============================================================================================
//  C O P Y R I G H T
// ---------------------------------------------------------------------------------------------
//  Copyright (c) 2021-2024 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
// =============================================================================================
#include <ara/core/abort.h>
#include <ara/exec/execution_client.h>
#include <signal.h>

#include <chrono>
#include <iostream>
#include <thread>

#include "AraHouseKeeping.h"
#include "ConfigLoader.h"
#include "HouseKeeping.h"
#include "bosch/vrte/tsync/tsync-ptp-lib/tsync_ptp_lib.h"
#include "bosch/vrte/tsync/tsync-ptp-lib/tsync_ptp_lib_types.h"
#include "tsync-utility-lib/SysCalls.h"
#include "internal/SharedMemLayout.h"

using namespace std::chrono;
using namespace ara::core;

namespace ara {
namespace tsync {

template <typename TAraHelper>
TsyncWorker<TAraHelper>::TsyncWorker() noexcept {
}

template <typename TAraHelper>
void TsyncWorker<TAraHelper>::Init(void) noexcept {
    std::cout << "tsyncd: TsyncWorker::Init - enter\n";
    if (!is_initialized_) {
        is_initialized_ = true;

        ::std::cout << "tsyncd: TsyncWorker::Init - Calling InitCore ...\n";
        ara_helper_.InitCore();
        ::std::cout << "tsyncd: TsyncWorker::Init - InitCore ...\n";

        ::std::cout << "tsyncd: TsyncWorker::Init - Calling InitDaemon ...\n";
        InitDaemon();
        ::std::cout << "tsyncd: TsyncWorker::Init - InitDaemon done\n";

        ::std::cout << "tsyncd: TsyncWorker::Init - Calling InitSignals ...\n";
        HouseKeeping hk;
        hk.InitSignals();
        ::std::cout << "tsyncd: TsyncWorker::Init - InitSignals done\n";

        ::std::cout << "tsyncd: TsyncWorker::Init - Calling InitIdMappings ...\n";
        InitIdMappings();
        ::std::cout << "tsyncd: TsyncWorker::Init - InitIdMappings done \n";

        ::std::cout << "tsyncd: TsyncWorker::Init - Calling InitTimeBaseAccessors ...\n";
        InitTimeBaseAccessors();
        ::std::cout << "tsyncd: TsyncWorker::Init - InitTimeBaseAccessors done\n";

        ::std::cout << "tsyncd: TsyncWorker::Init - Notifying Exm of running state...\n";
        ara_helper_.NotifyExecutionManager(ara::exec::ExecutionState::kRunning);
        ::std::cout << "tsyncd: TsyncWorker::Init - Notifying Exm of running state is done.\n";

        TSync_Open();

    } else {
        // TODO: log stuff
        std::cerr << "tsyncd: tsyncd: TsyncWorker::Init - TsyncWorker already initialized\n";
    }
    ::std::cout << "tsyncd: TsyncWorker::Init - done.\n";
}

template <typename TAraHelper>
void TsyncWorker<TAraHelper>::Run(void) noexcept {
    std::cout << "tsyncd: TsyncWorker::Run - enter\n";
    if (!is_initialized_) {
        // TODO: log stuff
        ara::core::Abort("tsyncd: TsyncWorker::Run - TsyncWorker::Init must be called before TsyncWorker::Run");
    }
    std::cout << "tsyncd: TsyncWorker::Run - entering loop\n";
    while (!exitFlag) {
        CheckTimeouts();
        std::this_thread::sleep_for(seconds(1));
    }
    std::cout << "tsyncd: TsyncWorker::Run - received exit signal\n";
}

template <typename TAraHelper>
void TsyncWorker<TAraHelper>::CheckTimeouts(void) {
    auto& cfg = TimeBaseConfiguration::GetInstance();
    std::size_t i = 0;

    for (auto& it : cfg) {
        // check if we have a valid consumer config
        // timeouts are only relevant for consumers
        if (it.second.timebase_config.consumer_config.time_slave_config.is_valid) {
            // check if we were ever synchronized and if the timeout state has already been set.
            // We may only switch to timeout state if we were synchronized at some point.
            // Resetting the timeout state will be done by ptpd, so if the flag is already set,
            // we do nothing
            TSync_TimeBaseStatusType timeBaseStatus = GetTimestampStatus(time_base_readers_[i]);
            if(((timeBaseStatus & (1 << TIMEBASE_STATUS_BIT_GLOBAL_SYNC)) != 0) &&
                ((timeBaseStatus & (1 << TIMEBASE_STATUS_BIT_TIMEOUT)) == 0)) {
                auto ts_update_time = GetTimestampLastUpdateTime(time_base_readers_[i]);
                auto ts_current_time = GetTimestampCurrentVlt(it.second.timebase_config.domain_id);
                if (ts_current_time >= ts_update_time) {
                    auto vlt_diff = ts_current_time - ts_update_time;
                    if (it.second.timebase_config.sync_loss_timeout < vlt_diff) {
                        std::lock_guard<ITimeBaseWriter> lock(*time_base_writers_[i]);
                        if(!time_base_writers_[i]->Write(timeBaseStatus | (1 << TIMEBASE_STATUS_BIT_TIMEOUT))) {
                            std::cerr << "TsyncWorker::CheckTimeouts() : Writing updated timeout status failed." << std::endl;
                        } else {
                            std::cerr << "TsyncWorker::CheckTimeouts(" << time_base_readers_[i]->GetAccessor().GetName()
                                      << "): timeBaseStatus has been set to time_out." << std::endl;
                        }
                     } else {
                     }
                } else {
                }
            } else {
            }
        } else {
        }
        ++i;
    }
}

template <typename TAraHelper>
std::chrono::nanoseconds TsyncWorker<TAraHelper>::GetTimestampLastUpdateTime(
    TimeBaseReaderFactory::PointerType& tb_reader) {
    std::chrono::nanoseconds res{0};
    std::lock_guard<ITimeBaseReader> lock{*tb_reader};
    if (AlignedSkip<ITimeBaseReader, TSync_TimeStampType>(*tb_reader)) {
        TSync_VirtualLocalTimeType vlt;
        if (tb_reader->Read(vlt)) {
            res = std::chrono::nanoseconds{
                ((static_cast<std::chrono::nanoseconds::rep>(vlt.nanosecondsHi) << 32) | vlt.nanosecondsLo)};
        } else {
        }
    } else {
        ara::core::Abort("TsyncWorker::GetTimestampLastUpdateTime() : Skip failed.");
    }

    return res;
}

template <typename TAraHelper>
std::chrono::nanoseconds TsyncWorker<TAraHelper>::GetTimestampCurrentVlt(
    std::uint16_t tb_id) {
    std::chrono::nanoseconds res{0};

    TSync_TimeBaseHandleType handle = TSync_OpenTimebase(tb_id);
    if (handle != TSYNC_INVALID_HANDLE) {
        TSync_VirtualLocalTimeType current_vlt;
        if (TSync_GetCurrentVirtualLocalTime(handle, &current_vlt) == E_OK) {
            res =
                std::chrono::nanoseconds{(static_cast<std::chrono::nanoseconds::rep>(current_vlt.nanosecondsHi) << 32) |
                                         current_vlt.nanosecondsLo};
        } else {
        }
        TSync_CloseTimebase(handle);
    } else {
    }

    return res;
}

template <typename TAraHelper>
TSync_TimeBaseStatusType TsyncWorker<TAraHelper>::GetTimestampStatus(
    TimeBaseReaderFactory::PointerType& tb_reader) {
    TSync_TimeBaseStatusType status{0};
    std::lock_guard<ITimeBaseReader> lock{*tb_reader};
    tb_reader->Read(status);
    return status;
}

template <typename TAraHelper>
void TsyncWorker<TAraHelper>::ShutDown(void) noexcept {
    if (is_initialized_) {
        TSync_Close();
        CloseTimeBaseAccessors();
        ara_helper_.DeinitCore();
        is_initialized_ = false;
    }
}

template <typename TAraHelper>
void TsyncWorker<TAraHelper>::InitDaemon(void) {
    const mode_t mask = 007;
    (void)OsUmask(mask);
}

template <typename TAraHelper>
void TsyncWorker<TAraHelper>::InitTimeBaseAccessors(void) {
    auto& cfg = TimeBaseConfiguration::GetInstance();
    std::size_t i = 0;

    for (auto& it : cfg) {
        time_base_writers_[i] = TimeBaseWriterFactory::Create(it.first, kSharedMemPageSize, true);
        time_base_readers_[i] = TimeBaseReaderFactory::Create(it.first, kSharedMemPageSize);
        time_base_writers_[i]->GetAccessor().Open();
        time_base_readers_[i]->GetAccessor().Open();
        {
            std::lock_guard<ITimeBaseWriter> lock(*time_base_writers_[i]);
            time_base_writers_[i]->WriteDefaults();
            time_base_writers_[i++]->Write(it.second.timebase_config);
        }
    }
}

template <typename TAraHelper>
void TsyncWorker<TAraHelper>::InitIdMappings(void) {
    id_mappings_handler_ = std::make_unique<TsyncIdMappingsHandler>();
    auto& cfg = TimeBaseConfiguration::GetInstance();

    for (auto& it : cfg) {
        auto res = id_mappings_handler_->AddDomainMapping(it.second.timebase_config.domain_id, it.second.timebase_name.c_str());
        if(res) {
            if(it.second.timebase_config.consumer_config.time_slave_config.is_valid) {
                // TODO: We currently only allow one consumer per time domain
                res = id_mappings_handler_->AddConsumerToDomain(it.second.timebase_config.domain_id, it.second.timebase_config.consumer_config.name);
                if(!res) {
                    ara::core::Abort("TsyncWorker::InitIdMappings(): Error adding consumer to time domain mapping.");
                }
            }
            if(it.second.timebase_config.provider_config.time_master_config.is_valid) {
                res = id_mappings_handler_->AddProviderToDomain(it.second.timebase_config.domain_id, it.second.timebase_config.provider_config.name);
                if(!res) {
                    ara::core::Abort("TsyncWorker::InitIdMappings(): Error adding provider to time domain mapping.");
                }
            }
        } else {
            ara::core::Abort("TsyncWorker::InitIdMappings(): Error adding domain mapping.");
        }
    }

    if (!id_mappings_handler_->CommitMappingsToSharedMemory()) {
        ara::core::Abort("CommitMappingsToSharedMemory failed");
    }
}

template <typename TAraHelper>
void TsyncWorker<TAraHelper>::CloseTimeBaseAccessors(void) {
    id_mappings_handler_.reset();

    for (auto& p : time_base_writers_) {
        if (!p) {
            break;
        }

        p.reset();
    }

    for (auto& p : time_base_readers_) {
        if (!p) {
            break;
        }

        p.reset();
    }

}

}  // namespace tsync
}  // namespace ara
