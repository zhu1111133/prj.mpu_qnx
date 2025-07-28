/*!
 * \file
 *
 * \brief      Listener for OperationCycles
 *
 * \details    Listener for OperationCycles
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_IDEMOPERATIONMODELISTENER_H_
#define DIA_IDEMOPERATIONMODELISTENER_H_

#include <dia_core.h>

#include "dia_dem_types.h"

#include <dia_Listener.h>
#include <dia_Notifier.h>

namespace dia {

namespace dem {

// https://www.guidgenerator.com/online-guid-generator.aspx
// HashCalculator ( UUID ) --> INT32 --> HEX
constexpr IID IID_OPERATION_CYCLE_LISTENER = 0x5caebf1cU;  // {83E654B4-C86F-492A-ABE0-861A4B749D8A}

/// @brief IDemOperationCycleListener class
/// @version IDemOperationCycleListener_MAJOR_1
/// @version IDemOperationCycleListener_MINOR_0
class IDemOperationCycleListener
   : public virtual ukernel::Listener
{
   DIA_DECL_INTERFACE_IID( IID_OPERATION_CYCLE_LISTENER )

public:
   //! Operation Cycle changed
   //!
   //! \param[in] f_uid   -- UID of Operation Cycle
   //! \param[in] f_state -- New state of operation cycle (kStart == 0U, kEnd == 1U)
   virtual void onOperationStateChange( const UID f_uid, const uint8_t f_state ) = 0;

   //! Start Operation Cycle
   //!
   //! \param[in] f_uid -- UID of Operation Cycle
   virtual void onOperationCycleStart( const UID f_uid ) = 0;

   //! Operation Cycle changed
   //!
   //! \param[in] f_uid -- UID of Operation Cycle
   virtual void onOperationCycleEnd( const UID f_uid ) = 0;

protected:
   //! virtual base class destructor
   ~IDemOperationCycleListener() override
   {
   }
};

/**
 *
 *  \class IDemOperationCycleListenerImpl
 *
 */
class IDemOperationCycleListenerImpl
   : public IDemOperationCycleListener
{
public:
   void onOperationStateChange( const UID /*f_uid*/, const uint8_t /*f_state*/ ) override
   {
   }

   void onOperationCycleStart( const UID /*f_uid*/ ) override
   {
   }

   void onOperationCycleEnd( const UID /*f_uid*/ ) override
   {
   }

protected:
   //! virtual base class destructor
   ~IDemOperationCycleListenerImpl() override
   {
   }
};

/**
 *
 *  \class IDemOperationCycleNotifier
 *
 */
class IDemOperationCycleNotifier
   : public IDemOperationCycleListener,
     public ukernel::Notifier<IDemOperationCycleListener>
{
public:
   DIA_M_ADD_NOTIFIER_TWO_ARG( onOperationStateChange, const UID, const uint8_t )
   DIA_M_ADD_NOTIFIER_ONE_ARG( onOperationCycleStart, const UID )
   DIA_M_ADD_NOTIFIER_ONE_ARG( onOperationCycleEnd, const UID )
};

} // namespace dem

} // namespace dia

#endif /* DIA_IDEMOPERATIONMODELISTENER_H_ */
