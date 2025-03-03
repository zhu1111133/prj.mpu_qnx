/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mocks
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_DIA_MOCK_CONFIGURATION_ITEM_REAL_MOCK_H_INCLUDED
#define DIA_UCORE_DIA_MOCK_CONFIGURATION_ITEM_REAL_MOCK_H_INCLUDED

#include "gmock/gmock.h"
#include <dia_ConfigurationItem.h>

using namespace dia::ukernel;
using namespace dia;

class MockConfigurationItem
   : public ConfigurationItem
{
public:
   //mock methods
   MockConfigurationItem()
      : ConfigurationItem( "dummy" )
   {
   }

   MOCK_CONST_METHOD2( queryConfigItem, std::shared_ptr<ConfigurationItem const> const ( std::vector<std::string> const&, size_t const ) );
   MOCK_METHOD1( addChild, tDiaResult( std::unique_ptr<ukernel::ConfigurationItem> & ) );
   MOCK_METHOD2( addChildToChild, tDiaResult( std::vector<std::string> const&, std::unique_ptr<ukernel::ConfigurationItem> & ) );
   MOCK_CONST_METHOD1( getChildren, std::shared_ptr<ConfigurationItem const> const ( size_t const ) );
   MOCK_CONST_METHOD1( getChildren1, std::shared_ptr<ConfigurationItem const> const ( std::string const & ) );
   MOCK_METHOD2( queryConfigItem_Editable, std::shared_ptr<ConfigurationItem> const ( std::vector<std::string> const&, size_t const ) );
   MOCK_CONST_METHOD0( getNumberOfChildren, std::size_t() );
   MOCK_CONST_METHOD2( getAttributeByID, tDiaResult( std::string const&, std::string& ) );
};

MockConfigurationItem* mockConfigurationItem_p = nullptr;

namespace dia {

namespace ukernel {

ConfigurationItem::ConfigurationItem( std::string const& f_name )
   : ConfigurationItemData( f_name )
{
}

std::size_t ConfigurationItem::getNumberOfChildren() const
{
   if( nullptr == mockConfigurationItem_p )
   {
      DIA_TR_ERR( "Initialize mockConfigurationItem_p" );

      return 0U;
   }

   return mockConfigurationItem_p->getNumberOfChildren();
}

std::shared_ptr<ConfigurationItem const> const ConfigurationItem::queryConfigItem( std::vector<std::string> const& f_queryString,
                                                                                   size_t const                    f_queryStringIdx ) const
{
   if( nullptr == mockConfigurationItem_p )
   {
      DIA_TR_ERR( "Initialize mockConfigurationItem_p" );

      return nullptr;
   }

   return mockConfigurationItem_p->queryConfigItem( f_queryString, f_queryStringIdx );
}

tDiaResult ConfigurationItem::addChild( std::unique_ptr<ukernel::ConfigurationItem>& f_configItem_up )
{
   if( nullptr == mockConfigurationItem_p )
   {
      DIA_TR_ERR( "Initialize mockConfigurationItem_p" );

      return DIA_E_ERROR;
   }

   return mockConfigurationItem_p->addChild( f_configItem_up );
}

tDiaResult ConfigurationItem::addChildToChild( std::vector<std::string> const& f_queryString, std::unique_ptr<ukernel::ConfigurationItem>& f_configItem_up )
{
   if( nullptr == mockConfigurationItem_p )
   {
      DIA_TR_ERR( "Initialize mockConfigurationItem_p" );

      return DIA_E_ERROR;
   }

   return mockConfigurationItem_p->addChildToChild( f_queryString, f_configItem_up );
}

std::shared_ptr<ConfigurationItem const> const ConfigurationItem::getChildren( size_t const f_index ) const
{
   if( nullptr == mockConfigurationItem_p )
   {
      DIA_TR_ERR( "Initialize mockConfigurationItem_p" );

      return nullptr;
   }

   return mockConfigurationItem_p->getChildren( f_index );
}

std::shared_ptr<ConfigurationItem const> const ConfigurationItem::getChildren( std::string const& f_childName ) const
{
   if( nullptr == mockConfigurationItem_p )
   {
      DIA_TR_ERR( "Initialize mockConfigurationItem_p" );

      return nullptr;
   }

   return mockConfigurationItem_p->getChildren1( f_childName );
}

std::shared_ptr<ConfigurationItem> const ConfigurationItem::queryConfigItem_Editable( std::vector<std::string> const& f_queryString,
                                                                                      size_t const                    f_queryStringIdx )
{
   if( nullptr == mockConfigurationItem_p )
   {
      DIA_TR_ERR( "Initialize mockConfigurationItem_p" );

      return nullptr;
   }

   return mockConfigurationItem_p->queryConfigItem_Editable( f_queryString, f_queryStringIdx );
}

} // ukernel

} // dia

#endif // DIA_UCORE_DIA_MOCK_CONFIGURATION_ITEM_REAL_MOCK_H_INCLUDED
