//! @copyright 2021-2023 Robert Bosch GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CARACOMRBDIAGMONITORSKELETON
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_ARA_COM_CARACOMRBDIAGMONITORSKELETON

#include <ara/com/types.h>
#include <ara/core/future.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/promise.h>
#include <ara/core/string.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/operationcycle/crbdiagoperationcycle_proxy.h>
#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/event/crbdiagevent_skeleton.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ara_com/monitor/crbdiagmonitor_skeleton.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagErrc.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagMonitorAction.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/IRbDiagMonitorSkeleton.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/IRbDiagMonitorSkeletonCallback.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/CEnableConditionsProxyManager.h>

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

constexpr std::size_t OPERATION_CYCLE_SUBSCRIBE_BUFFER_SIZE { 3U };

// RULECHECKER_comment(1, 1, check_multiple_non_interface_bases, "analyzed with PWI #35001", true);
class CAraComRbDiagMonitorSkeleton final
   : public bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeleton,
     private bosch::vrte::dia::rb_diag_eventmanagement::ara_com::event::skeleton::CRbDiagEventSkeleton,
     private bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::skeleton::CRbDiagMonitorSkeleton
{
public:
   /// @dynmalloc
   CAraComRbDiagMonitorSkeleton( const ara::core::InstanceSpecifier&                           f_specifier,
                                 const ara::core::String&                                      f_process_identifier,
                                 // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
                                 std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr );

   ~CAraComRbDiagMonitorSkeleton() override = default;


   /// Registers handlers on the skeletons and offers the services
   void offer( bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback& f_callback ) override;

   /// Stops offering the services
   void stopOffer() override;

   bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagErrc reportMonitorAction( bosch::vrte::dia::rb_diag_eventmanagement::ERbDiagMonitorAction f_action ) override;

   /// Publish the updated event status field
   void updateEventStatus( ERbDiagEventStatus f_newStatus ) override;

   // delete copy/assignment constructors/operators

   CAraComRbDiagMonitorSkeleton() = delete;

   CAraComRbDiagMonitorSkeleton( const CAraComRbDiagMonitorSkeleton& ) = delete;

   CAraComRbDiagMonitorSkeleton( CAraComRbDiagMonitorSkeleton&& ) = delete;

   CAraComRbDiagMonitorSkeleton& operator=( const CAraComRbDiagMonitorSkeleton& ) = delete;
   CAraComRbDiagMonitorSkeleton& operator=( CAraComRbDiagMonitorSkeleton&& )      = delete;

private:
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void handleOperationCycleUpdate( ara::com::SamplePtr<const bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::OperationCycleStateKeyType> f_newOperationCycleState ) const;

   // RULECHECKER_comment(1, 1, check_parameter_name_match, "see PWI #27098", false);
   void initMonitor( bosch::vrte::dia::rb_diag_eventmanagement::ara_com::monitor::EInitMonitorReason f_reason ) override;

   // RULECHECKER_comment(1, 1, check_parameter_name_match, "see PWI #27098", false);
   void handleControlDtcStatusChanged( bool const f_dtcControlEnabled ) override;

   void handleEnableConditionsStateChanged( bool const f_newState );

   /// @dynmalloc
   void registerForOperationCycleStateChanges();
   void onOperationCycleUpdate();

   ara::core::Future<int8_t> getFaultDetectionCounter() const;

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   static std::shared_ptr<const LIBARADIAGFlatBuffer::DiagnosticMonitor> getMonitorPtrFromFlatbuffer( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr, const ara::core::InstanceSpecifier& f_instanceSpecifier );

   /// Get the handle for the operation cycle proxy from the given configuration
   static bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::proxy::CRbDiagOperationCycleProxy::HandleType getOperationCycleProxyHandle( std::shared_ptr<const LIBARADIAGFlatBuffer::DiagnosticMonitor> f_monitorCfg );

   bosch::vrte::dia::rb_diag_eventmanagement::IRbDiagMonitorSkeletonCallback*                            m_monitorSkeletonCallback_p;
   std::shared_ptr<const LIBARADIAGFlatBuffer::DiagnosticMonitor>                                        m_monitorCfg;
   bosch::vrte::dia::rb_diag_eventmanagement::ara_com::operationcycle::proxy::CRbDiagOperationCycleProxy m_operationCycleProxy;
   std::atomic<bool>                                                                                     m_isDTCControlEnabled;
   std::atomic<bool>                                                                                     m_enableConditionsState;
   std::unique_ptr<CEnableConditionsProxyManager>                                                        m_enableConditionsProxyManager;
};

} // namespace ara_com

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif
