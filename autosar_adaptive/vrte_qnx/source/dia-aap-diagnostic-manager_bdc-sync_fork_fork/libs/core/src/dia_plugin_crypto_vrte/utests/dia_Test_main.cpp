/*!
 * \file
 *
 * \brief      runs all unit tests of dia_plugin_crypto_vrte
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_plugin_crypto_vrte_UT
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_Logger.h"
#include "dia_AdapterLoggerDefault.h"

// 3rd library headers
#include <gtest/gtest.h>

// C++ standard library headers
#include <iostream>

int main( int ac, char* av[] )
{
   std::cout << "Buildtime: " << __DATE__ << " @ " << __TIME__ << std::endl;

   dia::ukernel::Logger::setLoggerInstance( std::make_shared<dia::ukernel::AdapterLoggerDefault>( "TraceAdapterDefault" ) );
   dia::ukernel::Logger::setLoggerMode( true );
   dia::ukernel::Logger::setLogLevel( dia::ukernel::LogLevel::Debug );

   testing::InitGoogleTest( &ac, av );

   // run tests
   return RUN_ALL_TESTS();
}
