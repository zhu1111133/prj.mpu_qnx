// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_E2E_TSYNCTESTRUNNERLOGGER_HPP_INCLUDED
#define ARA_TSYNC_E2E_TSYNCTESTRUNNERLOGGER_HPP_INCLUDED

#include <iomanip>
#include <iostream>

#include "ara/core/span.h"
#include "ara/core/string_view.h"
#include "ara/tsync/synchronized_time_base_status.h"

namespace ara {
namespace tsync {
namespace e2e {

class TsyncTestRunnerLogger final {
   public:
    const char* const kTestLogCounterKey = "counter";
    const char* const kTestLogSystemTimeKey = "system_time";
    const char* const kTestLogUserDataKey = "user_data";
    const char* const kTestLogTimebaseSyncStatusKey = "sync_status";
    const char* const kTestLogTimestampKey = "timestamp";

    const char* const kTestLogTimebaseSyncStatusValueNeverSynchronized = "\"never synchronized\"";
    const char* const kTestLogTimebaseSyncStatusValueSynchronized = "\"synchronized\"";
    const char* const kTestLogTimebaseSyncStatusValueTimeout = "\"timeout\"";
    const char* const kTestLogTimebaseSyncStatusValueSyncToGateway = "\"Synchronized to gateway\"";

    template <typename T>
    void PrintKeyValue(ara::core::StringView key, const T& val) {
        std::cout << key << " : \"" << val << "\"" << std::endl;
    }

    void PrintKeyValue(ara::core::StringView key, SynchronizationStatus val) {
        std::cout << key << " : ";
        switch (val) {
            case SynchronizationStatus::kNotSynchronizedUntilStartup:
                std::cout << kTestLogTimebaseSyncStatusValueNeverSynchronized;
                break;
            case SynchronizationStatus::kTimeOut:
                std::cout << kTestLogTimebaseSyncStatusValueTimeout;
                break;
            case SynchronizationStatus::kSynchronized:
                std::cout << kTestLogTimebaseSyncStatusValueSynchronized;
                break;
            case SynchronizationStatus::kSynchToGateway:
                std::cout << kTestLogTimebaseSyncStatusValueSyncToGateway;
                break;
            default:
                std::cout << "unknown";
                break;
        }

        std::cout << std::endl;
    }

    void PrintKeyValue(ara::core::StringView key, std::chrono::system_clock::time_point val) {
        auto t = std::chrono::system_clock::to_time_t(val);
        char* t_str = std::ctime(&t);
        ara::core::StringView sv = t_str;
        t_str[sv.length() - 1] = 0;
        std::cout << key << " : \"" << sv << "\"" << std::endl;
    }

    void PrintKeyValue(ara::core::StringView key, ara::tsync::Timestamp val) {
        std::cout << key << " : \"" << val.time_since_epoch().count() << "\"" << std::endl;
    }

    void PrintKeyValue(ara::core::StringView key, ara::core::Span<const ara::core::Byte> val) {
        std::ios state(nullptr);
        std::cout << key << " : \"";

        state.copyfmt(std::cout);

        for (auto it = val.begin(); it != val.end(); ++it) {
            std::cout << std::hex << std::setfill('0') << std::setw(2)
                      << static_cast<uint32_t>(static_cast<unsigned char>(*it));
            if (val.end() != it + 1) {
                std::cout << ", ";
            }
        }
        std::cout << "\"" << std::endl;

        std::cout.copyfmt(state);
    }

    TsyncTestRunnerLogger() = default;
    ~TsyncTestRunnerLogger() = default;
};

}  // namespace e2e
}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_E2E_TSYNCTESTRUNNERLOGGER_HPP_INCLUDED
