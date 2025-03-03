/* PRQA S 1-9999 EOF # test process, do not include any feature */
#ifndef _TEST_H_
#define _TEST_H_  /*PRQA S 5003 ++*/

#include "rb/diag/svi_soceventdata_proxy.h"
#include "rb/diag/svi_socfiddata_proxy.h"
#include "shadow/mode/data/svi_shadowmodedatatransfer_proxy.h"
#include "com/bosch/wave3/einc/eincinterface_proxy.h"

#include "ara/core/future.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

class TestEvent
{
private:
    std::unique_ptr<rb::diag::proxy::Svi_SocEventDataProxy> m_SocEventData_Proxy;
    std::unique_ptr<rb::diag::proxy::Svi_SocFidDataProxy> m_SocFidDataProxy;
    std::unique_ptr<shadow::mode::data::proxy::Svi_ShadowModeDataTransferProxy> m_ShadowModeProxy;
    std::unique_ptr<com::bosch::wave3::einc::proxy::EincInterfaceProxy> m_Einc_Proxy;

public:
    TestEvent();
    ~TestEvent() = default;
    static TestEvent& getInstance();
    void receiveIncMsg();
    void setEventStatus(uint16_t eventId, uint8_t eventStatus);
    void setEventStatusVector(Vector_EventListItem& event_data);
    void checkItcMsgStatus(void);
    void setEventToMcu(uint16_t eventId, uint8_t eventStatus);
    bool findAndSubscribeToEinc();
    void setFidSatetyEvent(uint8_t status);
};

#endif
