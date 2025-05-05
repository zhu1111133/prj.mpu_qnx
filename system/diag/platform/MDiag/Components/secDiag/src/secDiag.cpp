/* PRQA S 4631 EOF #RB_DEVIATION_PJ-W3_qac_4631*/
#include <chrono>

#include "secDiag.h"
#include "DiagLog.h"

using Diag::MDiag::secDiag;

secDiag::secDiag()
    : m_DiagSecLevel31{nullptr}
    , m_DiagSecLevel1{nullptr}
    , m_DiagSecLevel6{nullptr}
{
    ara::core::Result<void> ret;

    m_DiagSecLevel31 = std::make_unique<DiagSecLevel31>(ara::core::InstanceSpecifier("Exe_MDiag/Exe_MDiag_RootSwComponent/secDiag/PP_SecurityLevel31"));
    ret = m_DiagSecLevel31->Offer();
    if (ret.HasValue() == false)
    {
        const ara::core::ErrorCode error = ret.Error();
        DIAG_LOG_E << "DiagSecLevel31 Offer failed: " << error.Message() << " [" << error.SupportData() << "]";
    }

    m_DiagSecLevel1 = std::make_unique<DiagSecLevel1>(ara::core::InstanceSpecifier("Exe_MDiag/Exe_MDiag_RootSwComponent/secDiag/PP_SecurityLevel1"));
    ret = m_DiagSecLevel1->Offer();
    if (ret.HasValue() == false)
    {
        const ara::core::ErrorCode error = ret.Error();
        DIAG_LOG_E << "DiagSecLevel1 Offer failed: " << error.Message() << " [" << error.SupportData() << "]";
    }

    m_DiagSecLevel6 = std::make_unique<DiagSecLevel6>(ara::core::InstanceSpecifier("Exe_MDiag/Exe_MDiag_RootSwComponent/secDiag/PP_SecurityLevel6"));
    ret = m_DiagSecLevel6->Offer();
    if (ret.HasValue() == false)
    {
        const ara::core::ErrorCode error = ret.Error();
        DIAG_LOG_E << "DiagSecLevel6 Offer failed: " << error.Message() << " [" << error.SupportData() << "]";
    }
}

void secDiag::stop()
{
    if (m_DiagSecLevel31 != nullptr)
    {
        m_DiagSecLevel31->StopOffer();
    }

    if (m_DiagSecLevel1 != nullptr)
    {
        m_DiagSecLevel1->StopOffer();
    }

    if (m_DiagSecLevel6 != nullptr)
    {
        m_DiagSecLevel6->StopOffer();
    }
}

secDiag& secDiag::getInstance()
{
    static secDiag s_Instance;
    return s_Instance;
}
