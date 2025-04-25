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

#ifndef FIDHANDLER_H
#define FIDHANDLER_H

/* Include std libraries */
#include <array>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <utility>
#include <vector>
/* Include generated proxy-skeletons and impl_types*/

/* Include ara-libs */
#include "DiagType.h"
#include "rb/diag/svi_socfiddata_skeleton.h"
#include "ara/core/future.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "DiagLog.h"

namespace Diag
{
namespace EvM
{

class fidHandler : public rb::diag::skeleton::Svi_SocFidDataSkeleton
{
private:

    fidHandler(const ara::com::InstanceIdentifier& f_instance); //PRQA S 2203 #RB_DEVIATION_PJ-W3_qacpp_2203
    fidHandler(const fidHandler&) = delete;
    fidHandler& operator=(const fidHandler&) = delete;
    fidHandler(fidHandler&&) = delete;
    fidHandler& operator=(fidHandler&&) = delete;

public:
    ~fidHandler() = default; /*PRQA S 2135 # RB_DEVIATION_PJ-W3_qac_2135*/
    static fidHandler& getInstance();
    ara::core::Future<rb::diag::OutputsetEplStatus> setEplStatus(const eplStatus_type epl_status) override;
    void receiveIncMsg(std::vector<uint8_t> data, int32_t msg_status);
    void stop();
};

}   // end of namespace EvM
}   // end of namespace Diag

#endif
