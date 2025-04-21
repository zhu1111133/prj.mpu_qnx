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

#ifndef SHADOW_MODE_HANDLER_H
#define SHADOW_MODE_HANDLER_H
/* Include std libraries */
#include <array>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <utility>
#include <vector>
#include <string>

/* Include generated proxy-skeletons and impl_types*/
#include "DiagType.h"
#include "ara/core/future.h"
#include "ara/core/string.h"
#include "shadow/mode/data/svi_shadowmodedatatransfer_skeleton.h"

namespace Diag
{
namespace EvM
{

class shadowModeHandler : public shadow::mode::data::skeleton::Svi_ShadowModeDataTransferSkeleton
{
private:
    shadowModeHandler(const ara::com::InstanceIdentifier& f_instance); //PRQA S 2203 #RB_DEVIATION_PJ-W3_qacpp_2203

public:
    ~shadowModeHandler() override = default;
    static shadowModeHandler& getInstance();
    shadowModeHandler(const shadowModeHandler&) = delete;
    shadowModeHandler& operator=(const shadowModeHandler&) = delete;
    bool findAndSubscribeMwGw();
    void receivedItcMsg(const std::vector<uint8_t>& data, const int32_t& msg_status);
    #ifdef VRTE_R2408
    ara::core::Future<void> checkItcMsgStatus(void) override;
    #else
    void checkItcMsgStatus(void) override;
    #endif
    void stop();
};

}   // end of namespace EvM
}   // end of namespace Diag

#endif
