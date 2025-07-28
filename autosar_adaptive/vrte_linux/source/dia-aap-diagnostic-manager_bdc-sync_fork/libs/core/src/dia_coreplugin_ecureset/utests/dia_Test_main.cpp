/*!
 * \file
 *
 * \brief      runs all unit tests of dia_coreplugin_ecureset
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 * \copyright  (c) 2019-2020 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_MockInitialize_ukernel.h"
#include "dia_MockInitialize_engine.h"
#include "dia_MockInitialize_props.h"
#include "dia_MockInitialize_udd.h"
#include "dia_MockInitialize_DoIP.h"
#include "dia_MockInitialize_ecureset.h"
#include <dia_Logger.h>
#include <dia_AdapterLoggerDefault.h>
#include <gtest/gtest.h>
#include <iostream>

int main( int ac, char* av[] )
{
   std::cout << "Buildtime: " << __DATE__ << " @ " << __TIME__ << std::endl;

   dia::ukernel::Logger::createLogger( "rb-dm" );
   dia::ukernel::Logger::setLoggerInstance( std::make_shared<dia::ukernel::AdapterLoggerDefault>( "TraceAdapterDefault" ) );
   dia::ukernel::Logger::setLoggerMode( true );
   dia::ukernel::Logger::setLogLevel( dia::ukernel::LogLevel::Debug );

   dia::engine::initializeMocks_engine();
   dia::props::initializeMocks_props();
   dia::ukernel::initializeMocks_ukernel();
   dia::udd::initializeMocks_udd();
   dia::doip::initializeMocks_DoIP();
   dia::ecureset::initializeMocks_ecureset();

   testing::InitGoogleTest( &ac, av );

   // run tests
   return RUN_ALL_TESTS();
}
