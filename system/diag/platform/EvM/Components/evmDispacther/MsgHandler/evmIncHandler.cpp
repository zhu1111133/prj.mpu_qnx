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
#include "evmIncHandler.h"
#include "evmDispacther.h"
#include "DiagUtilities.h"
#include "PromiseNoException.h"
#include "DiagType.h"
#include "DiagLog.h"
#include "SafetyEventReporter.h"

using Diag::EvM::evmIncHandler;

evmIncHandler::evmIncHandler()
    : m_Einc_Proxy{nullptr}
    , m_incStatus{0}
{
    DIAG_LOG_I << "DiagIncHandler Construct called.";
    std::ignore = init();
    std::ignore = SafetyEventReporter::getInstance();
}

int32_t evmIncHandler::init()
{
    std::ignore = findAndSubscribeToEinc();

    return 0;
}

bool evmIncHandler::findAndSubscribeToEinc()
{
    DIAG_LOG_I << "enter findAndSubscribeToEinc.";
    bool ret{false};
    #ifndef UNIT_TEST
    const ara::com::InstanceIdentifier insIden(INST_IDENTIFIER_FM);
    const auto handles = [this](ara::com::ServiceHandleContainer<com::bosch::wave3::einc::proxy::EincInterfaceProxy::HandleType> f_container,  /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/ /*PRQA S 2008 # RB_DEVIATION_PJ-W3_rcma_2008*/
                       ara::com::FindServiceHandle f_handle){
        // ignore not used f_handle parameter to avoid compiler warning
        std::ignore = f_handle;
        DIAG_LOG_I << "Found Service Instance Id: \"" << INST_IDENTIFIER_FM << "\" and f_container size is" << f_container.size();

        // this call back may be called more than once, sometimes container size may be 0
        if (f_container.size() > 0 && m_Einc_Proxy == nullptr)
        {
            DIAG_LOG_I << "Set proxy for Service Instance Id: \"" << INST_IDENTIFIER_FM << "\" and subscribe";
            m_Einc_Proxy = std::make_unique<com::bosch::wave3::einc::proxy::EincInterfaceProxy>(f_container[0U]);

            auto subscribe_ret = m_Einc_Proxy->EventIncData.Subscribe(1);
            if (subscribe_ret.HasValue() == false)
            {
                const ara::core::ErrorCode error = subscribe_ret.Error();
                DIAG_LOG_E << "findAndSubscribeToEinc() EventIncData Subscribe failed: " << error.Message() << " [" << error.SupportData() << "]";
            }
            auto setHandler_ret = m_Einc_Proxy->EventIncData.SetReceiveHandler(
                static_cast<ara::com::EventReceiveHandler>(std::bind(&evmIncHandler::receiveIncMsg, this)));
            if (setHandler_ret.HasValue() == false)
            {
                const ara::core::ErrorCode error = setHandler_ret.Error();
                DIAG_LOG_E << "findAndSubscribeToEinc() EventIncData SetReceiveHandler failed: " << error.Message() << " [" << error.SupportData() << "]";
            }

            subscribe_ret = m_Einc_Proxy->EventIncStatus.Subscribe(1);
            if (subscribe_ret.HasValue() == false)
            {
                const ara::core::ErrorCode error = subscribe_ret.Error();
                DIAG_LOG_E << "findAndSubscribeToEinc() EventIncStatus Subscribe failed: " << error.Message() << " [" << error.SupportData() << "]";
            }
            setHandler_ret = m_Einc_Proxy->EventIncStatus.SetReceiveHandler(
                static_cast<ara::com::EventReceiveHandler>(std::bind(&evmIncHandler::receiveIncStatus, this)));
            if (setHandler_ret.HasValue() == false)
            {
                const ara::core::ErrorCode error = setHandler_ret.Error();
                DIAG_LOG_E << "findAndSubscribeToEinc() EventIncData SetReceiveHandler failed: " << error.Message() << " [" << error.SupportData() << "]";
            }
        }
        else
        {
            DIAG_LOG_I << "Ignore setting proxy for Service Instance Id: \"" << INST_IDENTIFIER_FM << "\", countainer is empty or it was already set";
        }
    };

    const auto startFind_ret = com::bosch::wave3::einc::proxy::EincInterfaceProxy::StartFindService(handles, insIden);
    if (startFind_ret.HasValue() == false)
    {
        const ara::core::ErrorCode error = startFind_ret.Error();
        DIAG_LOG_E << "findAndSubscribeToEinc() StartFindService failed: " << error.Message() << " [" << error.SupportData() << "]";
    }
    else
    {
        ret = true;
    }
    #endif
    DIAG_LOG_I << "exit findAndSubscribeToEinc";
    return ret;
}

void evmIncHandler::receiveIncMsg()
{
#ifndef UNIT_TEST
    const auto result = m_Einc_Proxy->EventIncData.GetNewSamples([this](const ara::com::SamplePtr<const IncData> l_samples) {     /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/ /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
        // log the inc data
        //DIAG_LOG_I(m_logger) << "Received Inc data : ";
        processIncMsg(*l_samples);
    });

    if (!result.HasValue())
    {
        DIAG_LOG_E << "No Inc data samples received!";
    }
#endif
}

void evmIncHandler::receiveIncStatus()
{
#ifndef UNIT_TEST
    const auto result = m_Einc_Proxy->EventIncStatus.GetNewSamples([this](const ara::com::SamplePtr<const IncStatus> l_samples) {     /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/ /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
        // log the inc status
        DIAG_LOG_D << "Received Inc status : " << l_samples->inc_status;
    });

    if (!result.HasValue())
    {
        DIAG_LOG_E << "No Inc status samples received!";
    }
#endif
}
void evmIncHandler::processIncMsg(const IncData& data)     /*PRQA S 4212 # RB_DEVIATION_PJ-W3_qac_4212*/
{
    const std::vector<uint8_t> dt(data.msg_data.begin(), data.msg_data.end());

    std::ignore = evmDispacther::getInstance().dispatchMsg(data.origin, data.msg_id, dt, data.msg_status);

}

evmIncHandler& evmIncHandler::getInstance()
{
    static evmIncHandler s_Instance;
    return s_Instance;
}

bool evmIncHandler::sendIncMsg(bool async, uint8_t dest, uint8_t msg_id, const std::vector<uint8_t>& msg_data, const string channel)    /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
{
    bool ret{false};
#ifndef UNIT_TEST
    if (0 == m_incStatus && m_Einc_Proxy != nullptr)
    {
        if (async)
        {
            m_Einc_Proxy->MethodSendIncDataAsync(dest, channel, msg_id, msg_data); /*PRQA S 3803 # RB_DEVIATION_PJ-W3_qac_3803*/
            ret = true;
        }
        else
        {
            #ifndef UNIT_TEST
            const auto sendEincDataSync = [this, dest, channel = std::move(channel), msg_id, msg_data]()->bool{
                int32_t sentLen = -1;
                int32_t retryCnt = 0;
                do
                {
                    auto eincfuture = m_Einc_Proxy->MethodSendIncDataSync(dest, channel, msg_id, msg_data);
                    com::bosch::wave3::einc::OutputMethodSendIncDataSync output;

                    if(getFutureResult(output, std::move(eincfuture), 50)) /*PRQA S 3228 ++*/
                    {
                        sentLen = output.res;
                        DIAG_LOG_W << "sendEincDataSync " << retryCnt << " times, sentLen is " << sentLen;
                    }
                    else
                    {
                        sentLen = -1;
                        DIAG_LOG_E << "send Einc timeout";
                    }

                    ++retryCnt; 
                } while ((sentLen < 0) && (retryCnt < 3));

                return (sentLen >= 0);
            };
            if (sendEincDataSync())
            {
                ret = true;
            }
            else
            {
                DIAG_LOG_E << "Inc send sync failed ";
#ifdef QNX_ENABLED
                SafetyEventReporter::getInstance().reportEvent(SafetyEventReporter::EVM_EINC_FAILED, EventStaFail);
#endif
            }
            #endif
        }
    }
    else
    {
        DIAG_LOG_E << "Inc error, inc_status = " << m_incStatus;
        ret = false;
    }
#endif
    return ret;
}

void evmIncHandler::stop() const
{
#ifndef UNIT_TEST
    if(nullptr != m_Einc_Proxy)
    {
        m_Einc_Proxy->EventIncData.Unsubscribe();
        m_Einc_Proxy->EventIncStatus.Unsubscribe();
        std::ignore = m_Einc_Proxy->EventIncData.UnsetReceiveHandler();
        std::ignore = m_Einc_Proxy->EventIncStatus.UnsetReceiveHandler();
    }
#endif
}
