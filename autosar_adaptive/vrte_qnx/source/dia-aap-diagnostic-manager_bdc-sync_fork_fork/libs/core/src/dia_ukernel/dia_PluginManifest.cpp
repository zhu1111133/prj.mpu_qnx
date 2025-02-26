/*!
 * \file
 *
 * \brief      Base Classes for Dynamic Loading of Plugins, Configuration and Manifest
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_PluginManifest.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

std::function<std::shared_ptr<PluginManifest>( std::string const&, std::vector<std::string> const&, std::string const&,
                                               std::vector<std::string> const& )> PluginManifest::m_factoryMethod = nullptr;

std::function<std::shared_ptr<PluginEntryObject>( std::string const& )> PluginEntryObject::m_factoryMethod = nullptr;

std::shared_ptr<PluginManifest> PluginManifest::createPluginManifest( std::string const& f_Name, std::vector<std::string> const& f_LibNames, std::string const& f_Version,
                                                                      std::vector<std::string> const& f_Dependencies )
{
   std::shared_ptr<PluginManifest> pManifest { nullptr };

   if( nullptr == m_factoryMethod )
   {
      pManifest = std::make_shared<PluginManifest>( f_Name, f_LibNames, f_Version, f_Dependencies );
   }
   else
   {
      pManifest = m_factoryMethod( f_Name, f_LibNames, f_Version, f_Dependencies );
   }

   return pManifest;
}

void PluginManifest::setCreatorHook( std::function<std::shared_ptr<PluginManifest>( std::string const&, std::vector<std::string> const&, std::string const&,
                                                                                    std::vector<std::string> const& )> f_factoryMethod )
{
   m_factoryMethod = f_factoryMethod;
}

void PluginManifest::removeCreatorHook()
{
   m_factoryMethod = nullptr;
}

PluginManifest::PluginManifest( std::string const f_Name, std::vector<std::string> const& f_LibNames, std::string const& f_Version,
                                std::vector<std::string> const& f_Dependencies )
   : m_Name{ std::move( f_Name ) },
     m_LibNames{ f_LibNames },
     m_Version{ f_Version },
     m_Dependencies{ f_Dependencies }
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "Created Configuration: " );
   DIA_TR_INF( " Name   : %s", m_Name );

   std::string l_libs { "" };

   for( auto a : m_LibNames )
   {
      l_libs += ( a + " " );
   }
   DIA_TR_INF( " Lib    : %s", l_libs );
   DIA_TR_INF( " Version: %s", m_Version );
}

//---------------------------------------------------------------------------------------------------------------------

PluginManifest::~PluginManifest() noexcept
{
   // \TODO: (dmdm) creates a segfault within UTs ... needs to be clarified. Looks like the Logger is not available anymore.
   // DIA_TR_SCOPE( );
}

//---------------------------------------------------------------------------------------------------------------------

PluginEntryObject::PluginEntryObject()
{
}

//---------------------------------------------------------------------------------------------------------------------

PluginEntryObject::PluginEntryObject( char const* f_Name )
   : m_FileName( f_Name )
{
}

//---------------------------------------------------------------------------------------------------------------------

PluginEntryObject::PluginEntryObject( std::string const& f_Name )
   : m_FileName( f_Name )
{
}

//---------------------------------------------------------------------------------------------------------------------

PluginEntryObject::~PluginEntryObject() noexcept
{
   // \TODO: (dmdm) creates a segfault within UTs ... needs to be clarified. Looks like the Logger is not available anymore.
   // DIA_TR_SCOPE( );
   // dmdm: Commented out, will be used later
   // m_ItemRep.clear( );
}

std::shared_ptr<PluginEntryObject> PluginEntryObject::createPluginEntryObject( std::string const& f_Name )
{
   std::shared_ptr<PluginEntryObject> pEntryObject { nullptr };

   if( nullptr == m_factoryMethod )
   {
      pEntryObject = std::make_shared<PluginEntryObject>( f_Name );
   }
   else
   {
      pEntryObject = m_factoryMethod( f_Name );
   }

   return pEntryObject;
}

void PluginEntryObject::setCreatorHook( std::function<std::shared_ptr<PluginEntryObject>( std::string const& )> f_factoryMethod )
{
   m_factoryMethod = f_factoryMethod;
}

void PluginEntryObject::removeCreatorHook()
{
   m_factoryMethod = nullptr;
}

//---------------------------------------------------------------------------------------------------------------------

// dmdm: Commented out, will be used later
// tDiaResult PluginEntryObject::addItem( const std::shared_ptr<DynamicLoaderItem>& f_Item )
// {
//    DIA_TR_SCOPE( );
//    tDiaResult retCode{ DIA_FAILED };

//    // find the category of the item
//    const auto catIter = m_ItemRep.find( f_Item->getUID( ) );
//    if ( catIter != m_ItemRep.end( ) )
//    {
//       // category exists so add element if it was not added before
//       const auto itemIter = catIter->second.begin( );
//       if ( itemIter == catIter->second.end( ) )
//       {
//          catIter->second.insert( std::pair<std::shared_ptr<DynamicLoaderItem>, std::shared_ptr<DynamicLoaderItem>>( f_Item, f_Item ) );
//          retCode = DIA_SUCCESS;
//       }
//    }
//    else
//    {
//       m_ItemRep[ f_Item->getUID( ) ].insert( std::pair<std::shared_ptr<DynamicLoaderItem>, std::shared_ptr<DynamicLoaderItem>>( f_Item, f_Item ) );
//       retCode = DIA_SUCCESS;
//    }

//    return retCode;
// }

//---------------------------------------------------------------------------------------------------------------------

// dmdm: Commented out, will be used later
// const std::map<std::shared_ptr<DynamicLoaderItem>, std::shared_ptr<DynamicLoaderItem>>* PluginEntryObject::getItems(
//    const dia::UID f_UID ) const
// {
//    // const std::map<DynamicLoaderItem*,DynamicLoaderItem*>* pMap = 0;
//    const std::map<std::shared_ptr<DynamicLoaderItem>, std::shared_ptr<DynamicLoaderItem>>* pMap{ nullptr };

//    std::map<dia::UID, std::map<std::shared_ptr<DynamicLoaderItem>, std::shared_ptr<DynamicLoaderItem>>>::const_iterator cIter{ m_ItemRep.find(
//       f_UID ) };
//    if ( cIter != m_ItemRep.end( ) )
//    {
//       pMap = &( cIter->second );
//    }
//    else
//    {
//       DIA_TR_WRN( "We cannot find the Items for UID %u", f_UID );
//    }

//    return pMap;
// }

} // namespace ukernel

} // namespace dia
