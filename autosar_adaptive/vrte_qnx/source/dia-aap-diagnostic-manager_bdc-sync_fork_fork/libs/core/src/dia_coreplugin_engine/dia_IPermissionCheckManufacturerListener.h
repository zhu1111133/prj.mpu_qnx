/*!
 * \file
 *
 * \brief      Definition of the listener interface to the manufacturer permission checks
 *
 * \details    The listener-class covers methods which are used by Adapter to update the results of a manufacturer permission check
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2017-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef __INCLUDED_DIA_INTERFACE_PERMISSION_CHECK_MANUFACTURER_LISTENER__
#define __INCLUDED_DIA_INTERFACE_PERMISSION_CHECK_MANUFACTURER_LISTENER__

#include <dia_Listener.h>
#include <dia_Notifier.h>

namespace dia {

namespace engine {

// GUID generated with https://www.guidgenerator.com/
// CRC32 Hash calculated with https://www.fileformat.info/tool/hash.htm
constexpr IID IID_PERMISSION_CHECK_MANUFACTURER_LISTENER = 0xb17406baU;  // {C0BDB7BC-1AF5-4A18-9A7B-DEE586AA41FD}

/// @brief IPermissionCheckManufacturerListener class
/// @version IPermissionCheckManufacturerListener_MAJOR_1
/// @version IPermissionCheckManufacturerListener_MINOR_0
class IPermissionCheckManufacturerListener
   : public virtual ukernel::Listener
{
   DIA_DECL_INTERFACE_IID( IID_PERMISSION_CHECK_MANUFACTURER_LISTENER )

public:
   //! triggered when the result of the Manufacturer Permission Check is sent
   virtual void onPermissionCheckManufacturerResult( tDiaResult const f_Response ) = 0;


protected:
   //! virtual base class destructor
   ~IPermissionCheckManufacturerListener() override
   {
   }
};

/**
 *
 *  \class IPermissionCheckManufacturerListenerImpl
 *
 */

class IPermissionCheckManufacturerListenerImpl
   : public IPermissionCheckManufacturerListener
{
public:
   //! triggered when the result of the Manufacturer Permission Check is sent
   void onPermissionCheckManufacturerResult( tDiaResult const /*f_Response*/ ) override
   {
   }

protected:
   //! virtual base class destructor
   ~IPermissionCheckManufacturerListenerImpl() override
   {
   }
};


/**
 *
 *  \class IPermissionCheckManufacturerNotifier
 *
 */
class IPermissionCheckManufacturerNotifier
   : public IPermissionCheckManufacturerListener,
     public ukernel::Notifier<IPermissionCheckManufacturerListener>
{
public:

   //! triggered when the result of the Manufacturer Permission Check is sent
   DIA_M_ADD_NOTIFIER_ONE_ARG( onPermissionCheckManufacturerResult, tDiaResult const );
};

} // namespace engine

} // namespace dia


#endif /* __INCLUDED_DIA_INTERFACE_PERMISSION_CHECK_MANUFACTURER_LISTENER__ */
