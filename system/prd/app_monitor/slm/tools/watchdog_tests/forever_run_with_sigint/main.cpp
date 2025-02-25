#include <iostream>

#include <atomic>
#include <csignal>

// logapi lib
#include "logger/log.h" 

#include "print_watchdog.hpp"
#include "sigterm_watchdog.hpp"

#include "log/log.hpp"

using namespace std;

static std::atomic<bool> s_shutdown_signal{false};
static void signalHandler(std::int32_t signal)
{
    static_cast<void>(signal);
    s_shutdown_signal = true;
}

class WatchdogJob : public CBaseJob
{
public:
    WatchdogJob(const std::function<void()> &action)
        : action_(action)
    {}
protected:
#ifdef FDBUS_VERSION_5_4
    virtual void run(Ptr &ref) override
#else 
    virtual void run(CBaseWorker *worker, Ptr &ref) override
#endif
    {
        action_();
    }

private:
   const std::function<void()> action_;     
};

int main(int argc, char const* argv[])
{
    String name{"rb_exmd"};
    LOGREG(name.c_str(), LOG_LEVEL_INFO, 0, 10);

    std::signal(SIGINT, &signalHandler);

    Log_Info(wdg::Logger::log()) << "watchdog test start..";

#if 1
    SigTermWatchDog watchdog;
#else
    PrintWatchDog watchdog;
#endif
    CBaseWorker test_worker;
    test_worker.start();
    CBaseWorker test_worker2;
    test_worker2.start();

    watchdog.add_observer(test_worker, 3000);
    watchdog.add_observer(test_worker2, 5000);
    watchdog.start();
    // watchdog.remove_observer(test_worker);
    // watchdog.remove_observer(test_worker2);

    CBaseWorker test_worker3;
    test_worker3.start();
    watchdog.add_observer(test_worker3, 1000);

    CBaseWorker blocker;
    blocker.start();
    auto block_task = [&test_worker] () 
        { 
            auto never_return = [] ()
                {
                    while (1) { sleep(1000); }
                };
            test_worker.sendAsync(new WatchdogJob(never_return));
        };

    while (s_shutdown_signal == false) {
        sleep(1);
    }
    blocker.sendAsync(new WatchdogJob(block_task));

    /* convert main thread into worker */
    CBaseWorker background_worker;
    background_worker.start(FDB_WORKER_EXE_IN_PLACE);
    
    return 0;
}