#include "DiagDMClient.h"
#include "DiagLog.h"
#include "DiagLCMClient.h"

using diag::rbcommon::proxy::DiagDMClient;

DiagDMClient::DiagDMClient()
    : m_TesterPresentEventInterface_Proxy{nullptr}
{
    // get func 3e80 notify, need to find service when start up
    std::ignore = findAndSubscribeTesterPresentEvent();
}

bool DiagDMClient::findAndSubscribeTesterPresentEvent()
{
    DIAG_LOG_I << "enter findAndSubscribeTesterPresentEvent";
    bool ret{false};

    #ifdef VRTE_R2408
    const ara::com::InstanceIdentifier insIden("100");
    #else
    const ara::com::InstanceIdentifier insIden("dia_daemon_TesterPresentEvent");
    #endif

    const auto handles = [this](ara::com::ServiceHandleContainer<ara::diag::internal::proxy::TesterPresentEventInterfaceProxy::HandleType> f_container,  /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/ /*PRQA S 2008 # RB_DEVIATION_PJ-W3_rcma_2008*/
                       ara::com::FindServiceHandle f_handle) {
        // ignore not used f_handle parameter to avoid compiler warning
        std::ignore = f_handle;

        DIAG_LOG_I << "Found Service Instance Id: \"dia_daemon_TesterPresentEvent\" and f_container size is" << f_container.size();

        // this call back may be called more than once, sometimes container size may be 0
        if (f_container.size() > 0 && m_TesterPresentEventInterface_Proxy == nullptr)
        {
            DIAG_LOG_I << "Set proxy for Service Instance Id: \"dia_daemon_TesterPresentEvent\" and subscribe";
            // only expect take the first instance
            m_TesterPresentEventInterface_Proxy = std::make_unique<ara::diag::internal::proxy::TesterPresentEventInterfaceProxy>(f_container[0U]);

            const auto subscribe_ret = m_TesterPresentEventInterface_Proxy->TesterPresentEvent.Subscribe(1);
            if (subscribe_ret.HasValue() == false)
            {
                const auto error = subscribe_ret.Error();
                DIAG_LOG_E << "findAndSubscribeTesterPresentEvent() Subscribe failed: " << error.Message() << " [" << error.SupportData() << "]";
            }
            const auto setHandler_ret = m_TesterPresentEventInterface_Proxy->TesterPresentEvent.SetReceiveHandler(static_cast<ara::com::EventReceiveHandler>(std::bind(&DiagDMClient::receiveFuncTesterPresernt, this)));
            if (setHandler_ret.HasValue() == false)
            {
                const auto error = setHandler_ret.Error();
                DIAG_LOG_E << "findAndSubscribeTesterPresentEvent() SetReceiveHandler failed: " << error.Message() << " [" << error.SupportData() << "]";
            }
        }
        else
        {
            DIAG_LOG_I << "Ignore setting proxy for Service Instance Id: \"dia_daemon_TesterPresentEvent\", countainer is empty or it was already set";
        }

    };

    const auto startFind_ret = ara::diag::internal::proxy::TesterPresentEventInterfaceProxy::StartFindService(handles, insIden);
    if (startFind_ret.HasValue() == false)
    {
        const ara::core::ErrorCode error = startFind_ret.Error();
        DIAG_LOG_E << "findAndSubscribeTesterPresentEvent() StartFindService failed: " << error.Message() << " [" << error.SupportData() << "]";
    }
    else
    {
        ret = true;
    }
    DIAG_LOG_I << "exit findAndSubscribeTesterPresentEvent";
    return ret;
}

void DiagDMClient::receiveFuncTesterPresernt()
{
    DIAG_LOG_I << "Func3E80Heartbeat() Enter";
    const auto result = m_TesterPresentEventInterface_Proxy->TesterPresentEvent.GetNewSamples(
        [](const ara::com::SamplePtr<const ara::diag::internal::TesterPresentType> l_samples) {     /*PRQA S 1724 # RB_DEVIATION_PJ-W3_rcma_1724*/   /*PRQA S 2009 # RB_DEVIATION_PJ-W3_qac_2009*/
            std::ignore = l_samples;
            // DIAG_LOG_I << "Received TesterPresent data " << static_cast<uint8_t>(l_samples->isFunctional);
        });
    if (!result.HasValue())
    {
        DIAG_LOG_E << "No TesterPresent received!";
    }
    DiagLCMClient::getInstance().DiagActiveRequest();
}

void DiagDMClient::stop() const
{
    if(nullptr != m_TesterPresentEventInterface_Proxy)
    {
        m_TesterPresentEventInterface_Proxy->TesterPresentEvent.Unsubscribe();
        const auto unsetHandler_ret = m_TesterPresentEventInterface_Proxy->TesterPresentEvent.UnsetReceiveHandler();
        if (unsetHandler_ret.HasValue() == false)
        {
            const auto error = unsetHandler_ret.Error();
            DIAG_LOG_E << "~DiagServiceValidation() TesterPresentEvent UnsetReceiveHandler failed: " << error.Message() << " [" << error.SupportData() << "]";
        }
    }
}
