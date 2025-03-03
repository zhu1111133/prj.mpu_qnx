/*!
 * \file
 *
 * \brief      Listener for EventMemory
 *
 * \details    Listener for EventMemory
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_IDEM_EVENTMEMORY_LISTENER_H_
#define DIA_IDEM_EVENTMEMORY_LISTENER_H_

#include <dia_core.h>

#include "dia_dem_types.h"

#include <dia_Listener.h>
#include <dia_Notifier.h>
#include "dia_DemEventRecord.h"

namespace dia {

namespace dem {

// https://www.guidgenerator.com/online-guid-generator.aspx
// HashCalculator ( UUID ) --> INT32 --> HEX
constexpr IID IID_DEM_EVENTMEMORY_LISTENER = 0x99b9fe87U;  // {78b1824a-02ab-47ce-9bd6-8d07d580cd0e}


/// @brief   IDemEventMemoryListener class
/// @version IDemEventMemoryListener_MAJOR_1
/// @version IDemEventMemoryListener_MINOR_0
class IDemEventMemoryListener
   : public virtual ukernel::Listener
{
   DIA_DECL_INTERFACE_IID( IID_DEM_EVENTMEMORY_LISTENER )

public:
   //! Listener: Will be called if the complete Event Memory was cleared
   //!
   //! \param[in] f_memID -- Memory for which the clear call was executed
   virtual void onEventMemoryClear( const uint16_t f_memID )                                                                       = 0;
   virtual void onEventMemoryClear( const uint16_t f_memID, std::vector<std::shared_ptr<const EventRecord>>& f_clearedRecordsVev ) = 0;
   virtual void onSetControlDTC( const uint8_t f_controlType, const uint8_t f_PrevControlType )                                    = 0;

protected:
   //! virtual base class destructor
   ~IDemEventMemoryListener() override
   {
   }
};


class IDemMonitorListenerImpl
   : public IDemEventMemoryListener
{
public:
   void onEventMemoryClear( const uint16_t /*f_memID*/ ) override
   {
   }

   void onEventMemoryClear( const uint16_t /*f_memID*/, std::vector<std::shared_ptr<const EventRecord>>& /*f_clearedRecordsVev*/ ) override
   {
   }

   void onSetControlDTC( const uint8_t /*f_controlType*/, const uint8_t /*const uint8_t*/ ) override
   {
   }

protected:
   //! virtual base class destructor
   ~IDemMonitorListenerImpl() override
   {
   }
};


class IDemEventMemoryNotifier
   : public IDemEventMemoryListener,
     public ukernel::Notifier<IDemEventMemoryListener>
{
public:
   DIA_M_ADD_NOTIFIER_ONE_ARG( onEventMemoryClear, const uint16_t )
   DIA_M_ADD_NOTIFIER_TWO_ARG( onEventMemoryClear, const uint16_t, std::vector<std::shared_ptr<const EventRecord>>& )
   DIA_M_ADD_NOTIFIER_TWO_ARG( onSetControlDTC, const uint8_t, const uint8_t )
};

} // namespace dem

} // namespace dia

#endif /* DIA_IDEM_EVENTMEMORY_LISTENER_H_ */
