/*!
 * \file
 *
 * \brief      UT for APIPosix Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 */
// C++ standard library headers
#include <memory>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

// project headers
#include "dia_MockAPIPosix.h"

using namespace ::testing;

namespace dia {

namespace ukernel {

class UTAPIPosix
   : public ::testing::Test
{
public:
   void SetUp() override
   {
   }
   void TearDown() override
   {
   }
};

/// Description:
///    Call Interface methods to satisfy code coverage.
///
/// Expected result:
///    No return values
TEST_F( UTAPIPosix, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   std::string const cmdString { "ls *" };
   FILE*             cmdPipe { ukernel::popen( cmdString.c_str(), "r" ) };

   EXPECT_NE( nullptr, cmdPipe );
   ukernel::pclose( cmdPipe );

   ukernel::dlsym( nullptr, "test" );

   perror( "TEST ERROR" );

   char  s[100];
   int   count { 100 };
   FILE* stream { ukernel::popen( cmdString.c_str(), "r" ) };;

   ukernel::fgets( s, count, stream );

   const char* str1 { "This is a test" };
   const char* str2 { "T" };

   ukernel::strpbrk( str1, str2 );

   ukernel::access( "/tmp/doesNotExist", 1 );

   MockAPIPosix* pPosixAPI { new ukernel::MockAPIPosix() };

   ukernel::MockAPIPosix::setInstance( pPosixAPI );

   // APIPosix::popen
   EXPECT_CALL( *pPosixAPI, popen( An<const char*>(), An<const char*>() ) ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( *pPosixAPI, pclose( An<FILE*>() ) ).Times( 1 );
   cmdPipe = ukernel::popen( cmdString.c_str(), "r" );
   EXPECT_EQ( nullptr, cmdPipe );
   ukernel::pclose( cmdPipe );

   // APIPosix::perror
   EXPECT_CALL( *pPosixAPI, perror( An<const char*>() ) ).Times( 1 );
   ukernel::perror( "TEST ERROR" );

   // APIPosix::fgets
   EXPECT_CALL( *pPosixAPI, fgets( An<char*>(), An<int>(), An<FILE*>() ) ).Times( 1 );
   ukernel::fgets( s, count, stream );

   // APIPosix::strpbrk
   EXPECT_CALL( *pPosixAPI, strpbrk( An<const char*>(), An<const char*>() ) ).Times( 1 );
   ukernel::strpbrk( str1, str2 );

   // APIPosix::access
   EXPECT_CALL( *pPosixAPI, access( An<const char*>(), An<int>() ) ).Times( 1 );
   ukernel::access( "/tmp/doesNotExist", 1 );


   ukernel::MockAPIPosix::deleteInstance();
}

} // namespace ukernel

} // namespace dia
