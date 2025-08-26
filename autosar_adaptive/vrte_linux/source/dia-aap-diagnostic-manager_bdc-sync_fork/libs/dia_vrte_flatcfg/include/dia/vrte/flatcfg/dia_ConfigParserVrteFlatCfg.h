//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//! @file dia_ConfigParserVrteFlatCfg.h
//! @copyright 2022 Robert Bosch GmbH. All rights reserved.

#ifndef DIA_VRTE_FLATCFG_DIA_CONFIGPARSERVRTEFLATCFG_H_INCLUDED
#define DIA_VRTE_FLATCFG_DIA_CONFIGPARSERVRTEFLATCFG_H_INCLUDED

#include <dia_core.h>
#include <dia_ConfigurationParser.h>
#include <aradiagd_flatcfg_generated.h>
#include <dia_dem_types.h>
#include <memory>

namespace dia {

namespace vrte {

namespace flatcfg {

class ConfigParserVrteFlatCfg
   : public ukernel::ConfigurationParser
{
public:

   //! \brief default constructor for ConfigParserVrteFlatCfg deleted
   ConfigParserVrteFlatCfg() = delete;

   //! \brief constructor for ConfigParserVrteFlatCfg
   //! \param f_name - name for the config parser
   ConfigParserVrteFlatCfg( std::string const& f_name );

   //! \brief destructor for ConfigParserVrteFlatCfg
   ~ConfigParserVrteFlatCfg() override = default;

   // delete non-default constructors/assignment ops
   ConfigParserVrteFlatCfg( ConfigParserVrteFlatCfg& ) = delete;

   ConfigParserVrteFlatCfg( ConfigParserVrteFlatCfg&& ) = delete;

   ConfigParserVrteFlatCfg& operator=( ConfigParserVrteFlatCfg& )  = delete;
   ConfigParserVrteFlatCfg& operator=( ConfigParserVrteFlatCfg&& ) = delete;


   //! \brief Override parseConfiguration method of the ConfigurationParser class.
   //! \param[out] f_cfg_up -- parsed ConfigurationTree
   //! \return DIA_SUCCESS if everything run well, otherwise DIA_FAILED
   tDiaResult parseConfiguration( std::unique_ptr<ukernel::Configuration>& f_cfg_up ) override;

private:

   //! \brief This method creates and returns the pointer to flatbuffer.
   //! \return shared pointer to flatbuffer
   static std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg> getFlatBufferPtr();

   //! \brief Use this method to add the flatbuffer pointer to the config tree so that the plugins can access and use it.
   //! \param[inout] f_config - pass the reference for the configuration so that core config can be added
   //! \param[in] f_flatBuffer - the flatbuffer pointer to be added into the config tree
   static void addFlatBufferPtrToConfigTree( ukernel::Configuration& f_config, const std::shared_ptr<const ARADIAGDFlatBuffer::ARADIAGDEcuCfg>& f_flatBuffer );

   //! \brief Use this method to create the config tree for the core and add it to the configuration.
   //! \param[inout] f_config - pass the reference for the configuration so that core config can be added
   //! \param[in] f_flatBufferRef - reference for the flatbuffer used to access the configurations
   //! \return DIA_SUCCESS if everything run well, otherwise DIA_FAILED
   static tDiaResult createCoreConfigurationTree( ukernel::Configuration& f_config, const ARADIAGDFlatBuffer::ARADIAGDEcuCfg& f_flatBufferRef );

   //! \brief This method is internally called by createCoreConfigurationTree to parse the DCM configuration for core.
   //! \param[in] f_dcmFlatBufferRef - the flatbuffer reference for DCM config
   //! \return pointer to ConfigurationItem for DCM config
   static std::unique_ptr<ukernel::ConfigurationItem> createCoreDcmConfig( const ARADIAGDFlatBuffer::Dcm& f_dcmFlatBufferRef );

   //! \brief This method parses a DCM service table for core.
   //! \param[in] f_serviceTableFlatBufferRef - the flatbuffer reference for DCM service table
   //! \return ConfigurationItem for the service table
   static std::unique_ptr<ukernel::ConfigurationItem> createCoreDcmServiceTable( const ARADIAGDFlatBuffer::ServiceTableItem& f_serviceTableFlatBufferRef );

   //! \brief This method parses a DCM session parameters for core.
   //! \param[in] f_dcmFlatBufferRef - the flatbuffer reference for DCM config
   //! \return ConfigurationItem for the session parameters
   static std::unique_ptr<ukernel::ConfigurationItem> createCoreDcmSessionParams( const ARADIAGDFlatBuffer::Dcm& f_dcmFlatBufferRef );

   //! \brief This method parses a DCM Engine Parameters for core.
   //! \param[in] f_dcmFlatBufferRef - the flatbuffer reference for DCM config
   //! \return ConfigurationItem for the core engine parameters
   static std::unique_ptr<ukernel::ConfigurationItem> createCoreEngineParams( const ARADIAGDFlatBuffer::Dcm& f_dcmFlatBufferRef );

   //! \brief This method parses a DCM response on event parameters for core.
   //! \param[in] f_dcmFlatBufferRef - the flatbuffer reference for DCM config
   //! \return ConfigurationItem for the response on event parameters
   static std::unique_ptr<ukernel::ConfigurationItem> createCoreDcmResponseOnEvent( const ARADIAGDFlatBuffer::Dcm& f_dcmFlatBufferRef );

   //! \brief This method parses a DCM all DIDs parameters for core.
   //! \param[in] f_dcmFlatBufferRef - the flatbuffer reference for DCM config
   //! \return ConfigurationItem for all DIDs parameters
   static std::unique_ptr<ukernel::ConfigurationItem> createCoreDcmAllDids( const ARADIAGDFlatBuffer::Dcm& f_dcmFlatBufferRef );

   //! \brief This method is internally called by createCoreConfigurationTree to parse the DEM configuration for core.
   //! \param[in] f_demFlatBufferRef - the flatbuffer reference for DEM config
   //! \return pointer to ConfigurationItem for DEM config
   static std::unique_ptr<ukernel::ConfigurationItem> createCoreDemConfig( const ARADIAGDFlatBuffer::Dem& f_demFlatBufferRef );

   //! \brief This method is internally called by createCoreDemConfig to parse DEM Meories configuration for core.
   //! \param[in] f_demFlatBufferMemoryRef - the flatbuffer reference for DEM Memories config
   //! \return pointer to ConfigurationItem for DEM Memories config
   static std::unique_ptr<ukernel::ConfigurationItem> createCoreDemMemories( const ARADIAGDFlatBuffer::Memory& f_demFlatBufferMemoryRef );

   //! \brief This method is internally called by createCoreDemMemories to parse DEM Event Record configuration for core.
   //! \param[in] f_demFlatBufferEventRecordRef - the flatbuffer reference for DEM Event Record config
   //! \return pointer to ConfigurationItem for DEM Event Record config
   static std::unique_ptr<ukernel::ConfigurationItem> createCoreDemEventRecords( const ARADIAGDFlatBuffer::EventRecord& f_demFlatBufferEventRecordRef );

   //! \brief This method is internally called by createCoreDemEventRecords to parse DEM Extended Data Record for core.
   //! \param[in] f_demFlatBufferEventRecordRef - the flatbuffer reference for DEM Event Record config
   //! \return pointer to ConfigurationItem for DEM Extended Data Record
   static std::unique_ptr<ukernel::ConfigurationItem> createCoreDemExtendedDataRecords( const ARADIAGDFlatBuffer::EventRecord& f_demFlatBufferEventRecordRef );

   //! \brief This method is internally called by createCoreDemExtendedDataRecords to parse DEM Event Record configuration for core.
   //! \param[in] f_demFlatBufferExtendedDataRecordRef - the flatbuffer reference for DEM Extended Data Record config
   //! \return pointer to ConfigurationItem for DEM Extended Data Record config
   static std::unique_ptr<ukernel::ConfigurationItem> createCoreDemExtendedRecord( const ARADIAGDFlatBuffer::ExtendedDataRecord& f_demFlatBufferExtendedDataRecordRef );

   //! \brief This method is internally called by createCoreDemExtendedRecord to parse DEM Record Elements configuration for core.
   //! \param[in] f_demFlatBufferExtendedDataRecordRef - the flatbuffer reference for DEM Extended Data Record config
   //! \param[in] f_recordElements - the reference of vector which will have list of all record elements
   //! \return none
   static void createCoreDemRecordElements( const ARADIAGDFlatBuffer::ExtendedDataRecord& f_demFlatBufferExtendedDataRecordRef, std::vector<dem::DiagnosticParameter>& f_recordElements );

   //! \brief This method is internally called by createCoreDemEventRecords to parse DEM Snapshot Data Record for core.
   //! \param[in] f_demFlatBufferEventRecordRef - the flatbuffer reference for DEM Event Record config
   //! \return pointer to ConfigurationItem for DEM Snapshot Data Record
   static std::unique_ptr<ukernel::ConfigurationItem> createCoreDemSnapshotData( const ARADIAGDFlatBuffer::EventRecord& f_demFlatBufferEventRecordRef );
};

} // namespace flatcfg

} // namespace vrte

} // namespace dia

#endif // include protection
