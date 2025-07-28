/*!
 * \file
 *
 * \brief   This file contains the definition of the base class for all kinds of
 *          service handlers using the UDS protocol
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_SERVICE_HANDLER_UDS_H_INCLUDED
#define DIA_PLUGIN_ENGINE_SERVICE_HANDLER_UDS_H_INCLUDED

// project headers
#include <dia_core.h>
#include "dia_DiagSession.h"
#include "dia_ServiceHandler.h"
#include "dia_MessageBuffer.h"

// 3rd library headers

// C++ standard library headers


// handy macro for declarations of derived classes
#define SRVC_HANDLER_UDS_DECL( class, name ) \
protected:                                   \
   class( const char* name )                 \
      : ServiceHandlerUDS( name ) {}

#define DECL_SERVICE_HANDLER_METHODS( class ) \
public:                                       \
   virtual void vOnReqRx()                    \
   virtual void vOnTimeout()

namespace dia {

namespace engine {

class LookupKey;

constexpr uint8_t  DIA_C_U8_INVALID_SID                        = 0xFFU;
constexpr uint16_t DIA_C_U16_INVALID_DID                       = 0xFFFFU;
constexpr uint16_t DIA_C_U16_SRVDISPATCHER_KEY_LENGTH_NOT_USED = 0xFFFFU;


class ServiceHandlerUDS
   : public ServiceHandler
{
   DECL_DEPRECATED_DEFAULT_CONSTRUCTOR( ServiceHandlerUDS );
   //! deprecated copy constructor (no implementation)
   ServiceHandlerUDS( const ServiceHandlerUDS& ) = delete;

   //! deprecated assignment operator (no implementation)
   ServiceHandlerUDS& operator =( const ServiceHandlerUDS& ) = delete;

protected:
   //! protected class constructor, because this class is an abstract base class
   //!
   //! \param[in] f_name_p -- Name of the service handler
   ServiceHandlerUDS( char const* f_name_p );

   //! protected class constructor, because this class is an abstract base class
   //!
   //! \param[in] f_name_p -- Name of the service handler
   //! \param[in] f_sid    -- Id of the service handler
   ServiceHandlerUDS( char const* f_name_p, uint8_t f_sid );

   //! protected class constructor, because this class is an abstract base class
   //!
   //! \param[in] f_name_p -- Name of the service handler
   //! \param[in] f_sid    -- Id of the service handler
   //! \param[in] f_did    -- SubId of the service handler
   ServiceHandlerUDS( char const* f_name_p, uint8_t f_sid, uint8_t f_did );

   //! protected class constructor, because this class is an abstract base class
   //!
   //! \param[in] f_name_p -- Name of the service handler
   //! \param[in] f_sid    -- Id of the service handler
   //! \param[in] f_did    -- SubId of the service handler
   ServiceHandlerUDS( char const* f_name_p, uint8_t f_sid, uint16_t f_did );

   //! protected class constructor, because this class is an abstract base class
   //!
   //! \param[in] f_name_p     -- Name of the service handler
   //! \param[in] f_timeoutVal -- Service handler specific maximum processing time
   ServiceHandlerUDS( char const* f_name_p, uint32_t f_timeoutVal );

   //! protected class constructor, because this class is an abstract base class
   //!
   //! \param[in] f_name       -- Name of the service handler
   //! \param[in] f_sid        -- Id of the service handler
   //! \param[in] f_timeoutVal -- Service handler specific maximum processing time
   ServiceHandlerUDS( char const* f_name, uint8_t f_sid, uint32_t f_timeoutVal );

   //! protected class constructor, because this class is an abstract base class
   //!
   //! \param[in] f_name_p     -- Name of the service handler
   //! \param[in] f_sid        -- Id of the service handler
   //! \param[in] f_did        -- SubId of the service handler
   //! \param[in] f_timeoutVal -- Service handler specific maximum processing time
   ServiceHandlerUDS( char const* f_name_p, uint8_t f_sid, uint8_t f_did, uint32_t f_timeoutVal );

   //! protected class constructor, because this class is an abstract base class
   //!
   //! \param[in] f_name_p     -- Name of the service handler
   //! \param[in] f_sid        -- Id of the service handler
   //! \param[in] f_did        -- SubId of the service handler
   //! \param[in] f_timeoutVal -- Service handler specific maximum processing time
   ServiceHandlerUDS( char const* f_name_p, uint8_t f_sid, uint16_t f_did, uint32_t f_timeoutVal );

   //! protected class constructor, because this class is an abstract base class
   ~ServiceHandlerUDS() override;

public:
   //! default implementation for timeout notifications (initiates negative response 0x22)
   void vOnTimeout() override;

   //! method case if the service should be canceled (shall be implemented in derived class)
   void vOnCancel() override;

   //! \brief Notify timeout for the cancelling
   //!
   //! \details default implementation for cancelling timeout notifications
   void vOnCancellingTimeout() override
   {
      // TODO: not implement yet
   }

   //! return SID of the request handled by this handler
   virtual uint8_t getSID() const;

   //! return DID of the request handled by this handler
   virtual uint16_t getDID() const;

   //! setup a lookup key for the lookup table
   tDiaResult makeLookupKeys( std::vector<LookupKey*>& f_keys ) override;

   virtual void setMsgBuffer( MessageBuffer* f_msgBuffer_p )
   {
      mpMsgBuffer = f_msgBuffer_p;
   }

protected:
   //! create and send a negative response
   void vSendNegativeResponse( uint8_t f_errCode ) const;

   //! Create and send a negative response by converting diag specific error code to connected NRC code
   //!
   //! \param[in] f_diaErroCode -- Diag specific error code (will be converted into connected NRC)
   void vSendErrorCodeAsNRC( uint32_t const f_diaErroCode );

   //! set a new length of response (f_length doesn't contain length byte), get data from msg buffer, overwrite this data by <dataToAppend> if its length is less than or equal to msg buffer length.
   //! At the end create and send positive response. Call ResReadyAndQuit
   //! ATTENTION: This function might send a negative response, if the length is larger than the configured maximum buffer size.
   //! However, this is unlikely, because the maximum buffer size is at least 4 KB (ISO-TP)
   void vSendPositiveResponse( uint32_t f_length, const std::vector<uint8_t>* f_dataToAppend_p = nullptr ) const;

   //! set a new length of response (f_length doesn't contain length byte), get data from msg buffer, overwrite this data by <dataToAppend> if its length is less than or equal to msg buffer length.
   //! At the end create and send positive response. Call ResReady
   void vSendPositiveResponseBeforeProcessing( uint32_t f_length, const std::vector<uint8_t>& f_dataToAppend ) const;

   //! This method returns a reference to the currently active diag msg buffer object
   MessageBuffer& oDiagMsgBuffer() const;

   void vResReadyAndQuit() const;

   //! Method to post the ResReady Event
   void vResReady() const;

   //! \brief Post the CancellationConfirmed Event
   //!
   //! \details Method to post the CancellationConfirmed Event
   void vCancellationConfirmed() const;

   void postEvent( ukernel::Event* f_event_p ) const;

   void postMessage( ukernel::Event* f_event_p ) const
   {
      postEvent( f_event_p );
   }

protected:
   //! service identifier of the associated diagnosis request
   uint8_t mSID { DIA_C_U8_INVALID_SID };
   //! data identifier of the associated diagnosis request
   uint16_t mDID { DIA_C_U16_INVALID_DID };
   //! length of the DID
   uint16_t mDIDLen { 0U };

   //! use this msgBuffer if set
   MessageBuffer* mpMsgBuffer { nullptr };
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_SERVICE_HANDLER_UDS_H_INCLUDED
