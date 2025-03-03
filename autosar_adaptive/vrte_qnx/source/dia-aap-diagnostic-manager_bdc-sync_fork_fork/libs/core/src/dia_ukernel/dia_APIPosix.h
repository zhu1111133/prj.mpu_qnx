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
#ifndef DIA_UCORE_API_POSIX_H_INCLUDED
#define DIA_UCORE_API_POSIX_H_INCLUDED
// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

FILE* popen( const char* f_command_p, const char* f_mode_p );
int pclose( FILE* f_stream_p );
void perror( const char* f_message_p );

void* dlopen( const char* f_file_p, int f_mode );
int dlclose( void* f_handle_p );
void* dlsym( void* f_handle_p, const char* f_name_p );
char* dlerror();

int access( const char* f_pathname_p, int f_mode );
int clock_nanosleep( clockid_t f_clock_id, int f_flags, const struct timespec* f_req_p, struct timespec* f_rem_p );

constexpr int RTLD_LAZY         = 0x00001; /* Lazy function call binding.  */
constexpr int RTLD_NOW          = 0x00002; /* Immediate function call binding.  */
constexpr int RTLD_BINDING_MASK = 0x00003; /* Mask of binding time value.  */
constexpr int RTLD_NOLOAD       = 0x00004; /* Do not load the object.  */
constexpr int RTLD_DEEPBIND     = 0x00008; /* Use deep binding.  */
constexpr int RTLD_GLOBAL       = 0x00100;
constexpr int RTLD_LOCAL        = 0x00000;
constexpr int RTLD_NODELETE     = 0x01000;

char* fgets( char* f_s_p, int f_count, FILE* f_stream_p );
char* strpbrk( const char* f_string_p, const char* f_stopset_p );

class APIPosix
{
public:

   //! Get current registered posix handler instance.
   //!
   //! \return pointer to instance
   static APIPosix* getInstance();

   //! Set new instance which will be used to handle posix calls.
   //!
   //! \param[in] f_instance_p -- new instance
   static void setInstance( APIPosix* f_instance_p );

   //! Remove registered instance for posix call handling.
   static void deleteInstance();

   virtual FILE* popen( const char* f_command_p, const char* f_mode_p )                                                       = 0;
   virtual int pclose( FILE* f_stream_p )                                                                                     = 0;
   virtual void perror( const char* f_message_p )                                                                             = 0;
   virtual void* dlopen( const char* f_file_p, int f_mode )                                                                   = 0;
   virtual int dlclose( void* f_handle_p )                                                                                    = 0;
   virtual void* dlsym( void* f_handle_p, const char* f_name_p )                                                              = 0;
   virtual char* dlerror()                                                                                                    = 0;
   virtual char* fgets( char* f_s_p, int f_count, FILE* f_stream_p )                                                          = 0;
   virtual char* strpbrk( const char* f_string_p, const char* f_stopset_p )                                                   = 0;
   virtual int access( const char* f_pathname_p, int f_mode )                                                                 = 0;
   virtual int clock_nanosleep( clockid_t f_clock_id, int f_flags, const struct timespec* f_req_p, struct timespec* f_rem_p ) = 0;

protected:
   virtual ~APIPosix()
   {
   }

private:
   static APIPosix* m_apiHandler_p;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_API_POSIX_H_INCLUDED
