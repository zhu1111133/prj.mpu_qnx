/*!
 * \file
 *
 * \brief      Configuration Item Data Element Part
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019-2020 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include "dia_ConfigurationItemData.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

// ------------------------------------------------------------------------------------------------

ConfigurationItemData::ConfigurationItemData( std::string const& f_name )
   : Object(),
     ObjectWithUID( f_name )
{
}

// ------------------------------------------------------------------------------------------------

std::size_t ConfigurationItemData::getNumberOfAttributes() const
{
   return m_uidMap.size();
}

// ------------------------------------------------------------------------------------------------

std::vector<std::string> ConfigurationItemData::getListOfAttributes() const
{
   return getKeys( m_uidMapRev );
}

// ------------------------------------------------------------------------------------------------

void ConfigurationItemData::printDataValues( std::string const& f_intention ) const
{
   for( auto const& element : m_uidMap )
   {
      auto const it_type { m_anyMapType.find( element.first ) };

      if( m_anyMapType.end() != it_type )
      {
         DIA_TR_INF( "%s Name: %s with Type: %s", f_intention, element.second, it_type->second );
      }
      else
      {
         DIA_TR_INF( "%s Name: %s with Type: NO_MAP_ENTRY", f_intention, element.second );
      }
   }
}

// ------------------------------------------------------------------------------------------------

std::string ConfigurationItemData::toString( std::string f_indentation ) const
{
#if defined( DIA_ENABLE_DBG_TRACE )
      std::string res = "";

      for( auto const& nameUidPair : m_uidMapRev )
      {
         auto const itVal { m_anyMap.find( nameUidPair.second ) };
         auto const itType { m_anyMapType.find( nameUidPair.second ) };
         res += f_indentation + nameUidPair.first + " : " + itVal->second->toString() + " /*" + demangleTypeName( itType->second.c_str() ) + "*/,\n";
      }

      return res;
#else
      (void) f_indentation;

      return "";
#endif
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
