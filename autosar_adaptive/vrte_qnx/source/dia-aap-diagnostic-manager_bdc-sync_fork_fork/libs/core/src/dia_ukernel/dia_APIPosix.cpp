/*!
 * \file
 *
 * \brief      API for OS functions (POSIX)
 *
 * \details    API for OS functions (POSIX)
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_APIPosix.h>

// 3rd library headers

// C++ standard library headers
#include <unistd.h>
#include <cstring>
#include <dlfcn.h>

namespace dia {

namespace ukernel {

APIPosix* APIPosix::m_apiHandler_p { nullptr };

//-----------------------------------------------------------------------------

APIPosix* APIPosix::getInstance()
{
   return m_apiHandler_p;
}

//-----------------------------------------------------------------------------

void APIPosix::setInstance( APIPosix* f_instance_p )
{
   deleteInstance();
   m_apiHandler_p = f_instance_p;
}

//-----------------------------------------------------------------------------

void APIPosix::deleteInstance()
{
   if( nullptr != m_apiHandler_p )
   {
      delete m_apiHandler_p;
      m_apiHandler_p = nullptr;
   }
}

//-----------------------------------------------------------------------------
//*******This part of code has been commented out as a part of solving [DIA] SCA: CERT ENV33-C *********//

// FILE* popen( const char* f_command_p, const char* f_mode_p )
// {
//    FILE* result_p { nullptr };
//    APIPosix* apiImpl_p { APIPosix::getInstance() };
//    if( nullptr == apiImpl_p )
//    {
//       result_p = ::popen( f_command_p, f_mode_p );
//    }
//    else
//    {
//       result_p = apiImpl_p->popen( f_command_p, f_mode_p );
//    }
//    return result_p;
// }

//-----------------------------------------------------------------------------

int pclose( FILE* f_stream_p )
{
   int result { -1 };

   APIPosix* apiImpl_p { APIPosix::getInstance() };

   if( nullptr == apiImpl_p )
   {
      result = ::pclose( f_stream_p );
   }
   else
   {
      result = apiImpl_p->pclose( f_stream_p );
   }

   return result;
}

//-----------------------------------------------------------------------------

void perror( const char* f_message_p )
{
   APIPosix* apiImpl_p { APIPosix::getInstance() };

   if( nullptr == apiImpl_p )
   {
      ::perror( f_message_p );
   }
   else
   {
      apiImpl_p->perror( f_message_p );
   }
}

//-----------------------------------------------------------------------------

void* dlopen( const char* f_file_p, int f_mode )
{
   void* result_p { nullptr };

   APIPosix* apiImpl_p { APIPosix::getInstance() };

   if( nullptr == apiImpl_p )
   {
      result_p = ::dlopen( f_file_p, f_mode );
   }
   else
   {
      result_p = apiImpl_p->dlopen( f_file_p, f_mode );
   }

   return result_p;
}

//-----------------------------------------------------------------------------

int dlclose( void* f_handle_p )
{
   int result { -1 };

   APIPosix* apiImpl_p { APIPosix::getInstance() };

   if( nullptr == apiImpl_p )
   {
      result = ::dlclose( f_handle_p );
   }
   else
   {
      result = apiImpl_p->dlclose( f_handle_p );
   }

   return result;
}

//-----------------------------------------------------------------------------

void* dlsym( void* f_handle_p, const char* f_name_p )
{
   void* result_p { nullptr };

   APIPosix* apiImpl_p { APIPosix::getInstance() };

   if( nullptr == apiImpl_p )
   {
      result_p = ::dlsym( f_handle_p, f_name_p );
   }
   else
   {
      result_p = apiImpl_p->dlsym( f_handle_p, f_name_p );
   }

   return result_p;
}

//-----------------------------------------------------------------------------

char* dlerror()
{
   char* result_p { nullptr };

   APIPosix* apiImpl_p { APIPosix::getInstance() };

   if( nullptr == apiImpl_p )
   {
      result_p = ::dlerror();
   }
   else
   {
      result_p = apiImpl_p->dlerror();
   }

   return result_p;
}

//-----------------------------------------------------------------------------

char* fgets( char* f_s_p, int f_count, FILE* f_stream_p )
{
   char* result_p { nullptr };

   APIPosix* apiImpl_p { APIPosix::getInstance() };

   if( nullptr == apiImpl_p )
   {
      result_p = ::fgets( f_s_p, f_count, f_stream_p );

      if( nullptr == result_p )
      {
         DIA_TR_WRN( "::fgets returns nullptr." );
      }
   }
   else
   {
      result_p = apiImpl_p->fgets( f_s_p, f_count, f_stream_p );
   }

   return result_p;
}

//-----------------------------------------------------------------------------

char* strpbrk( const char* f_str_p, const char* f_stopset_p )
{
   char* result_p { nullptr };

   APIPosix* apiImpl_p { APIPosix::getInstance() };

   if( nullptr == apiImpl_p )
   {
      result_p = ::strpbrk( const_cast<char*>( f_str_p ), f_stopset_p );
   }
   else
   {
      result_p = apiImpl_p->strpbrk( f_str_p, f_stopset_p );
   }

   if( nullptr == result_p )
   {
      DIA_TR_INF( "strpbrk returns nullptr" );
   }

   return result_p;
}

//-----------------------------------------------------------------------------

int access( const char* f_pathname_p, int f_mode )
{
   int retVal { -1 };

   APIPosix* apiImpl_p { APIPosix::getInstance() };

   if( nullptr == apiImpl_p )
   {
      retVal = ::access( f_pathname_p, f_mode );
   }
   else
   {
      retVal = apiImpl_p->access( f_pathname_p, f_mode );
   }

   return retVal;
}

//-----------------------------------------------------------------------------

int clock_nanosleep( clockid_t f_clock_id, int f_flags, const struct timespec* f_req_p, struct timespec* f_rem_p )
{
   int retVal { -1 };

   APIPosix* apiImpl_p { APIPosix::getInstance() };

   if( nullptr == apiImpl_p )
   {
      retVal = ::clock_nanosleep( f_clock_id, f_flags, f_req_p, f_rem_p );
   }
   else
   {
      retVal = apiImpl_p->clock_nanosleep( f_clock_id, f_flags, f_req_p, f_rem_p );
   }

   return retVal;
}

//-----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
