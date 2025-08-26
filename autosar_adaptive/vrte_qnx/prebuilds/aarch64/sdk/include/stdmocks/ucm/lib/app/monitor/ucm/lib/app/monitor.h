//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/app/monitor.h
/// @brief
/// @copyright    Robert Bosch GmbH 2018
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__LIB_APP__MONITOR_H_
#define UCM_AAP_LIBRARY__LIB_APP__MONITOR_H_

#include "ucm/mock/sequence.h"

#include <queue>
#include <mutex>
#include <memory>
#include <atomic>
#include <exception>
#include <condition_variable>

#include "ucm/lib/utl/pidfile.h"
#include "ucm/lib/app/core_module.h"
#include "ucm/lib/app/supp_module.h"
#include "ucm/lib/app/monitor_event.h"
#include "ucm/lib/rte/sys/thread_signals.h"

namespace bosch {
namespace vrte {
namespace ucm {
namespace lib {
namespace app {

class Monitor final : virtual protected ucm::mock::Sequence
{
public:
    Monitor(const char*, int, char**) {}

    Monitor(Monitor&&)                 = delete;
    Monitor& operator=(Monitor&&)      = delete;

    Monitor(const Monitor&)            = delete;
    Monitor& operator=(const Monitor&) = delete;

    ~Monitor()                         = default;

    void run() { return pop<void>(); }

private:
    void gc_callback(void) { return pop<void>(); }
    void queue_wait() { return pop<void>(); }
    void queue_post(MonitorEvent::Type) { return pop<void>(); }
    void queue_process(const std::unique_ptr<MonitorEvent>&)
    {
        return pop<void>();
    }

    void posix_signal(siginfo_t*) { return pop<void>(); }

    void block_signals() { return pop<void>(); }
    void setup_logging() { return pop<void>(); }
    void setup_signals() { return pop<void>(); }
    void setup_pidfile() { return pop<void>(); }

    void modules_setup() { return pop<void>(); }
    void modules_parse() { return pop<void>(); }
    void modules_config() { return pop<void>(); }
    void modules_startoff() { return pop<void>(); }
    void modules_shutdown() { return pop<void>(); }

    void error_and_exit(const char*) { return pop<void>(); }
    void error_and_exit(const std::exception&, const char*)
    {
        return pop<void>();
    }
};

}  // namespace app
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__LIB_APP__MONITOR_H_
