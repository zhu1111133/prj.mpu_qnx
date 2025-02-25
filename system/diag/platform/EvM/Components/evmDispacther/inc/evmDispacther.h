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

#ifndef EVMDISPACTHER_H
#define EVMDISPACTHER_H

/* Include std libraries */
#include <array>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <utility>
#include <vector>
#include <map>
/* Include generated proxy-skeletons and impl_types*/

/* Include ara-libs */
#include "DiagType.h"
#include "ara/core/future.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"


namespace Diag
{
namespace EvM
{

class evmDispacther
{
    using Cbk = std::function<void(const std::vector<uint8_t>&,int32_t)>;
    using MapCbk = std::map<std::tuple<uint8_t, uint8_t>, Cbk>;
private:
    evmDispacther();
    MapCbk m_cbks{};
public:
    ~evmDispacther() = default;
    static evmDispacther& getInstance();

    bool dispatchMsg(uint8_t src, uint8_t msg_id, const std::vector<uint8_t>& data, int32_t msg_status = 0);
    bool sendIncMsg(bool async, uint8_t dest, uint8_t msg_id, const std::vector<uint8_t>& msg_data);
    bool registCallback(uint8_t src, uint8_t msg_type, Cbk cbk);
    void stop();
};

}   // end of namespace EvM
}   // end of namespace Diag

#endif
