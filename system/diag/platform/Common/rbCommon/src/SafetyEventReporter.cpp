#include "SafetyEventReporter.h"
#include "DiagPowerStateClient.h"

namespace Diag
{

SafetyEventReporter::SafetyEventReporter()
    : m_enableReport{true}
{
    std::ignore = diag::rbcommon::proxy::DiagPowerStateClient::getInstance().subscribePowerState([this](ara::sm::PowerStateType state){
        if (state == ara::sm::PowerStateType::kPowerStatePrepareShutdownEntered)
        {
            DIAG_LOG_W << "disable safety event report";
            this->m_enableReport.store(false);
        }
    });
}

void SafetyEventReporter::reportEvent(uint16_t eventId, uint8_t status)
{
    DIAG_LOG_W << "reportEvent() safety event " << ara::log::HexFormat(eventId) << " status " << status;
#ifdef QNX_ENABLED
    if (m_enableReport.load())
    {
        const int32_t ret = hb_diag_send_event(EVM_MODULE_ID, eventId, status);
        if (ret == DIAGLIB_SUCC)
        {
            DIAG_LOG_W << "safety event report success";
        }
        else
        {
            DIAG_LOG_E << "safety event report failed " << ret;
        }
    }
    else
    {
        DIAG_LOG_W << "report is disabled";
    }
#endif
}

} // namespace Diag
