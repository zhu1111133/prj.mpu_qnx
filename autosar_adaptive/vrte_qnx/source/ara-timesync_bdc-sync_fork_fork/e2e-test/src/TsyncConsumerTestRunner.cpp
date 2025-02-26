// ============================================================================================
//  C O P Y R I G H T
// --------------------------------------------------------------------------------------------
//  (c) [2022-2024] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// ============================================================================================

#include "TsyncConsumerTestRunner.h"

#include <signal.h>

#include <chrono>
#include <iostream>
#include <thread>

#include "TsyncTestRunnerLogger.h"
#include "ara/core/instance_specifier.h"

extern sig_atomic_t e2e_exit_flag;

namespace ara {
namespace tsync {
namespace e2e {

using ara::core::InstanceSpecifier;

TsyncConsumerTestRunner::TsyncConsumerTestRunner(const ArgParser& args)
    : args_(args), consumer_(InstanceSpecifier::Create(args_.GetTimebaseName()).Value()) {
}

void TsyncConsumerTestRunner::Run() {
    std::cout << "TsyncConsumerTestRunner: starting. \n";

    uint32_t counter = 0;

    while (!e2e_exit_flag) {
        TsyncTestRunnerLogger logger;
        auto st = consumer_.GetTimeWithStatus();
        auto sys_time = std::chrono::system_clock::now();

        logger.PrintKeyValue(logger.kTestLogCounterKey, counter++);
        logger.PrintKeyValue(logger.kTestLogSystemTimeKey, sys_time);
        logger.PrintKeyValue(logger.kTestLogTimebaseSyncStatusKey, st.GetSynchronizationStatus());
        logger.PrintKeyValue(logger.kTestLogTimestampKey, st.GetCreationTime());
        logger.PrintKeyValue(logger.kTestLogUserDataKey, st.GetUserData());

        std::this_thread::sleep_for(args_.GetInterval());
    }

    std::cout << "TsyncConsumerTestRunner: received exit signal. Terminating...\n";
}

}  // namespace e2e
}  // namespace tsync
}  // namespace ara
