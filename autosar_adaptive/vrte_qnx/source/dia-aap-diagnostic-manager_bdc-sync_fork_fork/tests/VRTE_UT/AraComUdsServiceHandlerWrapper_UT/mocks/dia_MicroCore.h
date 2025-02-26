/*!
 * \file    dia_MicroCore.h
 *
 * \class   MicroCore
 *
 * \brief      Mock for MicroCore Class header
 *
 * \ingroup  mock
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef TESTS_VRTE_UT_ARACOMUDSSERVICEHANDLERWRAPPER_UT_MOCKS_DIA_MICROCORE_H_INCLUDED
#define TESTS_VRTE_UT_ARACOMUDSSERVICEHANDLERWRAPPER_UT_MOCKS_DIA_MICROCORE_H_INCLUDED

#ifndef MICROCORE_MOCK_H_
#define MICROCORE_MOCK_H_

#include "dia_Factory.h"
#include "dia_Event.h"
#include <gmock/gmock.h>
namespace dia {

namespace ukernel {

extern bool isMicrocoreReturnsNull;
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

   static bool evaluateCommandLineArguments( int argc, char** argv );

   static MicroCore*               mpInstance;
   static std::vector<std::string> mArgv;

   static std::string mConfigFilePath;
   static bool        mConfigFilePathAvailable;

   static MicroCore* getInstance()
   {
      if( true == isMicrocoreReturnsNull )
      {
         return nullptr;
      }
      else
      {
         if( nullptr == mpInstance )
         {
            mpInstance = new MicroCore();
         }

         return mpInstance;
      }
   }

   MOCK_METHOD1( postEvent, tDiaResult( std::shared_ptr<dia::ukernel::Event>& f_pEvent ) );
};
MicroCore* getInstanceOfMicroCore();

}

}


#endif /* MICROCORE_MOCK_H_ */


#endif // TESTS_VRTE_UT_ARACOMUDSSERVICEHANDLERWRAPPER_UT_MOCKS_DIA_MICROCORE_H_INCLUDED
