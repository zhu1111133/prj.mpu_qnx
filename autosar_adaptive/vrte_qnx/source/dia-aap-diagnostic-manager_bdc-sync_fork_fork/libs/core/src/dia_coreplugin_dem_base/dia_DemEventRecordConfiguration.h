/*!
 * \file
 *
 * \brief      Configuration Elements of an EventRecord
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

#ifndef DIA_COREPLUGIN_DEM_DEM_EVENT_RECORD_CONFIGURATION_H_INCLUDED
#define DIA_COREPLUGIN_DEM_DEM_EVENT_RECORD_CONFIGURATION_H_INCLUDED

#include <dia_DemAgingStrategy.h>
#include <dia_DemEventRecordData.h>
#include <dia_DemSnapshotDataConfiguraton.h>
#include <dia_DemExtendedDataConfiguration.h>

namespace dia {

namespace dem {

class EventRecordConfiguration
   : public IEventRecordData
{
public:

   //! Constructor
   //!
   //! \param[in] f_CfgData -- EventRecordData used to create EventRecordConfiguration
   EventRecordConfiguration( IEventRecordData const& f_CfgData );

   //! Constructor
   //!
   //! \param[in] f_CfgData -- IEventRecordData used to create EventRecordConfiguration
   EventRecordConfiguration( std::unique_ptr<IEventRecordData> f_CfgData );

   //! Constructor
   //!
   //! \param[in] f_Configuration -- From EventRecordConfiguration we used initialization
   EventRecordConfiguration( EventRecordConfiguration const& f_Configuration );

   //! Constructor will create a default EventRecord using given ITC and DTC
   //!
   //! \param[in] f_ITC -- ITC used for EventRecord
   //! \param[in] f_DTC -- DTC used for EventRecord
   EventRecordConfiguration( ITC const f_ITC, DTC const f_DTC );

   ~EventRecordConfiguration() override
   {
   }

   //! add a snapshot data record configuration to be used in case of a CONFIGURED snapshot data record numeration type
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   tDiaResult addSnapshotDataConfiguration( std::shared_ptr<SnapshotDataConfiguration> f_pConfig );

   //! add snapshot data record configurations to be used in case of a CONFIGURED snapshot data record numeration type
   tDiaResult addSnapshotDataConfigurations( std::vector<std::shared_ptr<SnapshotDataConfiguration>> const& f_pConfigs );

   //! Get ITC of this Event Record.
   //!
   //! \return ITC
   ITC getITC() const override
   {
      return m_ITC;
   }

   //! Get DTC of this Event Record.
   //!
   //! \return DTC
   DTC getDTC() const override
   {
      return m_DTC;
   }

   //! Get TripCounter Algorithm for this EventRecord
   //!
   //! \return TripCounter Algorithm
   TripCounterAlgorithm getTripCounterAlgorithm() const override;

   //! GetEventFailCycleCounterThreshold
   uint8_t getTripCounterThreshold() const override;

   //! Get Occurence Counter Processing for this EventRecord
   //!
   //! \return Occurence Counter Processing
   OccurrenceCounterProcessing getOccurrenceCounterProcessing() const override;

   bool getAgingAllowed() const override;

   bool getAgingRequiresTestedCycle() const override;

   uint8_t getAgingThreshold() const override;

   std::string getAgingCycle() const override;

   std::shared_ptr<AgingStrategy> const getAgingStrategy() const override;

   //! Get the diagnostic status bit handling of testFailedSinceLastClear.
   eDiagnosticStatusBitHandlingTestFailedSinceLastClear getStatusBitHandlingTestFailedSinceLastClear() const override;

   uint8_t getSeverity() const override;

   uint8_t getSignificance() const override;

   //! Get the ImmediateNvDataStorageOnFirstOccurrence value for this EventRecord
   //! If no ImmediateNvDataStorageOnFirstOccurrence is set , we will use DEFAULT_ON_FIRST_OCCURRENCE_STORAGE_VALUE
   //!
   //! \return bool
   //!
   bool getImmediateNvDataStorageOnFirstOccurrence() const override;

   std::string getSnapshotDataName() const override;

   eTypeOfSnapshotDataRecordNumeration getSnapshotDataTypeOfRecordNumeration() const override;

   //! How many SnapshotData records should be kept.
   uint16_t getSnapshotDataMaxNumberOfRecords() const override;

   //! retrieve the list of DIDs to be recorded for a SnapshotData records
   //!
   //! \return vector with all freeze frame IDs
   std::vector<uint16_t> const getSnapshotDataFreezeFrameIDs() const override;

   std::shared_ptr<SnapshotDataCollectionStrategy> const getSnapshotDataCollectionStrategy() const override;

   //! Get Snapshot which will be recorded in case of CONFIGURED snapshot data record numeration type.
   //!
   //! \return vector of SnapshotDataConfiguration
   std::vector<std::shared_ptr<SnapshotDataConfiguration>> const getSnapshotDataConfigured() const override;

   //! Get ExtendedData Name.
   //!
   //! \return string containing Extended Data Name
   std::string getExtendedDataName() const override;

   //! Set ExtendedData strategy for collecting data for record
   //!
   //! \param[in] f_Strategy -- New strategy
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   tDiaResult setExtendedDataCollectionStrategy( std::shared_ptr<ExtendedDataCollectionStrategy> f_Strategy );

   //! Get Extended Data Collection strategy
   //!
   //! \return Extended Data Collection strategy
   std::shared_ptr<ExtendedDataCollectionStrategy> const getExtendedDataCollectionStrategy() const override;

   //! Get Extended Data Configuration
   //!
   //! \return vector of ExtendedDataConfiguration
   std::vector<std::shared_ptr<ExtendedDataConfiguration>> const getExtendedDataConfig() const override;

   std::string getOperationCycle() const override;

   //! Get Debounce Strategy of this Event Record
   //! If Debounce Strategy is not available, we will use DebounceStrategy_Default.
   std::shared_ptr<DebounceStrategy> const getDebounceStrategy() const override;

   //! assign the list of DIDs to be recorded for a snapshot data record
   //!
   //! \param[in] f_FreezeFrameIDs -- vector of freeze frame IDs which shall be captured within a Snapshot
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void setSnapshotDataFreezeFrameIDs( std::vector<uint16_t> const f_FreezeFrameIDs );

   //! Set the number of SnapshotData which shall be keeped.
   //!
   //! \param[in] f_MaxNumber -- New value for number of stored SnapshotData
   void setSnapshotDataMaxNumberOfRecords( uint8_t const f_MaxNumber );

   //! Set SnapShotData strategy for collecting data for record
   //!
   //! \param[in] f_Strategy -- New strategy
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   tDiaResult setSnapshotDataCollectionStrategy( std::shared_ptr<SnapshotDataCollectionStrategy> f_Strategy );

   //! Set a Trigger which will be used in case of Configured SnapshotData collecting.
   //!
   //! \param[in] f_Type -- new Trigger used for creation of SnapshotData
   //!
   void setSnapshotDataTypeOfRecordNumeration( eTypeOfSnapshotDataRecordNumeration const f_Type );

   //! Set the diagnostic status bit handling of testFailedSinceLastClear.
   //!
   //! \param[in] f_type -- new strategy for handling status bit testFailedSinceLastClear
   void setStatusBitHandlingTestFailedSinceLastClear( eDiagnosticStatusBitHandlingTestFailedSinceLastClear const f_type );

   //! Set the aging requires tested cycle value.
   //!
   //! \param[in] f_val -- says if tested cylce is required to change aging value or not
   void setAgingRequiresTestedCycle( bool const f_val );

private:
   ITC const                                               m_ITC { DEFAULT_ITC_VALUE };                                                                              //!< internal trouble code (might be mapped to external DTC)
   DTC const                                               m_DTC { DEFAULT_DTC_VALUE };                                                                              //!< diagnostic trouble code (used by customer diagnostics)
   TripCounterAlgorithm                                    m_TripCounterAlgorithm { DEFAULT_TRIP_COUNTER_ALGORITHM_VALUE };                                          //!< The algorithm used to increment TripCounter
   uint8_t                                                 m_TripCounterThreshold { DEFAULT_TRIP_COUNTER_THRESHOLD_VALUE };                                          //!< The TripCounter threshold -- Confirmation threshold (as per ISO)
   OccurrenceCounterProcessing                             m_OccurrenceCounterProcessing { DEFAULT_OCCURENCE_COUNTER_PROCESSING_VALUE };                             //!< The occurrence counter triggering type
   bool                                                    m_AgingAllowed { DEFAULT_AGING_ALLOWED_VALUE };                                                           //!< Aging allowed configuration for DTC
   bool                                                    m_AgingRequiresTestedCycle { DEFAULT_AGING_REQUIRES_TESTED_CYCLE_VALUE };                                 //!< Aging requires tested cycles configuration for DTC
   uint8_t                                                 m_AgingThreshold { DEFAULT_AGING_THRESHOLD_VALUE };                                                       //!< Aging counter threshold for DTC
   std::string                                             m_AgingCycle { DEFAULT_AGING_CYCLE_VALUE };                                                               //!< Name of aging cycle for DTC
   std::shared_ptr<AgingStrategy>                          m_AgingStrategy { nullptr };                                                                              //!< Strategy for aging handling
   eDiagnosticStatusBitHandlingTestFailedSinceLastClear    m_StatusBitHandlingTestFailedSinceLastClear { DEFAULT_STATUS_BIT_HANDLING_TEST_FAILED_SINCE_LAST_CLEAR }; //!< status bit which determines whether status bit TestFailedSinceLastClear shall be set to 0 or not in case of aging or displacement
   uint8_t                                                 m_Severity { DEFAULT_SEVERITY_VALUE };                                                                    //!< severity of DTC
   uint8_t                                                 m_Significance { DEFAULT_SIGNIFICANCE_VALUE };                                                            //!< Significance of DTC
   bool                                                    m_ImmediateNvDataStorageOnFirstOccurrence { DEFAULT_ON_FIRST_OCCURRENCE_STORAGE_VALUE };                  //!< ImmediateNvDataStorageOnFirstOccurrence configuration for DTC
   std::string                                             m_SnapshotData_Name { DEFAULT_SNAPSHOTDATA_NAME_VALUE };                                                  //!< Name of the SnapshotData Node
   eTypeOfSnapshotDataRecordNumeration                     m_SnapshotData_TypeOfRecordNumeration { DEFAULT_SNAPSHOTDATA_TYPE_RECORD_NUMERATION_VALUE };              //!< Calculated or Configured Snapshot
   uint16_t                                                m_SnapshotData_MaxNumberOfRecords { DEFAULT_SNAPSHOTDATA_MAX_NUMBER_OF_RECORDS_VALUE };                   //!< Number of Record
   std::vector<uint16_t>                                   m_SnapshotData_FreezeFrameIDs = {};                                                                       //!< Vector with all freeze frame IDs captured within a Snapshot
   std::shared_ptr<SnapshotDataCollectionStrategy>         m_SnapshotData_CollectionStrategy { nullptr };                                                            //!< Strategy for collecting SnapshotData
   std::vector<std::shared_ptr<SnapshotDataConfiguration>> m_SnapshotData_Configured = {};                                                                           //!< Configured SnapshotData (can be empty in case of Calculated)
   std::string                                             m_ExtendedData_Name { DEFAULT_EXTENDEDDATA_NAME_VALUE };                                                  //!< Name of the ExtendedData Node
   std::shared_ptr<ExtendedDataCollectionStrategy>         m_ExtendedData_CollectionStrategy { nullptr };                                                            //!< Strategy for collecting ExtendedData
   std::vector<std::shared_ptr<ExtendedDataConfiguration>> m_ExtendedData_Config = {};                                                                               //!< Configured ExtendedData
   std::string                                             m_OperationCycle { DEFAULT_OPERATION_CYCLE_VALUE };                                                       //!< Mapping between ITC and Operation Cycle
   std::shared_ptr<DebounceStrategy>                       m_DebounceStrategy { nullptr };
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_DEM_EVENT_RECORD_CONFIGURATION_H_INCLUDED
