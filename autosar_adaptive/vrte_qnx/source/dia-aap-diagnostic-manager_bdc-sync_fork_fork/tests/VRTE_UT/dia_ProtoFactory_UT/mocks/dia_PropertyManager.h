/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_VRTE_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PROPERTY_MANAGER_H_INCLUDED
#define DIA_PROPERTY_MANAGER_H_INCLUDED

#include "dia_core.h"
#include "dia_Manager.h"
#include "dia_Plugin.h"
#include "dia_defsProps.h"
#include "gmock/gmock.h"

namespace dia {
namespace props {

class PropertyManager
{
public:
    virtual ~PropertyManager() {};

    // definition of
    static PropertyManager* getInstance ()
    {
       if ( nullptr == mPropertyMng )
       {
          mPropertyMng = new PropertyManager( );
       }
       return mPropertyMng;
    }
   static void deleteInstance()
   {
      if ( nullptr != mPropertyMng )
      {
         delete mPropertyMng;
         mPropertyMng = nullptr;
      }
   };

   PropertyManager( ) {};
   static PropertyManager* mPropertyMng;
   static bool isReturnNullPtrForGetInstance;

   MOCK_METHOD1( getSize, uint16_t( uint32_t propID ) );
   MOCK_METHOD2( getProperty, tDiaResult( uint32_t propID, bool& propValue ) );
   MOCK_METHOD2( getProperty, tDiaResult( uint32_t propID, uint8_t& propValue ) );
   MOCK_METHOD2( getProperty, tDiaResult( uint32_t propID, uint16_t& propValue ) );
   MOCK_METHOD2( getProperty, tDiaResult( uint32_t propID, uint32_t& propValue ) );
   MOCK_METHOD3( getProperty, tDiaResult( uint32_t propID, uint8_t propValue[], uint16_t* propLength ) );
   MOCK_METHOD3( getProperty, tDiaResult( uint32_t propID, uint8_t propValue[], uint16_t propLength ) );
   MOCK_METHOD2( getProperty, tDiaResult( uint32_t propID, std::vector<uint8_t>& propValue ) );

   MOCK_METHOD2( setProperty, tDiaResult( uint32_t propID, uint8_t propValue ) );
   MOCK_METHOD3( setProperty, tDiaResult( uint32_t propID, uint8_t propValue[], uint16_t propLength ) );
   MOCK_METHOD2( setProperty, tDiaResult( uint32_t propID, const std::vector<uint8_t>& propData ) );
   tDiaResult loadProperties(const props::PropertyInfo*, uint16_t) { return dia::DIA_SUCCESS; }
};

extern PropertyManager* getInstanceOfPropertyManager( );
void releaseInstanceOfPropertyManager( );

} // namespace props
} // namespace dia

#endif // DIA_PROPERTY_MANAGER_H_INCLUDED
