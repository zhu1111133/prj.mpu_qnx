/*!
 * \file
 *
 * \brief      FitnessFunction
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
// C++ standard library headers
#include <algorithm>

// 3rd library headers

// project headers
#include <dia_FitnessFunction.h>
#include <dia_Profiler.h>

namespace dia {

namespace ukernel {

//-----------------------------------------------------------------------------

//! Will be called for update of fitness parameters. The received information will be stored
//! into the map m_meteringPointUIDs for later processing.
void FitnessFunction::onFitnessParameterUpdate( UID f_meteringPointUid, UID f_baseUid, std::string f_name )
{
   DIA_TR_INF( "Received update for metering point baseUID 0x%08x name %s ", f_baseUid, f_name.c_str() );
   m_meteringPointUIDs[f_meteringPointUid] = { std::pair<UID, std::string>( f_baseUid, f_name ) };
}

//-----------------------------------------------------------------------------

//!sorts f_map and returns a vector of tuple
//!
//! f_map: map[meteringPointUid] = { std::pair<baseUid, name> }
//!
//! return tuple:  std::vector<std::tuple<meteringPointUid, baseUid , name>>
//!
//! Hint: The group can be extracted from baseUid (with the mask METERPT_GRP_MASK)
vectorOfUidTuple_t FitnessFunction::sort( std::map<UID, std::pair<UID, std::string>> const& f_map ) const
{
   // Declare vector of pairs
   vectorOfUidTuple_t retVec;

   // Copy key-value pair from Map
   // to vector of pairs
   for(auto& it : f_map)
   {
      std::tuple<UID, UID, std::string> tmp { it.first, it.second.first, it.second.second };
      retVec.push_back( tmp );
   }

   // Sort using comparator function
   std::sort( retVec.begin(), retVec.end(), [] (std::tuple<UID, UID, std::string>& a, std::tuple<UID, UID, std::string>& b)
         {
            return std::get<2>( a ) < std::get<2>( b );
         } );

   return retVec;
}

//-----------------------------------------------------------------------------

//! Extracts all entries from group f_filter (i.e. METERPT_GRP_APP, METERPT_GRP_PLUGIN, ...)
//!
//! \return A vector with the extracted elements.
vectorOfUidTuple_t FitnessFunction::extract( vectorOfUidTuple_t const& f_meteringPointUids, UID const f_filter ) const
{
   vectorOfUidTuple_t ret;

   for(auto const& element : f_meteringPointUids)
   {
      if( f_filter == ( std::get<1>( element ) & METERPT_GRP_MASK ) )
      {
         ret.push_back( element );
      }
   }

   return ret;
}

//-----------------------------------------------------------------------------

void FitnessFunction::logMeteringPointUidsVector_csv
(
   std::stringstream&                 f_sStream,
   vectorOfUidTuple_t const&          f_meteringPointUids,
   UID const                          f_group,
   std::vector<UidSetStartEnd> const& f_uidVector
) const
{
   DIA_TR_SCOPE();

   auto meteringPointUids = extract( f_meteringPointUids, f_group );

   for(auto itElement { meteringPointUids.begin() }; itElement != meteringPointUids.end(); ++itElement)
   {
      auto const  meteringPointUid = std::get<0>( *itElement );
      auto const& name             = std::get<2>( *itElement );

      std::string groupType { Profiler::getStringFromMeterPtUidMap( f_group ) };

      // Column "Name"
      f_sStream << name << ";";

      ProfilerElapsedTime elapsedTimeSum;
      ProfilerCCRdiff     ccrDiffSum;

      bool timeAvailable { true };
      bool ccrAvailable { true };

      for(auto& uidPair : f_uidVector)
      {
         ProfilerElapsedTime tempElapsedTime;
         ProfilerCCRdiff     tempProfilerCCRdiff;

         UidSetMeteringPointBase startUidPair { meteringPointUid, uidPair.startId };
         UidSetMeteringPointBase endUidPair { meteringPointUid, uidPair.endId };

         timeAvailable &= Profiler::getElapsedTime( startUidPair, endUidPair, tempElapsedTime );
         ccrAvailable  &= Profiler::getCCRdiff( startUidPair, endUidPair, tempProfilerCCRdiff );

         if( timeAvailable )
         {
            elapsedTimeSum += tempElapsedTime;
         }

         if( ccrAvailable )
         {
            ccrDiffSum += tempProfilerCCRdiff;
         }
      }

      // Column "ElapsedCpuTime_ms"
      // Column "ElapsedSystemTime_ms"
      if( timeAvailable )
      {
         f_sStream << elapsedTimeSum.cpuTime << ";";
         f_sStream << elapsedTimeSum.wallTime << ";";
      }
      else
      {
         f_sStream << ";;";
      }

      // Column "residentSet_kb"
      // Column "vmUsage_kb"
      if( ccrAvailable )
      {
         f_sStream << ccrDiffSum.residentSetInKB << ";";
         f_sStream << ccrDiffSum.vmUsageInKB << ";";
      }
      else
      {
         f_sStream << ";;";
      }

      // Column "Phase" and "Type"
      f_sStream << Profiler::getStringFromMeterPtUidMap( getUid() ) << ";" << groupType << ";";

      // End line
      f_sStream << std::endl;
   }
}

//-----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
