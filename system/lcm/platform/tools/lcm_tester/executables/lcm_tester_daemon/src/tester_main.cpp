#include "CommandSet.hpp"
#include "LcmTesterDaemon.hpp"

static CBaseWorker main_worker;

int32_t main(int32_t argc, char *argv[])
{
    std::ignore = argc;
    std::ignore = argv;
    /* start fdbus context thread */
    FDB_CONTEXT->start();
    CBaseWorker *worker_ptr = &main_worker;
    /* start worker thread */
    worker_ptr->start();

    std::string server_name{"lcm_tester"};
    std::string url(FDB_URL_SVC);
    url += server_name;
    server_name += "_server";
    auto server = std::make_unique<stm::tester::LcmTesterDaemon>(server_name.c_str(), worker_ptr);
    server->bind(url.c_str());

    /* convert main thread into worker */
    CBaseWorker background_worker;
    background_worker.start(FDB_WORKER_EXE_IN_PLACE);

    return 0;
}
