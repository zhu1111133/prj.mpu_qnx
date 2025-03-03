// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include <signal.h>

#include <iostream>

#include "ArgParser.h"
#include "TsyncConsumerTestRunner.h"
#include "TsyncProviderTestRunner.h"

using ara::tsync::e2e::ArgParser;
using ara::tsync::e2e::TsyncConsumerTestRunner;
using ara::tsync::e2e::TsyncProviderTestRunner;

constexpr const char* const kAppName = "Tsync e2e test: ";

template <typename RUNNER>
void run(const ArgParser& args) {
    RUNNER runner(args);
    runner.Run();
}

// set by signal handler, checked by runners
sig_atomic_t e2e_exit_flag = 0;
sig_atomic_t e2e_signal_in_process = 0;

void SignalHandler(int signal) {
    if ((signal == SIGINT) || (signal == SIGTERM)) {
        if (e2e_signal_in_process) {
            raise(signal);
        }
        e2e_signal_in_process = 1;
        // This will end the run-loop in the worker instance
        e2e_exit_flag = 1;
    } else {
        // should never end up here
    }
}

void InstallSignalHandler() {
    struct sigaction act;
    sigemptyset(&act.sa_mask);
    act.sa_handler = SignalHandler;
    act.sa_flags = 0;

    if (sigaction(SIGINT, &act, nullptr)) {
        std::cerr << kAppName << "InstallSignalHandler - Cannot register SIGINT\n";
    }

    if (sigaction(SIGTERM, &act, nullptr)) {
        std::cerr << kAppName << "Cannot register SIGTERM\n";
    }
}

int main(int argc, char** argv) {
    // parse arguments and gather prerequisites
    ArgParser arg_parser(argc, argv);
    auto op_mode = arg_parser.GetOperationMode();
    auto timebase_name = arg_parser.GetTimebaseName();

    if (arg_parser.IsHelpRequested() || op_mode == ArgParser::OperationMode::Invalid || timebase_name.empty()) {
        ArgParser::PrintHelp();
    } else {
        // run
        std::cout << "\n" << kAppName << "Starting ...\n\n";
        InstallSignalHandler();

        switch (op_mode) {
            case ArgParser::OperationMode::Consumer:
                run<TsyncConsumerTestRunner>(arg_parser);
                break;
            case ArgParser::OperationMode::Provider:
                run<TsyncProviderTestRunner>(arg_parser);
                break;
            default:
                std::cerr << "Unknown operation mode!\n\n";
                ArgParser::PrintHelp();
                break;
        }
    }

    std::cerr << std::flush;
    std::cout << kAppName << "Done.\n" << std::flush;
    return 0;
}
