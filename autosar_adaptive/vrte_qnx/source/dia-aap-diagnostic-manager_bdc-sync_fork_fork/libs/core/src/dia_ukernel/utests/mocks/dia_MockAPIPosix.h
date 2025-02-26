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
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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

   MOCK_METHOD( FILE*, popen, ( const char*, const char* ), ( override ) );
   MOCK_METHOD( int, pclose, ( FILE* ), ( override ) );
   MOCK_METHOD( void, perror, ( const char* ), ( override ) );

   MOCK_METHOD( void*, dlopen, ( const char*, int ), ( override ) );
   MOCK_METHOD( int, dlclose, ( void* ), ( override ) );
   MOCK_METHOD( void*, dlsym, ( void*, const char* ), ( override ) );
   MOCK_METHOD( char*, dlerror, ( ), ( override ) );

   MOCK_METHOD( char*, fgets, ( char*, int, FILE* ), ( override ) );
   MOCK_METHOD( char*, strpbrk, ( const char*, const char* ), ( override ) );

   MOCK_METHOD( int, access, ( const char*, int ), ( override ) );
   MOCK_METHOD( int, clock_nanosleep, ( clockid_t, int, const struct timespec*, struct timespec* ), ( override ) );
};

}

}

#endif /* DIA_UCORE_MOCK_API_POSIX_H_ */
