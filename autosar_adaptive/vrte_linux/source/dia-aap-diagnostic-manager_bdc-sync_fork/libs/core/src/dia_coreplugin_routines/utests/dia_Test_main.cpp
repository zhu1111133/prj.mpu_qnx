/**
 * \file
 *
 * \brief     runs all unit tests
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines_UT
 *
 * \copyright  (c) 2019-2020 Robert Bosch GmbH. All rights reserved.
 */
#include <iostream>
#include <gtest/gtest.h>

#include <dia_MockInitialize_ukernel.h>
#include <dia_MockInitialize_props.h>
#include <dia_MockInitialize_engine.h>
#include <dia_MockInitialize_routines.h>

#include "dia_Logger.h"
#include "dia_AdapterLoggerDefault.h"

int main( int ac, char* av[] )
{
   std::cout << "Buildtime: " << __DATE__ << " @ " << __TIME__ << std::endl;

   dia::ukernel::Logger::createLogger( "rb-dm" );
   dia::ukernel::Logger::setLoggerInstance( std::make_shared<dia::ukernel::AdapterLoggerDefault>( "TraceAdapterDefault" ) );
   dia::ukernel::Logger::setLoggerMode( true );
   dia::ukernel::Logger::setLogLevel( dia::ukernel::LogLevel::Debug );

   dia::ukernel::initializeMocks_ukernel();
   dia::props::initializeMocks_props();
   dia::engine::initializeMocks_engine();

   dia::routines::initializeMocks_routines();

   testing::InitGoogleTest( &ac, av );

   // run tests
   return RUN_ALL_TESTS();
}
