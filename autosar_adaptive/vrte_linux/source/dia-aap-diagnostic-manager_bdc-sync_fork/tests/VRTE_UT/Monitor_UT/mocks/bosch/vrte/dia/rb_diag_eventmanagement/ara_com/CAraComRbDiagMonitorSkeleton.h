//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CARACOMRBDIAGMONITORSKELETON_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CARACOMRBDIAGMONITORSKELETON_H_

#include <ara/com/types.h>
#include <ara/core/future.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/string.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/operationcycle/crbdiagoperationcycle_proxy.h>
#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/crbdiagmonitor_skeleton.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagErrc.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagMonitorAction.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/IRbDiagMonitorSkeleton.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/IRbDiagMonitorSkeletonCallback.h>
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
   static ara::core::InstanceSpecifier m_instanceSpecifier;
   static ara::core::String            m_processIdentifier;

   CAraComRbDiagMonitorSkeleton( const ara::core::InstanceSpecifier& f_specifier, const ara::core::String& f_process_identifier, std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr )
   {
      m_instanceSpecifier = f_specifier;
      m_processIdentifier = f_process_identifier;
      static_cast<void>( f_flatBufferPtr );
   }

   ~CAraComRbDiagMonitorSkeleton()
   {
   }

   void offer( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback& ) override
   {
   }

   void stopOffer() override
   {
   }

   void updateEventStatus( ERbDiagEventStatus f_newStatus ) override
   {
      (void) f_newStatus;
   }

   bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc reportMonitorAction( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction ) override
   {
      return bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc::kAlreadyOffered;
   }
};

} // namespace ara_com

} // rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection
