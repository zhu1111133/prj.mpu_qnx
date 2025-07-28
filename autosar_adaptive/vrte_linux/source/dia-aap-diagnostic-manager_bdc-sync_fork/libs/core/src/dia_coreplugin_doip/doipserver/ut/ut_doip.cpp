/*!
 * \file
 *
 * \brief      main for unittests of doip
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include <string>


int main( int argc, char** argv )
{
   for( int i = 1; i < argc; ++i )
   {
      printf( "arg %2d = %s\n", i, argv[i] );
   }
   //   testing::InitGoogleTest(&argc, argv);
   testing::InitGoogleMock( &argc, argv );

   return RUN_ALL_TESTS();
}
