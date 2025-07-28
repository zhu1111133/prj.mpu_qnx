/*!
 * \file
 *
 * \brief      MeasurementCcr
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_MeasurementCcr.h>
#include <dia_ProfilerTypes.h>

// 3rd library headers

// C++ standard library headers

#if defined ( __QNX__ )
#include <malloc.h>
extern struct malloc_stats _malloc_stats;
#endif

namespace dia {

namespace ukernel {

MeasurementCcr::MeasurementCcr()
   : Measurement( MEASUREMENT_TYPE_CCR )
{
}

MeasurementCcr::~MeasurementCcr()
{
}

void MeasurementCcr::measure()
{
   m_available = processMemUsage( m_vmUsageInKB, m_residentSetInKB );
   DIA_TR_INF( "Measurement CCR: vmUsageInKB = %lf, residentSetInKB = %lf", m_vmUsageInKB, m_residentSetInKB );
}

bool MeasurementCcr::get_vmUsageDiff( MeasurementCcr const& f_startMeasurementCcr, double& f_diff ) const
{
   if( m_available )
   {
      f_diff = m_vmUsageInKB - f_startMeasurementCcr.m_vmUsageInKB;

      return true;
   }

   return false;
}

bool MeasurementCcr::get_residentDiff( MeasurementCcr const& f_startMeasurementCcr, double& f_diff ) const
{
   if( m_available )
   {
      f_diff = m_residentSetInKB - f_startMeasurementCcr.m_residentSetInKB;

      return true;
   }

   return false;
}

bool MeasurementCcr::processMemUsage( double& f_vmUsageInKiloBytes, double& f_residentSetInKiloBytes )
{
   // the two fields we want
   unsigned long vsize              = 0;
   long          rss                = 0;
   long          pageSizeInKiloByte = sysconf( _SC_PAGE_SIZE ) / 1024; // in case the page size is != 1 KB

   bool allValuesReadable { false };

#if defined ( __QNX__ )
   // QNX does not support /proc/self/stat or /proc/self/statm. Therefore we need to derive the memory consumption
   // from /proc/self/vmstat (resident_set) and from libc (heap)
   std::ifstream vmstatStream( "/proc/self/vmstat", std::ios_base::in );
   DIA_TR_INF( "vmstat is good: %d bad: %d fail: %d", vmstatStream.good(), vmstatStream.bad(), vmstatStream.fail() );

   // read first value from file. Before working on this value, the while-loop will prove if it was really existing, i.e. if vmstatStream.good()
   std::string currVal;
   vmstatStream >> currVal;

   // bit fields which holds information which values had been read.
   // rss is in bit 0, other interesting values might be put to other bits. Only if all
   // relevant bits are set, the function returns true via allValuesReadable
   uint8_t readBits = 0U;

   while( vmstatStream.good() )
   {
      // a new value could be read
      if( strcmp( "as_stats.rss=", currVal.substr( 0, 13 ).c_str() ) == 0 )
      {
         // rss is a hexadecimal value. nextVal[13] == 0 and nextVal[14] == x
         // The value itself starts at index 15
         DIA_TR_INF( "rss substring: %s", currVal.substr( 13, 1000 ).c_str() );
         rss = std::stoi( currVal.substr( 15, 1000 ), nullptr, 16 ) * pageSizeInKiloByte;
         DIA_TR_INF( "rss= %ld KB", rss );
         readBits |= 0x1U;
         break;  // currently only this value is needed. If other values shall also be read, we must not break here
      }
      // read next value. Before it is worked on, the while-loop will prove if it was really existing, i.e. if vmstatStream.good()
      vmstatStream >> currVal;
   }
   vmstatStream.close();

   if( 0x1U == readBits )
   {
      allValuesReadable = true;
   }
   vsize              = _malloc_stats.m_allocmem + _malloc_stats.m_small_allocmem;
   f_vmUsageInKiloBytes = static_cast<double>( vsize ) / 1024.0;

   DIA_TR_INF( "Used memory: %d arena: %d", ( _malloc_stats.m_allocmem + _malloc_stats.m_small_allocmem ), _malloc_stats.m_heapsize );
#elif defined ( __linux__ )
   std::string   dummy;
   std::ifstream statStream( "/proc/self/stat", std::ios_base::in );
   // If stat does not work for whatever reason in linux, we could also try the next eight lines instead
   //    std::ifstream statStream2("/proc/self/statm", std::ios_base::in);
   //    statStream2 >> vsize >> rss;
   //    DIA_TR_INF("stat2 is good: %d bad: %d fail: %d vsize: %ld KB rss: %ld KB", statStream2.good(), statStream2.bad(), statStream2.fail(), vsize*pageSizeInKiloByte, rss*pageSizeInKiloByte);
   //    if (statStream2.good())
   //    {
   //       f_vmUsageInKiloBytes = static_cast<double>(vsize);
   //       f_residentSetInKiloBytes = static_cast<double>(rss);
   //    }

   DIA_TR_INF( "stat is good: %d bad: %d fail: %d", statStream.good(), statStream.bad(), statStream.fail() );

   // read the first 22 values before we come to the 2 interesting values vsize and rss
   for(size_t index = 0; ( index < 22 ) && statStream.good(); ++index)
   {
      statStream >> dummy;
   }
   statStream >> vsize;

   if( statStream.good() )
   {
      statStream >> rss;

      if( statStream.good() )
      {
         rss              *= pageSizeInKiloByte;
         allValuesReadable = true;
      }
      else
      {
         // reset wrongly read value
         rss = 0;
      }
   }
   else
   {
      // reset wrongly read value
      vsize = 0;
   }
   statStream.close();
   DIA_TR_INF( "stat is good: %d bad: %d fail: %d rss: %d KB vsize = %d Bytes", statStream.good(), statStream.bad(), statStream.fail(), rss, vsize );
   f_vmUsageInKiloBytes = static_cast<double>( vsize ) / 1024.0;
#else
   DIA_TR_WRN( "Memory values are not yet determined for this environment. Please check if linux or QNX variant also works here. Set values to 0 for the time being." );
   f_vmUsageInKiloBytes = 0.0;
   rss                = 0;
#endif

   f_residentSetInKiloBytes = static_cast<double>( rss );

   return allValuesReadable;
}

} // namespace ukernel

} // namespace dia
