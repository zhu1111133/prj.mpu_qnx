#ifndef __INCLUDED_DIA_DEM_OPERATION_CYCLE__
#define __INCLUDED_DIA_DEM_OPERATION_CYCLE__

#include <dia_core.h>
#include <dia_IDemOperationCycle.h>
#include "gmock/gmock.h"
namespace dia {

namespace dem {

class DemOperationCycle
   : public IDemOperationCycle
{
public:
   DemOperationCycle( const std::string& f_name, const bool f_autoStart = false, const bool f_autoEnd = false )
      : m_autoStart( f_autoStart ),
        m_autoEnd( f_autoEnd )
   {
      int i;

      if( sscanf( f_name.c_str(), "%d", &i ) == 1 )
      {
         m_uid = (uint32_t) i;
      }
   }

   DemOperationCycle( const int f_Id, const bool f_autoStart = false, const bool f_autoEnd = false )
      : m_autoStart( f_autoStart ),
        m_autoEnd( f_autoEnd )
   {
      m_uid = (uint32_t) f_Id;
   }

   virtual ~DemOperationCycle()
   {
   }

   tDiaResult operationCycleStart()
   {
      m_cycleIsActive = true;return DIA_SUCCESS;
   }

   tDiaResult operationCycleEnd()
   {
      m_cycleIsActive = false;return DIA_SUCCESS;
   }

   bool operationCycleIsActive() const
   {
      return m_cycleIsActive;
   }

   bool isAutoStarted() const
   {
      return m_autoStart;
   }

   bool isAutoEnded() const
   {
      return m_autoEnd;
   }

   tDiaResult setup()
   {
      return DIA_SUCCESS;
   }

   tDiaResult shutdown()
   {
      return DIA_SUCCESS;
   }

   UID getUID() const
   {
      return m_uid;
   }

   bool m_cycleIsActive = false; //!< Provides information about the state of this operation cycle (true if operation cycle is started)
   bool m_autoStart     = false; //!< Should this operation cycle start automatically
   bool m_autoEnd       = false; //!< Should this operation cycle end automatically
   UID  m_uid           = 0;
};

} // end namespace dem

} // end namespace dia

#endif // include protection
