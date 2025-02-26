/*!
 * \file
 *
 * \brief      Extended Data Configuration
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_DEM_BASE_DIA_DEM_EXTENDED_DATA_CONFIGURATION_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_DIA_DEM_EXTENDED_DATA_CONFIGURATION_H_INCLUDED

#include <dia_core.h>
#include <dia_dem_types.h>
#include <vector>

namespace dia {

namespace dem {

class ExtendedDataRecord;

class ExtendedDataConfiguration
{
public:
   //! Default constructor. Record number starts with 0, Trigger is eTriggerDataCapture::ON_FAILED
   //! and update is not allowed.
   ExtendedDataConfiguration()
   {
   }

   // RULECHECKER_comment(4, 3, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   ExtendedDataConfiguration( uint8_t const                                    f_RecNo,
                              eTriggerDataCapture const                        f_Trigger,
                              bool const                                       f_Update,
                              std::vector<DiagnosticParameter> const           f_RecordElement,
                              bool                                             f_IsPortMappingSupportedDataElement,
                              std::vector<std::pair<std::string, std::string>> f_InstanceIdentifierVect )
      : m_RecordNumber{ f_RecNo },
        m_TriggerDataCapture{ f_Trigger },
        m_IsUpdateEnabled{ f_Update },
        m_RecordElement{ f_RecordElement },
        m_isPortMappingSupportedDataElement{ f_IsPortMappingSupportedDataElement },
        m_instanceIdentifierVect{ f_InstanceIdentifierVect }
   {
   }

   virtual ~ExtendedDataConfiguration()
   {
   }

public:
   uint8_t                          m_RecordNumber { 0U };                                   //! configured record number for the extended data
   eTriggerDataCapture              m_TriggerDataCapture { eTriggerDataCapture::ON_FAILED }; //! defines the primary trigger to collect the extended frame
   bool                             m_IsUpdateEnabled { false };                             //! update configuration. false: captured only once. true: can be overwritten
   std::vector<DiagnosticParameter> m_RecordElement;                                         //! Vector of DiagnosticParameters comprised in the record number
   //! \TODO:: check if the next elements are really needed for processing the reading of the Extended Data RecNumber, as these will be provided from the internal service config
   bool                                             m_isPortMappingSupportedDataElement;     //!< Check port mapping for dataElement
   std::vector<std::pair<std::string, std::string>> m_instanceIdentifierVect;                //!< Vector list for Instance Id and Process Id of DataElements
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_DIA_DEM_EXTENDED_DATA_CONFIGURATION_H_INCLUDED
