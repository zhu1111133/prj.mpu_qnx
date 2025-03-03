//! @copyright 2020-2023 ETAS GmbH. All rights reserved.

#ifndef SERVICE_CRBDIAGMONITOR_SKELETON_H_INCLUDED
#define SERVICE_CRBDIAGMONITOR_SKELETON_H_INCLUDED

#include <stdint.h>
#include <stdio.h>
#include <vector>
#include <string>
#include "ara/runtime.h"

#include "ara/com/SkeletonEvent.hpp"
#include "ara/com/SkeletonMethod.hpp"
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include <mock_delegatee.h>


namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

namespace ara_com {

namespace monitor {

using ERbDiagMonitorAction = enum class ERbDiagMonitorAction:uint8_t
{
   kClearPrestore      = 0x00U,
   kFailed             = 0x01U,
   kFdcThreshodReached = 0x02U,
   kPassed             = 0x03U,
   kPrestore           = 0x04U,
   kResetTestFailed    = 0x05U
};
using EInitMonitorReason = enum class EInitMonitorReason:uint8_t
{
   kClear     = 0x00U,
   kReenabled = 0x02U,
   kDisabled  = 0x03U
};

namespace skeleton {

/**
 * \brief  To separate all the events they are encapsulated in a namespace
 * called Events.
 */

namespace events {

using M_monitorAction = ara::com::SkeletonEvent<bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::ERbDiagMonitorAction>;

} // namespace events

class CRbDiagMonitorSkeletonMock
   : public MockDelegatee<CRbDiagMonitorSkeletonMock>
{
public:
   static inline const char* GetMockName()
   {
      return "CRbDiagMonitorSkeletonMock";
   }

   static CRbDiagMonitorSkeletonMock& GetDelegatee()
   {
      return MockDelegatee<CRbDiagMonitorSkeletonMock>::GetDelegatee();
   }

   MOCK_METHOD( ara::core::Result<void>, OfferService, ( ) );
   MOCK_METHOD( void, StopOfferService, ( ) );
   MOCK_METHOD( void, handleControlDtcStatusChanged, ( const bool ) );
   MOCK_METHOD( void, initMonitor, ( const bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason ) );
};
class CRbDiagMonitorSkeleton
{
public:
   ara::com::InstanceIdentifier IdentifierInst;

   CRbDiagMonitorSkeleton( const ara::com::InstanceIdentifier& f_instance, const ara::com::MethodCallProcessingMode mode = ara::com::MethodCallProcessingMode::kEvent )
      : IdentifierInst( f_instance )
   {
      (void) mode;
   }

   virtual ~CRbDiagMonitorSkeleton()
   {
   }

   ara::core::Result<void> OfferService()
   {
      return CRbDiagMonitorSkeletonMock::GetDelegatee().OfferService();
   }

   void StopOfferService()
   {
      return CRbDiagMonitorSkeletonMock::GetDelegatee().StopOfferService();
   }

   /*events*/
   static events::M_monitorAction m_monitorAction;

   /*methods*/
   virtual void initMonitor( const bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason f_reason )
   {
      return CRbDiagMonitorSkeletonMock::GetDelegatee().initMonitor( f_reason );
   }

   virtual void handleControlDtcStatusChanged( bool const f_dtcControlEnabled )
   {
      return CRbDiagMonitorSkeletonMock::GetDelegatee().handleControlDtcStatusChanged( f_dtcControlEnabled );
   }
};

} // namespace skeleton

} // namespace monitor

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch
#endif
