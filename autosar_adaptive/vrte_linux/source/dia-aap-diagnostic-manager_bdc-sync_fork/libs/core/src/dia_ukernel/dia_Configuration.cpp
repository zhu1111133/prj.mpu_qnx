/*!
 * \file
 *
 * \brief      Configuration Root Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019-2020 Robert Bosch GmbH. All rights reserved.
 */
// C++ standard library headers
#include <string>
#include <algorithm>
#include <iostream>

// 3rd library headers

// project headers
#include "dia_Configuration.h"


namespace dia {

namespace ukernel {

//-----------------------------------------------------------------------------

Configuration::Configuration( std::string const& f_name )
   : Object(),
     ObjectWithUID( f_name )
{
}

//-----------------------------------------------------------------------------

Configuration::~Configuration()
{
}

//-----------------------------------------------------------------------------

std::string Configuration::getCategory() const
{
   return getName();
}

//-----------------------------------------------------------------------------

tDiaResult Configuration::addConfigItem( std::unique_ptr<ConfigurationItem>& f_configItem_up )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_SUCCESS };

   if( nullptr != f_configItem_up )
   {
      std::string itemName { f_configItem_up->getName() };
      // using transform() function and ::tolower in STL
      std::transform( itemName.begin(), itemName.end(), itemName.begin(), ::tolower );

      m_configItems_up.insert( std::pair<std::string, std::shared_ptr<ukernel::ConfigurationItem>>( itemName, std::move( f_configItem_up ) ) );
   }
   else
   {
      DIA_TR_WRN( "ConfigurationItem is a nullptr." );
      retCode = DIA_FAILED;
   }

   return retCode;
}

//-----------------------------------------------------------------------------

std::shared_ptr<ConfigurationItem const> const Configuration::queryConfigItem( std::vector<std::string> const& f_queryString,
                                                                               uint32_t const                  f_queryStringIdx ) const
{
   DIA_TR_SCOPE();
   std::shared_ptr<ConfigurationItem const> result;

   // search string available --> search all children
   if( f_queryString.empty() )
   {
      DIA_TR_WRN( "No search path or configuration name provided!" );
   }
   else
   {
      DIA_TR_INF( "QueryString Size = %u, child items = %u.", f_queryString.size(), m_configItems_up.size() );

      // get the root Node of the search path
      std::string searchKey { f_queryString[f_queryStringIdx] };
      // using transform() function and ::tolower in STL
      std::transform( searchKey.begin(), searchKey.end(), searchKey.begin(), ::tolower );
      DIA_TR_INF( "Searching for: %s in Configuration %s.", searchKey, this->getName() );

      auto const iteratorChild = m_configItems_up.find( searchKey );

      if( iteratorChild != m_configItems_up.end() )
      {
         // we found the element
         DIA_TR_INF( "We found the element (%s).", searchKey );

         // the first element is already the node requested, return it.
         if( 1 == f_queryString.size() )
         {
            DIA_TR_INF( "Configuration item %s found will be returned", searchKey );
            result = iteratorChild->second;

            if( nullptr == result )
            {
               DIA_TR_WRN( "m_configItems_up contains a nullptr as content in this Configuration." );
            }
         }
         else if( nullptr != iteratorChild->second )
         {
            // we are calling the query function from a child (different type). This call is not a recursive one.
            result = iteratorChild->second->queryConfigItem( f_queryString, f_queryStringIdx + 1 );
         }
         else
         {
            DIA_TR_WRN( "Node >> %s << contains a nullptr as content in child map. Returning nullptr.", searchKey );
         }
      }
      else
      {
         DIA_TR_INF( "Node >> %s << is unknown in Configuration %s. Returning nullptr.", searchKey, this->getName() );
      }
   }

   return result;
}

//-----------------------------------------------------------------------------

void Configuration::traverse() const
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "ConfigName: %s ", this->getName() );
   DIA_TR_INF( "   with %u configItems", m_configItems_up.size() );

   for( auto const& confs : m_configItems_up )
   {
      if( nullptr != confs.second )
      {
         // we are calling the query function from a child (different type). This call is not a recursive one.
         confs.second->traverse();
      }
      else
      {
         DIA_TR_WRN( "m_configItems_up contains a nullptr as content" );
      }
   }
}

//-----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
