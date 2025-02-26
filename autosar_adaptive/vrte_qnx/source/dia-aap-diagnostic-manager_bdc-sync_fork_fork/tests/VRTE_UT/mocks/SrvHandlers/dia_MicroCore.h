//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_SRVHANDLERS_DIA_MICROCORE_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_SRVHANDLERS_DIA_MICROCORE_H_INCLUDED

#include "dia_Factory.h"

namespace dia {

namespace ukernel {

class ApplicationStateManagementAdapter;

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

   static MicroCore* getInstance();

   std::shared_ptr<Factory> getFactory( void )
   {
      return Factory::getInstance();
   }

   static bool evaluateCommandLineArguments( int argc, char** argv );

   static std::vector<std::string>& getCmdLineArguments()
   {
      return mArgv;
   }

   static MicroCore*               mpInstance;
   static std::vector<std::string> mArgv;

   static std::string mConfigFilePath;
   static bool        mConfigFilePathAvailable;

   static std::unique_ptr<ApplicationStateManagementAdapter> m_pAppStateAdapter;
   static bool                                               isReturnNullPtrForCreateInstance;
   static bool                                               resultOfEvaluateCommandLineArguments;
};

MicroCore* getInstanceOfMicroCore();
MicroCore* createInstanceOfMicroCore( Factory& f_Factory );

}

}

#endif // TESTS_VRTE_UT_MOCKS_SRVHANDLERS_DIA_MICROCORE_H_INCLUDED
