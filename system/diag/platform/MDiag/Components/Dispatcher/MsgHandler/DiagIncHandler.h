#ifndef DIAG_INC_HANDLER_H
#define DIAG_INC_HANDLER_H

#include<atomic>

/* Include generated proxy-skeletons and impl_types*/
#include "com/bosch/wave3/einc/eincinterface_proxy.h"

/* Include ara-libs */
#include "ara/core/future.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "PromiseNoException.h"


namespace Diag
{
namespace MDiag
{

const std::string CHAN_NAME_DIAGNOSTIC     = "Diagnostic";
const std::string INST_IDENTIFIER_DIAGNOSTIC     = "105";

enum class SendIncStatus: uint8_t
{
    POSITIVE_RESP = 0u,
    NEGATIVE_RESP,
    FAILURE
};

class DiagIncHandler
{
private:

    // proxy
    std::unique_ptr<com::bosch::wave3::einc::proxy::EincInterfaceProxy> m_Einc_Proxy;
    /* data */
    int32_t m_incStatus;

    // TODO: There is only one m_promise, so multiple threads are not allowed to use this variable at the same time.
    PromiseNoException<std::vector<uint8_t>> m_promise;
    std::atomic<SendIncStatus> m_sendStatus;

    DiagIncHandler(/* args */);

    int32_t init();

    bool findAndSubscribeToEinc();
    void receiveIncMsg();
    void receiveIncStatus();

    void processIncMsg(const IncData& data);

    void handleRequestFromMcu(uint8_t& sid, uint8_t& subid, uint16_t& id, const std::vector<uint8_t>& data);

    void handleResponseFromMcu(const std::vector<uint8_t>& data);

public:
    ~DiagIncHandler() = default;

    DiagIncHandler(const DiagIncHandler&) = delete;
    DiagIncHandler& operator=(const DiagIncHandler&) = delete;

    DiagIncHandler(DiagIncHandler&&) = delete;
    DiagIncHandler& operator=(DiagIncHandler&&) = delete;

    static DiagIncHandler& getInstance();
    void stop();

    // TODO test channel for test, later will modify to diagnose when it is ready
    SendIncStatus sendIncMsg(uint8_t dest, uint8_t msg_id, const std::vector<uint8_t>& msg_data, std::vector<uint8_t>& responseData, const string channel = CHAN_NAME_DIAGNOSTIC);
};

}   // end of namespace MDiag
}   // end of namespace Diag

#endif
