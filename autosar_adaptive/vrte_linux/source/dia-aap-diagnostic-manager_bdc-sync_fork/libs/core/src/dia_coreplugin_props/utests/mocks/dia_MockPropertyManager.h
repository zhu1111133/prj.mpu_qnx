/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_props_UT
 *
 * \copyright  (c) 2013-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_PROPS_MOCK_PROPERTY_MANAGER_H_INCLUDED
#define DIA_PLUGIN_PROPS_MOCK_PROPERTY_MANAGER_H_INCLUDED

#include <dia_PropertyManager.h>

#include <gmock/gmock.h> // Brings in Google Mock.

#define DIA_UT_KDS_KEY_01   ( (uint16_t) 0x0D01 )
#define DIA_UT_KDS_KEY_02   ( (uint16_t) 0x0D02 )
#define DIA_UT_KDS_KEY_03   ( (uint16_t) 0x0D03 )
#define DIA_UT_KDS_KEY_04   ( (uint16_t) 0x0D04 )
#define DIA_UT_KDS_KEY_05   ( (uint16_t) 0x0D05 )
#define DIA_UT_KDS_KEY_06   ( (uint16_t) 0x0D06 )
#define DIA_UT_KDS_KEY_07   ( (uint16_t) 0x0D07 )
#define DIA_UT_KDS_KEY_08   ( (uint16_t) 0x0D08 )


namespace dia {

namespace props {

extern const PropertyInfo aUTPropData[];
extern const uint16_t     gCountPropties;

class MockPropertyManager
   : public PropertyManager
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockPropertyManager );

public:
   //! controls if a default-configuration is created
   static bool useDefaultSetup;

   //! setup method for the application
   virtual tDiaResult setup();

   //! tearDown method for the application
   virtual tDiaResult tearDown();

   MOCK_METHOD2( getPropertySize, tDiaResult( uint32_t f_propID, size_t& f_size ) );
   MOCK_METHOD1( getSize, size_t ( uint32_t f_propID ) );
   MOCK_METHOD2( getProperty, tDiaResult( UID f_propID, uint64_t & f_propValue ) );
   MOCK_METHOD2( getProperty, tDiaResult( UID f_propID, std::vector<uint8_t>& f_propValue ) );
   MOCK_METHOD2( getProperty, tDiaResult( UID f_propID, std::string& f_propValue ) );
   MOCK_METHOD2( getProperty, tDiaResult( UID f_propID, bool& f_propValue ) );

   MOCK_METHOD2( setProperty, tDiaResult( UID f_propID, uint64_t const& f_propValue ) );
   MOCK_METHOD2( setProperty, tDiaResult( UID f_propID, std::vector<uint8_t> const& f_propValue ) );
   MOCK_METHOD2( setProperty, tDiaResult( UID f_propID, std::string const& f_propValue ) );
   MOCK_METHOD2( setProperty, tDiaResult( UID f_propID, bool const& f_propValue ) );


   //! return repository of registered notifiers
   std::map<UID, std::set<PropertyNotifier*>>& getPropertyNotifierRepository();

protected:
   MockPropertyManager();

   ~MockPropertyManager() override;
};

PropertyManager* UTgetInstanceOfPropertyManager();
void UTreleaseInstanceOfPropertyManager();

} // namespace props

} // namespace dia

#endif // DIA_PLUGIN_PROPS_MOCK_PROPERTY_MANAGER_H_INCLUDED
