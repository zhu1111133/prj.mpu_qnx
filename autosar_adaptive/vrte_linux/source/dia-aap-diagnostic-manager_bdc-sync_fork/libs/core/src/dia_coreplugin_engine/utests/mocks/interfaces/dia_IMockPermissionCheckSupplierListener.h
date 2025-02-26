/*!
 * \file
 *
 * \brief   mock listener of IMockPermissionCheckSupplierListener
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_MOCK_INTERFACE_PERMISSION_CHECK_SUPPLIER_LISTENER__
#define __INCLUDED_DIA_MOCK_INTERFACE_PERMISSION_CHECK_SUPPLIER_LISTENER__

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_IPermissionCheckSupplierListener.h>

namespace dia {

namespace engine {

class IMockPermissionCheckSupplierListener
   : public IPermissionCheckSupplierListener
{
public:
   IMockPermissionCheckSupplierListener( void )
   {
   }

   virtual ~IMockPermissionCheckSupplierListener()
   {
   }

   //! triggered when the result of the Supplier Permission Check is sent
   MOCK_METHOD1( onPermissionCheckSupplierResult, void ( tDiaResult const ) );
};

} // namespace engine

} // namespace dia
#endif // __INCLUDED_DIA_MOCK_INTERFACE_PERMISSION_CHECK_SUPPLIER__
