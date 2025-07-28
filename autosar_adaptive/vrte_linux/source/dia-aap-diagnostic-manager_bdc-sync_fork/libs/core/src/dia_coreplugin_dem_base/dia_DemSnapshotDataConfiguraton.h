/*!
 * \file
 *
 * \brief      Snapshot Data Configuration
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2020-2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_DEM_BASE_DIA_DEM_SNAPSHOT_DATA_CONFIGURATION_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_DIA_DEM_SNAPSHOT_DATA_CONFIGURATION_H_INCLUDED

#include <dia_core.h>
#include <dia_dem_types.h>
#include <vector>

namespace dia {

namespace dem {

class SnapshotDataRecord;

class SnapshotDataConfiguration
{
public:
   //! Default constructor. Record number starts with 0, Trigger is eTriggerDataCapture::ON_FAILED
   //! and update is not allowed.
   SnapshotDataConfiguration()
   {
   }

   SnapshotDataConfiguration( uint8_t const f_RecNo, eTriggerDataCapture const f_Trigger, bool const f_Update )
      : m_RecordNumber{ f_RecNo },
        m_TriggerDataCapture{ f_Trigger },
        m_IsUpdateEnabled{ f_Update }
   {
   }

   virtual ~SnapshotDataConfiguration()
   {
   }

public:
   uint8_t             m_RecordNumber { 0U };                                   //! configured record number for the freeze frame
   eTriggerDataCapture m_TriggerDataCapture { eTriggerDataCapture::ON_FAILED }; //! defines the primary trigger to collect the freeze frame
   bool                m_IsUpdateEnabled { false };                             //! update configuration. false: captured only once. true: can be overwritten
};

} // namespace dem

} // namespace dia


#endif // DIA_COREPLUGIN_DEM_BASE_DIA_DEM_SNAPSHOT_DATA_CONFIGURATION_H_INCLUDED
