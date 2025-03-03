#include "CommandSet.hpp"
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wtype-limits"
#include "fdbus.h"
#pragma GCC diagnostic pop


using namespace ipc::fdbus;
static CBaseWorker main_worker;

class LcmTesterDaemonClient : public CBaseClient
{
public:
    LcmTesterDaemonClient(const char *name, CBaseWorker *worker = 0)
    : CBaseClient(name, worker)
    {
    }

protected:
    /* called when connected to the server */
    void onOnline(const CFdbOnlineInfo &info)
    {
        LOG_INFO << "client session up 1: " << info.mConnId << ", secure: " << info.mCtrlFlag;
        
    }

    /* called when disconnected from server */
    void onOffline(const CFdbOnlineInfo &info)
    {
        LOG_INFO << "client session shutdown: " << info.mConnId << ", secure: " << info.mCtrlFlag;
    }

    /* called when events broadcasted from server is received */
    void onBroadcast(CBaseJob::Ptr &msg_ref)
    {
    }

    /* called when client call asynchronous version of invoke() and reply() is called at server */
    void onReply(CBaseJob::Ptr &msg_ref)
    {
    }

    /* check if something happen... */
    void onStatus(CBaseJob::Ptr &msg_ref
                        , int32_t error_code
                        , const char *description)
    {
    }
};

int32_t main(int32_t argc, char *argv[])
{
    /* start fdbus context thread */
    FDB_CONTEXT->start();
    CBaseWorker *worker_ptr = &main_worker;
    /* start worker thread */
    worker_ptr->start();

    std::string server_name{"lcm_tester"};
    std::string url(FDB_URL_SVC);
    url += server_name;
    server_name += "_client";
    auto client = std::make_unique<LcmTesterDaemonClient>(server_name.c_str(), worker_ptr);
    client->enableReconnect(true);
    // client->enableUDP(true);
    client->enableTimeStamp(true);
    client->connect(url.c_str());

    sleep(2);
    client->invoke(1314);

    /* convert main thread into worker */
    CBaseWorker background_worker;
    background_worker.start(FDB_WORKER_EXE_IN_PLACE);

    return 0;
}
