/*!
 * \file
 *
 * \brief      Definition of the listener interface to the EventStatus
 *
 * \details    The listener-class covers methods which are used by Adapter to obtain the Event Status updates.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base
 *
 * \copyright  (c) 2017-2019 Robert Bosch GmbH. All rights reserved.
 */


#ifndef __INCLUDED_DIA_INTERFACE_DEM_EVENTSTATUS_LISTENER__
#define __INCLUDED_DIA_INTERFACE_DEM_EVENTSTATUS_LISTENER__

#include <dia_DemEventRecord.h>
#include <dia_Listener.h>
#include <dia_Notifier.h>

namespace dia {

namespace dem {

// GUID generated with https://www.guidgenerator.com/
// CRC32 Hash calculated with https://www.fileformat.info/tool/hash.htm
constexpr IID IID_EVENT_STATUS_LISTENER = 0x8fe0a5e1U;  // {7BC9E1CE-886A-4502-B773-FE9317290280}

/// @brief IDemEventStatusListener class
/// @version IDemEventStatusListener_MAJOR_1
/// @version IDemEventStatusListener_MINOR_0
class IDemEventStatusListener
   : public virtual ukernel::Listener
{
   DIA_DECL_INTERFACE_IID( IID_EVENT_STATUS_LISTENER )

public:
   //! triggered when the status of the bits are changed
   virtual void onEventStatusChanged( EventRecord const& pEventRecord, uint8_t const newStatus, uint8_t const oldStatus ) = 0;

   //! sends the list of changed event records when the status of the bits are changed
   virtual void onSendChangedEventRecords( uint16_t const f_memID, std::vector<std::shared_ptr<EventRecord>> const& f_changedRecords ) = 0;

protected:
   //! virtual base class destructor
   ~IDemEventStatusListener() override
   {
   }
};

/**
 *
 *  \class IDemEventStatusListenerImpl
 *
 */

class IDemEventStatusListenerImpl
   : public IDemEventStatusListener
{
public:
   //! triggered when the status of the DTC changes
   void onEventStatusChanged( EventRecord const& /*pEventRecord*/, uint8_t const /*newStatus*/, uint8_t const /*oldStatus*/ ) override
   {
   }

   //! sends the list of changed event records when the status of the bits are changed
   void onSendChangedEventRecords( uint16_t const /*f_memID*/, std::vector<std::shared_ptr<EventRecord>> const& /*f_changedRecords*/ ) override
   {
   }

protected:
   //! virtual base class destructor
   ~IDemEventStatusListenerImpl() override
   {
   }
};


/**
 *
 *  \class IDemEventStatusNotifier
 *
 */
class IDemEventStatusNotifier
   : public IDemEventStatusListener,
     public ukernel::Notifier<IDemEventStatusListener>
{
public:
   //! triggered when the status of the DTC changes
   DIA_M_ADD_NOTIFIER_THREE_ARG( onEventStatusChanged, EventRecord const&, uint8_t const, uint8_t const );
   //! sends the list of changed event records when the status of the bits are changed
   DIA_M_ADD_NOTIFIER_TWO_ARG( onSendChangedEventRecords, uint16_t const, std::vector<std::shared_ptr<EventRecord>> const& );
};

} // namespace dem

} // namespace dia


#endif /* __INCLUDED_DIA_INTERFACE_DEM_EVENTSTATUS_LISTENER__ */
