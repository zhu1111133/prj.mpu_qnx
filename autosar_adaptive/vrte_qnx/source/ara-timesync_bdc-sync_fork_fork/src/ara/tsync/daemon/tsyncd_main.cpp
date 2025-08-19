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
#include <ara/core/string_view.h>
#include <iostream>
#include "AraHouseKeeping.h"
#include "ArgParserDaemon.h"
#include "ConfigLoader.h"
#include "TsyncWorker.h"

using ara::tsync::AraHouseKeeping;
using ara::tsync::ArgParserDaemon;
using ara::tsync::ConfigLoader;
using ara::tsync::TsyncWorker;
using namespace ara::core;
using Tworker = TsyncWorker<AraHouseKeeping>;

int main(int argc, char* argv[]) {
    std::cout << "Hello World! This is the tsync daemon" << std::endl;
    ArgParserDaemon argParser(argc, argv);
    if (argParser.IsHelpRequested()) {
        ArgParserDaemon::PrintHelp();
        return 0;
    }

    ConfigLoader confLoader;

    if (argParser.IsDebugEnabled()) {
        confLoader.DumpConfig();
    }

    Tworker worker;

    worker.Init();
    worker.Run();
    worker.ShutDown();

    return 0;
}
