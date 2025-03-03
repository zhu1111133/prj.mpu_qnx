/*!
 * \file
 *
 * OS-Specific implementation for setting the core affinity to single core.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#if defined ( __QNX__ )
#include <sys/syspage.h>  // to get number of cpus
#include <sys/neutrino.h> // to set cpu core affinity
#elif defined ( __linux__ )
   #if !defined ( _GNU_SOURCE )
   #define _GNU_SOURCE   // sched_getcpu() is only available on glibc
   #endif
#include <sched.h>       // to get current cpu
#include <pthread.h>     // to set cpu core affinity
#endif

#include "dia_MockSetCoreAffinity.h"

#include <vector>
#include <algorithm>

#include <dia_core_macros.h>

namespace dia {

tDiaResult setCoreAffinitySingleCore()
{
#if defined ( __QNX__ )
   {
      // The size of struct _thread_runmask depends on the number of cpus in the system
      const auto num_cpu = _syspage_ptr->num_cpu;
      const int  rsize   = RMSK_SIZE( num_cpu );

      // Definition of struct _thread_runmask as per QNX documentation
      // struct _thread_runmask {
      //    int rsize;
      //    /* unsigned runmask[rsize]; */
      //    /* unsigned inherit_mask[rsize]; */
      // };
      std::vector<uint8_t> thread_runmask(
         sizeof( int )
         + ( sizeof( unsigned ) * rsize )
         + ( sizeof( unsigned ) * rsize )
         );
      int*      rsizep        = reinterpret_cast<int*>( &thread_runmask[0] );
      unsigned* runmaskp      = reinterpret_cast<unsigned*>( &thread_runmask[sizeof( int )] );
      unsigned* inherit_maskp = reinterpret_cast<unsigned*>( &thread_runmask[sizeof( int ) + sizeof( unsigned ) * rsize] );

      *rsizep = rsize;

      if( ThreadCtl( _NTO_TCTL_RUNMASK_GET_AND_SET_INHERIT, thread_runmask.data() ) == -1 )
      {
         perror( "Failed to get CPU affinity mask" );

         return DIA_FAILED;
      }

      // Find first CPU that is enabled in the runmask
      unsigned first_cpu = 0;

      while( !RMSK_ISSET( first_cpu, runmaskp ) && first_cpu < num_cpu )
      {
         ++first_cpu;
      }

      // Clear masks
      std::fill( thread_runmask.begin(), thread_runmask.end(), 0 );

      *rsizep = rsize;
      RMSK_SET( first_cpu, runmaskp );
      RMSK_SET( first_cpu, inherit_maskp );

      if( ThreadCtl( _NTO_TCTL_RUNMASK_GET_AND_SET_INHERIT, thread_runmask.data() ) == -1 )
      {
         perror( "Failed to set CPU affinity mask" );

         return DIA_FAILED;
      }

      return DIA_SUCCESS;
   }
#elif defined ( __linux__ )
   {
      // set cpu core affinity
      cpu_set_t cpuset;
      pthread_t thread = pthread_self();

      int cpu = sched_getcpu();

      if( cpu < 0 )
      {
         perror( "Failed to get the number of the CPU which we are running on" );

         return DIA_FAILED;
      }

      // set affinity mask, that rb-dm runs only on current CPU
      CPU_ZERO( &cpuset );
      CPU_SET( cpu, &cpuset );

      if( 0 != pthread_setaffinity_np( thread, sizeof( cpuset ), &cpuset ) )
      {
         std::cerr << "Failed to set affinity mask, that rb-dm runs only on CPU " << cpu << std::endl;

         return DIA_FAILED;
      }

      return DIA_SUCCESS;
   }
#else
   DIA_PRAGMA_WARNING( "No automatic core affinity setting available for this platform" );

   return DIA_FAILED;
#endif
}

}
