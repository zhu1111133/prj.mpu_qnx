/*!
 * \file
 *
 * \brief      Extended Data Base Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

// C++ standard library headers
#include <vector>

// project headers
#include <dia_core.h>
#include <dia_IPersistentObject.h>
#include <dia_DemExtendedData.h>


namespace dia {

namespace dem {

// ----------------------------------------------------------------------------

std::vector<uint8_t>::iterator ExtendedData::load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it )
{
   DIA_TR_SCOPE();

   reset();

   f_it = persistence::IPersistentObject::deserialise( m_Data, f_source, f_it );
   DIA_TR_INF( "loading m_Data.size: %d", m_Data.size() );

   return f_it;
}

// ----------------------------------------------------------------------------

void ExtendedData::save( std::vector<uint8_t>& f_db )
{
   DIA_TR_SCOPE();
   persistence::IPersistentObject::serialise( f_db, m_Data );
}

// ----------------------------------------------------------------------------

} // namespace dem

} // namespace dia
