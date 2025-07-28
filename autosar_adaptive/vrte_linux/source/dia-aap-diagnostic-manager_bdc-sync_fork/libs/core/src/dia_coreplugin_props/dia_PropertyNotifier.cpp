/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_props
 *
 * \copyright  (c) 2013-2021 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include "dia_PropertyNotifier.h"

namespace dia {

namespace props {

//-----------------------------------------------------------------------------

PropertyNotifier::PropertyNotifier( const char* f_name_p, UID f_propId )
   : m_configNotifierName( f_name_p )
{
   DIA_TR_INF( "propID=0x%08X name=%s", f_propId, f_name_p );

   if( f_propId != DIA_PROP_INVALID_IDENTIFIER )
   {
      addProperty( f_propId );
   }
}

//-----------------------------------------------------------------------------

PropertyNotifier::~PropertyNotifier()
{
}

//-----------------------------------------------------------------------------

bool PropertyNotifier::queryProperty( UID f_propId ) const
{
   std::set<UID>::const_iterator iter { m_propRep.find( f_propId ) };

   return ( iter != m_propRep.end() ) ? true : false;
}

//-----------------------------------------------------------------------------


void PropertyNotifier::getProperties( std::vector<UID>& f_results ) const
{
   f_results.clear();
   std::set<UID>::const_iterator iter { m_propRep.begin() };

   for( ; iter != m_propRep.end(); iter++ )
   {
      f_results.push_back( *iter );
   }
}

//-----------------------------------------------------------------------------

tDiaResult PropertyNotifier::addProperty( UID f_propId )
{
   DIA_TR_SCOPE();

   std::set<UID>::iterator iter { m_propRep.find( f_propId ) };

   // check if the property does not already exist in the repository
   if( iter != m_propRep.end() )
   {
      DIA_TR_ERR( "DIA_E_KEY_ALREADY_EXISTS propID=0x%08X", f_propId );

      return DIA_E_KEY_ALREADY_EXISTS;
   }

   // property does not exist, so we create a new entry in the repository
   m_propRep.insert( f_propId );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult PropertyNotifier::removeProperty( UID f_propId )
{
   DIA_TR_SCOPE();

   std::set<UID>::iterator iter { m_propRep.find( f_propId ) };

   // check if the property really exists in the repository
   if( iter == m_propRep.end() )
   {
      return DIA_E_KEY_NOT_FOUND;
   }

   m_propRep.erase( f_propId );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

} // namespace props

} // namespace dia
