/*PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976*/
#include <algorithm>
#include <sstream>
#include "evmDispacther.h"
#include "DiagUtilities.h"
#include "shadowModeHandler.h"
#include "DiagLog.h"

using Diag::EvM::shadowModeHandler;

shadowModeHandler::shadowModeHandler(const ara::com::InstanceIdentifier& f_instance)
: shadow::mode::data::skeleton::Svi_ShadowModeDataTransferSkeleton::Svi_ShadowModeDataTransferSkeleton{f_instance}
{
    std::ignore = evmDispacther::getInstance().registCallback(MASTER_MCU, SHADOW_MODE_ITC_MSG,
        [this](const std::vector<uint8_t>& data,int32_t msg_status){       /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/
            this->receivedItcMsg(data, msg_status);
        }
    );

#ifndef UNIT_TEST
    try
    {
        std::ignore = this->OfferService();
    }catch(...)
    {
        DIAG_LOG_E << "shadowModeHandler: offerService got an excepetion";
    }
#endif
}

shadowModeHandler& shadowModeHandler::getInstance()
{
    #ifdef VRTE_R2408
    const ara::com::InstanceIdentifier shadowid("1");
    #else
    const ara::com::InstanceIdentifier shadowid("shadowmode");
    #endif
    static shadowModeHandler s_Instance(shadowid);
    return s_Instance;
}

void shadowModeHandler::receivedItcMsg(const std::vector<uint8_t>& data, const int32_t& msg_status)
{

    std::string itcstring = R"json(
    {
        "timestamp": 0,
        "tid": 100031,
        "inf": "ITC happen",
        "extra":{
            "Itccode":""
        }
    }
    )json";

    DIAG_LOG_D << "msg status" << msg_status;

    std::string v_str = bin2hexstr(data, true);

    size_t i = 0;

    for(; (i + 50) < v_str.size();i+=50)
    {
        DIAG_LOG_W << "rev ItcMsg data: " << v_str.substr(i,50);
    }

    DIAG_LOG_W << "rev ItcMsg data: " << v_str.substr(i);

    std::ignore = itcstring.insert(itcstring.cbegin() + itcstring.find("\"Itccode\":") + 11,std::begin(v_str), std::end(v_str)); //PRQA S 3000 #RB_DEVIATION_PJ-W3_qacpp_3000

    auto allocate_result = this->ItcDataTransfer.Allocate();
    auto itcMsg = std::move(allocate_result).Value();
    std::ignore = (*itcMsg).assign(itcstring.cbegin(),itcstring.cend());

    std::ignore = this->ItcDataTransfer.Send(std::move(itcMsg));
}

#ifdef VRTE_R2408
ara::core::Future<void> shadowModeHandler::checkItcMsgStatus(void)  /*PRQA S 2666 ++*/
#else
void shadowModeHandler::checkItcMsgStatus(void)
#endif
{
    const std::vector<uint8_t> v{0};

    DIAG_LOG_W << "check itc msg status";

    std::ignore = evmDispacther::getInstance().sendIncMsg(true, MASTER_MCU, CHECK_ITC_MESSAGE,v);

#ifdef VRTE_R2408
    ara::core::Promise<void> promise;
    promise.set_value();
    return promise.get_future();
#endif
}

void shadowModeHandler::stop()
{
    this->StopOfferService();
}
