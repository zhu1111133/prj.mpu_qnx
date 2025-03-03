#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_IRBDIAGMONITORSKELETON_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_IRBDIAGMONITORSKELETON_H_

#include <bosch/vrte/dia/rb_diag_eventmanagement/IRbDiagMonitorSkeletonCallback.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagErrc.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagEventStatus.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagMonitorAction.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

class IRbDiagMonitorSkeleton
{
public:
   virtual ~IRbDiagMonitorSkeleton() noexcept = default;

   virtual void offer( IRbDiagMonitorSkeletonCallback& f_callback )         = 0;
   virtual void stopOffer()                                                 = 0;
   virtual ERbDiagErrc reportMonitorAction( ERbDiagMonitorAction f_action ) = 0;

   /// Called when the event status has changed and also before offer()
   /// @param f_newStatus The new event status
   virtual void updateEventStatus( ERbDiagEventStatus f_newStatus ) = 0;

   IRbDiagMonitorSkeleton() = default;                                          // delete default constructor

   IRbDiagMonitorSkeleton( const IRbDiagMonitorSkeleton& ) = delete;            // delete copy constructor

   IRbDiagMonitorSkeleton( IRbDiagMonitorSkeleton&& ) = delete;                 // delete move constructor

   IRbDiagMonitorSkeleton& operator=( const IRbDiagMonitorSkeleton& ) = delete; // delete copy assignment operator
   IRbDiagMonitorSkeleton& operator=( IRbDiagMonitorSkeleton&& )      = delete; // delete move assignment operator
};

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif
