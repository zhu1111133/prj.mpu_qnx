//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_ENGINECONFIG_UT_MOCKS_DIA_CONFIGURATIONITEM_H_INCLUDED
#define TESTS_VRTE_UT_DIA_ENGINECONFIG_UT_MOCKS_DIA_CONFIGURATIONITEM_H_INCLUDED

#include "dia_ConfigurationItemData.h"
#include "gmock/gmock.h"
#include <mock_delegatee.h>
#include <memory>

namespace dia {

namespace ukernel {

class ConfigurationItem
   : public ConfigurationItemData,
     public std::enable_shared_from_this<ConfigurationItem>
{
public:
   ConfigurationItem( std::string const& )
   {
   }

   ConfigurationItem()
   {
   }

   ConfigurationItem( const ConfigurationItem& other )
      : ConfigurationItemData( other ),
        std::enable_shared_from_this<ConfigurationItem>( other )
   {
   }

   //! destructor
   ~ConfigurationItem() override
   {
   }

   MOCK_METHOD( std::size_t, getNumberOfChildren, ( ), ( const ) );
   MOCK_METHOD( std::shared_ptr<const ConfigurationItem>, getChildren, ( uint32_t const f_index ), ( const ) );
};

} // namespace ukernel

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_ENGINECONFIG_UT_MOCKS_DIA_CONFIGURATIONITEM_H_INCLUDED
