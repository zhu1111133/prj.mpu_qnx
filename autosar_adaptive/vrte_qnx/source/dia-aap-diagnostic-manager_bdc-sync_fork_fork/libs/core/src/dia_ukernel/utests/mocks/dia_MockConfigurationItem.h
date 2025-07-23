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
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_DIA_MOCK_CONFIGURATION_ITEM_MOCK_H_INCLUDED
#define DIA_UCORE_DIA_MOCK_CONFIGURATION_ITEM_MOCK_H_INCLUDED

#include "gmock/gmock.h"
#include <dia_ConfigurationItem.h>

namespace dia {

namespace ukernel {

class MockConfigurationItem
   : public ConfigurationItem
{
public:
   //mock methods
   MockConfigurationItem()
      : ConfigurationItem( "dummy" )
   {
   }

   MOCK_METHOD( const std::shared_ptr<ConfigurationItem const>, queryConfigItem, ( std::vector<std::string> const&, size_t ), ( const, override ) );
   MOCK_METHOD( tDiaResult, addChild, ( std::unique_ptr<ukernel::ConfigurationItem>& ), ( override ) );
   MOCK_METHOD( tDiaResult, addChildToChild, ( std::vector<std::string> const&, std::unique_ptr<ukernel::ConfigurationItem>& ), ( override ) );
   MOCK_METHOD( const std::shared_ptr<ConfigurationItem const>, getChildren, ( size_t ), ( const, override ) );
   MOCK_METHOD( const std::shared_ptr<ConfigurationItem>, queryConfigItem_Editable, ( std::vector<std::string> const&, size_t ), ( override ) );
   MOCK_METHOD( std::size_t, getNumberOfChildren, ( ), ( const, override ) );
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_DIA_MOCK_CONFIGURATION_ITEM_MOCK_H_INCLUDED
