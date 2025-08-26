//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CMONITORCOUNTERBASEDDEBOUNCING_H_
#define LIBS_RB_DIAG_SRC_BOSCH_VRTE_DIA_RB_DIAG_EVENTMANAGEMENT_CMONITORCOUNTERBASEDDEBOUNCING_H_

#include <bosch/vrte/dia/rb_diag_eventmanagement/CMonitor.h>
#include <bosch/vrte/dia/rb_diag_eventmanagement/CMonitorInternalDebouncing.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_eventmanagement {

/// @brief Struct embedding the parameters for counter-based debouncing
struct CounterBasedDebouncing
{
   std::int16_t  failedThreshold; ///< threshold until qualified failed
   std::int16_t  passedThreshold; ///< threshold until qualified passed
   std::uint16_t failedStepsize;  ///< stepsize per pre-failed report
   std::uint16_t passedStepsize;  ///< stepsize per pre-passed report
   std::int16_t  failedJumpValue; ///< jump up value
   std::int16_t  passedJumpValue; ///< jump down value
   bool          useJumpToFailed; ///< is jump up supported
   bool          useJumpToPassed; ///< is jump down supported
};

/// @brief Class to implement the counter based debouncing behavior.
class CMonitorCounterBasedDebouncing
   : public CMonitor
{
public:


   /// @brief Constructor of class CMonitorCounterBasedDebouncing
   ///
   /// @param[in] f_skeleton - pointer to IRbDiagMonitorSkeleton
   /// @param[in] f_initMonitor - initMonitor callback
   /// @param[in] f_counterBasedDebouncing - debouncing parameters
   CMonitorCounterBasedDebouncing( std::unique_ptr<IRbDiagMonitorSkeleton> f_skeleton,
                                   CInitMonitorCallback                    f_initMonitor,
                                   CounterBasedDebouncing                  f_counterBasedDebouncing );

   /// @brief Destructor of class CMonitorCounterBasedDebouncing
   ~CMonitorCounterBasedDebouncing() noexcept override = default;

   /// @brief Report qualified test result failed
   ///
   /// @returns ERbDiagErrc
   ERbDiagErrc implReportFailed() override;

   /// @brief Report a qualified test result passed
   ///
   /// @returns ERbDiagErrc
   ERbDiagErrc implReportPassed() override;

   /// @brief Reset TestFailed bit
   ///
   /// @returns ERbDiagErrc
   ERbDiagErrc implResetTestFailed() override;

   /// @brief Report unqualified test result pre-failed
   ///
   /// @returns ERbDiagErrc
   ERbDiagErrc implReportPreFailed() override;

   /// @brief Report unqualified test result pre-passed
   ///
   /// @returns ERbDiagErrc
   ERbDiagErrc implReportPrePassed() override;

   /// @brief Reset internal debounce counter
   ///
   /// @returns ERbDiagErrc
   ERbDiagErrc implResetDebouncing() override;

   /// @brief Get Debouncing Algorithm Type
   ///
   /// @returns DebouncingAlgorithm
   DebouncingAlgorithm getDebouncingAlgorithm() override;

private:

   CMonitorCounterBasedDebouncing() = delete;                                                   // delete default constructor

   CMonitorCounterBasedDebouncing( const CMonitorCounterBasedDebouncing& ) = delete;            // delete copy constructor

   CMonitorCounterBasedDebouncing( CMonitorCounterBasedDebouncing&& ) = delete;                 // delete move constructor

   CMonitorCounterBasedDebouncing& operator=( const CMonitorCounterBasedDebouncing& ) = delete; // delete copy assignment operator

   CMonitorCounterBasedDebouncing& operator=( CMonitorCounterBasedDebouncing&& ) = delete;      // delete move assignment operator

   /// @brief Call initMonitor callback with the specified reason
   ///
   /// @param[in] f_reason - monitor reason
   void initMonitor( IRbDiagMonitorSkeletonCallback::EInitMonitorReason f_reason );

   /// @brief Get the fault detection counter (FDC) value
   ///
   /// @returns the FDC value within the range -128...127
   std::int8_t getFaultDetectionCounter();

   /// @brief Represents all possible directions of debounce counter
   enum class ECounterDirection : std::uint8_t
   {
      RESET, ///< counter direction RESET
      UP,    ///< counter direction UP
      DOWN   ///< counter direction Down
   };

   std::int32_t                                m_counter { 0 };                                     ///< internal debounce counter
   CounterBasedDebouncing                      m_counterBasedParams {};                             ///< parameters for counter-based debouncing
   ECounterDirection                           m_lastCounterDirection { ECounterDirection::RESET }; ///< last debounce counter direction
   std::unique_ptr<CMonitorInternalDebouncing> m_monitorInternalDebouncing_up { nullptr };          ///< instance of CMonitorInternalDebouncing to which qualified reports will be delegated
};

} // namespace rb_diag_eventmanagement

} // namespace dia

} // namespace vrte

} // namespace bosch

#endif // include protection
