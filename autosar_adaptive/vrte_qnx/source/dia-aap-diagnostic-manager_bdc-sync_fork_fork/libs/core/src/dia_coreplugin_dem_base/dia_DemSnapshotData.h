/*!
 * \file
 *
 * \brief      Snapshot Data Base Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_DEM_BASE_DIA_DEM_SNAPSHOT_DATA_H_INCLUDED
#define DIA_COREPLUGIN_DEM_BASE_DIA_DEM_SNAPSHOT_DATA_H_INCLUDED

#include <dia_core.h>
#include <dia_IPersistentObject.h>
#include <vector>

namespace dia {

namespace dem {

class SnapshotData
   : public persistence::IPersistentObject
{
public:
   SnapshotData() = delete;

   //! Create a new SnapshotData object with a given DID
   //!
   //! \param[in] f_DID -- DID for this SnapshotData object
   SnapshotData( uint16_t const f_DID )
      : persistence::IPersistentObject(),
        m_DID{ f_DID }
   {
      DIA_DBG_TR_INF( "Creating SnapshotData for DID = 0x%x", f_DID );
   }

   //! remove content from m_Data
   void reset()
   {
      DIA_TR_SCOPE();
      m_Data.clear();
   }

   bool operator==( SnapshotData const& f_cmp ) const
   {
      return ( m_DID == f_cmp.m_DID ) && ( m_Data == f_cmp.m_Data );
   }

public:
   uint16_t             m_DID { 0U }; //! DID of this SnapshotData
   std::vector<uint8_t> m_Data;       //! SnapshotData collected for connected DID

   //! Load status
   std::vector<uint8_t>::iterator load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it ) override;

   //! Save status
   void save( std::vector<uint8_t>& f_db ) override;
};

} // namespace dem

} // namespace dia

#endif // DIA_COREPLUGIN_DEM_BASE_DIA_DEM_SNAPSHOT_DATA_H_INCLUDED
