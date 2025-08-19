/*!
 * \file
 *
 * \brief      FitnessFunctionUdsRequest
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
#ifndef DIA_UCORE_FITNESSFUNCTION_UDS_REQUEST_H_INCLUDED
#define DIA_UCORE_FITNESSFUNCTION_UDS_REQUEST_H_INCLUDED
// project headers
#include <dia_FitnessFunction.h>
#include <dia_ProfilerTypes.h>

// 3rd library headers

// C++ standard library headers
#include <memory>
#include <map>


namespace dia {

namespace ukernel {

class MeteringPoint;

class FitnessFunctionUdsRequest
   : public FitnessFunction,
     virtual public std::enable_shared_from_this<FitnessFunctionUdsRequest>
{
public:
   FitnessFunctionUdsRequest()
      : std::enable_shared_from_this<FitnessFunctionUdsRequest>(),
        FitnessFunction(
           "FitnessFunctionUdsRequest",
         {
            METERPT_HANDLE_DOIP_MSG_RECEIVED,
            METERPT_HANDLE_DOIP_MSG_SENT
         }
           ),
        m_meteringPointStart_sp{ nullptr },
        m_meteringPointEnd_sp{ nullptr },
        m_isMeasurementStarted{ false }
   {
   }

   ~FitnessFunctionUdsRequest() override
   {
   }

   UID getFitnessFunctionUid() const override
   {
      return METERPT_FITNESS_FUNC_UDS_REQUEST;
   }

   //! write fitness information to .csv report (Excel)
   //! TODO: violates OCP principle in order to support other report formats
   void logCsv( std::stringstream& f_sStream ) const override;

   //! Will be called for update of fitness parameters. The received information will be stored
   //! into the map m_meteringPointUids for later processing.
   void onFitnessParameterUpdate( std::shared_ptr<MeteringPoint> f_meteringPoint_sp ) override;

   //! Inner data structure to collect fitness information for all kind of services
   struct FitnessData
   {
      //! Thresholds for the histograms
      //! TODO: might be better to make the thresholds customizable in the future
      static constexpr double   HISTOGRAM_THRESHOLD_IN_MILLISECS_1 { 5. };
      static constexpr double   HISTOGRAM_THRESHOLD_IN_MILLISECS_2 { 10. };
      static constexpr double   HISTOGRAM_THRESHOLD_IN_MILLISECS_3 { 15. };
      static constexpr double   HISTOGRAM_THRESHOLD_IN_MILLISECS_4 { 20. };
      static constexpr double   HISTOGRAM_THRESHOLD_IN_MILLISECS_5 { 25. };
      static constexpr double   HISTOGRAM_THRESHOLD_IN_MILLISECS_6 { 50. };
      static constexpr double   HISTOGRAM_THRESHOLD_IN_MILLISECS_7 { 100. };
      static constexpr uint32_t NUM_OF_HISTOGRAM_COLUMNS { 8U };

      //! histogram for the CPU time consumed for processing the associated request
      uint32_t                  m_histogramDataCpuTime[NUM_OF_HISTOGRAM_COLUMNS];
      //! histogram for the overall system time consumed for processing the associated request
      uint32_t                  m_histogramDataSysTime[NUM_OF_HISTOGRAM_COLUMNS];
      //! average of overall system processing times
      //! TODO: Histograms might be better suited than average value as they show deviations from the main distribution
      double                    m_averageWallTime { 0. };
      //! average of CPU processing times
      //! TODO: Histograms might be better suited than average value as they show deviations from the main distribution
      double                    m_averageCpuTime { 0. };
      //! serial counter to record how often the diagnostic service was requested
      uint32_t                  m_counter { 0U };

      //! Add a new measurement point
      //!
      //! \param[in] f_measurement -- WallTime/CPUTime measurement point
      void addTimeMeasurement( ProfilerElapsedTime const& f_measurement );

      //! Update histogram
      //!
      //! \param[in] f_value           -- value to add
      //! \param[in] f_thresholds      -- threshold (used to add the value into a column)
      //! \param[in] f_histogram       -- histogram we will add value to
      //! \param[in] f_histogramSize   -- size of histogram
      void updateHistogram( double f_value, const std::vector<double>& f_thresholds, uint32_t f_histogram[], uint32_t f_histogramSize );
   };

protected:
   std::map<uint32_t, std::shared_ptr<FitnessData>> m_measurementData {};
   std::shared_ptr<MeteringPoint>                   m_meteringPointStart_sp { nullptr };
   std::shared_ptr<MeteringPoint>                   m_meteringPointEnd_sp { nullptr };
   bool                                             m_isMeasurementStarted { false };
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_FITNESSFUNCTION_UDS_REQUEST_H_INCLUDED
