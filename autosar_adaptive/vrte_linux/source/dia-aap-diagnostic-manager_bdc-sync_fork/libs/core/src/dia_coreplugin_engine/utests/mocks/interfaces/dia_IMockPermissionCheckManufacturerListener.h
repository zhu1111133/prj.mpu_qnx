/*!
 * \file
 *
 * \brief   mock listener of IMockPermissionCheckManufacturerListener
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_MOCK_INTERFACE_PERMISSION_CHECK_MANUFACTURER_LISTENER__
#define __INCLUDED_DIA_MOCK_INTERFACE_PERMISSION_CHECK_MANUFACTURER_LISTENER__

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_IPermissionCheckManufacturerListener.h>

namespace dia {

namespace engine {

class IMockPermissionCheckManufacturerListener
   : public IPermissionCheckManufacturerListener
{
public:
   IMockPermissionCheckManufacturerListener( void )
   {
   }

   virtual ~IMockPermissionCheckManufacturerListener()
   {
   }

   //! triggered when the result of the Manufacturer Permission Check is sent
   MOCK_METHOD1( onPermissionCheckManufacturerResult, void ( tDiaResult const ) );
};

} // namespace engine

} // namespace dia
#endif // __INCLUDED_DIA_MOCK_INTERFACE_PERMISSION_CHECK_MANUFACTURER__
