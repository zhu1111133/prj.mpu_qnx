// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include <ara/core/string_view.h>

#include <iostream>

#include "AraHouseKeeping.h"
#include "ArgParserDaemon.h"
#include "ConfigLoader.h"
#include "TsyncWorker.h"
#include "internal/SharedMemTimeBaseWriter.h"

using namespace ara::tsync;
using namespace ara::core;

using Tworker = TsyncWorker<AraHouseKeeping, SharedMemTimeBaseWriter>;

static const char* outPrefix = "\033[3;40;33mtsync demo: - ";
// static const char* errPreFix = "\033[3;40;31mtsync demo: - ";
static const char* outPostfix = "\033[0m\n";
// static const char* errPostfix = outPostfix;

std::ostream& operator<<(std::ostream& os, TimeBaseConfigData::TimeBaseType timebase_type) {
    switch (timebase_type) {
        case TimeBaseConfigData::TimeBaseType::Synchronized:
            os << "synchronized";
            break;
        case TimeBaseConfigData::TimeBaseType::Offset:
            os << "offset";
            break;
        default:
            os << "unknown";
            break;
    }

    return os;
}

static void DumpParsedConfig() {
    ::std::cout << outPrefix;
    std::cout << ">>>>>>>>>>>>>>>>>>>>> <tsyncd: Parsed configuration> <<<<<<<<<<<<<<<<<<<<\n\n";
    for (auto& cfg : TimeBaseConfiguration::GetInstance()) {
        std::cout << "Timebase name: " << cfg.second.name << "\t\t"
                  << " id: " << cfg.second.id << "\t\t"
                  << " type: " << cfg.second.type << "\t\t"
                  << " ref: " << cfg.second.referenced_timebase_name << "\n";
    }
    std::cout << "\n>>>>>>>>>>>>>>>>>>>>> </tsyncd: Parsed configuration> <<<<<<<<<<<<<<<<<<<n";
    ::std::cout << outPostfix;
}

int main(int argc, char* argv[]) {
    std::cout << outPrefix << "Hello World! This is the tsync daemon" << outPostfix;
    ArgParserDaemon argParser(argc, argv);
    if (argParser.IsHelpRequested()) {
        ArgParserDaemon::PrintHelp();
        return 0;
    }

    StringView confPath = argParser.GetConfigPath();
    if (confPath.empty()) {
        ArgParserDaemon::PrintHelp();
        return 0;
    }

    ConfigLoader confLoader;
    confLoader.Open(confPath);
    if (argParser.IsDebugEnabled()) {
        confLoader.DumpConfig();
    }

    confLoader.Parse();
    if (argParser.IsDebugEnabled()) {
        DumpParsedConfig();
    }

    Tworker worker;

    worker.Init();
    worker.Run();
    worker.ShutDown();

    return 0;
}
