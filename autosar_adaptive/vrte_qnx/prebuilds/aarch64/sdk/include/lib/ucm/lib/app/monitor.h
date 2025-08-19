//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2025 by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law.
// Its content is company confidential.
//=============================================================================

/// @file         ucm/lib/app/monitor.h
/// @brief
/// @copyright    Robert Bosch GmbH and ETAS GmbH 2025
/// @author       Vesselin Mladenov
/// @version
/// @remarks

#ifndef UCM_AAP_LIBRARY__LIB_APP__MONITOR_H_
#define UCM_AAP_LIBRARY__LIB_APP__MONITOR_H_

#include <queue>
#include <mutex>
#include <memory>
#include <atomic>
#include <exception>
#include <condition_variable>

#if defined(UCMS_GTEST_SOURCES)
#include "gtest/gtest_prod.h"
#endif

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

class Monitor final
{
#if defined(UCMS_GTEST_SOURCES)
    FRIEND_TEST(Test_Monitor, Simple);
    FRIEND_TEST(Test_ucm_app_Monitor, CTor);
    FRIEND_TEST(Test_ucm_app_Monitor, other_private_func);
    FRIEND_TEST(Test_ucm_app_Monitor, run_signal_1);
    FRIEND_TEST(Test_ucm_app_Monitor, run_signal_2);
    FRIEND_TEST(Test_ucm_app_Monitor, module_config);
    FRIEND_TEST(Test_ucm_app_Monitor, module_setup);
    FRIEND_TEST(Test_ucm_app_Monitor, module_startoff);
    FRIEND_TEST(Test_ucm_app_Monitor, modules_parse);
    FRIEND_TEST(Test_ucm_app_Monitor, setup_pidfile);
    FRIEND_TEST(Test_ucm_app_Monitor, queue_wait_1);
    FRIEND_TEST(Test_ucm_app_Monitor, queue_wait_2);
    FRIEND_TEST(Test_ucm_app_Monitor, queue_wait_3);
    FRIEND_TEST(Test_ucm_app_Monitor, queue_wait_4);
    FRIEND_TEST(Test_ucm_app_Monitor, queue_wait_5);
#endif

public:
    Monitor(const char* buildid) noexcept;

    Monitor(Monitor&&)            = delete;
    Monitor& operator=(Monitor&&) = delete;

    Monitor(const Monitor&)            = delete;
    Monitor& operator=(const Monitor&) = delete;

    ~Monitor();

    void run();

private:
    fun::string buildid_;
    std::unique_ptr<CoreModule> core_module_{};
    std::unique_ptr<lib::utl::PidFile> pidfile_{};
    std::shared_ptr<lib::rte::sys::ThreadSignals> thread_signals_{};

    mutable std::mutex queue_mutex_{};
    std::condition_variable queue_cond_{};
    bool queue_quit_{false};
    bool queue_notified_{false};
    std::queue<std::unique_ptr<MonitorEvent>> queue_{};

    void run_1();
    void run_2();

    void gc_callback(void);
    void queue_wait();
    void queue_post(MonitorEvent::Type type) noexcept;
    void queue_process(const MonitorEvent& evt);

    void posix_signal(siginfo_t* siginfo);

    void block_signals();
    void setup_logging();
    void setup_signals();
    void setup_pidfile();

    void modules_setup();
    void modules_parse();
    void modules_config();
    void modules_startoff();
    void modules_shutdown();

    void error_and_exit(const char* text);
    void error_and_exit(const std::exception& e, const char* text);
};

}  // namespace app
}  // namespace lib
}  // namespace ucm
}  // namespace vrte
}  // namespace bosch

#endif  // UCM_AAP_LIBRARY__LIB_APP__MONITOR_H_
