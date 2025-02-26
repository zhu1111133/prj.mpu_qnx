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
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef DIA_IDEM_EVENTMEMORY_LISTENER_H_
#define DIA_IDEM_EVENTMEMORY_LISTENER_H_

#include <dia_core.h>

#include "dia_DemTypes.h"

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
   virtual void onEventMemoryClear( uint16_t const f_memID )                                                                       = 0;
   virtual void onEventMemoryClear( uint16_t const f_memID, std::vector<std::shared_ptr<const EventRecord>>& f_clearedRecordsVev ) = 0;

   //! Listener: Will be called if the control dtc flag was set
   //!
   //! \param[in] f_memID           -- Memory for which the clear call was executed
   //! \param[in] f_controlType     -- Newly set control type
   //! \param[in] f_prevControlType -- Previous control type
   virtual void onSetControlDTC( uint16_t const f_memID, uint8_t const f_controlType, uint8_t const f_prevControlType ) = 0;

   //! Listener: Will be called if fault detection counter has to be retrieved
   //!
   //! \param[in]  f_eventRecord_p   -- Event record
   //! \param[out] f_outFDC          -- Value of fault detection counter
   virtual void onGetFaultDetectionCounter( dem::EventRecord const* f_eventRecord_p, int8_t& f_outFDC ) = 0;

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
   void onEventMemoryClear( uint16_t const /*f_memID*/ ) override
   {
   }

   void onEventMemoryClear( uint16_t const /*f_memID*/, std::vector<std::shared_ptr<const EventRecord>>& /*f_clearedRecordsVev*/ ) override
   {
   }

   void onSetControlDTC( uint16_t const /*f_memID*/, uint8_t const /*f_controlType*/, uint8_t const /*f_prevControlType*/ ) override
   {
   }

   void onGetFaultDetectionCounter( dem::EventRecord const* /*f_eventRecord_p*/, int8_t& /*f_outFDC*/ ) override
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
   DIA_M_ADD_NOTIFIER_ONE_ARG( onEventMemoryClear, uint16_t const )
   DIA_M_ADD_NOTIFIER_TWO_ARG( onEventMemoryClear, uint16_t const, std::vector<std::shared_ptr<const EventRecord>>& )
   DIA_M_ADD_NOTIFIER_TWO_ARG( onGetFaultDetectionCounter, dem::EventRecord const*, int8_t& )
   DIA_M_ADD_NOTIFIER_THREE_ARG( onSetControlDTC, uint16_t const, uint8_t const, uint8_t const )
};

} // namespace dem

} // namespace dia

#endif /* DIA_IDEM_EVENTMEMORY_LISTENER_H_ */
