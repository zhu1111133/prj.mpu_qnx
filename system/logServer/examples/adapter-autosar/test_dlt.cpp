#include "dlt/dlt.h"
#include "dlt/dlt_common.h"
#include "dlt/dlt_protocol.h"
//#include <dlt_types.h>
#include <iostream>
#include <thread>
#include <string>
using namespace std;

bool init(std::string appID, std::string contextID, DltContext& dltcontext)
{
    DltReturnValue result;

    result = dlt_register_app(appID.c_str(), "DLT AppID for LogServerDLT");

    if(DLT_RETURN_OK != result){
        return false;
    }

    result = dlt_register_context(&dltcontext, contextID.c_str(), "DLT Dltcontext for LogServerDLT" );

    if(DLT_RETURN_OK != result){
        return false;
    }

    return true;
}

bool deinit(DltMessage& msg)
{
    try
    {
        dlt_message_free(&msg, 0);

        dlt_unregister_app();
        dlt_free();
    }
    catch(const std::exception& e)
    {
        cout << "exception: " << e.what() << endl;
    }
    return true;
}

int main(int argc, char** argv)
{
	(void)argc;
	(void)argv;
    cout << "start" << endl;
    dlt_init();
    DltContext ctx;
    //DltMessage msg;
    init("ASW", "pro", ctx);
    DltReturnValue result;
    uint32_t count = 0;
    std::string payload("hello world!");
    while(true)
    {
        payload = "hello world this is test message period is 5, " + std::to_string(count++);
        result = dlt_log_string(&ctx, DLT_LOG_INFO, payload.c_str());
        dlt_log_string(&ctx, DLT_LOG_WARN, payload.c_str());
        dlt_log_string(&ctx, DLT_LOG_ERROR, payload.c_str());
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    if(DLT_RETURN_OK != result){
        cout << "error log msg" << endl;
        return false;
    }
  //  deinit(msg);
    cout << "end" << endl;
    return 0;
}