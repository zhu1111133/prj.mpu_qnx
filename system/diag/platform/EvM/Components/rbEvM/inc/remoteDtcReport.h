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

#ifndef REMOTE_DTC_REPORT_H
#define REMOTE_DTC_REPORT_H

/* Include std libraries */
#include <array>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <utility>
#include <vector>
#include <thread>

/* Include ara-libs */
#include "DiagType.h"
#include "ara/core/future.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"


namespace Diag
{
namespace EvM
{

class remoteDtcReport
{
private:
    remoteDtcReport();

public:
    static remoteDtcReport& getInstance();
    void receiveMsg(std::vector<uint8_t> data, int32_t msg_status) const;
    void init();
};

}   // end of namespace EvM
}   // end of namespace Diag

#endif   // REMOTE_DTC_REPORT_H
