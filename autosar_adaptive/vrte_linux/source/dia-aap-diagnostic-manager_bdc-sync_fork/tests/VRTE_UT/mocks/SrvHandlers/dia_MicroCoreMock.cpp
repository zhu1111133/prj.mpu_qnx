/*!
 * \file    dia_MicroCore.cpp
 *
 * \class   MicroCore
 *
 * \brief  	Mock for MicroCore Class implementation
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

#include "dia_MicroCore.h"


namespace dia {
namespace ukernel{

MicroCore* MicroCore::mpInstance = 0;

std::string  MicroCore::mConfigFilePath{"dummypath"};
bool MicroCore::mConfigFilePathAvailable{ true };

MicroCore* getInstanceOfMicroCore ( ){
	return MicroCore::getInstance();
}


MicroCore* MicroCore::getInstance ( ){
	if ( !mpInstance )
	{
	  mpInstance = new MicroCore();
	}

	return mpInstance;
}

MicroCore* createInstanceOfMicroCore(Factory& f_Factory) {
    Factory::mpInstance = std::make_shared<Factory>(f_Factory);
    return MicroCore::getInstance();
}

bool MicroCore::evaluateCommandLineArguments( int /* argc */, char**  /*argv*/ )
{
   return true;
}

}
}



