/*!
 * \file
 *
 * \brief      Listener Interface used to access ECUReset Manager
 *
 * \details    The interface-class covers methods for sending requests and data to SAFeature.
 *             The reception and processing is replied with a tDiaResult value.
 *             For details about the available methods see the list below.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_INTERFACE_ECU_RESET_LISTENER__
#define __INCLUDED_DIA_INTERFACE_ECU_RESET_LISTENER__

#include "dia_IEcuResetManager.h"
#include <dia_Listener.h>
#include <dia_Notifier.h>

/**
 *
 *  \class IEcuResetListener
 *
 */

namespace dia {

namespace ecureset {

/// @brief IEcuResetListener class
/// @version IEcuResetListener_MAJOR_1
/// @version IEcuResetListener_MINOR_0
class IEcuResetListener
   : public virtual ukernel::Listener
{
   DIA_DECL_INTERFACE_IID( IID_ECU_RESET_MANAGER_LISTENER )
public:
   //! there was an update of the given ecu reset routine
   virtual void vOnEcuResetPositiveUpdate( uint8_t /*resetType*/, uint8_t /*powerDownTime*/ ) = 0;
   virtual void vOnEcuResetNegativeUpdate( tDiaResult /*nrc*/ )                               = 0;

   virtual void vOnEcuResetUpdate( EcuResetStrategy* /*pEcuResetStrategy*/, tDiaResult /*result*/ ) = 0;

protected:
   //! virtual base class destructor
   ~IEcuResetListener() override
   {
   }
};

/**
 *
 *  \class IEcuResetListenerImpl
 *
 */

class IEcuResetListenerImpl
   : public IEcuResetListener
{
public:
   //! there was an update of the given ecu reset routine
   void vOnEcuResetPositiveUpdate( uint8_t /*resetType*/, uint8_t /*powerDownTime*/ ) override
   {
   }

   void vOnEcuResetNegativeUpdate( tDiaResult /*nrc*/ ) override
   {
   }

   void vOnEcuResetUpdate( EcuResetStrategy* /*pEcuResetStrategy*/, tDiaResult /*result*/ ) override
   {
   };

protected:
   //! virtual base class destructor
   ~IEcuResetListenerImpl() override
   {
   }
};

/**
 *
 *  \class IEcuResetNotifier
 *
 */

//lint -e665 review result: lint does not handle the macro properly 665:

class IEcuResetNotifier
   : public IEcuResetListener,
     public ukernel::Notifier<IEcuResetListener>
{
public:
   //! there was an update of the given ecu reset routine
   DIA_M_ADD_NOTIFIER_TWO_ARG( vOnEcuResetPositiveUpdate, uint8_t, uint8_t )
   DIA_M_ADD_NOTIFIER_ONE_ARG( vOnEcuResetNegativeUpdate, tDiaResult )
   DIA_M_ADD_NOTIFIER_TWO_ARG( vOnEcuResetUpdate, EcuResetStrategy*, tDiaResult )
};

//lint +e665

} // namespace ecureset

} // namespace dia
#endif /* __INCLUDED_DIA_INTERFACE_ECU_RESET_LISTENER__ */
