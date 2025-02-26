#include "pipc/daemon/Daemon.hpp"

#include <signal.h>

using namespace pipc;

static daemon::Daemon myDaemon;
static utils::Semaphore stopSignal{0, false};

/* RULECHECKER_comment(0, 100, check_definition_duplicate, "False Positive", true_no_defect) */

/**
 * @brief Handler for termination signals.
 *
 * Posts a signal to wake up the main thread and stop the daemon.
 */
void sigint_handler(int)
{
    stopSignal.post();
}

/**
 * @brief Main function of the daemon.
 */
int main()
{
    signal(SIGINT, sigint_handler);
    signal(SIGTERM, sigint_handler);

    myDaemon.start();
    stopSignal.wait();
    myDaemon.stop();

    return 0;
}
