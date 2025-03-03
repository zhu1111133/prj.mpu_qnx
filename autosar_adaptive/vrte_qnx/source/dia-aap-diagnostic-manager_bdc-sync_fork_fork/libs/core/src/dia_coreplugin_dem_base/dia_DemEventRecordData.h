/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_DEM_BASE_DIA_DEM_EVENT_RECORD_DATA_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_DIA_DEM_EVENT_RECORD_DATA_H_INCLUDED

#include <dia_core.h>

#include "dia_DemFeatureToggle.h"

#include <dia_DemTypes.h>
#include <dia_DemEventRecordDebounceStrategy.h>

#include <dia_DemAgingStrategy.h>

#include <dia_DemSnapshotDataCollectionStrategy.h>
#include <dia_DemExtendedDataCollectionStrategy.h>
#include <dia_DemSnapshotDataConfiguraton.h>
#include <dia_DemExtendedDataConfiguration.h>

#include <vector>

namespace dia {

namespace dem {

//! \TODO This should be moved into a class like DebounceStrategy --> can be extended easily
enum class TripCounterAlgorithm: uint16_t
{
   DEM_TRIP_COUNTER_ON_EACH_FAILED,                                 //!< counting on each change from PASSED->FAILED
   DEM_TRIP_COUNTER_ON_EACH_FAILED_ONCE_A_OPERATION_CYCLE,          //!< counting on each change from PASSED->FAILED, but only once an Operation cycle // <<<UDS STANDARD>>>
   DEM_TRIP_COUNTER_ON_EACH_CONFIRMED_FAILED,                       //!< counting on each change from PASSED->FAILED (Qualified)
   DEM_TRIP_COUNTER_ON_EACH_CONFIRMED_FAILED_ONCE_A_OPERATION_CYCLE //!< counting on each change from PASSED->FAILED (Qualified), but only once an Operation cycle
};

enum class OccurrenceCounterProcessing: uint8_t
{
   CONFIRMED_DTC_BIT = 0,
   TEST_FAILED_BIT   = 1
};

//! Default values for a EventRecord
constexpr ITC                         DEFAULT_ITC_VALUE { 0U };                                                                                              //!< Default ITC Code
constexpr DTC                         DEFAULT_DTC_VALUE { 0U };                                                                                              //!< Default DTC Code
constexpr TripCounterAlgorithm        DEFAULT_TRIP_COUNTER_ALGORITHM_VALUE { TripCounterAlgorithm::DEM_TRIP_COUNTER_ON_EACH_FAILED_ONCE_A_OPERATION_CYCLE }; //!< Default Trip Counter Algorithm
constexpr uint8_t                     DEFAULT_TRIP_COUNTER_THRESHOLD_VALUE { 1U };                                                                           //!< Default Trip Counter threshold (number of failed in different operation cylces before confirm bit is set)
constexpr OccurrenceCounterProcessing DEFAULT_OCCURENCE_COUNTER_PROCESSING_VALUE { OccurrenceCounterProcessing::TEST_FAILED_BIT };                           //!< Default Occurrence Counter Processing
constexpr char                        DEFAULT_OPERATION_CYCLE_VALUE[] { "Default" };

constexpr bool                                                 DEFAULT_AGING_ALLOWED_VALUE { false };
constexpr bool                                                 DEFAULT_AGING_REQUIRES_TESTED_CYCLE_VALUE { false };
constexpr uint8_t                                              DEFAULT_AGING_THRESHOLD_VALUE { 0U };
static constexpr char                                          DEFAULT_AGING_CYCLE_VALUE[] { "IGNITION" };
constexpr eDiagnosticStatusBitHandlingTestFailedSinceLastClear DEFAULT_STATUS_BIT_HANDLING_TEST_FAILED_SINCE_LAST_CLEAR { eDiagnosticStatusBitHandlingTestFailedSinceLastClear::NORMAL };

constexpr uint8_t DEFAULT_SEVERITY_VALUE { 0U };
constexpr uint8_t DEFAULT_SIGNIFICANCE_VALUE { 0U };

constexpr bool DEFAULT_ON_FIRST_OCCURRENCE_STORAGE_VALUE { false };

constexpr char                                DEFAULT_SNAPSHOTDATA_NAME_VALUE[] { "Default" };
constexpr eTypeOfSnapshotDataRecordNumeration DEFAULT_SNAPSHOTDATA_TYPE_RECORD_NUMERATION_VALUE { eTypeOfSnapshotDataRecordNumeration::CALCULATED };
constexpr uint16_t                            DEFAULT_SNAPSHOTDATA_MAX_NUMBER_OF_RECORDS_VALUE { 1U };
constexpr bool                                DEFAULT_SNAPSHOTDATA_CONFIGURED_UPDATE_VALUE { false };                                                //!< Default SnapshotData Configured Update
constexpr eTriggerDataCapture                 DEFAULT_SNAPSHOTDATA_CONFIGURED_TRIGGER_VALUE { eTriggerDataCapture::ON_FAILED };                      //!< Default SnapshotData Configured Trigger

constexpr char                DEFAULT_EXTENDEDDATA_NAME_VALUE[] { "Default" };
constexpr bool                DEFAULT_EXTENDEDDATA_UPDATE_VALUE { false };                                                      //!< Default ExtendedData Update attribute
constexpr eTriggerDataCapture DEFAULT_EXTENDEDDATA_TRIGGER_VALUE { eTriggerDataCapture::ON_FAILED };                            //!< Default ExtendedData Trigger attribute

//! Interface for EventRecordData
class IEventRecordData
{
public:
   //! virtual destructor
   virtual ~IEventRecordData()
   {
   };

   //! Get DTC value
   virtual DTC getDTC() const = 0;

   //! Get ITC value
   virtual ITC getITC() const = 0;

   //! Get Trip Counter algorithm
   virtual TripCounterAlgorithm getTripCounterAlgorithm() const = 0;

   //! Get Trip Counter threshold
   virtual uint8_t getTripCounterThreshold()  const = 0;

   //! Get Occurence Counter Processing
   virtual OccurrenceCounterProcessing getOccurrenceCounterProcessing() const = 0;

   //! Get Aging allowed value
   virtual bool getAgingAllowed() const = 0;

   //! Get Aging requires tested cycle value
   virtual bool getAgingRequiresTestedCycle() const = 0;

   //! Get Aging threshold
   virtual uint8_t getAgingThreshold() const = 0;

   //! Get Aging cycle value
   virtual std::string getAgingCycle() const = 0;

   // Get Aging strategy
   virtual std::shared_ptr<AgingStrategy> const getAgingStrategy() const = 0;

   // Get status bit handling strategy for TestFailedSinceLastClear
   virtual eDiagnosticStatusBitHandlingTestFailedSinceLastClear getStatusBitHandlingTestFailedSinceLastClear() const = 0;

   //! Get Severity value
   virtual uint8_t getSeverity() const = 0;

   //! Get Significance value
   virtual uint8_t getSignificance() const = 0;

   //! Get ImmediateNvDataStorageOnFirstOccurrence value
   virtual bool getImmediateNvDataStorageOnFirstOccurrence() const = 0;

   //! Get SnapshotData name
   virtual std::string getSnapshotDataName() const = 0;

   //! Get SnapshotData type of numeration computation
   virtual eTypeOfSnapshotDataRecordNumeration getSnapshotDataTypeOfRecordNumeration() const = 0;

   //! Get SnapshotData maximum number of records
   virtual uint16_t getSnapshotDataMaxNumberOfRecords() const = 0;

   //! Get SnapshotData FreezeFrame IDs (Data will be stored within a Snapshot)
   virtual std::vector<uint16_t> const getSnapshotDataFreezeFrameIDs() const = 0;

   //! Get SnapshotData Collection strategy
   virtual std::shared_ptr<SnapshotDataCollectionStrategy> const getSnapshotDataCollectionStrategy() const = 0;

   //! Get SnapshotData configured ones
   virtual std::vector<std::shared_ptr<SnapshotDataConfiguration>> const getSnapshotDataConfigured() const = 0;

   //! Get ExtendedData name
   virtual std::string getExtendedDataName() const = 0;

   //! Get ExtendedData Collection strategy
   virtual std::shared_ptr<ExtendedDataCollectionStrategy> const getExtendedDataCollectionStrategy() const = 0;

   //! Get ExtendedData config
   virtual std::vector<std::shared_ptr<ExtendedDataConfiguration>> const getExtendedDataConfig() const = 0;

   //! Get Operation cycle
   virtual std::string getOperationCycle() const = 0;

   //! Get Debounce strategy
   virtual std::shared_ptr<DebounceStrategy> const getDebounceStrategy() const = 0;
};

//! Default implemention, can be used for inheritance.
class IEventRecordDataImpl
   : public IEventRecordData
{
public:
   DTC getDTC() const override
   {
      return DEFAULT_DTC_VALUE;
   }

   ITC getITC() const override
   {
      return DEFAULT_ITC_VALUE;
   }

   TripCounterAlgorithm getTripCounterAlgorithm() const override
   {
      return DEFAULT_TRIP_COUNTER_ALGORITHM_VALUE;
   }

   uint8_t getTripCounterThreshold() const override
   {
      return DEFAULT_TRIP_COUNTER_THRESHOLD_VALUE;
   }

   OccurrenceCounterProcessing getOccurrenceCounterProcessing() const override
   {
      return DEFAULT_OCCURENCE_COUNTER_PROCESSING_VALUE;
   }

   bool getAgingAllowed() const override
   {
      return DEFAULT_AGING_ALLOWED_VALUE;
   }

   bool getAgingRequiresTestedCycle() const override
   {
      return DEFAULT_AGING_REQUIRES_TESTED_CYCLE_VALUE;
   }

   uint8_t getAgingThreshold() const override
   {
      return DEFAULT_AGING_THRESHOLD_VALUE;
   }

   std::string getAgingCycle() const override
   {
      return DEFAULT_AGING_CYCLE_VALUE;
   }

   std::shared_ptr<AgingStrategy> const getAgingStrategy() const override
   {
      return nullptr;
   }

   eDiagnosticStatusBitHandlingTestFailedSinceLastClear getStatusBitHandlingTestFailedSinceLastClear() const override
   {
      return DEFAULT_STATUS_BIT_HANDLING_TEST_FAILED_SINCE_LAST_CLEAR;
   }

   uint8_t getSeverity() const override
   {
      return DEFAULT_SEVERITY_VALUE;
   }

   uint8_t getSignificance() const override
   {
      return DEFAULT_SIGNIFICANCE_VALUE;
   }

   bool getImmediateNvDataStorageOnFirstOccurrence() const override
   {
      return DEFAULT_ON_FIRST_OCCURRENCE_STORAGE_VALUE;
   }

   std::string getSnapshotDataName() const override
   {
      return DEFAULT_SNAPSHOTDATA_NAME_VALUE;
   }

   eTypeOfSnapshotDataRecordNumeration getSnapshotDataTypeOfRecordNumeration() const override
   {
      return DEFAULT_SNAPSHOTDATA_TYPE_RECORD_NUMERATION_VALUE;
   }

   uint16_t getSnapshotDataMaxNumberOfRecords() const override
   {
      return DEFAULT_SNAPSHOTDATA_MAX_NUMBER_OF_RECORDS_VALUE;
   }

   std::vector<uint16_t> const getSnapshotDataFreezeFrameIDs() const override
   {
      return {};
   }

   std::shared_ptr<SnapshotDataCollectionStrategy> const getSnapshotDataCollectionStrategy() const override
   {
      return nullptr;
   }

   std::vector<std::shared_ptr<SnapshotDataConfiguration>> const getSnapshotDataConfigured() const override
   {
      return {};
   }

   std::string getExtendedDataName() const override
   {
      return DEFAULT_EXTENDEDDATA_NAME_VALUE;
   }

   std::shared_ptr<ExtendedDataCollectionStrategy> const getExtendedDataCollectionStrategy() const override
   {
      return nullptr;
   }

   std::vector<std::shared_ptr<ExtendedDataConfiguration>> const getExtendedDataConfig() const override
   {
      return {};
   }

   std::string getOperationCycle() const override
   {
      return DEFAULT_OPERATION_CYCLE_VALUE;
   }

   std::shared_ptr<DebounceStrategy> const getDebounceStrategy() const override
   {
      return nullptr;
   }
};


//! For legacy support
class EventRecordData_v0
   : public IEventRecordData
{
public:
   ITC const                         m_ITC { DEFAULT_ITC_VALUE };                                                  //!< internal trouble code (might be mapped to external DTC)
   DTC const                         m_DTC { DEFAULT_DTC_VALUE };                                                  //!< diagnostic trouble code (used by customer diagnostics)
   TripCounterAlgorithm              m_TripCounterAlgorithm { DEFAULT_TRIP_COUNTER_ALGORITHM_VALUE };              //!< The algorithm used to increment TripCounter
   uint8_t                           m_TripCounterThreshold { DEFAULT_TRIP_COUNTER_THRESHOLD_VALUE };              //!< The TripCounter threshold -- Confirmation threshold (as per ISO)
   OccurrenceCounterProcessing       m_OccurrenceCounterProcessing { DEFAULT_OCCURENCE_COUNTER_PROCESSING_VALUE }; //!< The occurrence counter triggering type
   std::string                       m_OperationCycle { DEFAULT_OPERATION_CYCLE_VALUE };                           //!< Mapping between ITC and Operation Cycle
   std::shared_ptr<DebounceStrategy> m_DebounceStrategy { nullptr };                                               //!< DebounceStrategy for this EventRecord

public:
   // RULECHECKER_comment(5, 2, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   EventRecordData_v0( ITC const                               f_ITC,
                       DTC const                               f_DTC,
                       TripCounterAlgorithm const              f_TripCounterAlgorithm = DEFAULT_TRIP_COUNTER_ALGORITHM_VALUE,
                       uint8_t const                           f_TripCounterThreshold = DEFAULT_TRIP_COUNTER_THRESHOLD_VALUE,
                       std::string const                       f_OperationCycle       = std::string (DEFAULT_OPERATION_CYCLE_VALUE),
                       std::shared_ptr<DebounceStrategy> const f_DebounceStrategy     = nullptr
                       )
      : IEventRecordData(),
        m_ITC( f_ITC ),
        m_DTC( f_DTC ),
        m_TripCounterAlgorithm( f_TripCounterAlgorithm ),
        m_TripCounterThreshold( f_TripCounterThreshold ),
        m_OperationCycle( f_OperationCycle ),
        m_DebounceStrategy( f_DebounceStrategy )
   {
   }

   EventRecordData_v0()
      : IEventRecordData()
   {
   }

   // // // // // // //
   // //  GETTER  // //
   // // // // // // //

   DTC getDTC() const override
   {
      return m_DTC;
   }

   ITC getITC() const override
   {
      return m_ITC;
   }

   TripCounterAlgorithm getTripCounterAlgorithm() const override
   {
      return m_TripCounterAlgorithm;
   }

   uint8_t getTripCounterThreshold() const override
   {
      return m_TripCounterThreshold;
   }

   OccurrenceCounterProcessing getOccurrenceCounterProcessing() const override
   {
      return m_OccurrenceCounterProcessing;
   }

   bool getAgingAllowed() const override
   {
      return DEFAULT_AGING_ALLOWED_VALUE;
   }

   bool getAgingRequiresTestedCycle() const override
   {
      return DEFAULT_AGING_REQUIRES_TESTED_CYCLE_VALUE;
   }

   uint8_t getAgingThreshold() const override
   {
      return DEFAULT_AGING_THRESHOLD_VALUE;
   }

   std::string getAgingCycle() const override
   {
      return DEFAULT_AGING_CYCLE_VALUE;
   }

   std::shared_ptr<AgingStrategy> const getAgingStrategy() const override
   {
      return nullptr;
   }

   eDiagnosticStatusBitHandlingTestFailedSinceLastClear getStatusBitHandlingTestFailedSinceLastClear() const override
   {
      return DEFAULT_STATUS_BIT_HANDLING_TEST_FAILED_SINCE_LAST_CLEAR;
   }

   uint8_t getSeverity() const override
   {
      return DEFAULT_SEVERITY_VALUE;
   }

   uint8_t getSignificance() const override
   {
      return DEFAULT_SIGNIFICANCE_VALUE;
   }

   bool getImmediateNvDataStorageOnFirstOccurrence() const override
   {
      return DEFAULT_ON_FIRST_OCCURRENCE_STORAGE_VALUE;
   }

   std::string getSnapshotDataName() const override
   {
      return DEFAULT_SNAPSHOTDATA_NAME_VALUE;
   }

   eTypeOfSnapshotDataRecordNumeration getSnapshotDataTypeOfRecordNumeration() const override
   {
      return DEFAULT_SNAPSHOTDATA_TYPE_RECORD_NUMERATION_VALUE;
   }

   uint16_t getSnapshotDataMaxNumberOfRecords() const override
   {
      return DEFAULT_SNAPSHOTDATA_MAX_NUMBER_OF_RECORDS_VALUE;
   }

   std::vector<uint16_t> const getSnapshotDataFreezeFrameIDs() const override
   {
      return {};
   }

   std::shared_ptr<SnapshotDataCollectionStrategy> const getSnapshotDataCollectionStrategy() const override
   {
      return nullptr;
   }

   std::vector<std::shared_ptr<SnapshotDataConfiguration>> const getSnapshotDataConfigured() const override
   {
      return {};
   }

   std::string getExtendedDataName() const override
   {
      return DEFAULT_EXTENDEDDATA_NAME_VALUE;
   }

   std::shared_ptr<ExtendedDataCollectionStrategy> const getExtendedDataCollectionStrategy() const override
   {
      return nullptr;
   }

   std::vector<std::shared_ptr<ExtendedDataConfiguration>> const getExtendedDataConfig() const override
   {
      return {};
   }

   std::string getOperationCycle() const override
   {
      return m_OperationCycle;
   }

   std::shared_ptr<DebounceStrategy> const getDebounceStrategy() const override
   {
      return m_DebounceStrategy;
   }

   // // // // // // //
   // //  SETTER  // //
   // // // // // // //

   void setTripCounterAlgorithm( TripCounterAlgorithm const f_TripCounterAlgorithm )
   {
      m_TripCounterAlgorithm = f_TripCounterAlgorithm;
   };

   void setTripCounterThreshold( uint8_t const f_TripCounterThreshold )
   {
      m_TripCounterThreshold = f_TripCounterThreshold;
   };

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void setOperationCycle( std::string const f_OperationCycle )
   {
      m_OperationCycle = f_OperationCycle;
   }

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void setDebounceStrategy( std::shared_ptr<DebounceStrategy> const f_DebounceStrategy )
   {
      m_DebounceStrategy = f_DebounceStrategy;
   }
};

//! Configuration Layout for EventRecord
//!  Mapping between ITC -> DTC
//!
//!  Binding: DTC --> Operation Cycle
//!  Binding: DTC --> TripCounter
//!  Binding: DTC --> DebounceStrategy
//!
//! \TODO: Define and set default values
class EventRecordData_v1
   : public IEventRecordData
{
private:
   ITC const                                               m_ITC { DEFAULT_ITC_VALUE };                                                                              //!< internal trouble code (might be mapped to external DTC)
   DTC const                                               m_DTC { DEFAULT_DTC_VALUE };                                                                              //!< diagnostic trouble code (used by customer diagnostics)
   TripCounterAlgorithm                                    m_TripCounterAlgorithm { DEFAULT_TRIP_COUNTER_ALGORITHM_VALUE };                                          //!< The algorithm used to increment TripCounter
   uint8_t                                                 m_TripCounterThreshold { DEFAULT_TRIP_COUNTER_THRESHOLD_VALUE };                                          //!< The TripCounter threshold -- Confirmation threshold (as per ISO)
   OccurrenceCounterProcessing                             m_OccurrenceCounterProcessing { DEFAULT_OCCURENCE_COUNTER_PROCESSING_VALUE };                             //!< The occurrence counter triggering type
   bool                                                    m_AgingAllowed { DEFAULT_AGING_ALLOWED_VALUE };                                                           //!< Aging allowed configuration for DTC
   bool                                                    m_AgingRequiresTestedCycle { DEFAULT_AGING_REQUIRES_TESTED_CYCLE_VALUE };                                 //!< Aging allowed configuration for DTC
   uint8_t                                                 m_AgingThreshold { DEFAULT_AGING_THRESHOLD_VALUE };                                                       //!< Aging counter threshold for DTC
   std::string                                             m_AgingCycle { std::string( DEFAULT_AGING_CYCLE_VALUE ) };                                                //!< Name of aging cycle for DTC
   std::shared_ptr<AgingStrategy>                          m_AgingStrategy { nullptr };                                                                              //!< Strategy for aging handling
   eDiagnosticStatusBitHandlingTestFailedSinceLastClear    m_StatusBitHandlingTestFailedSinceLastClear { DEFAULT_STATUS_BIT_HANDLING_TEST_FAILED_SINCE_LAST_CLEAR }; //!< Strategy for setting TestFailedSinceLastClear bit
   uint8_t                                                 m_Severity { DEFAULT_SEVERITY_VALUE };                                                                    //!< severity of DTC
   uint8_t                                                 m_Significance { DEFAULT_SIGNIFICANCE_VALUE };                                                            //!< Significance of DTC
   bool                                                    m_ImmediateNvDataStorageOnFirstOccurrence { DEFAULT_ON_FIRST_OCCURRENCE_STORAGE_VALUE };                  //!< ImmediateNvDataStorageOnFirstOccurrence configuration for DTC
   std::string                                             m_SnapshotData_Name { std::string( DEFAULT_SNAPSHOTDATA_NAME_VALUE ) };                                   //!< Name of the SnapshotData Node
   eTypeOfSnapshotDataRecordNumeration                     m_SnapshotData_TypeOfRecordNumeration { DEFAULT_SNAPSHOTDATA_TYPE_RECORD_NUMERATION_VALUE };              //!< Calculated or Configured Snapshot
   uint16_t                                                m_SnapshotData_MaxNumberOfRecords { DEFAULT_SNAPSHOTDATA_MAX_NUMBER_OF_RECORDS_VALUE };                   //!< Number of Record
   std::vector<uint16_t>                                   m_SnapshotData_FreezeFrameIDs = {};                                                                       //!< Vector with all freeze frame IDs captured within a Snapshot
   std::shared_ptr<SnapshotDataCollectionStrategy>         m_SnapshotData_CollectionStrategy { nullptr };                                                            //!< Strategy for collecting SnapshotData
   std::vector<std::shared_ptr<SnapshotDataConfiguration>> m_SnapshotData_Configured = {};                                                                           //!< Configured SnapshotData (can be empty in case of Calculated)
   std::string                                             m_ExtendedData_Name { std::string( DEFAULT_EXTENDEDDATA_NAME_VALUE ) };
   std::shared_ptr<ExtendedDataCollectionStrategy>         m_ExtendedData_CollectionStrategy { nullptr };
   std::vector<std::shared_ptr<ExtendedDataConfiguration>> m_ExtendedData_Config = {};
   std::string                                             m_OperationCycle { std::string( DEFAULT_OPERATION_CYCLE_VALUE ) };                          //!< Mapping between ITC and Operation Cycle
   std::shared_ptr<DebounceStrategy>                       m_DebounceStrategy { nullptr };                                                             //!< DebounceStrategy for this EventRecord

public:
   // RULECHECKER_comment(7, 14, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   EventRecordData_v1( ITC const                                               f_ITC,
                       DTC const                                               f_DTC,
                       TripCounterAlgorithm const                              f_TripCounterAlgorithm                      = DEFAULT_TRIP_COUNTER_ALGORITHM_VALUE,
                       uint8_t const                                           f_TripCounterThreshold                      = DEFAULT_TRIP_COUNTER_THRESHOLD_VALUE,
                       OccurrenceCounterProcessing const                       f_OccurrenceCounterProcessing               = DEFAULT_OCCURENCE_COUNTER_PROCESSING_VALUE,
                       bool const                                              f_AgingAllowed                              = DEFAULT_AGING_ALLOWED_VALUE,
                       bool const                                              f_AgingRequiresTestedCycle                  = DEFAULT_AGING_REQUIRES_TESTED_CYCLE_VALUE,
                       uint8_t const                                           f_AgingThreshold                            = DEFAULT_AGING_THRESHOLD_VALUE,
                       std::string const                                       f_AgingCycle                                = std::string (DEFAULT_AGING_CYCLE_VALUE),
                       std::shared_ptr<AgingStrategy>                          f_AgingStrategy                             = nullptr,
                       eDiagnosticStatusBitHandlingTestFailedSinceLastClear    f_StatusBitHandlingTestFailedSinceLastClear = DEFAULT_STATUS_BIT_HANDLING_TEST_FAILED_SINCE_LAST_CLEAR,
                       uint8_t const                                           f_Severity                                  = DEFAULT_SEVERITY_VALUE,
                       uint8_t const                                           f_Significance                              = DEFAULT_SIGNIFICANCE_VALUE,
                       bool const                                              f_ImmediateNvDataStorageOnFirstOccurrence   = DEFAULT_ON_FIRST_OCCURRENCE_STORAGE_VALUE,
                       std::string const                                       f_SnapshotData_Name                         = std::string (DEFAULT_SNAPSHOTDATA_NAME_VALUE),
                       eTypeOfSnapshotDataRecordNumeration                     f_SnapshotData_TypeOfRecordNumeration       = DEFAULT_SNAPSHOTDATA_TYPE_RECORD_NUMERATION_VALUE,
                       uint16_t                                                f_SnapshotData_MaxNumberOfRecords           = DEFAULT_SNAPSHOTDATA_MAX_NUMBER_OF_RECORDS_VALUE,
                       std::vector<uint16_t>                                   f_SnapshotData_FreezeFrameIDs               = {},
                       std::shared_ptr<SnapshotDataCollectionStrategy> const   f_SnapshotData_CollectionStrategy           = nullptr,
                       std::vector<std::shared_ptr<SnapshotDataConfiguration>> f_SnapshotData_Configured                   = {},
                       std::string const                                       f_ExtendedData_Name                         = std::string (DEFAULT_EXTENDEDDATA_NAME_VALUE),
                       std::shared_ptr<ExtendedDataCollectionStrategy>         f_ExtendedData_CollectionStrategy           = nullptr,
                       std::vector<std::shared_ptr<ExtendedDataConfiguration>> f_ExtendedData_Config                       = {},
                       std::string const                                       f_OperationCycle                            = std::string (DEFAULT_OPERATION_CYCLE_VALUE),
                       std::shared_ptr<DebounceStrategy> const                 f_DebounceStrategy                          = nullptr
                       )
      : IEventRecordData(),
        m_ITC( f_ITC ),
        m_DTC( f_DTC ),
        m_TripCounterAlgorithm( f_TripCounterAlgorithm ),
        m_TripCounterThreshold( f_TripCounterThreshold ),
        m_OccurrenceCounterProcessing( f_OccurrenceCounterProcessing ),
        m_AgingAllowed( f_AgingAllowed ),
        m_AgingRequiresTestedCycle( f_AgingRequiresTestedCycle ),
        m_AgingThreshold( f_AgingThreshold ),
        m_AgingCycle( f_AgingCycle ),
        m_AgingStrategy( f_AgingStrategy ),
        m_StatusBitHandlingTestFailedSinceLastClear( f_StatusBitHandlingTestFailedSinceLastClear ),
        m_Severity( f_Severity ),
        m_Significance( f_Significance ),
        m_ImmediateNvDataStorageOnFirstOccurrence( f_ImmediateNvDataStorageOnFirstOccurrence ),
        m_SnapshotData_Name( f_SnapshotData_Name ),
        m_SnapshotData_TypeOfRecordNumeration( f_SnapshotData_TypeOfRecordNumeration ),
        m_SnapshotData_MaxNumberOfRecords( f_SnapshotData_MaxNumberOfRecords ),
        m_SnapshotData_FreezeFrameIDs( f_SnapshotData_FreezeFrameIDs ),
        m_SnapshotData_CollectionStrategy( f_SnapshotData_CollectionStrategy ),
        m_SnapshotData_Configured( f_SnapshotData_Configured ),
        m_ExtendedData_Name( f_ExtendedData_Name ),
        m_ExtendedData_CollectionStrategy( f_ExtendedData_CollectionStrategy ),
        m_ExtendedData_Config( f_ExtendedData_Config ),
        m_OperationCycle( f_OperationCycle ),
        m_DebounceStrategy( f_DebounceStrategy )
   {
   }

   //! For easy convert from OLD v0 data structure
   EventRecordData_v1( ITC const                               f_ITC,
                       DTC const                               f_DTC,
                       TripCounterAlgorithm const              f_TripCounterAlgorithm,
                       uint8_t const                           f_TripCounterThreshold,
                       std::string const                       f_OperationCycle   = std::string (DEFAULT_OPERATION_CYCLE_VALUE),
                       std::shared_ptr<DebounceStrategy> const f_DebounceStrategy = nullptr
                       )
      : IEventRecordData(),
        m_ITC( f_ITC ),
        m_DTC( f_DTC ),
        m_TripCounterAlgorithm( f_TripCounterAlgorithm ),
        m_TripCounterThreshold( f_TripCounterThreshold ),
        m_OperationCycle( f_OperationCycle ),
        m_DebounceStrategy( f_DebounceStrategy )
   {
   }

   EventRecordData_v1()
      : IEventRecordData()
   {
   }

   // // // // // // //
   // //  GETTER  // //
   // // // // // // //

   DTC getDTC() const override
   {
      return m_DTC;
   }

   ITC getITC() const override
   {
      return m_ITC;
   }

   TripCounterAlgorithm getTripCounterAlgorithm() const override
   {
      return m_TripCounterAlgorithm;
   }

   uint8_t getTripCounterThreshold() const override
   {
      return m_TripCounterThreshold;
   }

   OccurrenceCounterProcessing getOccurrenceCounterProcessing() const override
   {
      return m_OccurrenceCounterProcessing;
   }

   bool getAgingAllowed() const override
   {
      return m_AgingAllowed;
   }

   bool getAgingRequiresTestedCycle() const override
   {
      return m_AgingRequiresTestedCycle;
   }

   uint8_t getAgingThreshold() const override
   {
      return m_AgingThreshold;
   }

   std::string getAgingCycle() const override
   {
      return m_AgingCycle;
   }

   std::shared_ptr<AgingStrategy> const getAgingStrategy() const override
   {
      return m_AgingStrategy;
   }

   eDiagnosticStatusBitHandlingTestFailedSinceLastClear getStatusBitHandlingTestFailedSinceLastClear() const override
   {
      return m_StatusBitHandlingTestFailedSinceLastClear;
   }

   uint8_t getSeverity() const override
   {
      return m_Severity;
   }

   uint8_t getSignificance() const override
   {
      return m_Significance;
   }

   bool getImmediateNvDataStorageOnFirstOccurrence() const override
   {
      return m_ImmediateNvDataStorageOnFirstOccurrence;
   }

   std::string getSnapshotDataName() const override
   {
      return m_SnapshotData_Name;
   }

   eTypeOfSnapshotDataRecordNumeration getSnapshotDataTypeOfRecordNumeration() const override
   {
      return m_SnapshotData_TypeOfRecordNumeration;
   }

   uint16_t getSnapshotDataMaxNumberOfRecords() const override
   {
      return m_SnapshotData_MaxNumberOfRecords;
   }

   std::vector<uint16_t> const getSnapshotDataFreezeFrameIDs() const override
   {
      return m_SnapshotData_FreezeFrameIDs;
   }

   std::shared_ptr<SnapshotDataCollectionStrategy> const getSnapshotDataCollectionStrategy() const override
   {
      return m_SnapshotData_CollectionStrategy;
   }

   std::vector<std::shared_ptr<SnapshotDataConfiguration>> const getSnapshotDataConfigured() const override
   {
      return m_SnapshotData_Configured;
   }

   std::string getExtendedDataName() const override
   {
      return m_ExtendedData_Name;
   }

   std::shared_ptr<ExtendedDataCollectionStrategy> const getExtendedDataCollectionStrategy() const override
   {
      return m_ExtendedData_CollectionStrategy;
   }

   std::vector<std::shared_ptr<ExtendedDataConfiguration>> const getExtendedDataConfig() const override
   {
      return m_ExtendedData_Config;
   }

   std::string getOperationCycle() const override
   {
      return m_OperationCycle;
   }

   std::shared_ptr<DebounceStrategy> const getDebounceStrategy() const override
   {
      return m_DebounceStrategy;
   }

   uint16_t getSnapshotDataRecordNumber() const
   {
      return m_SnapshotData_MaxNumberOfRecords;
   }

   // // // // // // //
   // //  SETTER  // //
   // // // // // // //

   void setTripCounterAlgorithm( TripCounterAlgorithm const f_TripCounterAlgorithm )
   {
      m_TripCounterAlgorithm = f_TripCounterAlgorithm;
   }

   void setTripCounterThreshold( uint8_t const f_TripCounterThreshold )
   {
      m_TripCounterThreshold = f_TripCounterThreshold;
   }

   void setAgingAllowed( bool const f_AgingAllowed )
   {
      m_AgingAllowed = f_AgingAllowed;
   }

   void setAgingRequiresTestedCycle( bool const f_AgingRequiresTestedCycle )
   {
      m_AgingRequiresTestedCycle = f_AgingRequiresTestedCycle;
   }

   void setAgingThreshold( uint8_t const f_AgingThreshold )
   {
      m_AgingThreshold = f_AgingThreshold;
   }

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void setAgingCycle( std::string const f_AgingCycle )
   {
      m_AgingCycle = f_AgingCycle;
   }

   void setStatusBitHandlingTestFailedSinceLastClear( eDiagnosticStatusBitHandlingTestFailedSinceLastClear const f_type )
   {
      m_StatusBitHandlingTestFailedSinceLastClear = f_type;
   }

   void setSeverity( uint8_t const f_Severity )
   {
      m_Severity = f_Severity;
   }

   void setSignificance( uint8_t const f_Significance )
   {
      m_Significance = f_Significance;
   }

   void setImmediateNvDataStorageOnFirstOccurrence( bool const f_ImmediateNvDataStorageOnFirstOccurrence )
   {
      m_ImmediateNvDataStorageOnFirstOccurrence = f_ImmediateNvDataStorageOnFirstOccurrence;
   }

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void setSnapshotData_Name( std::string const f_SnapshotData_Name )
   {
      m_SnapshotData_Name = f_SnapshotData_Name;
   }

   void setSnapshotData_TypeOfRecordNumeration( eTypeOfSnapshotDataRecordNumeration const f_SnapshotData_TypeOfRecordNumeration )
   {
      m_SnapshotData_TypeOfRecordNumeration = f_SnapshotData_TypeOfRecordNumeration;
   }

   void setSnapshotData_RecordNumber( uint16_t const f_SnapshotData_MaxNumberOfRecords )
   {
      m_SnapshotData_MaxNumberOfRecords = f_SnapshotData_MaxNumberOfRecords;
   }

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void setSnapshotData_FreezeFrameIDs( std::vector<uint16_t> f_SnapshotData_FreezeFrameIDs )
   {
      m_SnapshotData_FreezeFrameIDs = f_SnapshotData_FreezeFrameIDs;
   }

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void setSnapshotData_CollectionStrategy( std::shared_ptr<SnapshotDataCollectionStrategy> f_SnapshotData_CollectionStrategy )
   {
      m_SnapshotData_CollectionStrategy = f_SnapshotData_CollectionStrategy;
   }

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void setSnapshotData_Configured( std::vector<std::shared_ptr<SnapshotDataConfiguration>> f_SnapshotData_Configured )
   {
      m_SnapshotData_Configured = f_SnapshotData_Configured;
   }

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void setOperationCycle( std::string const f_OperationCycle )
   {
      m_OperationCycle = f_OperationCycle;
   }

   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void setDebounceStrategy( std::shared_ptr<DebounceStrategy> const f_DebounceStrategy )
   {
      m_DebounceStrategy = f_DebounceStrategy;
   }
};


//! EventRecordData which shall be used, can be set via FeatureToggle during compilation
typedef std::conditional
   <
      FeatureToggle::FEATURE_DEM_EVENT_RECORD_DATA_V1,
      EventRecordData_v1,
      EventRecordData_v0
   >::type EventRecordData;

}

}

#endif // DIA_COREPLUGIN_DEM_BASE_DIA_DEM_EVENT_RECORD_DATA_H_INCLUDED
