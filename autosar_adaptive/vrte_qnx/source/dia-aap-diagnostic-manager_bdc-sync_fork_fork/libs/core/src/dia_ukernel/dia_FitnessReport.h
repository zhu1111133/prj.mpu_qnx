/*!
 * \file
 *
 * \brief      FitnessReport
 *
 * \details    Logs the results of all fitness functions, e.g. to a file
 *             so that the results can be further processed by for
 *             example scripts.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_DIA_FITNESS_REPORT_H_INCLUDED
#define DIA_UCORE_DIA_FITNESS_REPORT_H_INCLUDED
// project headers
#include <dia_FitnessFunction.h>

// 3rd library headers

// C++ standard library headers
#include <sstream>


namespace dia {

namespace ukernel {

class FitnessReport
{
public:
   // Constructor
   FitnessReport()
   {
   }

   // Destructor
   virtual ~FitnessReport()
   {
   }

   void logCsv( std::map<UID, std::shared_ptr<FitnessFunction>> const f_fitnessFunctionRepository, std::stringstream& f_sStream ) const;

   //!Write stringstream into file
   //!
   //! \param[in] f_sStream   -- String data stream we want to write into a file
   //! \param[in] f_filepath  -- Path and Filename we will data write into
   void save( std::stringstream const& f_sStream, const char f_filepath[] = "/tmp/rb_dm_profiler.csv" ) const;

protected:
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_DIA_FITNESS_REPORT_H_INCLUDED
