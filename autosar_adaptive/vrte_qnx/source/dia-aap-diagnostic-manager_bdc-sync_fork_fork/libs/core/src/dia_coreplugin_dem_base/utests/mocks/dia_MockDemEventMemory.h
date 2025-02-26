/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EVENT_MEMORY_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EVENT_MEMORY_H_INCLUDED
// C++ standard library headers
#include <map>
// 3rd library headers
#include "gmock/gmock.h" // Brings in Google Mock.

// project headers
#define protected   public
#include <dia_DemEventMemory.h>
#undef protected
#include "dia_DemEventRecordData.h"
#include "dia_DemEventMemoryConfiguration.h"
#include "dia_MockDemEventMemoryConfiguration.h"

#include <dia_DemEventRecordDebounceStrategy_Default.h>
#include <dia_DemEventRecordDebounceStrategy_CounterBased_Default.h>

#include "dia_DemSnapshotDataCollectionStrategyFake.h"

#include <dia_DemAgingStrategy.h>


namespace dia {

namespace dem {

//! Class with Testing Data for Memory Configuration
struct MockMemoryData
{
   std::vector<std::shared_ptr<SnapshotDataConfiguration>> const   m_ConfiguredSnaphot { std::make_shared<SnapshotDataConfiguration>( 0U, DEFAULT_SNAPSHOTDATA_CONFIGURED_TRIGGER_VALUE, DEFAULT_SNAPSHOTDATA_CONFIGURED_UPDATE_VALUE ) };
   std::vector<std::shared_ptr<SnapshotDataConfiguration>> const   m_ConfiguredSnaphotEmpty {};
   std::vector<uint16_t> const                                     m_SnapDid { 1U, 2U };

   std::shared_ptr<AgingStrategy>                                  m_agingStrategy_sp { std::make_shared<AgingStrategy>( "AgingStrategy" ) };
   std::shared_ptr<SnapshotDataCollectionStrategy>                 m_spSnapCollectionStrategy { std::make_shared<SnapshotDataCollectionStrategyFake>( "SnapshotDataCollectionStrategyFake" ) };

   //! Single internal data source (DEM_AGINGCTR_UPCNT) for extended data record
   std::vector<DiagnosticParameter> const                          m_recordElementSingleInternalUpCounter
   {
      { 0U /*BitOffset*/, 0U, 8U /*BaseType_Size*/, 0U, "", "", eDataElementType::DEM_AGINGCTR_UPCNT }
   };

   //! Single internal data source (DEM_OCCCTR) for extended data record
   std::vector<DiagnosticParameter> const                          m_recordElementSingleInternalOccurence
   {
      { 0U /*BitOffset*/, 0U, 8U /*BaseType_Size*/, 0U, "", "", eDataElementType::DEM_OCCCTR }
   };

   //! Single internal data source (DEM_CURRENT_FDC) for extended data record
   std::vector<DiagnosticParameter> const                          m_recordElementSingleFDC
   {
      { 0U /*BitOffset*/, 0U, 8U /*BaseType_Size*/, 0U, "", "", eDataElementType::DEM_CURRENT_FDC }
   };

   //! Several external and internal data sources for extended data record
   std::vector<DiagnosticParameter> const                          m_RecordElement
   {
      { 0U /*BitOffset*/, 0U, 8U /*BaseType_Size*/, 0U, "", "", eDataElementType::External },
      { 8U /*BitOffset*/, 0U, 8U /*BaseType_Size*/, 0U, "", "", eDataElementType::DEM_AGINGCTR_UPCNT },
      { 16U /*BitOffset*/, 0U, 8U /*BaseType_Size*/, 0U, "", "", eDataElementType::DEM_AGINGCTR_DOWNCNT },
      { 24U /*BitOffset*/, 0U, 8U /*BaseType_Size*/, 0U, "", "", eDataElementType::DEM_OCCCTR },
      { 32U /*BitOffset*/, 0U, 8U /*BaseType_Size*/, 0U, "", "", eDataElementType::DEM_CURRENT_FDC },
      { 40U /*BitOffset*/, 0U, 8U /*BaseType_Size*/, 0U, "", "", eDataElementType::External },
      { 48U /*BitOffset*/, 0U, 8U /*BaseType_Size*/, 0U, "", "", static_cast<eDataElementType>( 0xFF )},
   };
   bool                                                            m_IsPortMappingSupportedDataElement { false };
   std::vector<std::pair<std::string, std::string>>                m_InstanceIdentifierVect {};

   std::vector<std::shared_ptr<ExtendedDataConfiguration>> const   m_ConfigExtendedData {
      std::make_shared<ExtendedDataConfiguration>( 1U, DEFAULT_EXTENDEDDATA_TRIGGER_VALUE, true, m_RecordElement, false, std::vector<std::pair<std::string, std::string>>{ std::make_pair( "Instance1", "Process1" ) } ), 
      std::make_shared<ExtendedDataConfiguration>( 2U, DEFAULT_EXTENDEDDATA_TRIGGER_VALUE, false, std::vector<DiagnosticParameter>{}, false, std::vector<std::pair<std::string, std::string>>{ std::make_pair( "Instance2", "Process2" ) } ),
      std::make_shared<ExtendedDataConfiguration>( 3U, DEFAULT_EXTENDEDDATA_TRIGGER_VALUE, true, m_recordElementSingleInternalUpCounter, false, std::vector<std::pair<std::string, std::string>>{ std::make_pair( "Instance3", "Process3" ) } ),
      std::make_shared<ExtendedDataConfiguration>( 4U, DEFAULT_EXTENDEDDATA_TRIGGER_VALUE, true, m_recordElementSingleInternalOccurence, false, std::vector<std::pair<std::string, std::string>>{ std::make_pair( "Instance4", "Process4" ) } ),
      std::make_shared<ExtendedDataConfiguration>( 5U, DEFAULT_EXTENDEDDATA_TRIGGER_VALUE, true, m_recordElementSingleFDC, false, std::vector<std::pair<std::string, std::string>>{ std::make_pair( "Instance5", "Process5" ) } )
   };
   std::vector<std::shared_ptr<ExtendedDataConfiguration>> const   m_ConfigExtendedDataEmpty {};

   const std::vector<dem::EventRecordData>                         m_MockEventRecordDefinitionTable =
#if defined( DEFINE_FEATURE_DEM_EVENT_RECORD_DATA_V1 ) && ( 1 == DEFINE_FEATURE_DEM_EVENT_RECORD_DATA_V1 )
   {
      // ok                                                        * ok          * Occurrence                                               *   DiagnosticEvent     *   ??     *   ??,                         * severity * warning   * enable  * Clear      * Ageing  * clear on  * clear on  *  change    *   fail  *  pass  * max   * Aging Cycle     * TestFrequency    * DTC Block List     *  Blocking Mode   * Application-ID                                               * Freeze Frame Data                 * Snapshot Data
      // ITC                                                       * DTC         * Counter                                                  *   eventFailureCycle   *   report *   variant,                    * severity * warning   * enable  * Clear      * Ageing  * clear on  * clear on  *  change    *   fail  *  pass  * max   * Aging Cycle     * TestFrequency    * DTC Block List     *  Blocking Mode   * Application-ID                                               * Freeze Frame Data                 * Snapshot Data
      //                                                           * (inc. FTB)  * Algorithm                                                *   Counter             *   TYP    *                               * priority * indicator * Logging * allowed    * allowed * FirstPass * Startup   *  without   *   delta *  delta * age   *                 *                  *                    *  Blocking Mode   * for retrigger                                                *                                   * (max Elements
      //                                                           *                                                                        *   Threshold           *                               *          *           *         *            *         *           *           *  debounce  *   [ms]  *  [ms]  *       *                 *                  *                    *                  *                                                              *                                   *  or final 0)
      { 0x00000001 /*ITC_USB2_HUB_NOT_DETECTED*/, 0x300002, TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED, 2U, OccurrenceCounterProcessing::TEST_FAILED_BIT, true /*AGING_ALLOWED*/, false /*AGING_REQUIRES_TESTED_CYCLE*/, 3 /*AGING_THRESHOLD*/, DEFAULT_AGING_CYCLE_VALUE, m_agingStrategy_sp, eDiagnosticStatusBitHandlingTestFailedSinceLastClear::NORMAL, DEFAULT_SEVERITY_VALUE, DEFAULT_SIGNIFICANCE_VALUE, true /*ON_FIRST_OCCURRENCE_STORAGE*/, DEFAULT_SNAPSHOTDATA_NAME_VALUE, eTypeOfSnapshotDataRecordNumeration::CALCULATED, 2U, m_SnapDid, m_spSnapCollectionStrategy, m_ConfiguredSnaphot, "", nullptr, m_ConfigExtendedData, "Ignition", std::make_shared<DebounceStrategy_Default>( "DebounceStrategy_Default" ) /*,               BASE  ,     V_VAR1,                          1,         false,    true,      true,       true,       false,      false,      false,          0,      0,   40,     AGE_IGN_START,      CONTINUOUSLY,  {0},                     BM_DIAG     ,    DIAGLOG_RETRIGGER_ID_CCA  | CCA_C_U16_APP_DEVICEMANAGER,        {XD_AGE_CTR, XD_OCC_CTR ,XD_ALL},            {0} */ },
      { 0x00000002 /*ITC_USB2_HUB_NOT_DETECTED*/, 0x300011, TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED_ONCE_A_OPERATION_CYCLE, 2U, OccurrenceCounterProcessing::TEST_FAILED_BIT, true /*AGING_ALLOWED*/, true /*AGING_REQUIRES_TESTED_CYCLE*/, 3 /*AGING_THRESHOLD*/, DEFAULT_AGING_CYCLE_VALUE, m_agingStrategy_sp, eDiagnosticStatusBitHandlingTestFailedSinceLastClear::AGING_AND_DISPLACEMENT, DEFAULT_SEVERITY_VALUE, DEFAULT_SIGNIFICANCE_VALUE, false /*ON_FIRST_OCCURRENCE_STORAGE*/, DEFAULT_SNAPSHOTDATA_NAME_VALUE, eTypeOfSnapshotDataRecordNumeration::CALCULATED, 2U, m_SnapDid, m_spSnapCollectionStrategy, m_ConfiguredSnaphot, "", nullptr, m_ConfigExtendedData, "Ignition", std::make_shared<DebounceStrategy_Default>( "DebounceStrategy_Default" ) /*,               BASE  ,     V_VAR1,                          1,         false,    true,      true,       true,       false,      false,      false,          0,      0,   40,     AGE_IGN_START,      CONTINUOUSLY,  {0},                     BM_DIAG     ,    DIAGLOG_RETRIGGER_ID_CCA  | CCA_C_U16_APP_DEVICEMANAGER,        {XD_AGE_CTR, XD_OCC_CTR ,XD_ALL},            {0} */ },
      { 0x00000003 /*ITC_USB2_HUB_NOT_DETECTED*/, 0x300012, TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED, 2U, OccurrenceCounterProcessing::CONFIRMED_DTC_BIT, DEFAULT_AGING_ALLOWED_VALUE, DEFAULT_AGING_REQUIRES_TESTED_CYCLE_VALUE, DEFAULT_AGING_THRESHOLD_VALUE, DEFAULT_AGING_CYCLE_VALUE, m_agingStrategy_sp, DEFAULT_STATUS_BIT_HANDLING_TEST_FAILED_SINCE_LAST_CLEAR, DEFAULT_SEVERITY_VALUE, DEFAULT_SIGNIFICANCE_VALUE, DEFAULT_ON_FIRST_OCCURRENCE_STORAGE_VALUE, DEFAULT_SNAPSHOTDATA_NAME_VALUE, eTypeOfSnapshotDataRecordNumeration::CALCULATED, 2U, m_SnapDid, m_spSnapCollectionStrategy, m_ConfiguredSnaphot, "", nullptr, m_ConfigExtendedData, "Ignition", std::make_shared<DebounceStrategy_Default>( "DebounceStrategy_Default" ) /*,               BASE  ,     V_VAR1,                          1,         false,    true,      true,       true,       false,      false,      false,          0,      0,   40,     AGE_IGN_START,      CONTINUOUSLY,  {0},                     BM_DIAG     ,    DIAGLOG_RETRIGGER_ID_CCA  | CCA_C_U16_APP_DEVICEMANAGER,        {XD_AGE_CTR, XD_OCC_CTR ,XD_ALL},            {0} */ },
      { 0x00000004 /*ITC_USB2_HUB_NOT_DETECTED*/, 0x300013, TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED_ONCE_A_OPERATION_CYCLE, 2U, OccurrenceCounterProcessing::CONFIRMED_DTC_BIT, DEFAULT_AGING_ALLOWED_VALUE, DEFAULT_AGING_REQUIRES_TESTED_CYCLE_VALUE, 3U /*AgingThreshold*/, DEFAULT_AGING_CYCLE_VALUE, m_agingStrategy_sp, DEFAULT_STATUS_BIT_HANDLING_TEST_FAILED_SINCE_LAST_CLEAR, DEFAULT_SEVERITY_VALUE, DEFAULT_SIGNIFICANCE_VALUE, DEFAULT_ON_FIRST_OCCURRENCE_STORAGE_VALUE, DEFAULT_SNAPSHOTDATA_NAME_VALUE, eTypeOfSnapshotDataRecordNumeration::CALCULATED, 2U, m_SnapDid, m_spSnapCollectionStrategy, m_ConfiguredSnaphot, "", nullptr, m_ConfigExtendedData, "Ignition", std::make_shared<DebounceStrategy_CounterBased_Default>( "DebounceStrategy_CounterBased_Default", 0, 2, -2 ) /*,               BASE  ,     V_VAR1,                          1,         false,    true,      true,       true,       false,      false,      false,          0,      0,   40,     AGE_IGN_START,      CONTINUOUSLY,  {0},                     BM_DIAG     ,    DIAGLOG_RETRIGGER_ID_CCA  | CCA_C_U16_APP_DEVICEMANAGER,        {XD_AGE_CTR, XD_OCC_CTR ,XD_ALL},            {0} */ }
   };
#else
   {
      // ok                                                        * ok          * Occurrence                                               *   DiagnosticEvent     *   ??     *   ??,                         * severity * warning   * enable  * Clear      * Ageing  * clear on  * clear on  *  change    *   fail  *  pass  * max   * Aging Cycle     * TestFrequency    * DTC Block List     *  Blocking Mode   * Application-ID                                               * Freeze Frame Data                 * Snapshot Data
      // ITC                                                       * DTC         * Counter                                                  *   eventFailureCycle   *   report *   variant,                    * severity * warning   * enable  * Clear      * Ageing  * clear on  * clear on  *  change    *   fail  *  pass  * max   * Aging Cycle     * TestFrequency    * DTC Block List     *  Blocking Mode   * Application-ID                                               * Freeze Frame Data                 * Snapshot Data
      //                                                           * (inc. FTB)  * Algorithm                                                *   Counter             *   TYP    *                               * priority * indicator * Logging * allowed    * allowed * FirstPass * Startup   *  without   *   delta *  delta * age   *                 *                  *                    *  Blocking Mode   * for retrigger                                                *                                   * (max Elements
      //                                                           *                                                                        *   Threshold           *                               *          *           *         *            *         *           *           *  debounce  *   [ms]  *  [ms]  *       *                 *                  *                    *                  *                                                              *                                   *  or final 0)
      { 0x00000001 /*ITC_USB2_HUB_NOT_DETECTED*/, 0x300002, TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED, 2U, "Ignition", std::make_shared<DebounceStrategy_Default>( "DebounceStrategy_Default" ) /*,               BASE  ,     V_VAR1,                          1,         false,    true,      true,       true,       false,      false,      false,          0,      0,   40,     AGE_IGN_START,      CONTINUOUSLY,  {0},                     BM_DIAG     ,    DIAGLOG_RETRIGGER_ID_CCA  | CCA_C_U16_APP_DEVICEMANAGER,        {XD_AGE_CTR, XD_OCC_CTR ,XD_ALL},            {0} */ },
      { 0x00000002 /*ITC_USB2_HUB_NOT_DETECTED*/, 0x300011, TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED_ONCE_A_OPERATION_CYCLE, 2U, "Ignition", std::make_shared<DebounceStrategy_Default>( "DebounceStrategy_Default" ) /*,               BASE  ,     V_VAR1,                          1,         false,    true,      true,       true,       false,      false,      false,          0,      0,   40,     AGE_IGN_START,      CONTINUOUSLY,  {0},                     BM_DIAG     ,    DIAGLOG_RETRIGGER_ID_CCA  | CCA_C_U16_APP_DEVICEMANAGER,        {XD_AGE_CTR, XD_OCC_CTR ,XD_ALL},            {0} */ },
      { 0x00000003 /*ITC_USB2_HUB_NOT_DETECTED*/, 0x300012, TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED, 2U, "Ignition", std::make_shared<DebounceStrategy_Default>( "DebounceStrategy_Default" ) /*,               BASE  ,     V_VAR1,                          1,         false,    true,      true,       true,       false,      false,      false,          0,      0,   40,     AGE_IGN_START,      CONTINUOUSLY,  {0},                     BM_DIAG     ,    DIAGLOG_RETRIGGER_ID_CCA  | CCA_C_U16_APP_DEVICEMANAGER,        {XD_AGE_CTR, XD_OCC_CTR ,XD_ALL},            {0} */ },
      { 0x00000004 /*ITC_USB2_HUB_NOT_DETECTED*/, 0x300013, TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED_ONCE_A_OPERATION_CYCLE, 2U, "Ignition", std::make_shared<DebounceStrategy_CounterBased_Default>( "DebounceStrategy_CounterBased_Default", 0, 2, -2 ) /*,               BASE  ,     V_VAR1,                          1,         false,    true,      true,       true,       false,      false,      false,          0,      0,   40,     AGE_IGN_START,      CONTINUOUSLY,  {0},                     BM_DIAG     ,    DIAGLOG_RETRIGGER_ID_CCA  | CCA_C_U16_APP_DEVICEMANAGER,        {XD_AGE_CTR, XD_OCC_CTR ,XD_ALL},            {0} */ }
   };
#endif

#if defined( DEFINE_FEATURE_DEM_EVENT_RECORD_DATA_V1 ) && ( 1 == DEFINE_FEATURE_DEM_EVENT_RECORD_DATA_V1 )
   const std::vector<dem::EventRecordData>                         m_MockEventRecordSnapshotEmptyDefinitionTable =
   {
      // ok                                                        * ok          * Occurrence                                               *   DiagnosticEvent     *   ??     *   ??,                         * severity * warning   * enable  * Clear      * Ageing  * clear on  * clear on  *  change    *   fail  *  pass  * max   * Aging Cycle     * TestFrequency    * DTC Block List     *  Blocking Mode   * Application-ID                                               * Freeze Frame Data                 * Snapshot Data
      // ITC                                                       * DTC         * Counter                                                  *   eventFailureCycle   *   report *   variant,                    * severity * warning   * enable  * Clear      * Ageing  * clear on  * clear on  *  change    *   fail  *  pass  * max   * Aging Cycle     * TestFrequency    * DTC Block List     *  Blocking Mode   * Application-ID                                               * Freeze Frame Data                 * Snapshot Data
      //                                                           * (inc. FTB)  * Algorithm                                                *   Counter             *   TYP    *                               * priority * indicator * Logging * allowed    * allowed * FirstPass * Startup   *  without   *   delta *  delta * age   *                 *                  *                    *  Blocking Mode   * for retrigger                                                *                                   * (max Elements
      //                                                           *                                                                        *   Threshold           *                               *          *           *         *            *         *           *           *  debounce  *   [ms]  *  [ms]  *       *                 *                  *                    *                  *                                                              *                                   *  or final 0)
      { 0x00000001 /*ITC_USB2_HUB_NOT_DETECTED*/,
          0x300011,
          TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED_ONCE_A_OPERATION_CYCLE,
          2U,
          OccurrenceCounterProcessing::TEST_FAILED_BIT,
          DEFAULT_AGING_ALLOWED_VALUE,
          DEFAULT_AGING_REQUIRES_TESTED_CYCLE_VALUE,
          DEFAULT_AGING_THRESHOLD_VALUE,
          DEFAULT_AGING_CYCLE_VALUE,
          m_agingStrategy_sp,
          DEFAULT_STATUS_BIT_HANDLING_TEST_FAILED_SINCE_LAST_CLEAR,
          DEFAULT_SEVERITY_VALUE,
          DEFAULT_SIGNIFICANCE_VALUE,
          DEFAULT_ON_FIRST_OCCURRENCE_STORAGE_VALUE,
          DEFAULT_SNAPSHOTDATA_NAME_VALUE,
          eTypeOfSnapshotDataRecordNumeration::CALCULATED,
          2U,
          m_SnapDid,
          m_spSnapCollectionStrategy,
          m_ConfiguredSnaphotEmpty,
          DEFAULT_EXTENDEDDATA_NAME_VALUE,
          nullptr,
          {},
          "Ignition",
          std::make_shared<DebounceStrategy_Default>( "DebounceStrategy_Default" ) /*,               BASE  ,     V_VAR1,                          1,         false,    true,      true,       true,       false,      false,      false,          0,      0,   40,     AGE_IGN_START,      CONTINUOUSLY,  {0},                     BM_DIAG     ,    DIAGLOG_RETRIGGER_ID_CCA  | CCA_C_U16_APP_DEVICEMANAGER,        {XD_AGE_CTR, XD_OCC_CTR ,XD_ALL},            {0} */ }
   };

   //! \todo: Validator story: dead code needs to be clarified in follow-up story
//   EventRecordData_v1( ITC const                                               f_ITC,
//                       DTC const                                               f_DTC,
//                       TripCounterAlgorithm const                              f_TripCounterAlgorithm                = DEFAULT_TRIP_COUNTER_ALGORITHM_VALUE,
//                       uint8_t const                                           f_TripCounterThreshold                = DEFAULT_TRIP_COUNTER_THRESHOLD_VALUE,
//                       bool const                                              f_AgingAllowed                        = DEFAULT_AGING_ALLOWED_VALUE,
//                       bool const                                              f_AgingRequiresTestedCycle            = DEFAULT_AGING_REQUIRES_TESTED_CYCLE_VALUE,
//                       uint8_t const                                           f_AgingThreshold                      = DEFAULT_AGING_THRESHOLD_VALUE,
//                       std::string const                                       f_AgingCycle                          = DEFAULT_AGING_CYCLE_VALUE,
//                       uint8_t const                                           f_Severity                            = DEFAULT_SEVERITY_VALUE,
//                       uint8_t const                                           f_Significance                        = DEFAULT_SIGNIFICANCE_VALUE,
//                       bool const                                              f_ImmediateNvDataStorageOnFirstOccurrence  = DEFAULT_ON_FIRST_OCCURRENCE_STORAGE_VALUE,
//                       std::string const                                       f_SnapshotData_Name                   = DEFAULT_SNAPSHOTDATA_NAME_VALUE,
//                       eTypeOfSnapshotDataRecordNumeration                     f_SnapshotData_TypeOfRecordNumeration = DEFAULT_SNAPSHOTDATA_TYPE_RECORD_NUMERATION_VALUE,
//                       uint16_t                                                f_SnapshotData_MaxNumberOfRecords     = DEFAULT_SNAPSHOTDATA_MAX_NUMBER_OF_RECORDS_VALUE,
//                       std::vector<uint16_t>                                   f_SnapshotData_FreezeFrameIDs         = {},
//                       std::shared_ptr<SnapshotDataCollectionStrategy>         f_SnapshotData_CollectionStrategy     = nullptr,
//                       std::vector<std::shared_ptr<SnapshotDataConfiguration>> f_SnapshotData_Configured             = {},
//                       std::string                                             f_ExtendedData_Name                   = DEFAULT_EXTENDEDDATA_NAME_VALUE,
//                       std::shared_ptr<ExtendedDataCollectionStrategy>         f_ExtendedData_CollectionStrategy     = nullptr,
//                       std::vector<std::shared_ptr<ExtendedDataConfiguration>> f_ExtendedData_Config                 = {},
//                       std::string const                                       f_OperationCycle                      = DEFAULT_OPERATION_CYCLE_VALUE,
//                       std::shared_ptr<DebounceStrategy> const                 f_DebounceStrategy                    = nullptr
//                       )
#else
   const std::vector<dem::EventRecordData>                         m_MockEventRecordSnapshotEmptyDefinitionTable =
   {
      // ok                                                        * ok          * Occurrence                                               *   DiagnosticEvent     *   ??     *   ??,                         * severity * warning   * enable  * Clear      * Ageing  * clear on  * clear on  *  change    *   fail  *  pass  * max   * Aging Cycle     * TestFrequency    * DTC Block List     *  Blocking Mode   * Application-ID                                               * Freeze Frame Data                 * Snapshot Data
      // ITC                                                       * DTC         * Counter                                                  *   eventFailureCycle   *   report *   variant,                    * severity * warning   * enable  * Clear      * Ageing  * clear on  * clear on  *  change    *   fail  *  pass  * max   * Aging Cycle     * TestFrequency    * DTC Block List     *  Blocking Mode   * Application-ID                                               * Freeze Frame Data                 * Snapshot Data
      //                                                           * (inc. FTB)  * Algorithm                                                *   Counter             *   TYP    *                               * priority * indicator * Logging * allowed    * allowed * FirstPass * Startup   *  without   *   delta *  delta * age   *                 *                  *                    *  Blocking Mode   * for retrigger                                                *                                   * (max Elements
      //                                                           *                                                                        *   Threshold           *                               *          *           *         *            *         *           *           *  debounce  *   [ms]  *  [ms]  *       *                 *                  *                    *                  *                                                              *                                   *  or final 0)
      { 0x00000001 /*ITC_USB2_HUB_NOT_DETECTED*/, 0x300011, TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED_ONCE_A_OPERATION_CYCLE, 2U, "Ignition", std::make_shared<DebounceStrategy_Default>( "DebounceStrategy_Default" ) /*,               BASE  ,     V_VAR1,                          1,         false,    true,      true,       true,       false,      false,      false,          0,      0,   40,     AGE_IGN_START,      CONTINUOUSLY,  {0},                     BM_DIAG     ,    DIAGLOG_RETRIGGER_ID_CCA  | CCA_C_U16_APP_DEVICEMANAGER,        {XD_AGE_CTR, XD_OCC_CTR ,XD_ALL},            {0} */ }
   };
#endif

#if defined( DEFINE_FEATURE_DEM_EVENT_RECORD_DATA_V1 ) && ( 1 == DEFINE_FEATURE_DEM_EVENT_RECORD_DATA_V1 )
   const std::vector<dem::EventRecordData>                         m_MockEventRecordDefinitionTableWithInvalidDtc =
   {
      // ok                                                        * ok          * Occurrence                                               *   DiagnosticEvent     *   ??     *   ??,                         * severity * warning   * enable  * Clear      * Ageing  * clear on  * clear on  *  change    *   fail  *  pass  * max   * Aging Cycle     * TestFrequency    * DTC Block List     *  Blocking Mode   * Application-ID                                               * Freeze Frame Data                 * Snapshot Data
      // ITC                                                       * DTC         * Counter                                                  *   eventFailureCycle   *   report *   variant,                    * severity * warning   * enable  * Clear      * Ageing  * clear on  * clear on  *  change    *   fail  *  pass  * max   * Aging Cycle     * TestFrequency    * DTC Block List     *  Blocking Mode   * Application-ID                                               * Freeze Frame Data                 * Snapshot Data
      //                                                           * (inc. FTB)  * Algorithm                                                *   Counter             *   TYP    *                               * priority * indicator * Logging * allowed    * allowed * FirstPass * Startup   *  without   *   delta *  delta * age   *                 *                  *                    *  Blocking Mode   * for retrigger                                                *                                   * (max Elements
      //                                                           *                                                                        *   Threshold           *                               *          *           *         *            *         *           *           *  debounce  *   [ms]  *  [ms]  *       *                 *                  *                    *                  *                                                              *                                   *  or final 0)
      { 0x00000001 /*ITC_USB2_HUB_NOT_DETECTED*/,
          0xFFFFFF,
          TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED_ONCE_A_OPERATION_CYCLE,
          2U,
          OccurrenceCounterProcessing::TEST_FAILED_BIT,
          DEFAULT_AGING_ALLOWED_VALUE,
          DEFAULT_AGING_REQUIRES_TESTED_CYCLE_VALUE,
          DEFAULT_AGING_THRESHOLD_VALUE,
          DEFAULT_AGING_CYCLE_VALUE,
          m_agingStrategy_sp,
          DEFAULT_STATUS_BIT_HANDLING_TEST_FAILED_SINCE_LAST_CLEAR,
          DEFAULT_SEVERITY_VALUE,
          DEFAULT_SIGNIFICANCE_VALUE,
          DEFAULT_ON_FIRST_OCCURRENCE_STORAGE_VALUE,
          DEFAULT_SNAPSHOTDATA_NAME_VALUE,
          eTypeOfSnapshotDataRecordNumeration::CALCULATED,
          2U,
          m_SnapDid,
          m_spSnapCollectionStrategy,
          m_ConfiguredSnaphotEmpty,
          DEFAULT_EXTENDEDDATA_NAME_VALUE,
          nullptr,
          {},
          "Ignition",
          std::make_shared<DebounceStrategy_Default>( "DebounceStrategy_Default" ) /*,               BASE  ,     V_VAR1,                          1,         false,    true,      true,       true,       false,      false,      false,          0,      0,   40,     AGE_IGN_START,      CONTINUOUSLY,  {0},                     BM_DIAG     ,    DIAGLOG_RETRIGGER_ID_CCA  | CCA_C_U16_APP_DEVICEMANAGER,        {XD_AGE_CTR, XD_OCC_CTR ,XD_ALL},            {0} */ }
   };
#else
   const std::vector<dem::EventRecordData>                         m_MockEventRecordDefinitionTableWithInvalidDtc =
   {
      // ok                                                        * ok          * Occurrence                                               *   DiagnosticEvent     *   ??     *   ??,                         * severity * warning   * enable  * Clear      * Ageing  * clear on  * clear on  *  change    *   fail  *  pass  * max   * Aging Cycle     * TestFrequency    * DTC Block List     *  Blocking Mode   * Application-ID                                               * Freeze Frame Data                 * Snapshot Data
      // ITC                                                       * DTC         * Counter                                                  *   eventFailureCycle   *   report *   variant,                    * severity * warning   * enable  * Clear      * Ageing  * clear on  * clear on  *  change    *   fail  *  pass  * max   * Aging Cycle     * TestFrequency    * DTC Block List     *  Blocking Mode   * Application-ID                                               * Freeze Frame Data                 * Snapshot Data
      //                                                           * (inc. FTB)  * Algorithm                                                *   Counter             *   TYP    *                               * priority * indicator * Logging * allowed    * allowed * FirstPass * Startup   *  without   *   delta *  delta * age   *                 *                  *                    *  Blocking Mode   * for retrigger                                                *                                   * (max Elements
      //                                                           *                                                                        *   Threshold           *                               *          *           *         *            *         *           *           *  debounce  *   [ms]  *  [ms]  *       *                 *                  *                    *                  *                                                              *                                   *  or final 0)
      { 0x00000001 /*ITC_USB2_HUB_NOT_DETECTED*/, 0xFFFFFF, TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED_ONCE_A_OPERATION_CYCLE, 2U, "Ignition", std::make_shared<DebounceStrategy_Default>( "DebounceStrategy_Default" ) /*,               BASE  ,     V_VAR1,                          1,         false,    true,      true,       true,       false,      false,      false,          0,      0,   40,     AGE_IGN_START,      CONTINUOUSLY,  {0},                     BM_DIAG     ,    DIAGLOG_RETRIGGER_ID_CCA  | CCA_C_U16_APP_DEVICEMANAGER,        {XD_AGE_CTR, XD_OCC_CTR ,XD_ALL},            {0} */ }
   };
#endif

   std::vector<std::shared_ptr<dem::EventMemoryConfigurationData>> m_MockEventMemoryConfigs =
   {
      /*                                                   Memory Name         Memory Id    ProtocolId  StatusAvailabilityMask  vector to record        FileName       */
      std::make_shared<dem::EventMemoryConfigurationData>( "TestEventMemory",  0x01, 0x01, 0x7F, m_MockEventRecordDefinitionTable,               "dem.log" ),
      std::make_shared<dem::EventMemoryConfigurationData>( "TestEventMemory",  0x02, 0x01, 0x7F, m_MockEventRecordDefinitionTable,               "dem.log" ),
      std::make_shared<dem::EventMemoryConfigurationData>( "TestEventMemory",  0x03, 0x01, 0x7F, m_MockEventRecordDefinitionTableWithInvalidDtc, "dem.log" ),
      std::make_shared<dem::EventMemoryConfigurationData>( "TestEventMemory",  0x01, 0x01, 0x7F, m_MockEventRecordDefinitionTable,               "IdoNotExists.log" ),
      std::make_shared<dem::EventMemoryConfigurationData>( "TestEventMemory",  0x01, 0x01, 0x7F, m_MockEventRecordDefinitionTable,               "TEST.log" ),
      std::make_shared<dem::EventMemoryConfigurationData>( "TestEventMemory2", 0x05, 0x01, 0x7F, m_MockEventRecordDefinitionTable,               "TEST.log" ),
   };
};


class MockDemEventMemory
   : public EventMemory
// public enable_shared_from_this<dia_MockDemEventMemory>
{
public:
   //! this is the only class constructor subclasses can use
   MockDemEventMemory( std::unique_ptr<EventMemoryConfiguration> pConfig )
      : EventMemory( move( pConfig ) )
   {
      //By default call the non mock version of clear (EventMemory::clear())
      ON_CALL( *this, clear ).WillByDefault( [this]( const uint32_t f_dtcMask ) -> tDiaResult
            {
               return mock_call_nonmock_clear( f_dtcMask );
            } );

      //By default call the non mock version of processTestReport (EventMemory::processTestReport())
      ON_CALL( *this, processTestReport ).WillByDefault( [this]( std::shared_ptr<const TestReport> const& f_Report ) -> tDiaResult
            {
               return mock_call_nomock_processTestReport( f_Report );
            } );

      ::testing::Mock::AllowLeak( this );
   }

   //! class destructor
   ~MockDemEventMemory() override
   {
   }

   //  //mock methods
   //     MOCK_METHOD0(setup, tDiaResult());
   //     MOCK_METHOD0(tearDown, tDiaResult());
   //     MOCK_METHOD2(startControl, tDiaResult( std::vector<tArgsType>& , bool));
   //     MOCK_METHOD0(stopControl, tDiaResult());
   //     MOCK_METHOD2(clearDTC, tDiaResult(std::vector<uint16_t>&, uint32_t));
   //     MOCK_METHOD0(close, tDiaResult());
   tDiaResult mockAddEventRecords();
   tDiaResult mockEmptyRecordsVector();

   void mockAddNullptrEventRecord()
   {
      std::shared_ptr<EventRecord> pRecord;

      m_EventRecords.push_back( pRecord );
   }

   // hold a ptr to the test eventrecords
   std::vector<std::shared_ptr<EventRecord>> mpvecEventRecords;

   // holds Test Data for Memeroy Configuration
   MockMemoryData m_MemoryData;

   //mock methods
   MOCK_METHOD2( processGetFDCByDTC, tDiaResult( uint32_t const, int8_t& ) );
   MOCK_METHOD2( processGetFDCByITC, tDiaResult( uint32_t const, int8_t& ) );
   MOCK_METHOD2( getStatusByDTC, tDiaResult( DTC const, uint8_t& ) );
   MOCK_METHOD2( getStatusByITC, tDiaResult( ITC const, uint8_t& ) );
   MOCK_CONST_METHOD2( processGetNumberOfDTCByStatusMask, tDiaResult( uint8_t const, uint32_t& ) );
   MOCK_METHOD3( getSnapshotData, tDiaResult( DTC const, uint8_t const, std::vector<std::shared_ptr<SnapshotDataRecord>>& ) );
   MOCK_METHOD3( getExtendedData, tDiaResult( DTC const, uint8_t const, std::vector<std::shared_ptr<ExtendedDataRecord>>& ) );
   MOCK_METHOD1( clear, tDiaResult( const uint32_t ) );
   MOCK_METHOD1( processTestReport, tDiaResult( std::shared_ptr<const TestReport> const& ) );
   MOCK_METHOD1( setControlDTC, tDiaResult( const uint8_t ) );

   tDiaResult mock_call_nonmock_clear( const uint32_t f_dtcMask )
   {
      return EventMemory::clear( f_dtcMask );
   }

   std::vector<std::shared_ptr<EventRecord>> const& mock_get_m_EventRecords() const
   {
      return m_EventRecords;
   }

   tDiaResult mock_processGetFDCByDTC( DTC const f_DTC, int8_t& f_FDC )
   {
      return EventMemory::processGetFDCByDTC( f_DTC, f_FDC );
   }

   tDiaResult mock_processGetFDCByITC( ITC const f_ITC, int8_t& f_FDC )
   {
      return EventMemory::processGetFDCByITC( f_ITC, f_FDC );
   }

   tDiaResult mock_processGetNumberOfDTCByStatusMask( uint8_t const f_StatusMask, uint32_t& f_NumberOfDTC ) const
   {
      return EventMemory::processGetNumberOfDTCByStatusMask( f_StatusMask, f_NumberOfDTC );
   }

   tDiaResult mock_clearAll()
   {
      return EventMemory::clearAll();
   }

   tDiaResult mock_call_nomock_processTestReport( std::shared_ptr<const TestReport> const& f_Report )
   {
      return EventMemory::processTestReport( f_Report );
   }

   class EventRecordWrapper
      : public EventRecord
   {
public:
      std::map<uint8_t, std::shared_ptr<SnapshotDataRecord>>& getSnapshotDataRecords()
      {
         return m_SnapshotDataRecordsMap;
      }

      void invalidateSnapshotDataRecord()
      {
         for( auto mapElem : m_SnapshotDataRecordsMap )
         {
            mapElem.second = nullptr;
         }
      }
   };

   void mock_invalidateEventRecord()
   {
      for( auto itEventRecord = m_EventRecords.begin(); itEventRecord < m_EventRecords.end(); ++itEventRecord )
      {
         ( (EventRecordWrapper*) itEventRecord->get() )->invalidateSnapshotDataRecord();
      }
   }
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_UTESTS_MOCKS_DIA_MOCK_DEM_EVENT_MEMORY_H_INCLUDED
