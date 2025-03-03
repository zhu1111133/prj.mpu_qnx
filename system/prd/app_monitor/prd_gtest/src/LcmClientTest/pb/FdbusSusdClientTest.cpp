#include "TestMacros.hpp"
#include "gtest/gtest.h"
#include "com.bosch.cm.housekeeping.susdif.pb.h"
#include "lcm_client/LcmClientCb.hpp"

#define private public
#define protected public
#include "protobuf_client/fdbus/FdbusSusdClient.hpp"
#undef private
#undef protected
#include "mocks/Mock_ILcmClient.hpp"

#define STR_MODE_ENABLED 1
#define STR_MODULE_CLIENT_ID "com.bosch.cm.prd"
using namespace com::bosch::cm::housekeeping;

#ifdef FDBUS_VERSION_5_4
    using namespace ipc::fdbus;
#endif

namespace prd
{
namespace testing
{
class T_FdbusSusdClientTest : public ::testing::Test{
public:
    T_FdbusSusdClientTest():
    worker_(),psusd_client(STR_MODULE_CLIENT_ID, &worker_){
    }
    virtual void SetUp()
    {
        psusd_client.setCb(new lcm::LcmClientCb(lcm_client_));
    }
    ~T_FdbusSusdClientTest() noexcept override
    {
    }
    virtual void TearDown()
    {
    }
    CBaseWorker worker_;
    Mock_ILcmClient lcm_client_;
    lcm::FdbusSusdClient psusd_client;
};

TEST_F(T_FdbusSusdClientTest,OnOnline)
{    
    CFdbOnlineInfo info;
    info.mFirstOrLast = true;
    info.mSid = 12;
    psusd_client.onOnline(info);
}

TEST_F(T_FdbusSusdClientTest,OnOffline)
{    
    CFdbOnlineInfo info;
    info.mFirstOrLast = true;
    info.mSid = 12;
    psusd_client.onOffline(info);
}

TEST_F(T_FdbusSusdClientTest,onBroadcastStateChange)
{    
    CBaseJob::Ptr msg_ref(new CBaseMessage(pb::susdif::SUSD_STATE_CHANGED));

    // shutdown prepare
    {
        pb::susdif::SUSDStateChanged request;
        request.set_susd_state(pb::susdif::SUSD_RTOS_SHUTDOWN_PREPARE);
        CFdbProtoMsgBuilder builder(request);

        auto msg = castToMessage<CFdbMessage *>(msg_ref);
        msg->serialize(builder, &psusd_client);
        psusd_client.onBroadcast(msg_ref);
    }

    // other (SUSD_IVI_SLEEP)
    {
        pb::susdif::SUSDStateChanged request;
        request.set_susd_state(pb::susdif::SUSD_IVI_SLEEP);
        CFdbProtoMsgBuilder builder(request);

        auto msg = castToMessage<CFdbMessage *>(msg_ref);
        msg->serialize(builder, &psusd_client);
        psusd_client.onBroadcast(msg_ref);
    }
}

TEST_F(T_FdbusSusdClientTest,OnBroadcastSuspendPrepare)
{    
    CBaseJob::Ptr msg_ref(new CBaseMessage(pb::susdif::SUSD_POWER_SUSPEND_PREPARE));

    // suspend prepare
    {
        pb::susdif::SUSDSTRSuspendPrepareMsg request;
        request.set_type(pb::susdif::SUSD_STR_SUSPEND_TYPE_DEFAULT);
        request.set_reason(pb::susdif::SUSD_STR_SUSPEND_REASON_SYS);
        CFdbProtoMsgBuilder builder(request);

        auto msg = castToMessage<CFdbMessage *>(msg_ref);
        msg->serialize(builder, &psusd_client);
        psusd_client.onBroadcast(msg_ref);
    }

    // suspend prepare deserialize failed
    {
        pb::susdif::SUSDSTRSuspendPrepareMsg request;
        request.set_type(pb::susdif::SUSD_STR_SUSPEND_TYPE_DEFAULT);
        CFdbProtoMsgBuilder builder(request);

        auto msg = castToMessage<CFdbMessage *>(msg_ref);
        msg->serialize(builder, &psusd_client);
        psusd_client.onBroadcast(msg_ref);
    }
}

TEST_F(T_FdbusSusdClientTest,OnBroadcastResume)
{    
    CBaseJob::Ptr msg_ref(new CBaseMessage(pb::susdif::SUSD_POWER_RESUME));
    // resume
    {
        pb::susdif::SUSDSTRResumeMsg request;
        CFdbProtoMsgBuilder builder(request);
        request.set_reason(pb::susdif::SUSD_STR_RESUME_REASON_NORMAL);

        auto msg = castToMessage<CFdbMessage *>(msg_ref);
        msg->serialize(builder, &psusd_client);
        psusd_client.onBroadcast(msg_ref);
    }

    // resume failed
    {
        pb::susdif::SUSDSTRResumeMsg request;
        CFdbProtoMsgBuilder builder(request);

        auto msg = castToMessage<CFdbMessage *>(msg_ref);
        msg->serialize(builder, &psusd_client);
        psusd_client.onBroadcast(msg_ref);
    }
}

TEST_F(T_FdbusSusdClientTest,OnBroadcast_default)
{    
    CBaseJob::Ptr ref(new CBaseMessage(10086));
    psusd_client.onBroadcast(ref);
}

TEST_F(T_FdbusSusdClientTest,OnReply)
{    
    CBaseJob::Ptr ref(new CBaseMessage(0));
    psusd_client.onReply(ref);
}

TEST_F(T_FdbusSusdClientTest,OnStatus)
{    
    CBaseJob::Ptr ref(new CBaseMessage(0));
    int32_t error_code = 0;
    psusd_client.onStatus(ref, error_code, STR_MODULE_CLIENT_ID);
}

TEST_F(T_FdbusSusdClientTest,InvokeSUSDStrPrepareCompleted)
{    
    psusd_client.invokeSUSDStrPrepareCompleted();
}

TEST_F(T_FdbusSusdClientTest,InvokeSUSDStrResumeCompleted)
{    
    psusd_client.invokeSUSDStrResumeCompleted();
}

}
}