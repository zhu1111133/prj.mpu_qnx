/**
 * \file
 *
 * \brief     runs all unit tests
 *
 * \details   Dummy Dependencies:
 *            This file includes all dummy dependencies for the unit tests
 *            of the different plugins, kernel etc.
 *            Further there is a call for each dummy dependency function in the
 *            'main' function.
 *            These dummy dependencies are necessary to force the linker linking
 *            the utest libs. The googletest macro magic seems to register a test
 *            via global variables in the TEST or TEST_F macro. Without dummy
 *            dependencies the utest libs will not be linked and therefore the global
 *            registration process will not be done. As a result the test will not
 *            performed. If you extend the unittests, take care that you have a dummy
 *            dependency function in each new module which will be called in the same
 *            way like the existing pattern.
 *
 *            Initialize Mocks:
 *            In the past the define __DIA_UNIT_TESTING__ was used to compile either the
 *            production code version of 'getInstanceOf...' functions and similar or the
 *            mock version for the unit tests.
 *            Nowadays these factory methods makes usage of a function pointer. The default
 *            value of these function pointer is set to the production code version of the
 *            factory method. To use the mock version in unit tests a call of 'initializeMocks_...'
 *            is necessary.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */
#include <iostream>
#include <gtest/gtest.h>
#include <dia_MockInitialize_ukernel.h>
#include <dia_MockInitialize_props.h>
#include <dia_MockInitialize_engine.h>
#include <dia_MockInitialize_udd.h>
#include <dia_Logger.h>
#include <dia_AdapterLoggerDefault.h>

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

   testing::InitGoogleTest( &ac, av );

   // run tests
   return RUN_ALL_TESTS();
}
