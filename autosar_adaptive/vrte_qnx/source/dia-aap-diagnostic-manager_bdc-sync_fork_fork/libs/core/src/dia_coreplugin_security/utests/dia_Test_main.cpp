/**
 * \file
 *
 * \brief     runs all unit tests
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include <iostream>
#include <gtest/gtest.h>

#include <dia_MockInitialize_ukernel.h>
#include <dia_MockInitialize_persistence.h>
#include <dia_MockInitialize_security.h>

#include "dia_Logger.h"
#include "dia_AdapterLoggerDefault.h"

int main( int ac, char* av[] )
{
   std::cout << "Buildtime: " << __DATE__ << " @ " << __TIME__ << std::endl;

   dia::ukernel::Logger::setLoggerInstance( std::make_shared<dia::ukernel::AdapterLoggerDefault>( "TraceAdapterDefault" ) );
   dia::ukernel::Logger::setLoggerMode( true );
   dia::ukernel::Logger::setLogLevel( dia::ukernel::LogLevel::Debug );

   dia::ukernel::initializeMocks_ukernel();
   dia::persistence::initializeMocks_persistence();
   dia::security::initializeMocks_security();

   testing::InitGoogleTest( &ac, av );

   // run tests
   return RUN_ALL_TESTS();
}
