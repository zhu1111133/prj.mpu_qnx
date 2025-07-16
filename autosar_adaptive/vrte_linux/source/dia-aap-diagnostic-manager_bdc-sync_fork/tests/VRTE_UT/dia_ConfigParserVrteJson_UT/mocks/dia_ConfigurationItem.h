/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  UT
 *
 * \ingroup
 *
 * \copyright  (c) 2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */
#ifndef DIA_UKERNEL_CONFIGURATION_ITEM_H_INCLUDED
#define DIA_UKERNEL_CONFIGURATION_ITEM_H_INCLUDED

#include "dia_ConfigurationItemData.h"
#include "dia_ConfigurationItemTree.h"

#include "gmock/gmock.h"

namespace dia {

namespace ukernel {

class ConfigurationItem
   : public ConfigurationItemData,
     public ConfigurationItemTree,
     public std::enable_shared_from_this<ConfigurationItem>
//class ConfigurationItem
{
public:
   //! constructor
   ConfigurationItem( std::string const& )
   {
      //DIA_TR_SCOPE( );
      //DIA_TR_INF( "Own Implementation of ConfigurationItem" );
   };
   ConfigurationItem()
   {
   };
   ConfigurationItem( const ConfigurationItem& other )
      : ConfigurationItemData( other ),
        std::enable_shared_from_this<ConfigurationItem>( other )
   {
      //DIA_TR_SCOPE( );
      //DIA_TR_INF( "Own Implementation of ConfigurationItem" );
   };
   //! destructor
   ~ConfigurationItem() override
   {
   };

   MOCK_METHOD2( queryConfigItem, std::shared_ptr<ConfigurationItem const>( std::vector<std::string> const& f_QueryString, uint32_t const f_QueryStringIdx ) );
   tDiaResult addChild( std::unique_ptr<ukernel::ConfigurationItem>& /*f_upConfigItem*/ )
   {
      return DIA_SUCCESS;
   }

   MOCK_METHOD2( addChildToChild, tDiaResult( std::vector<std::string> const& f_QueryString, std::unique_ptr<ukernel::ConfigurationItem>& f_upConfigItem ) );
   MOCK_CONST_METHOD0( getNumberOfChildren, std::size_t ( void ) );
   MOCK_CONST_METHOD1( getChildren, std::shared_ptr<ConfigurationItem const>( uint32_t const f_Index ) );
   MOCK_CONST_METHOD1( getChildren, std::shared_ptr<ConfigurationItem const>( std::string const& f_ChildName ) );

   void traverse() const
   {
   };
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UKERNEL_CONFIGURATION_ITEM_H_INCLUDED
