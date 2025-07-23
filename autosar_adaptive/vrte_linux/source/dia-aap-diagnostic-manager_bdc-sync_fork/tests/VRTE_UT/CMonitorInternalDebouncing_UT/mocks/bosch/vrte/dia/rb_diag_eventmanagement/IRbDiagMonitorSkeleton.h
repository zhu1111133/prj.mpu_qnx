#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_IRBDIAGMONITORSKELETON_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_IRBDIAGMONITORSKELETON_H_

#include <bosch/vrte/dia/rb_diag_eventmanagement/IRbDiagMonitorSkeletonCallback.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagErrc.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagMonitorAction.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/ERbDiagEventStatus.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

class IRbDiagMonitorSkeleton
{
public:
   virtual ~IRbDiagMonitorSkeleton()
   {
   }

   virtual void offer( IRbDiagMonitorSkeletonCallback& f_initMonitor ) = 0;
   virtual void stopOffer()                                            = 0;

   MOCK_METHOD1( reportMonitorAction, ERbDiagErrc( ERbDiagMonitorAction ) );

   /// Called when the event status has changed and also before offer()
   /// @param f_newStatus The new event status
   MOCK_METHOD1( updateEventStatus, void( ERbDiagEventStatus ) );
};

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection
