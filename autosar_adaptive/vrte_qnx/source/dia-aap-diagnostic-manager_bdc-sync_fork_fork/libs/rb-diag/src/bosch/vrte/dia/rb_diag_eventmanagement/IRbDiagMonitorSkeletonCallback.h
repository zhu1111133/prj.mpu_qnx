#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_IINITMONITOR_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_IINITMONITOR_H_

#include <cstdint>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

class IRbDiagMonitorSkeletonCallback
{
public:

   enum class EInitMonitorReason : std::uint8_t
   {
      kClear     = 0x00, ///<  Event was cleared and all internal values and states are reset.
      kRestart   = 0x01, ///<  Operation cycle of the event was (re-)started
      kReenabled = 0x02, ///<  Enable conditions are fulfilled and control DTC setting is set to on
      kDisabled  = 0x03  ///<  Enable conditions no longer fulfilled, or Control DTC setting is set to off
   };

   /// Virtual destructor
   virtual ~IRbDiagMonitorSkeletonCallback() noexcept = default;

   /// Called when the monitor needs to be (re-)initialized
   /// @param f_reason The reason why the monitor is being (re-)intialized
   virtual void initMonitor( EInitMonitorReason f_reason ) = 0;

   /// Get the current fault detection counter value
   /// @returns FDC as specified by ISO 14229-1
   /// @retval -128    Event failed
   /// @retval  127    Event passed
   virtual std::int8_t getFaultDetectionCounter() = 0;

   IRbDiagMonitorSkeletonCallback() = default;                                                  // delete default constructor

   IRbDiagMonitorSkeletonCallback( const IRbDiagMonitorSkeletonCallback& ) = delete;            // delete copy constructor

   IRbDiagMonitorSkeletonCallback( IRbDiagMonitorSkeletonCallback&& ) = delete;                 // delete move constructor

   IRbDiagMonitorSkeletonCallback& operator=( const IRbDiagMonitorSkeletonCallback& ) = delete; // delete copy assignment operator
   IRbDiagMonitorSkeletonCallback& operator=( IRbDiagMonitorSkeletonCallback&& )      = delete; // delete move assignment operator
};

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection
