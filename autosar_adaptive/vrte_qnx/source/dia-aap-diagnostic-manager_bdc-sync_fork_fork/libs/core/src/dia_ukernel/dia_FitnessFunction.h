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
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_FITNESSFUNCTION_H_INCLUDED
#define DIA_UCORE_FITNESSFUNCTION_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_FitnessParameterListener.h>
#include <dia_ProfilerTypes.h>

// 3rd library headers

// C++ standard library headers
#include <sstream>


namespace dia {

namespace ukernel {

using vectorOfUidTuple_t = std::vector<std::tuple<UID, UID, std::string>>;

class FitnessFunction
   : public ObjectWithUID,
     public FitnessParameterListener,
     virtual public std::enable_shared_from_this<FitnessFunction>
{
public:
   FitnessFunction() = delete;

   //! A fitness function uses a set of measuring point UIDs. Therefore the fitness function itself does not need to know details about
   //! concrete measuring points
   FitnessFunction( const std::string& f_name, std::vector<UID> f_uidVec )
      : std::enable_shared_from_this<FitnessFunction>(),
        ObjectWithUID( f_name ),
        FitnessParameterListener(),
        m_observedUids{ f_uidVec }
   {
   }

   ~FitnessFunction() override
   {
   }

   const std::vector<UID>& getObservedUids() const
   {
      return m_observedUids;
   }

   //! @TODO unfortunately we assume Excel csv format in the string stream. This violates the OCP principle. Code has to be modified in case we
   //! want to write the logs in a different format
   virtual void logCsv( std::stringstream& /*f_sStream*/ ) const
   {
      // stub
   }

   //! Will be called for update of fitness parameters. The received information will be stored
   //! into the map m_meteringPointUids for later processing.
   //!
   //! \param[in] f_meteringPointUid -- for this metering point we will add a new 
   //! \param[in] f_baseUid
   //! \param[in] f_name
   void onFitnessParameterUpdate( UID f_meteringPointUid, UID f_baseUid, std::string f_name ) override;

   //! Will be called for update of fitness parameters. The received information will be stored
   //! into the map m_meteringPointUids for later processing.
   //! \param[in] f_meteringPoint_sp -- MeteringPoint
   void onFitnessParameterUpdate( std::shared_ptr<MeteringPoint> f_meteringPoint_sp ) override;

   //! Get fitness function id 
   //! \return the FitnessFunctionUID (e.g. METERPT_FITNESS_FUNC_STARTUP)
   virtual UID getFitnessFunctionUid() const = 0;

protected:
   std::vector<UID>                           m_observedUids;
   std::map<UID, std::pair<UID, std::string>> m_meteringPointUids;

   vectorOfUidTuple_t sort( std::map<UID, std::pair<UID, std::string>> const& f_map ) const;

   vectorOfUidTuple_t extract( vectorOfUidTuple_t const& f_meteringPointUids, UID const f_filter ) const;

   void logMeteringPointUidsVector_csv( std::stringstream& f_sStream, vectorOfUidTuple_t const& f_meteringPointUids, UID const f_group, std::vector<UidSetStartEnd> const& f_uidVector ) const;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_FITNESSFUNCTION_H_INCLUDED
