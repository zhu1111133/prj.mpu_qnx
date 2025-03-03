// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "TsyncProviderTestRunner.h"

#include <signal.h>

#include <chrono>
#include <iostream>
#include <thread>

#include "TsyncTestRunnerLogger.h"
#include "ara/core/instance_specifier.h"
#include "ara/core/span.h"
#include "ara/core/utility.h"

extern sig_atomic_t e2e_exit_flag;

namespace ara {
namespace tsync {
namespace e2e {

using ara::core::Byte;
using ara::core::InstanceSpecifier;
using ara::core::Span;

TsyncProviderTestRunner::TsyncProviderTestRunner(const ArgParser& args)
    : args_(args), provider_(InstanceSpecifier::Create(args_.GetTimebaseName()).Value()) {
}

void TsyncProviderTestRunner::Run() {
    std::cout << "TsyncProviderTestRunner: starting.\n";
    uint32_t counter = 0;

    while (!e2e_exit_flag) {
        TsyncTestRunnerLogger logger;
        // ud[0] will hold the most significant byte of (counter + 1)
        // ud[2] will hold the least significant byte of (counter + 1)
        Byte user_data[3];
        Span<const Byte> user_data_span(user_data, 3);
        uint32_t counter_ud = counter + 1;

        user_data[0] = static_cast<Byte>((counter_ud & 0x00ff0000) >> 16);
        user_data[1] = static_cast<Byte>((counter_ud & 0x0000ff00) >> 8);
        user_data[2] = static_cast<Byte>((counter_ud & 0x000000ff));
        auto sys_time = std::chrono::system_clock::now();
        auto sys_time_dur = std::chrono::duration_cast<ara::tsync::Timestamp::duration>(sys_time.time_since_epoch());
        ara::tsync::Timestamp ts(sys_time_dur);
        auto ret = provider_.UpdateTime(ts, user_data_span);
        if (!ret.HasValue()) {
            ara::core::Abort("UpdateTime was unsuccessful!");
        }

        logger.PrintKeyValue(logger.kTestLogCounterKey, counter++);
        logger.PrintKeyValue(logger.kTestLogSystemTimeKey, sys_time);
        logger.PrintKeyValue(logger.kTestLogTimestampKey, ts);
        logger.PrintKeyValue(logger.kTestLogUserDataKey, user_data_span);

        std::this_thread::sleep_for(args_.GetInterval());
    }

    std::cout << "TsyncProviderTestRunner: received exit signal. Terminating...\n";
}

}  // namespace e2e
}  // namespace tsync
}  // namespace ara
