/*!
 * \file
 *
 * \brief      MOCK for MicroCore
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mock
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef MICROCORE_MOCK_H_
#define MICROCORE_MOCK_H_

#include "dia_Factory.h"
#include <dia_uCoreFSM.h>

namespace dia {

namespace ukernel {

// fwd
class ApplicationStateManagementAdapter;
class Event;

class MicroCore
{
public:
   MicroCore()
   {
   }

   virtual ~MicroCore()
   {
   }

   virtual void join()
   {
   }

   void acceptEvent( dia_uCoreFSM::FsmEvent, void* )
   {
      DIA_TR_INF( "Mock of acceptEvent called" );
      ++m_NumberOfAcceptEventCalled;
   }

   tDiaResult postEvent( std::shared_ptr<Event>& )
   {
      DIA_TR_INF( "Mock of postEvent called" );
      ++m_NumberOfPostEventCalled;

      return DIA_SUCCESS;
   }

   static MicroCore* getInstance();

   std::shared_ptr<Factory> getFactory( void )
   {
      return Factory::getInstance();
   }

   static bool evaluateCommandLineArguments( int argc, char** argv );

   static MicroCore* mpInstance;

   static std::string              mConfigFilePath;
   static bool                     mConfigFilePathAvailable;
   static std::vector<std::string> mArgv;

   static std::unique_ptr<ApplicationStateManagementAdapter> m_pAppStateAdapter;

   static void resetMockVariables()
   {
      m_NumberOfAcceptEventCalled = 0;
      m_NumberOfPostEventCalled   = 0;
   }

   static uint16_t m_NumberOfAcceptEventCalled;
   static uint16_t m_NumberOfPostEventCalled;
};

MicroCore* getInstanceOfMicroCore();
MicroCore* createInstanceOfMicroCore( Factory& f_Factory );

} // namespace ukernel

} // namespace dia


#endif /* MICROCORE_MOCK_H_ */
