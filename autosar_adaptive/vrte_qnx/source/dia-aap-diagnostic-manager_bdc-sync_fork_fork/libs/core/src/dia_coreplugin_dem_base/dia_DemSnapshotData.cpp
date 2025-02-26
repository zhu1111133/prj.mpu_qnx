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

#include <vector>
#include <dia_core.h>
#include <dia_IPersistentObject.h>
#include <dia_DemSnapshotData.h>

namespace dia {

namespace dem {

std::vector<uint8_t>::iterator SnapshotData::load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it )
{
   DIA_TR_SCOPE();

   reset();

   f_it = persistence::IPersistentObject::deserialise( m_DID, f_source, f_it );
   DIA_TR_INF( "loading DID: 0x%02x", m_DID );

   f_it = persistence::IPersistentObject::deserialise( m_Data, f_source, f_it );
   DIA_TR_INF( "loading m_Data.size: %d", m_Data.size() );

   return f_it;
}

void SnapshotData::save( std::vector<uint8_t>& f_db )
{
   DIA_TR_SCOPE();
   persistence::IPersistentObject::serialise( f_db, m_DID );
   DIA_TR_INF( "saving DID: 0x%04x", m_DID );

   persistence::IPersistentObject::serialise( f_db, m_Data );
}

} // namespace dem

} // namespace dia
