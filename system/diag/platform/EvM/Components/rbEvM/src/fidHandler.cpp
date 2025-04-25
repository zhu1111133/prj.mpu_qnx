/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2019. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as
 *the communication of its contents to others without explicit authorization is
 *prohibited. Offenders will be held liable for the payment of damages. All
 *rights reserved in the event of the grant of a patent, utility model or
 *design.
 *
 **********************************************************************************************************************
 */
/*PRQA S 2976 EOF #RB_DEVIATION_PJ-W3_qacpp_2976*/
#include "fidHandler.h"
#include "evmDispacther.h"
#include "DiagUtilities.h"
#include "DiagType.h"
#include "DiagLog.h"
#include "SafetyEventReporter.h"

using Diag::EvM::fidHandler;

fidHandler::fidHandler(const ara::com::InstanceIdentifier &f_instance)
    : rb::diag::skeleton::Svi_SocFidDataSkeleton::Svi_SocFidDataSkeleton{f_instance}
{
    DIAG_LOG_I << "fidHandler Construct called.";

    std::ignore = evmDispacther::getInstance().registCallback(MASTER_MCU, FID_STATUS_REPORT,        /*PRQA S 2135 # RB_DEVIATION_PJ-W3_qac_2135*/
        [this](const std::vector<uint8_t>& data, int32_t msg_status)       /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/
        {
            this->receiveIncMsg(data, msg_status);
        }
    );
    std::ignore = SafetyEventReporter::getInstance();
#ifndef UNIT_TEST
    try
    {
        std::ignore = this->OfferService();
    }catch(...)
    {
        DIAG_LOG_E << "fidHandler: offerService got an excepetion";
    }
#endif
}

fidHandler& fidHandler::getInstance()
{
    const ara::com::InstanceIdentifier fid("1");
    static fidHandler s_Instance(fid);
    return s_Instance;
}

void fidHandler::receiveIncMsg(std::vector<uint8_t> data, int32_t msg_status)
{
    auto allocate_result = this->ReactionIdList_Data.Allocate();
    auto reactionid_data = std::move(allocate_result).Value();

    if(nullptr != reactionid_data)
    {
        reactionid_data->REACTION_ID_STATUS.assign(data.begin()+1,data.end());
        reactionid_data->REACTION_ID_COM_STATUS = static_cast<EReactionIdComStatus>(msg_status);
        reactionid_data->REACTION_ID_ENABLE_CONDITON = static_cast<EReactionIdEnableCondition>(data[0]);
        std::ignore = this->ReactionIdList_Data.Send(std::move(reactionid_data));
    }

}

ara::core::Future<rb::diag::OutputsetEplStatus> fidHandler::setEplStatus(const eplStatus_type epl_status)
{
    ara::core::Promise<rb::diag::OutputsetEplStatus> promise;

    rb::diag::OutputsetEplStatus r{};

    r.ret = retValuetype::SUCCESS;

    DIAG_LOG_W << "setEplStatus" << static_cast<uint8_t> (epl_status);

    if(eplStatus_type::EPL_EVENT_STATUS_PASSED != epl_status)
    {
        DIAG_LOG_E <<"fid safety event reported";
#ifdef QNX_ENABLED
        SafetyEventReporter::getInstance().reportEvent(SafetyEventReporter::EVM_FID_FAILED, EventStaFail);
#endif
    }

    promise.set_value(r);

    return promise.get_future();
}

void fidHandler::stop()
{
    this->StopOfferService();
}
