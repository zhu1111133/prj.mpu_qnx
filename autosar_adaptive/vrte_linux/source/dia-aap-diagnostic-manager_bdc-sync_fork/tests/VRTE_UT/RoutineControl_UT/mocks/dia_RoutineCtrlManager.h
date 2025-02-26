/*
 * dia_RoutineCtrlManager.h
 *
 *  Created on: Nov 5, 2020
 *      Author: LIH2KOR
 */

#ifndef TESTS_VRTE_UT_ROUTINECONTROL_UT_MOCKS_DIA_ROUTINECTRLMANAGER_H_
#define TESTS_VRTE_UT_ROUTINECONTROL_UT_MOCKS_DIA_ROUTINECTRLMANAGER_H_


#include <dia_routines.h>
#include <dia_Routine.h>
#include <gmock/gmock.h>

namespace dia {

namespace routines {

class RoutineCtrlManager
{
public:
   static RoutineCtrlManager* getInstance()
   {
      if( mpInstance == nullptr )
      {
         mpInstance = new RoutineCtrlManager();
      }

      return mpInstance;
   }

   //! class destructor
   virtual ~RoutineCtrlManager()
   {
   }

   static RoutineCtrlManager* mpInstance;

   MOCK_METHOD1( addRoutine, tDiaResult( std::shared_ptr<dia::routines::Routine> pRoutine ) );
   MOCK_METHOD1( vOnRoutineUpdate, void (dia::routines::Routine& routine) );
   MOCK_METHOD1( vOnRoutineCanceled, void (dia::routines::Routine& routine) );
};
RoutineCtrlManager* getInstanceOfRoutineControlManager();

} //namespace routines

} //namespace dia


#endif /* TESTS_VRTE_UT_ROUTINECONTROL_UT_MOCKS_DIA_ROUTINECTRLMANAGER_H_ */
