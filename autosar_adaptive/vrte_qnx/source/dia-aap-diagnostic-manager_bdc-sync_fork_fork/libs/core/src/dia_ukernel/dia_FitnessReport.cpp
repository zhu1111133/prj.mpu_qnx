/*!
 * \file
 *
 * \brief      FitnessReport
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_FitnessReport.h>
#include <dia_Profiler.h> // temp

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

//-----------------------------------------------------------------------------

void FitnessReport::logCsv( std::map<UID, std::shared_ptr<FitnessFunction>> const f_fitnessFunctionRepository, std::stringstream& f_sStream ) const
{
   DIA_TR_SCOPE();

   if( f_fitnessFunctionRepository.empty() )
   {
      DIA_TR_WRN( "f_fitnessFunctionRepository is empty" );

      return;
   }

   // Headline
   f_sStream << "Name;ElapsedCpuTime_ms;ElapsedSystemTime_ms;residentSet_kb;vmUsage_kb;Phase;Type;AdditionalInfo" << std::endl;

   for(auto const& element : f_fitnessFunctionRepository)
   {
      if( nullptr != element.second )
      {
         DIA_TR_INF( "Generating Fitness Report for Fitness Function '%s'", element.second->getName().c_str() );
         element.second->logCsv( f_sStream );
      }
   }
}

//-----------------------------------------------------------------------------

void FitnessReport::save( std::stringstream const& f_sStream, const char f_filepath[] ) const
{
   std::ofstream fileStream( f_filepath, std::ofstream::out );

   if( fileStream.is_open() )
   {
      fileStream << f_sStream.str();
      fileStream.close();
   }
   else
   {
      DIA_TR_WRN( "filestream cannot be opened" );
   }
}

//-----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
