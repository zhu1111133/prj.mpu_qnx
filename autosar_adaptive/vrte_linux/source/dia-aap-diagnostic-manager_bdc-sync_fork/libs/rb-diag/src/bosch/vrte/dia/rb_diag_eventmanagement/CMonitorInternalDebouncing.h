#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CMONITORINTERNALDEBOUNCING_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CMONITORINTERNALDEBOUNCING_H_

#include <bosch/vrte/dia/rb_diag_eventmanagement/CMonitor.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/IRbDiagMonitorSkeleton.h>
#include <cstdint>
#include <memory>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

// RULECHECKER_comment(1, 1, check_multiple_non_interface_bases, "false positive, analyzed with PWI #35001", false);
class CMonitorInternalDebouncing
   : public CMonitor,
     private IRbDiagMonitorSkeletonCallback
{
public:
   using CGetFdcCallback = std::function<int8_t ( void )>;

   // RULECHECKER_comment(1, 3, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   CMonitorInternalDebouncing( std::unique_ptr<IRbDiagMonitorSkeleton> f_skeleton,
                               CInitMonitorCallback                    f_init_monitor,
                               CGetFdcCallback                         f_get_fault_detection_counter );

   ~CMonitorInternalDebouncing() override
   {
   }

   ERbDiagErrc reportFailed() override;
   ERbDiagErrc reportFdcThresholdReached() override;
   ERbDiagErrc reportPassed() override;
   ERbDiagErrc resetTestFailed() override;

private:

   CMonitorInternalDebouncing() = delete;                                               // delete default constructor

   CMonitorInternalDebouncing( const CMonitorInternalDebouncing& ) = delete;            // delete copy constructor

   CMonitorInternalDebouncing( CMonitorInternalDebouncing&& ) = delete;                 // delete move constructor

   CMonitorInternalDebouncing& operator=( const CMonitorInternalDebouncing& ) = delete; // delete copy assignment operator

   CMonitorInternalDebouncing& operator=( CMonitorInternalDebouncing&& ) = delete;      // delete move assignment operator

   ERbDiagErrc reportMonitorAction( ERbDiagMonitorAction action ) const;

   /// Implement IRbDiagMonitorSkeletonCallback interface
   /// @{
   /// Update event status if needed and call m_initMonitor
   void initMonitor( IRbDiagMonitorSkeletonCallback::EInitMonitorReason f_reason ) override;

   /// Calls m_get_fault_detection_counter
   std::int8_t getFaultDetectionCounter() override;

   /// @}

   /// Helper functions for initMonitor method.
   /// @{
   void initMonitor_kClear();
   void initMonitor_kRestart();
   void initMonitor_kDisabled();
   void initMonitor_kReenabled();

   /// @}

   /// Helper function to update event status and notify about event status changes.
   void updateEventStatus( ERbDiagEventStatus f_newStatus );

   std::unique_ptr<IRbDiagMonitorSkeleton> m_skeleton;
   CGetFdcCallback                         m_get_fault_detection_counter;
   bool                                    m_isDisabled;

   /// Subset of status bits as defined in ISO 14229-1
   ERbDiagEventStatus m_eventStatus;
};

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection
