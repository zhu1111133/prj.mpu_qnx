//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_ENGINECONFIG_UT_MOCKS_DIA_CONFIGURATIONITEMDATA_H_INCLUDED
#define TESTS_VRTE_UT_DIA_ENGINECONFIG_UT_MOCKS_DIA_CONFIGURATIONITEMDATA_H_INCLUDED

#include <dia_core.h>
#include <gmock/gmock.h>
#include <map>
#include <utility>

namespace dia {

namespace ukernel {

class ConfigurationItemData
{
public:
   ConfigurationItemData( std::string const& )
   {
   }

   ConfigurationItemData()
   {
   }

   ConfigurationItemData( const ConfigurationItemData& )
   {
   }

   virtual ~ConfigurationItemData()
   {
   }

   template<class T>
   tDiaResult setAttributeByID( UID const& f_AttrID, T f_AttrValue )
   {
      return DIA_SUCCESS;
   }

   template<class T>
   tDiaResult getAttributeByID( std::string const&, T& ) const
   {
      return DIA_SUCCESS;
   }

   MOCK_METHOD( tDiaResult, setAttributeByID, ( std::string const& ) );

   MOCK_METHOD( tDiaResult, getAttributeByID, ( std::string const& f_AttrIDString, uint32_t & f_AttrValue ), ( const ) );
   MOCK_METHOD( tDiaResult, getAttributeByID, ( std::string const& f_AttrIDString, uint16_t & f_AttrValue ), ( const ) );
   MOCK_METHOD( tDiaResult, getAttributeByID, ( std::string const& f_AttrIDString, uint8_t & f_AttrValue ), ( const ) );
   MOCK_METHOD( tDiaResult, getAttributeByID, ( std::string const& f_AttrIDString, int8_t & f_AttrValue ), ( const ) );
   MOCK_METHOD( tDiaResult, getAttributeByID, ( std::string const& f_AttrIDString, bool& f_AttrValue ), ( const ) );
   MOCK_METHOD( tDiaResult, getAttributeByID, ( std::string const& f_AttrIDString, std::string& f_AttrValue ), ( const ) );
   MOCK_METHOD( tDiaResult, getAttributeByID, ( std::string const& f_AttrIDString, std::vector<uint8_t>& f_AttrValue ), ( const ) );
   MOCK_METHOD( tDiaResult, getAttributeByID, ( std::string const& f_AttrIDString, std::vector<uint16_t>& f_AttrValue ), ( const ) );
   MOCK_METHOD( tDiaResult, getAttributeByID, ( std::string const& f_AttrIDString, std::vector<uint32_t>& f_AttrValue ), ( const ) );

   MOCK_CONST_METHOD2( getAttributeByID, tDiaResult( std::string const& f_AttrIDString, std::map<uint16_t, std::pair<uint32_t, uint32_t>>& f_AttrValue ) );
   MOCK_CONST_METHOD2( getAttributeByID, tDiaResult( std::string const& f_AttrIDString, std::vector<std::pair<std::string, std::string>>& f_AttrValue ) );
   MOCK_CONST_METHOD2( getAttributeByID, tDiaResult( std::string const& f_AttrIDString, std::map<std::string, std::pair<uint32_t, uint32_t>>& f_AttrValue ) );
};

} // namespace ukernel

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_ENGINECONFIG_UT_MOCKS_DIA_CONFIGURATIONITEMDATA_H_INCLUDED
