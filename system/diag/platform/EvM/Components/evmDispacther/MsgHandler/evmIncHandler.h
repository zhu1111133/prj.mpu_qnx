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
#ifndef EVMINCHANDLER_H
#define EVMINCHANDLER_H

/* Include generated proxy-skeletons and impl_types*/
#include "com/bosch/wave3/einc/eincinterface_proxy.h"

/* Include ara-libs */
#include "ara/core/future.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

namespace Diag
{
namespace EvM
{
const std::string CHAN_NAME_FM     = "FM";
const std::string INST_IDENTIFIER_FM             = "106";

class evmIncHandler
{
private:
    // proxy
    std::unique_ptr<com::bosch::wave3::einc::proxy::EincInterfaceProxy> m_Einc_Proxy;
    /* data */
    int32_t m_incStatus;

    evmIncHandler();

    int32_t init();

    bool findAndSubscribeToEinc();
    void receiveIncMsg();
    void receiveIncStatus();
    void processIncMsg(const IncData& data);

public:
    ~evmIncHandler() = default;
    static evmIncHandler& getInstance();

    // TODO test channel for test, later will modify to diagnose when it is ready
    bool sendIncMsg(bool async, uint8_t dest, uint8_t msg_id, const std::vector<uint8_t>& msg_data, const string channel = CHAN_NAME_FM);
    void stop() const;
};

}   // end of namespace EvM
}   // end of namespace Diag

#endif
