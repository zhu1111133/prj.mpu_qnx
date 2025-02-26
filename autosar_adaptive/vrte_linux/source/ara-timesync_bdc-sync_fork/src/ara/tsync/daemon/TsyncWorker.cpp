// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2023 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include <ara/core/abort.h>
#include <ara/exec/execution_client.h>
#include <json/json_parser_interface.h>
#include <signal.h>

#include <chrono>
#include <iostream>
#include <thread>

#include "AraHouseKeeping.h"
#include "ConfigLoader.h"
#include "HouseKeeping.h"
#include "JsonStore.h"
#include "internal/TsyncIdMappingsHandler.h"

using namespace std::chrono;
using namespace ara::core;
using namespace bosch::vrte::json;

namespace ara {
namespace tsync {

template <typename TAraHelper, typename TTimeBaseWriterImpl>
TsyncWorker<TAraHelper, TTimeBaseWriterImpl>::TsyncWorker() noexcept {
}

template <typename TAraHelper, typename TTimeBaseWriterImpl>
void TsyncWorker<TAraHelper, TTimeBaseWriterImpl>::Init(void) noexcept {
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

        ::std::cout << "tsyncd: TsyncWorker::Init - Calling InitTimeBaseWriters ...\n";
        InitTimeBaseWriters();
        ::std::cout << "tsyncd: TsyncWorker::Init - InitTimeBaseWriters done\n";

        ::std::cout << "tsyncd: TsyncWorker::Init - Notifying Exm of running state...\n";
        ara_helper_.NotifyExecutionManager(ara::exec::ExecutionState::kRunning);
        ::std::cout << "tsyncd: TsyncWorker::Init - Notifying Exm of running state is done.\n";

    } else {
        // TODO: log stuff
        std::cerr << "tsyncd: tsyncd: TsyncWorker::Init - TsyncWorker already initialized\n";
    }
    ::std::cout << "tsyncd: TsyncWorker::Init - done.\n";
}

template <typename TAraHelper, typename TTimeBaseWriterImpl>
void TsyncWorker<TAraHelper, TTimeBaseWriterImpl>::Run(void) noexcept {
    std::cout << "tsyncd: TsyncWorker::Run - enter\n";
    if (!is_initialized_) {
        // TODO: log stuff
        std::cerr << "tsyncd: TsyncWorker::Run - TsyncWorker::Init must be called before TsyncWorker::Run\n";
        std::exit(EXIT_FAILURE);
    }
    std::cout << "tsyncd: TsyncWorker::Run - entering loop\n";
    while (!exitFlag) {
        std::this_thread::sleep_for(seconds(1));
    }
    std::cout << "tsyncd: TsyncWorker::Run - received exit signal\n";
}

template <typename TAraHelper, typename TTimeBaseWriterImpl>
void TsyncWorker<TAraHelper, TTimeBaseWriterImpl>::ShutDown(void) noexcept {
    if (is_initialized_) {
        CloseTimeBaseWriters();
        ::std::cout << "tsyncd: TsyncWorker::ShutDown.\n";
        ara_helper_.DeinitCore();
        is_initialized_ = false;
    }
}

template <typename TAraHelper, typename TTimeBaseWriterImpl>
void TsyncWorker<TAraHelper, TTimeBaseWriterImpl>::InitDaemon(void) {
}

template <typename TAraHelper, typename TTimeBaseWriterImpl>
void TsyncWorker<TAraHelper, TTimeBaseWriterImpl>::InitTimeBaseWriters(void) {
    auto& cfg = TimeBaseConfiguration::GetInstance();
    std::size_t i = 0;

    const ara::core::String prefix = "/";

    for (auto& it : cfg) {
        time_base_writers_[i] = std::make_unique<TTimeBaseWriterImpl>(prefix + it.first, true);
        time_base_writers_[i]->Open();
        {
            std::lock_guard<ITimeBaseWriter> lockW(*time_base_writers_[i]);
            time_base_writers_[i++]->WriteDefaults();
            // TODO (WI-42451): use writer to write config values
            // for provider and consumer to shared memory
        }
    }
}

template <typename TAraHelper, typename TTimeBaseWriterImpl>
void TsyncWorker<TAraHelper, TTimeBaseWriterImpl>::InitIdMappings(void) {
    TsyncIdMappingsHandler idMapping;
    ConfigLoader confLoader;

    auto& cfg = TimeBaseConfiguration::GetInstance();

    for (auto& it : cfg) {
        std::cout << "add mapping for : " << it.first.c_str() << "\n";
        idMapping.AddMapping(it.second.id, it.second.name.data());
    }

    if (!idMapping.CommitMappingsToSharedMemory()) {
        ara::core::Abort("CommitMappingsToSharedMemory failed");
    }
}

template <typename TAraHelper, typename TTimeBaseWriterImpl>
void TsyncWorker<TAraHelper, TTimeBaseWriterImpl>::CloseTimeBaseWriters(void) {
    for (auto& p : time_base_writers_) {
        if (!p) {
            break;
        }

        p->Close();
    }
}

}  // namespace tsync
}  // namespace ara
