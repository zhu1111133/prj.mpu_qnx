#include "protobuf_client/fdbus/FdbusSusdClient.hpp"

#include "log/Log.hpp"

#include "lcm_client/LcmClientCb.hpp"

namespace prd
{
namespace lcm
{

FdbusSusdClient::FdbusSusdClient(const char *name, CBaseWorker *worker)
    : CBaseClient(name, worker)
{

}

void FdbusSusdClient::setCb(LcmClientCb *cb)
{ 
    cb_.reset(cb); 
}

/* called when connected to the server */
void FdbusSusdClient::onOnline(const CFdbOnlineInfo &info)
{
    PRD_Log(Severity::INFO, "Client:%s, onOnline:%d", name().c_str(), info.mSid);
    if (info.mFirstOrLast)
    {
        /* add all events to subscribe list */
        CFdbMsgSubscribeList subscribe_list;
#ifdef STR_MODE_ENABLED
        addNotifyItem(subscribe_list, pb::susdif::SUSD_POWER_SUSPEND_PREPARE, STR_MODULE_CLIENT_ID);
        addNotifyItem(subscribe_list, pb::susdif::SUSD_POWER_RESUME, STR_MODULE_CLIENT_ID);
#endif
        addNotifyItem(subscribe_list, pb::susdif::SUSD_STATE_CHANGED);
        subscribe(subscribe_list);
        onInvokeSUSDShutdownPrepareCompleted(pb::susdif::SUSD_SHUTDOWN_PREPARE_COMPLETED, pb::susdif::SUSD_SET);         

#ifdef STR_MODE_ENABLED
        invokeSusdStrRegister();
#endif
    }
}

/* called when disconnected from server */
void FdbusSusdClient::onOffline(const CFdbOnlineInfo &info)
{
    PRD_Log(Severity::INFO, "Client:%s, onOffline:%d", name().c_str(), info.mSid);
    if (info.mFirstOrLast)
    {
    }
#ifdef STR_MODE_ENABLED
    invokeSusdStrUnregister();
#endif
}

void FdbusSusdClient::send(FdbMsgCode_t code, const CFdbProtoMessage &request)
{
    CFdbProtoMsgBuilder builder(request);
    CFdbBaseObject::send(code, builder);
}

void FdbusSusdClient::send_shutdown_request(const CFdbProtoMessage &request)
{
    send(pb::susdif::SUSDMsgId::SUSD_SET_POWER_CYCLE, request);
    if (cb_) {
        cb_->onshutdown_prepare();    
        cb_->onshutdown();    
    }
}

/* called when events broadcasted from server is received */
void FdbusSusdClient::onBroadcast(CBaseJob::Ptr &msg_ref)
{
    auto msg = castToMessage<CBaseMessage *>(msg_ref);
    // PRD_Log(Severity::INFO, "Broadcast is received: 0x%x; filter: %s\n", msg->code(), msg->getFilter());

    switch (msg->code())
    {
        case pb::susdif::SUSD_STATE_CHANGED:
        {
            pb::susdif::SUSDStateChanged pwr_stat;
            CFdbProtoMsgParser parser(pwr_stat);
            if (msg->deserialize(parser))
            {
                switch (pwr_stat.susd_state())
                {
                    case pb::susdif::SUSD_RTOS_SHUTDOWN_PREPARE:
                    {
                        PRD_Log(Severity::INFO, "SUSD_RTOS_SHUTDOWN_PREPARE will be handled!");

                        if (cb_) {
                            cb_->onshutdown_prepare();
                            cb_->onshutdown();
                        }

                        onInvokeSUSDShutdownPrepareCompleted(pb::susdif::SUSD_SHUTDOWN_PREPARE_COMPLETED, pb::susdif::SUSD_DONE);            
                        break;
                    }
                    default:
                        // PRD_Log(Severity::WARN, "Susd State[%d] will not be handled!\n", pwr_stat.susd_state());
                        break;
                }
            }
            else
            {
                PRD_Log(Severity::ERROR, "Unable to decode SUSDStateChanged!\n");
            }
            break;
        }
#ifdef STR_MODE_ENABLED
        case pb::susdif::SUSD_POWER_SUSPEND_PREPARE:
        {
            pb::susdif::SUSDSTRSuspendPrepareMsg rxMsg;
            CFdbProtoMsgParser parser(rxMsg);
            if (!msg->deserialize(parser))
            {
                msg->status(msg_ref, GENERIC_FDB_ST_MSG_DECODE_FAIL, "Fail to decode request!");
                PRD_Log(Severity::ERROR, "Fail to decode SUSD_POWER_SUSPEND_PREPARE request!");
                return;
            }

            if (cb_) {                
                cb_->onsuspending();
            }

            invokeSUSDStrPrepareCompleted();

            break;
        }
        case pb::susdif::SUSD_POWER_RESUME:
        {
            pb::susdif::SUSDSTRResumeMsg rxMsg;
            CFdbProtoMsgParser parser(rxMsg);
            if (!msg->deserialize(parser))
            {
                msg->status(msg_ref, GENERIC_FDB_ST_MSG_DECODE_FAIL, "Fail to decode request!");
                PRD_Log(Severity::ERROR, "Fail to decode SUSD_POWER_RESUME request!");
                return;
            }

            if (cb_) {                
                cb_->onresuming();
            }
            invokeSUSDStrResumeCompleted();
            break;
        }
#endif
        default:
            break;
    }

    return;
}

void FdbusSusdClient::onReply(CBaseJob::Ptr &msg_ref)
{

}

void FdbusSusdClient::onStatus(CBaseJob::Ptr &msg_ref
                               , int32_t error_code
                               , const char *description)
{
 
}

void FdbusSusdClient::onInvokeSUSDShutdownPrepareCompleted(int32_t code, pb::susdif::SUSDAppCompletionType type)
{
    pb::susdif::SUSDShutdownPrepareCompleted request;
    request.set_type(type);
    request.set_app_name(STR_MODULE_PROC_NAME);

    CFdbProtoMsgBuilder builder(request);
    CFdbBaseObject::invoke(code, builder);
}

#ifdef STR_MODE_ENABLED
void FdbusSusdClient::invokeSUSDStrPrepareCompleted()
{
    pb::susdif::SUSDSTRSuspendPrepareACKMsg txMsg;
    txMsg.set_client_id(STR_MODULE_CLIENT_ID);
    txMsg.set_client_domain(pb::susdif::SUSDSTRDomain::SUSD_STR_DOMAIN_QNX);
    txMsg.set_result(pb::susdif::SUSD_STR_SUSPEND_PREPARE_OK);
    txMsg.set_state(pb::susdif::SUSD_STR_COMP_STATE_PREPARE);

    CFdbProtoMsgBuilder builder(txMsg);
    invoke(pb::susdif::SUSD_POWER_SUSPEND_PREPARE_ACK, builder);
}

void FdbusSusdClient::invokeSUSDStrResumeCompleted()
{
    pb::susdif::SUSDSTRResumeACKMsg txMsg;
    txMsg.set_client_id(STR_MODULE_CLIENT_ID);
    txMsg.set_client_domain(pb::susdif::SUSDSTRDomain::SUSD_STR_DOMAIN_QNX);
    txMsg.set_result(pb::susdif::SUSD_STR_RESUME_OK);
    txMsg.set_state(pb::susdif::SUSD_STR_COMP_STATE_NORMAL);

    CFdbProtoMsgBuilder builder(txMsg);
    invoke(pb::susdif::SUSD_POWER_RESUME_ACK, builder);
}

void FdbusSusdClient::invokeSusdStrRegister()
{
    pb::susdif::SUSDRegisterSTRClientMsg txMsg;
    txMsg.set_client_id(STR_MODULE_CLIENT_ID);
    txMsg.set_client_pid(getpid());
    txMsg.set_client_process_name(STR_MODULE_PROC_NAME);
    txMsg.set_client_domain(pb::susdif::SUSDSTRDomain::SUSD_STR_DOMAIN_QNX);
    txMsg.set_client_priority(pb::susdif::SUSDSTRPrioLevel::SUSD_STR_PRIO_LEVEL_4);

    CFdbProtoMsgBuilder builder(txMsg);
    invoke(pb::susdif::SUSD_STR_REGISTER, builder);
}

void FdbusSusdClient::invokeSusdStrUnregister()
{
    pb::susdif::SUSDUnregisterSTRClientMsg txMsg;
    txMsg.set_client_id(STR_MODULE_CLIENT_ID);
    txMsg.set_client_domain(pb::susdif::SUSDSTRDomain::SUSD_STR_DOMAIN_QNX);

    CFdbProtoMsgBuilder builder(txMsg);
    invoke(pb::susdif::SUSD_STR_UNREGISTER, builder);
}
#endif

}  // namespace lcm
}  // namespace prd