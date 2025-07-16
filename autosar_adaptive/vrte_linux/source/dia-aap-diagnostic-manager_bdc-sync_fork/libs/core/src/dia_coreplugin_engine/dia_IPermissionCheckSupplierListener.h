/*!
 * \file
 *
 * \brief     Definition of the listener interface to the supplier permission checks
 *
 * \details    The listener-class covers methods which are used by Adapter to update the results of a supplier permission check
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2017-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef __INCLUDED_DIA_INTERFACE_PERMISSION_CHECK_SUPPLIER_LISTENER__
#define __INCLUDED_DIA_INTERFACE_PERMISSION_CHECK_SUPPLIER_LISTENER__

#include <dia_Listener.h>
#include <dia_Notifier.h>

namespace dia {

namespace engine {

// GUID generated with https://www.guidgenerator.com/
// CRC32 Hash calculated with https://www.fileformat.info/tool/hash.htm
constexpr IID IID_PERMISSION_CHECK_SUPPLIER_LISTENER = 0x5a9388efU;  // {59AA8EE9-E0B2-4DCC-8DF9-64F3754418D4}

/// @brief IPermissionCheckSupplierListener class
/// @version IPermissionCheckSupplierListener_MAJOR_1
/// @version IPermissionCheckSupplierListener_MINOR_0
class IPermissionCheckSupplierListener
   : public virtual ukernel::Listener
{
   DIA_DECL_INTERFACE_IID( IID_PERMISSION_CHECK_SUPPLIER_LISTENER )

public:
   //! triggered when the result of the Supplier Permission Check is sent
   virtual void onPermissionCheckSupplierResult( tDiaResult const f_Response ) = 0;


protected:
   //! virtual base class destructor
   ~IPermissionCheckSupplierListener() override
   {
   }
};

/**
 *
 *  \class IPermissionCheckSupplierListenerImpl
 *
 */

class IPermissionCheckSupplierListenerImpl
   : public IPermissionCheckSupplierListener
{
public:
   //! triggered when the result of the Supplier Permission Check is sent
   void onPermissionCheckSupplierResult( tDiaResult const /*f_Response*/ ) override
   {
   }

protected:
   //! virtual base class destructor
   ~IPermissionCheckSupplierListenerImpl() override
   {
   }
};


/**
 *
 *  \class IPermissionCheckSupplierNotifier
 *
 */
class IPermissionCheckSupplierNotifier
   : public IPermissionCheckSupplierListener,
     public ukernel::Notifier<IPermissionCheckSupplierListener>
{
public:

   //! triggered when the result of the Supplier Permission Check is sent
   DIA_M_ADD_NOTIFIER_ONE_ARG( onPermissionCheckSupplierResult, tDiaResult const );
};

} // namespace engine

} // namespace dia


#endif /* __INCLUDED_DIA_INTERFACE_PERMISSION_CHECK_SUPPLIER_LISTENER__ */
