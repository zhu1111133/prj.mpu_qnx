/*!
 * \file
 *
 * \brief   mock listener of IMockPermissionCheckManufacturer
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_MOCK_INTERFACE_PERMISSION_CHECK_MANUFACTURER__
#define __INCLUDED_DIA_MOCK_INTERFACE_PERMISSION_CHECK_MANUFACTURER__

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_IPermissionCheckManufacturer.h>

namespace dia {

namespace engine {

class IMockPermissionCheckManufacturer
   : public IPermissionCheckManufacturer
{
public:
   IMockPermissionCheckManufacturer( void )
   {
   }

   virtual ~IMockPermissionCheckManufacturer()
   {
   }

   //! Call for Manufacturer Permission Validation
   MOCK_METHOD1( validatePermissionCheckManufacturer, tDiaResult( MessageBuffer const& ) );

   //! Call for Manufacturer Permission Confirmation
   MOCK_METHOD2( confirmPermissionCheckManufacturer, tDiaResult( uint8_t const, const std::shared_ptr<ukernel::Message>& ) );
   MOCK_METHOD0( onTimeout, tDiaResult() );
};

} // namespace engine

} // namespace dia
#endif // __INCLUDED_DIA_MOCK_INTERFACE_PERMISSION_CHECK_MANUFACTURER__
