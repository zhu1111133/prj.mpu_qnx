/*!
 * \file
 *
 * \brief      Configuration Item Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include "dia_ConfigurationItem.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

//-----------------------------------------------------------------------------

ConfigurationItem::ConfigurationItem( std::string const& f_name )
   : Object(),
     ConfigurationItemData( f_name ),
     ConfigurationItemTree(),
     std::enable_shared_from_this<ConfigurationItem>()
{
}

//-----------------------------------------------------------------------------

tDiaResult ConfigurationItem::addChildToChild( std::vector<std::string> const&              f_queryString,
                                               std::unique_ptr<ukernel::ConfigurationItem>& f_configItem_up )
{
   DIA_TR_SCOPE();

   tDiaResult result { DIA_E_INVALID_POINTER };

   if( nullptr != f_configItem_up )
   {
      result = DIA_FAILED;

      if( f_queryString.empty() )
      {
         DIA_TR_WRN( "No search path provided!" );
      }
      else
      {
         std::shared_ptr<ConfigurationItem> const tmp_Item { queryConfigItem_Editable( f_queryString ) };

         if( nullptr != tmp_Item )
         {
            result = tmp_Item->addChild( f_configItem_up );
         }
         else
         {
            std::string tmp_string;

            for( auto const& value : f_queryString )
            {
               tmp_string = tmp_string + value;
            }
            DIA_TR_WRN( "Adding not possible, search path %s is wrong", tmp_string );
         }
      }
   }

   return result;
}

//-----------------------------------------------------------------------------

tDiaResult ConfigurationItem::addChild( std::unique_ptr<ukernel::ConfigurationItem>& f_configItem_up )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_E_INVALID_POINTER };

   if( nullptr != f_configItem_up )
   {
      std::string itemName { f_configItem_up->getName() };

      // using transform() function and ::tolower in STL
      std::transform( itemName.begin(), itemName.end(), itemName.begin(), ::tolower );

      // m_children.push_back( std::move( f_configItem_up ) );
      m_children.insert( std::pair<std::string, std::shared_ptr<ukernel::ConfigurationItem>>( itemName, std::move( f_configItem_up ) ) );
      retCode = DIA_SUCCESS;
   }

   return retCode;
}

//-----------------------------------------------------------------------------

std::shared_ptr<ConfigurationItem const> const ConfigurationItem::queryConfigItem( std::vector<std::string> const& f_queryString,
                                                                                   size_t const                    f_queryStringIdx ) const
{
   DIA_TR_SCOPE();
   // return a const version of the configuration node, could be a nullptr
   std::shared_ptr<ConfigurationItem const> result { const_cast<ConfigurationItem*>( this )->queryConfigItem_Editable( f_queryString, f_queryStringIdx ) };

   return result;
}

//-----------------------------------------------------------------------------

// Private method with write access to the child.
std::shared_ptr<ConfigurationItem> const ConfigurationItem::queryConfigItem_Editable( std::vector<std::string> const& f_queryString,
                                                                                      size_t const                    f_queryStringIdx )
{
   DIA_TR_SCOPE();
   std::shared_ptr<ConfigurationItem> result { nullptr };

   if( f_queryString.empty() )
   {
      DIA_TR_WRN( "Empty query string. This shouldn't happend!" );
   }
   else
   {
      DIA_DBG_TR_INF( "Searching children (# %u) and current index %u", f_queryString.size(), f_queryStringIdx );
      // search string available --> search all children
      size_t index { f_queryStringIdx };

      std::shared_ptr<ConfigurationItem> currItem { nullptr };

      try
      {
         currItem = shared_from_this();
      }
      catch( ... ) //std::bad_weak_ptr, but only in C++17 onward, undefined behavior for older versions we must stay compatible with.
      {
         //This shouldn't be possible, but if we don't handle it Coverity complains everywhere this function is called.
         DIA_TR_ERR( "Logic error: ConfigurationItem not owned by shared_ptr" );

         return nullptr;
      }

      bool continueSearch { true };

      while( ( index < f_queryString.size() ) && continueSearch )
      {
         // per default indicate that search shall be stopped
         continueSearch = false;
         std::string searchKey { f_queryString[index] };
         // using transform() function and ::tolower in STL
         std::transform( searchKey.begin(), searchKey.end(), searchKey.begin(), ::tolower );

         DIA_DBG_TR_INF( "SearchKey: %s", searchKey );
         auto const iteratorChild = currItem->getUpChildren().find( searchKey );

         if( iteratorChild != currItem->getUpChildren().end() )
         {
            // we found the element
            ++index;

            DIA_TR_INF( "We found the element (%s). Will be removed from search path (%u)", searchKey, f_queryString.size() - index );

            // no search element left (we found it, therefore we dont need to go deeper in our tree)
            if( index == f_queryString.size() )
            {
               DIA_TR_INF( "Configuration item %s found, will be returned", searchKey );
               result = iteratorChild->second;
            }
            else if( nullptr != iteratorChild->second )
            {
               currItem = iteratorChild->second;
               // This is the only case where search has to be continued
               continueSearch = true;
            }
            else
            {
               DIA_TR_WRN( "This node has no children but search vector is not empty. Returning nullptr." );
            }
         }
         else
         {
            DIA_TR_INF( "Node >> %s << is unknown. Returning nullptr.", searchKey );
         }
      }
   }

   return result;
}

//-----------------------------------------------------------------------------

std::shared_ptr<ConfigurationItem const> const ConfigurationItem::getChildren( size_t const f_index ) const
{
   DIA_TR_SCOPE();

   std::shared_ptr<ConfigurationItem> result { nullptr };

   if( f_index < m_children.size() )
   {
      auto const end = m_children.end();

      uint32_t counter { 0u };

      for( std::map<std::string, std::shared_ptr<ukernel::ConfigurationItem>>::const_iterator it { m_children.begin() }; it != end; ++it )
      {
         if( counter == f_index )
         {
            result = it->second;
         }

         ++counter;
      }
   }
   else
   {
      DIA_TR_WRN( "Input value is bigger than array size." );
   }

   return result;
}

//-----------------------------------------------------------------------------

std::shared_ptr<ConfigurationItem const> const ConfigurationItem::getChildren( std::string const& f_childName ) const
{
   DIA_TR_SCOPE();

   std::shared_ptr<ConfigurationItem> result { nullptr };

   std::string searchKey { f_childName };

   std::transform( f_childName.begin(), f_childName.end(), searchKey.begin(), ::tolower );

   auto const iteratorChild = m_children.find( searchKey );

   if( iteratorChild != m_children.end() )
   {
      result = iteratorChild->second;
   }
   else
   {
      DIA_TR_INF( "Child: %s was not found, returning nullptr.", f_childName );
   }

   return result;
}

//-----------------------------------------------------------------------------

std::size_t ConfigurationItem::getNumberOfChildren() const
{
   return m_children.size();
}

} // namespace ukernel

} // namespace dia
