//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CARACOMRBDIAGMONITORSKELETON_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CARACOMRBDIAGMONITORSKELETON_H_

#include <ara/com/types.h>
#include <ara/core/future.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/string.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/operationcycle/crbdiagoperationcycle_proxy.h>
#include <atomic>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/crbdiagmonitor_skeleton.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagErrc.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagMonitorAction.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/IRbDiagMonitorSkeleton.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/IRbDiagMonitorSkeletonCallback.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <map>
#include <memory>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

/**
 * This namespace contains the ara::com implementation for the IRbDiagMonitorSkeleton.
 *
 * Other platforms than VRTE might replace this with their own implementation that provides the communication
 * with the daemon.
 */
namespace ara_com {

constexpr size_t OPERATION_CYCLE_SUBSCRIBE_BUFFER_SIZE { 3 };

class CAraComRbDiagMonitorSkeleton
   : public bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeleton
{
public:

   CAraComRbDiagMonitorSkeleton( const ara::core::InstanceSpecifier&, const ara::core::String&, const LIBARADIAGFlatBuffer::DiagnosticMonitor* )
   {
   }

   ~CAraComRbDiagMonitorSkeleton()
   {
   }

   MOCK_METHOD1( offer, void (bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback&) );
   void stopOffer() override
   {
   }

   MOCK_METHOD1( reportMonitorAction, bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction ) );
};

} // namespace ara_com

} // rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection
