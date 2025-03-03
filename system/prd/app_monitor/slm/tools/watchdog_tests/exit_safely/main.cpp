#include <iostream>

// logapi lib
#include "logger/log.h" 

#include "print_watchdog.hpp"
#include "sigterm_watchdog.hpp"

#include "log/log.hpp"

using namespace std;


class WatchdogJob : public CBaseJob
{
public:
    WatchdogJob(const std::function<void()> action)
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

    cout << "watchdog test exit start.." << endl;

    std::unique_ptr<SigTermWatchDog> watchdog{new SigTermWatchDog()};

    CBaseWorker test_worker;
    test_worker.start();
    CBaseWorker test_worker2;
    test_worker2.start();

    watchdog->add_observer(test_worker, 3000);
    watchdog->add_observer(test_worker2, 5000);
    watchdog->start();

    CBaseWorker test_worker3;
    test_worker3.start();
    watchdog->add_observer(test_worker3, 1000);

    cout << "sleep 6s.." << endl;
    sleep(6);

    // 1. stop watchdog
    watchdog->stop();
    cout << "stop done" << endl;
    // 2. exit all the test_workers
    test_worker.exit(1);
    test_worker2.exit(1);
    test_worker3.exit(1);
    test_worker.join();
    test_worker2.join();
    test_worker3.join();
    cout << "test workers exit done" << endl;
    // 3. release watchdog
    watchdog.reset();
    cout << "watchdog reset done" << endl;

    return 0;
}