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
#include "dia_APIPosix.h"

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

// C++ standard library headers
#include <memory>
#include <string>

#if !defined ( __QNXNTO__ )
   #include <gnu/lib-names.h>
#else
   #include <dlfcn.h>
#endif

using namespace ::testing;

namespace dia {

namespace ukernel {

class UTAPIPosix
   : public ::testing::Test
{
public:
   void SetUp() override
   {
      m_posixApi_p = new ukernel::MockAPIPosix();
      ASSERT_NE( nullptr, m_posixApi_p );

      ukernel::MockAPIPosix::setInstance( m_posixApi_p );
   }

   void TearDown() override
   {
      ukernel::MockAPIPosix::deleteInstance();
   }

   MockAPIPosix* m_posixApi_p { nullptr };
};

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call Interface method access.
///
/// Expected result:
///    No return values
TEST_F( UTAPIPosix, access )
{
   // APIPosix::access
   EXPECT_CALL( *m_posixApi_p, access( An<const char*>(), An<int>() ) ).Times( 1 );
   ukernel::access( "/tmp/doesNotExist", 1 );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call Interface method dlopen and dlclose.
///
/// Expected result:
///    No return values but method shall be called
TEST_F( UTAPIPosix, dlopen_dlclose )
{
   // APIPosix::perror
   EXPECT_CALL( *m_posixApi_p, dlopen( An<const char*>(), An<int>() ) ).Times( 1 );
   ukernel::dlopen( "test dlopen", 0U );

   EXPECT_CALL( *m_posixApi_p, dlclose( An<void*>() ) ).Times( 1 );
   ukernel::dlclose( nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTAPIPosix, dlopen_while_apiImpl_p_is_nullptr )
{
   APIPosix::setInstance( nullptr );

   #if !defined ( __QNXNTO__ )
   void* handle_p { ukernel::dlopen( LIBM_SO, RTLD_LAZY ) };
   #else
   void* handle_p { ukernel::dlopen( "libm.so", RTLD_LAZY ) };
   #endif

   ASSERT_NE( nullptr, handle_p );
   ukernel::dlclose( handle_p );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call Interface method dlerror.
///
/// Expected result:
///    No return values
TEST_F( UTAPIPosix, dlerror )
{
   // APIPosix::perror
   EXPECT_CALL( *m_posixApi_p, dlerror() ).Times( 1 );
   ukernel::dlerror();
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call Interface method dlsym.
///
/// Expected result:
///    No return values
TEST_F( UTAPIPosix, dlsym )
{
   // APIPosix::dlsym
   EXPECT_CALL( *m_posixApi_p, dlsym( An<void*>(), An<const char*>() ) ).Times( 1 );
   ukernel::dlsym( nullptr, "test" );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call Interface method clock_nanosleep.
///
/// Expected result:
///    No return values
TEST_F( UTAPIPosix, clock_nanosleep )
{
   struct timespec requestedTime {};
   struct timespec remainingTime {};

   // APIPosix::clock_nanosleep
   EXPECT_CALL( *m_posixApi_p, clock_nanosleep( An<clockid_t>(), An<int>(), An<const struct timespec*>(), An<struct timespec*>() ) ).Times( 1 );
   ukernel::clock_nanosleep( CLOCK_MONOTONIC, 0, &requestedTime, &remainingTime );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call Interface method perror.
///
/// Expected result:
///    No return values
TEST_F( UTAPIPosix, perror )
{
   // APIPosix::perror
   EXPECT_CALL( *m_posixApi_p, perror( An<const char*>() ) ).Times( 1 );
   ukernel::perror( "TEST ERROR" );
}

// ------------------------------------------------------------------------------------------------

// /// Description:
// ///    Call Interface method popen and pclose.
// ///
// /// Expected result:
// ///    No return values
// TEST_F( UTAPIPosix, popen_pclose )
// {
//    std::string const cmdString { "ls *" };

//    // APIPosix::popen
//    EXPECT_CALL( *m_posixApi_p, popen( An<const char*>(), An<const char*>() ) ).WillRepeatedly( Return( nullptr ) );
//    FILE* cmdPipe { ukernel::popen( cmdString.c_str(), "r" ) };

//    EXPECT_EQ( nullptr, cmdPipe );

//    // APIPosix::pclose
//    EXPECT_CALL( *m_posixApi_p, pclose( An<FILE*>() ) ).Times( 1 );
//    ukernel::pclose( cmdPipe );
// }

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call Interface method strpbrk.
///
/// Expected result:
///    No return values
TEST_F( UTAPIPosix, strpbrk )
{
   const char* str1 { "This is a test" };
   const char* str2 { "T" };

   // APIPosix::strpbrk
   EXPECT_CALL( *m_posixApi_p, strpbrk( An<const char*>(), An<const char*>() ) ).Times( 1 );
   ukernel::strpbrk( str1, str2 );
}

// ------------------------------------------------------------------------------------------------

/// Coverage of ukernel::pclose().
TEST_F( UTAPIPosix, pclose_1 )
{
   // APIPosix::pclose
   EXPECT_CALL( *m_posixApi_p, pclose( An<FILE*>() ) ).Times( 1 );
   ukernel::pclose( nullptr );
}

// ------------------------------------------------------------------------------------------------

/// Open a file with ::popen and close it with ukernel::pclose while ApiPosix::getInstance() returns nullptr.
/// ukernel::pclose() calls ::pclose() in this case.
/// Hint: ukernel::popen is commented out as a part of solving [DIA] SCA: CERT ENV33-C
TEST_F( UTAPIPosix, pclose_apiImpl_p_is_nullptr )
{
   APIPosix::setInstance( nullptr );
   FILE* handle_p { ::popen( "ls *", "r" ) };

   ASSERT_NE( nullptr, handle_p );
   ukernel::pclose( handle_p );
}

// ------------------------------------------------------------------------------------------------

/// This test is to cover fgets() when ApiPosix::getInstance() returns no nullptr
TEST_F( UTAPIPosix, fgets )
{
   std::string const cmdString { "ls *" };
   char              s[100] {};
   int               count { 100 };
   char              fgetsReturnString[] { "test" };
   FILE*             stream { ::popen( cmdString.c_str(), "r" ) };;

   EXPECT_CALL( *m_posixApi_p, fgets( An<char*>(), An<int>(), An<FILE*>() ) ).WillRepeatedly( Return( fgetsReturnString ) );
   char* res { ukernel::fgets( s, count, stream ) };

   EXPECT_STREQ( fgetsReturnString, res );
}

// ------------------------------------------------------------------------------------------------

/// This test is to cover fgets() when ApiPosix::getInstance() returns a nullptr
TEST_F( UTAPIPosix, fgets_WhileApiPosixIsNullptr )
{
   std::string const cmdString { "ls *" };
   char              s[100] {};
   int               count { 100 };
   FILE*             stream { ::popen( cmdString.c_str(), "r" ) };;

   APIPosix::setInstance( nullptr );

   char* resultString { ukernel::fgets( s, count, stream ) };

   ASSERT_NE( nullptr, resultString );
   EXPECT_STRNE( "", resultString );
}

// ------------------------------------------------------------------------------------------------

/// This test is to cover fgets() when ApiPosix::getInstance() returns a nullptr and ::fgets() returns a nullptr
/// because the count parameter is 0
TEST_F( UTAPIPosix, fgets_WhileApiPosixIsNullptrReturnNullptr )
{
   std::string const cmdString { "ls *" };
   char              s[100] {};
   FILE*             stream { ::popen( cmdString.c_str(), "r" ) };;

   APIPosix::setInstance( nullptr );

   char* resultString { ukernel::fgets( s, 0, stream ) };

   EXPECT_EQ( nullptr, resultString );
}

} // namespace ukernel

} // namespace dia
