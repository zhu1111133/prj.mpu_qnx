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
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_MockAPIPosix.h"

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

// C++ standard library headers
#include <memory>
#include <string>


using namespace ::testing;

namespace dia {

namespace ukernel {

class UTAPIPosixNoInstance
   : public ::testing::Test
{
public:
   void SetUp() override
   {
      m_posixApi_p = new ukernel::MockAPIPosix();
      ASSERT_NE( nullptr, m_posixApi_p );
   }

   void TearDown() override
   {
      delete m_posixApi_p;
      m_posixApi_p = nullptr;
   }

   MockAPIPosix* m_posixApi_p { nullptr };
};

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call Interface method access.
///
/// Expected result:
///    No return values
TEST_F( UTAPIPosixNoInstance, access )
{
   // APIPosix::access
   ukernel::access( "/tmp/doesNotExist", 1 );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call Interface method dlerror.
///
/// Expected result:
///    No return values
TEST_F( UTAPIPosixNoInstance, dlerror )
{
   // APIPosix::perror
   ukernel::dlerror();
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call Interface method dlsym.
///
/// Expected result:
///    No return values
TEST_F( UTAPIPosixNoInstance, dlsym )
{
   // APIPosix::dlsym
   ukernel::dlsym( nullptr, "test" );
}

// ------------------------------------------------------------------------------------------------
//  **************Commenting as a part of solving [DIA] SCA: CERT ENV33-C**************/
/// Description:
///    Call Interface method fgets.
///
/// Expected result:
///    No return values
// TEST_F( UTAPIPosixNoInstance, fgets )
// {
//    std::string const cmdString { "ls *" };
//    char              s[100];
//    int               count { 100 };

//    EXPECT_CALL( *m_posixApi_p, popen( An<const char*>(), An<const char*>() ) ).WillRepeatedly( Return( nullptr ) );
//    FILE* stream { ukernel::popen( cmdString.c_str(), "r" ) };;

//    // APIPosix::fgets
//    ukernel::fgets( s, count, stream );
// }

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call Interface method clock_nanosleep.
///
/// Expected result:
///    No return values
TEST_F( UTAPIPosixNoInstance, clock_nanosleep )
{
   struct timespec requestedTime {};
   struct timespec remainingTime {};

   // APIPosix::clock_nanosleep
   ukernel::clock_nanosleep( CLOCK_MONOTONIC, 0, &requestedTime, &remainingTime );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call Interface method perror.
///
/// Expected result:
///    No return values
TEST_F( UTAPIPosixNoInstance, perror )
{
   // APIPosix::perror
   ukernel::perror( "TEST ERROR" );
}

// ------------------------------------------------------------------------------------------------
//  Commenting as a part of solving [DIA] SCA: CERT ENV33-C
/// Description:
///    Call Interface method popen and pclose.
///
/// Expected result:
///    No return values
// TEST_F( UTAPIPosixNoInstance, popen_pclose )
// {
//    std::string const cmdString { "ls *" };

//    // APIPosix::popen
//    FILE* cmdPipe { ukernel::popen( cmdString.c_str(), "r" ) };

//    EXPECT_NE( nullptr, cmdPipe );

//    // APIPosix::pclose
//    ukernel::pclose( cmdPipe );
// }

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call Interface method strpbrk.
///
/// Expected result:
///    No return values
TEST_F( UTAPIPosixNoInstance, strpbrk )
{
   const char* str1 { "This is a test" };
   const char* str2 { "T" };

   // APIPosix::strpbrk
   ukernel::strpbrk( str1, str2 );
}

} // namespace ukernel

} // namespace dia
