/*!
 * \file       dia_Test_main.cpp
 *
 * \brief      Entry point for all ROE UTs
 *
 * \details    Entry point for all ROE UTs
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#include <iostream>
#include <gtest/gtest.h>

#include <dia_Logger.h>
#include <dia_AdapterLoggerDefault.h>

#include <dia_MockInitialize_roe.h>
#include <dia_MockInitialize_ukernel.h>
#include <dia_MockInitialize_props.h>
#include <dia_MockInitialize_engine.h>
#include <dia_MockInitialize_udd.h>
#include <dia_MockInitialize_dem.h>
#include <dia_MockInitialize_DoIP.h>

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
   dia::udd::initializeMocks_udd();
   dia::roe::initializeMocks_roe();
   dia::dem::initializeMocks_dem();
   dia::doip::initializeMocks_DoIP();

   testing::InitGoogleTest( &ac, av );

   // run tests
   return RUN_ALL_TESTS();
}
