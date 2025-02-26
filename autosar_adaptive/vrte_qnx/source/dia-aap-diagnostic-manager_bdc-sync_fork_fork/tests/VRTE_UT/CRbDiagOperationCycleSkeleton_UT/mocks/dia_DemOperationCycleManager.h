/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef __INCLUDED_DIA_DEM_OPERATION_CYCLE_MANAGER__
#define __INCLUDED_DIA_DEM_OPERATION_CYCLE_MANAGER__

#include <dia_core.h>

#include <dia_DemOperationCycle.h>
#include <dia_IDemOperationCycleManager.h>
#include <dia_IDemOperationCycleListener.h>

#include "gmock/gmock.h"

namespace dia {

namespace dem {

class DemOperationCycleManager
   : public IDemOperationCycleManager
{
public:
   MOCK_METHOD1( addOperationCycle, tDiaResult( std::shared_ptr<dem::DemOperationCycle> /*f_operationCycle_sp*/ ) );

   tDiaResult removeOperationCycle( const UID /*f_uid*/ )
   {
      return DIA_SUCCESS;
   }

   MOCK_METHOD1( operationCycleStart, void (Notify const /*f_kindOfNotify*/) );

   MOCK_METHOD2( operationCycleStart, tDiaResult( const dia::UID /*f_uid*/, Notify const /*f_kindOfNotify*/ ) );

   MOCK_METHOD2( operationCycleEnd, tDiaResult( const dia::UID /*f_uid*/, Notify const /*f_notifyMe*/ ) );

   MOCK_METHOD1( addListener, tDiaResult( IDemOperationCycleListener* /*f_listener_p*/ ) );

   MOCK_METHOD1( removeListener, tDiaResult( IDemOperationCycleListener* /*f_listener_p*/ ) );

   MOCK_METHOD1( setOperationCycleActive, void ( const UID /*f_uid*/ ) );

   bool isSetupDoneForOperationCycle( const UID /*f_uid*/ )
   {
      return true;
   }

   bool isOperationCycleActive( const UID /*f_uid*/ )
   {
      return true;
   }

   size_t getNumberOfOperationCycles() const
   {
      return 1U;
   }

   DemOperationCycleManager()
   {
   }

   ~DemOperationCycleManager() override
   {
   }

   tDiaResult tearDown();

   static constexpr uint8_t m_startOperationCycleID = 0U;    //!< Identifier for Start of Operation Cycle
   static constexpr uint8_t m_endOperationCycleID   = 1U;    //!< Identifier for End of Operation Cycle

   static DemOperationCycleManager* mpInstance;
   static DemOperationCycleManager* getInstance()
   {
      if( nullptr == mpInstance )
      {
         mpInstance = new DemOperationCycleManager();
      }

      return mpInstance;
   }

   static void deleteInstance()
   {
      delete mpInstance;
      mpInstance = nullptr;
   }
};

DemOperationCycleManager* getInstanceOfDemOperationCycleManager();
void releaseInstanceOfDemOperationCycleManager();

} // namespace dem

} // namespace dia

#endif // include protection
