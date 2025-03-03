/*!
 * \file
 *
 * \brief      FitnessFunction
 *
 * \details    Observes a set of metering points. Once all information
 *             is available it will evaluate the measurements to calculate
 *             a fitness. The result will be logged in the fitness report.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_FITNESSFUNCTION_H_INCLUDED
#define DIA_UCORE_FITNESSFUNCTION_H_INCLUDED
// C++ standard library headers
#include <sstream>

// 3rd library headers

// project headers
#include <dia_core.h>
#include <dia_FitnessParameterListener.h>
#include <dia_ProfilerTypes.h>


namespace dia {

namespace ukernel {

using vectorOfUidTuple_t = std::vector<std::tuple<UID, UID, std::string>>;

class FitnessFunction
   : virtual public std::enable_shared_from_this<FitnessFunction>,
     public FitnessParameterListener
{
public:
   FitnessFunction() = delete;

   FitnessFunction( std::vector<UID> f_uidVec )
      : std::enable_shared_from_this<FitnessFunction>(),
        FitnessParameterListener(),
        m_observedUIDs{ f_uidVec }
   {
//      Profiler::registerFitnessParameterListener(shared_from_this(),m_observedUIDs);
   }

   ~FitnessFunction() override
   {
   }

   const std::vector<UID>& getObservedUids() const
   {
      return m_observedUIDs;
   }

   virtual void logCsv( std::stringstream& /*f_sStream*/ ) const
   {
      // stub
   }

   void onFitnessParameterUpdate( UID f_meteringPointUid, UID f_baseUid, std::string f_name ) override;

   // returns the FitnessFunctionUID (e.g. METERPT_FITNESS_FUNC_STARTUP)
   virtual UID getUid() const = 0;

protected:
   std::vector<UID>                           m_observedUIDs;
   std::map<UID, std::pair<UID, std::string>> m_meteringPointUIDs;

   vectorOfUidTuple_t sort( std::map<UID, std::pair<UID, std::string>> const& f_map ) const;

   vectorOfUidTuple_t extract( vectorOfUidTuple_t const& f_meteringPointUids, UID const f_filter ) const;

   void logMeteringPointUidsVector_csv( std::stringstream& f_sStream, vectorOfUidTuple_t const& f_meteringPointUids, UID const f_group, std::vector<UidSetStartEnd> const& f_uidVector ) const;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_FITNESSFUNCTION_H_INCLUDED
