/**
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2023. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as
 *the communication of its contents to others without explicit authorization is
 *prohibited. Offenders will be held liable for the payment of damages. All
 *rights reserved in the event of the grant of a patent, utility model or
 *design.
 *
 **********************************************************************************************************************
 */

#ifndef FAULT_LIGHT_HANDLER_H
#define FAULT_LIGHT_HANDLER_H

/* Include std libraries */
#include <array>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <utility>
#include <vector>
#include <thread>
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

using VectorUint8 = std::vector<uint8_t>;
class faultLightHandler
{
private:
    VectorUint8 m_lightdata;
    std::unique_ptr<std::thread> mpThread;
    volatile bool  mbStop;
    faultLightHandler();
    void run() const;

public:
    static faultLightHandler& getInstance();
    void receiveMsg(std::vector<uint8_t> data,int32_t msg_status);
    VectorUint8& get();
    void start();
    void stop();
    void join() const;
    void clear();
};

}   // end of namespace EvM
}   // end of namespace Diag

#endif   // FAULT_LIGHT_HANDLER_H
