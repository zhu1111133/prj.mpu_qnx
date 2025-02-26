/*!
 * \file
 *
 * \brief      Mock for system functions
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_MOCK_API_POSIX_H_
#define DIA_UCORE_MOCK_API_POSIX_H_

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_APIPosix.h>

namespace dia {

namespace ukernel {

class MockAPIPosix
   : public APIPosix
{
public:
   MockAPIPosix()
   {
   }

   virtual ~MockAPIPosix()
   {
   }

   MOCK_METHOD2( popen, FILE * ( const char* command, const char* mode ) );
   MOCK_METHOD1( pclose, int (FILE * stream) );
   MOCK_METHOD1( perror, void (const char* message) );

   MOCK_METHOD2( dlopen, void* ( const char* filen, int mode ) );
   MOCK_METHOD1( dlclose, int (void* handle) );
   MOCK_METHOD2( dlsym, void* ( void* f_handle, const char* name ) );
   MOCK_METHOD0( dlerror, char* ( ) );

   MOCK_METHOD3( fgets, char* ( char* str, int num, FILE * stream ) );
   MOCK_METHOD2( strpbrk, char* ( const char* string, const char* stopset ) );

   MOCK_METHOD2( access, int ( const char* f_Pathname, int f_Mode ) );
   MOCK_METHOD2( nanosleep, int( const struct timespec* f_req_p, struct timespec* f_rem_p ) );
};

}

}

#endif /* DIA_UCORE_MOCK_API_POSIX_H_ */
