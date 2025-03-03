//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_DIA_PROPERTYMANAGER_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_DIA_PROPERTYMANAGER_H_INCLUDED

#include "dia_core.h"
#include "dia_Manager.h"
#include "dia_Plugin.h"
#include "gmock/gmock.h"

namespace dia {

namespace props {

class PropertyManager
{
public:
   virtual ~PropertyManager()
   {
   };

   static std::unique_ptr<PropertyManager> mPropertyMng;

   static PropertyManager* getInstance()
   {
      if( !mPropertyMng )
      {
         mPropertyMng = std::make_unique<PropertyManager>();
      }

      return mPropertyMng.get();
   }

   static void deleteInstance()
   {
      mPropertyMng.reset();
   }

   PropertyManager()
   {
   }

   static bool isReturnNullPtrForGetInstance;

   MOCK_METHOD( uint16_t, getSize, ( uint32_t propID ) );
   MOCK_METHOD( tDiaResult, getProperty, ( uint32_t propID, bool& propValue ) );
   MOCK_METHOD( tDiaResult, getProperty, ( uint32_t propID, uint8_t & propValue ) );
   MOCK_METHOD( tDiaResult, getProperty, ( uint32_t propID, uint16_t & propValue ) );
   MOCK_METHOD( tDiaResult, getProperty, ( uint32_t propID, uint32_t & propValue ) );
   MOCK_METHOD( tDiaResult, getProperty, ( uint32_t propID, uint8_t propValue[], uint16_t * propLength ) );
   MOCK_METHOD( tDiaResult, getProperty, ( uint32_t propID, uint8_t propValue[], uint16_t propLength ) );
   MOCK_METHOD( tDiaResult, getProperty, ( uint32_t propID, std::vector<uint8_t>& propValue ) );

   MOCK_METHOD( tDiaResult, setProperty, ( uint32_t propID, uint8_t propValue ) );
   MOCK_METHOD( tDiaResult, setProperty, ( uint32_t propID, uint8_t propValue[], uint16_t propLength ) );
   MOCK_METHOD( tDiaResult, setProperty, ( uint32_t propID, const std::vector<uint8_t>& propData ) );
};

extern PropertyManager* getInstanceOfPropertyManager();
extern void releaseInstanceOfPropertyManager();

} // namespace props

} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_DIA_PROPERTYMANAGER_H_INCLUDED
