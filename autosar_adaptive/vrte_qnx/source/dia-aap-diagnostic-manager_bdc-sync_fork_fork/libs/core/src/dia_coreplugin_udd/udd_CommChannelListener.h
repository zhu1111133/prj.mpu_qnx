/*!
 * \file
 *
 * \brief      Core Plugin: Udd Communication Channel Listener
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_UDD_UDD_COMMUNICATION_CHANNEL_LISTENER_H_INCLUDED
#define DIA_COREPLUGIN_UDD_UDD_COMMUNICATION_CHANNEL_LISTENER_H_INCLUDED

#include "udd_types.h"

namespace dia {

namespace udd {

// ----------------------------------------------------------------------------------------------------------------- //

class ICommChannelListener
{
public:
   //! this method is used to deliver an incoming request to a service provider
   virtual tDiaResult onDiagRequest( UID channelUID, uint8_t* data, uint16_t length ) = 0;

   //! informs the sender of the request that the request was sent
   virtual tDiaResult onDiagRequestACK( UID channelUID, bool status ) = 0;

   //! informs the sender of the request that the request was sent
   virtual tDiaResult onDiagRequestACK( UID channelUID, const udd_CommData& data, bool status ) = 0;

   //! this method is used to deliver an incoming response to a service provider
   virtual tDiaResult onDiagResponse( UID channelUID, uint8_t* data, uint16_t length ) = 0;

   //! this method is used to deliver an incoming response to a service provider
   virtual tDiaResult onDiagResponse( UID channelUID, const udd_CommData& data ) = 0;

   //! informs the service provider that the response was sent
   virtual tDiaResult onDiagResponseACK( UID channelUID, bool status ) = 0;

protected:
   //! virtual destructor
   virtual ~ICommChannelListener()
   {
   }
};

// ----------------------------------------------------------------------------------------------------------------- //

class ICommChannelListenerImpl
   : public ICommChannelListener
{
public:
   //! this method is used to deliver an incoming request to a service provider
   tDiaResult onDiagRequest( UID /*channelUID*/, uint8_t* /*data*/, uint16_t /*length*/ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   //! informs the sender of the request that the request was sent
   tDiaResult onDiagRequestACK( UID /*channelUID*/, bool /*status*/ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   //! informs the sender of the request that the request was sent
   tDiaResult onDiagRequestACK( UID /*channelUID*/, const udd_CommData& /*data*/, bool /*status*/ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   //! this method is used to deliver an incoming response to a service provider
   tDiaResult onDiagResponse( UID /*channelUID*/, uint8_t* /*data*/, uint16_t /*length*/ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   //! this method is used to deliver an incoming response to a service provider
   tDiaResult onDiagResponse( UID /*channelUID*/, const udd_CommData& /*data*/ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   //! informs the service provider that the response was sent
   tDiaResult onDiagResponseACK( UID /*channelUID*/, bool /*status*/ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

protected:
   //! virtual destructor
   virtual ~ICommChannelListenerImpl()
   {
   }
};


//! \class ICommChannelNotifier
//!
//!
class ICommChannelNotifier
   : public ICommChannelListenerImpl,
     public ukernel::Notifier<ICommChannelListenerImpl>
{
public:
   // DIA_M_ADD_NOTIFIER_TWO_ARG ( onOperationStateChange, const UID, const uint8_t )
   // DIA_M_ADD_NOTIFIER_ONE_ARG ( onOperationCycleStart, const UID )
   // DIA_M_ADD_NOTIFIER_ONE_ARG ( onOperationCycleEnd, const UID )
};

} // namespace udd

} // namespace dia

#endif // DIA_COREPLUGIN_UDD_UDD_COMMUNICATION_CHANNEL_LISTENER_H_INCLUDED
