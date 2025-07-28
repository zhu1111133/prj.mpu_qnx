//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_EVENTIMPL_H_
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_EVENTIMPL_H_

#include <ara/core/instance_specifier.h>
#include <ara/core/result.h>
#include <ara/core/vector.h>
#include <ara/diag/event.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/event/crbdiagevent_proxy.h>
#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>

namespace ara {

namespace diag {

/// Internal namespace for implementations of the AUTOSAR API.
namespace internal {

using CRbDiagEventProxy = bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::proxy::CRbDiagEventProxy;

/// Implementation class for class ara::diag::Event
class EventImpl final
{
public:
   /// ctor
   EventImpl( const ara::core::InstanceSpecifier& f_instanceSpecifier );

   /// dtor
   ~EventImpl();

   /// Implementation of ara::diag::Event::GetEventStatus
   ara::core::Result<ara::diag::Event::EventStatusByte> GetEventStatus();

   /// Implementation of ara::diag::Event::SetEventStatusChangedNotifier
   // RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   // RULECHECKER_comment(1, 1, check_clean_global_namespace, "false positive, see PWI #27172 of VRTE Infrastructure Project", false);
   ara::core::Result<void> SetEventStatusChangedNotifier( std::function<void (ara::diag::Event::EventStatusByte)> f_notifier );

   /// Implementation of ara::diag::Event::GetDTCNumber
   ara::core::Result<std::uint32_t> GetDTCNumber( ara::diag::DTCFormatType f_dtcFormat ) const;

   /// Implementation of ara::diag::Event::GetTestComplete
   ara::core::Result<bool> GetTestComplete();

   /// Implementation of ara::diag::Event::GetDebouncingStatus
   ara::core::Result<ara::diag::Event::DebouncingState> GetDebouncingStatus();

   /// Implementation of ara::diag::Event::GetFaultDetectionCounter
   ara::core::Result<ara::diag::sint8_t> GetFaultDetectionCounter();

   EventImpl() = delete;

   EventImpl( const EventImpl& ) = delete;

   EventImpl( const EventImpl&& ) = delete;

   EventImpl& operator=( const EventImpl& )  = delete;
   EventImpl& operator=( const EventImpl&& ) = delete;


private:
   static std::shared_ptr<const LIBARADIAGFlatBuffer::DiagnosticEvent> getEventPtrFromFlatbuffer( const ara::core::InstanceSpecifier& f_instanceSpecifier );

   /// Get the handle for the event proxy for the given instance specifier
   static CRbDiagEventProxy::HandleType getEventProxyHandle( const ara::core::InstanceSpecifier& f_instanceSpecifier );

   void onEventStatus();

   // RULECHECKER_comment(1, 1, check_clean_global_namespace, "false positive, see PWI #27172 of VRTE Infrastructure Project", false);
   std::function<void (ara::diag::Event::EventStatusByte)>      m_eventStatusChangedNotifier { nullptr };
   std::shared_ptr<const LIBARADIAGFlatBuffer::DiagnosticEvent> m_eventCfg;
   CRbDiagEventProxy                                            m_eventProxy;
};

} // namespace internal

} // namespace diag

} // namespace ara

#endif // include protection
