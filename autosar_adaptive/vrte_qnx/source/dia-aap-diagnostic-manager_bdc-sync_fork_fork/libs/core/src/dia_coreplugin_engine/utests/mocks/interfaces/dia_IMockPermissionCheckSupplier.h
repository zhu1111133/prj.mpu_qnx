/*!
 * \file
 *
 * \brief   mock listener of IMockPermissionCheckSupplier
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_MOCK_INTERFACE_PERMISSION_CHECK_SUPPLIER__
#define __INCLUDED_DIA_MOCK_INTERFACE_PERMISSION_CHECK_SUPPLIER__

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_IPermissionCheckSupplier.h>

namespace dia {

namespace engine {

class IMockPermissionCheckSupplier
   : public IPermissionCheckSupplier
{
public:
   IMockPermissionCheckSupplier( void )
   {
   }

   virtual ~IMockPermissionCheckSupplier()
   {
   }

   //! Call for Supplier Permission Validation
   MOCK_METHOD1( validatePermissionCheckSupplier, tDiaResult( MessageBuffer const& ) );
   //! Call for Supplier Permission Confirmation
   MOCK_METHOD2( confirmPermissionCheckSupplier, tDiaResult( uint8_t const, const std::shared_ptr<ukernel::Message>& ) );
   MOCK_METHOD0( onTimeout, tDiaResult() );
};

} // namespace engine

} // namespace dia
#endif // __INCLUDED_DIA_MOCK_INTERFACE_PERMISSION_CHECK_SUPPLIER__
