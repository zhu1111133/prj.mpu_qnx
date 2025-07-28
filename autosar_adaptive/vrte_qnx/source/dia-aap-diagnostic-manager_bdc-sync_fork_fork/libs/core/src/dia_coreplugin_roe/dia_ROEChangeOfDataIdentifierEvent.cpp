/*!
 * \file       dia_ROEChangeOfDataIdentifierEvent.cpp
 *
 * \brief      ROEChangeOfDataIdentifierEvent class
 *
 * \details    class defining what is stored in the ROE internal cache/persistent object
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_ROEChangeOfDataIdentifierEvent.h"

namespace dia {

namespace roe {

std::vector<uint8_t>::iterator ChangeOfDataIdentifierEvent::load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it )
{
   DIA_TR_SCOPE();

   reset();

   // deserialize did
   f_it = persistence::IPersistentObject::deserialise( m_did, f_source, f_it );

   // deserialize STRT ID
   uint8_t serviceID { 0U };

   f_it = persistence::IPersistentObject::deserialise( serviceID, f_source, f_it );
   m_serviceToRespondToRecord.setSID( serviceID );

   // deserialize STRT parameters
   std::vector<uint8_t> strtParameters {};

   f_it = persistence::IPersistentObject::deserialise( strtParameters, f_source, f_it );
   m_serviceToRespondToRecord.setParameters( std::move( strtParameters ) );

   return f_it;
}

void ChangeOfDataIdentifierEvent::save( std::vector<uint8_t>& f_db )
{
   DIA_TR_SCOPE();

   // serialize did
   persistence::IPersistentObject::serialise( f_db, m_did );

   // serialize STRT ID
   persistence::IPersistentObject::serialise( f_db, m_serviceToRespondToRecord.getSID() );

   // serialize STRT parameters
   std::vector<uint8_t> strtParameters { m_serviceToRespondToRecord.getParameters() };

   persistence::IPersistentObject::serialise( f_db, strtParameters );
}

}     // namespace roe

} // namespace dia
