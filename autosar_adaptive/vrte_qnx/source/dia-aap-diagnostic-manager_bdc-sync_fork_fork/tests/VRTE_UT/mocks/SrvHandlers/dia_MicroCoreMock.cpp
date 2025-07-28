//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "dia_MicroCore.h"


namespace dia {

namespace ukernel {

MicroCore* MicroCore::mpInstance = 0;

std::string              MicroCore::mConfigFilePath { "dummypath" };
bool                     MicroCore::mConfigFilePathAvailable { true };
bool                     MicroCore::isReturnNullPtrForCreateInstance { false };
bool                     MicroCore::resultOfEvaluateCommandLineArguments { true };
std::vector<std::string> MicroCore::mArgv;

MicroCore* getInstanceOfMicroCore()
{
   return MicroCore::getInstance();
}

MicroCore* MicroCore::getInstance()
{
   if( !mpInstance )
   {
      mpInstance = new MicroCore();
   }

   return mpInstance;
}

MicroCore* createInstanceOfMicroCore( Factory& f_Factory )
{
   if( MicroCore::isReturnNullPtrForCreateInstance == true )
   {
      return nullptr;
   }
   Factory::mpInstance = std::make_shared<Factory>( f_Factory );

   return MicroCore::getInstance();
}

bool MicroCore::evaluateCommandLineArguments( int /* argc */, char**  /*argv*/ )
{
   return resultOfEvaluateCommandLineArguments;
}

}

}
