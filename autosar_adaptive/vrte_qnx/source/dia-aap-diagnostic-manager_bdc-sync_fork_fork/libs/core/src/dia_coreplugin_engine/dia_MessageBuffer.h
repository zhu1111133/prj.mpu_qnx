/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_DIA_MESSAGE_BUFFER_H_INCLUDED
#define DIA_PLUGIN_ENGINE_DIA_MESSAGE_BUFFER_H_INCLUDED

#include <dia_core.h>
#include <vector>
#include <functional>
#include <dia_Message.h>

namespace dia {

namespace engine {

class MessageBuffer
   : public ukernel::Object
{
   DECL_DEPRECATED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( MessageBuffer );

public:
   enum enBufferState
   {
      holds_request = 0,
      holds_request_internal,
      holds_response
   };

   // function pointer to functions used to send responses via the communication channel to the external tester
   typedef void (* tFuncSendResponse) ( MessageBuffer const* const f_pMsgBuffer );

   MessageBuffer() = delete;

   //! class constructor
   MessageBuffer(
      const uint8_t           f_byteBuffer[],
      const uint32_t          f_length,
      const tFuncSendResponse f_funcSendResponse_p     = nullptr,
      const tCookieType       f_cookie                 = tCookieType (nullptr),
      const bool              f_isInternal             = false,
      const bool              f_isValidationSuppressed = false
      );

   //! class constructor
   MessageBuffer(
      const uint8_t           f_byteBuffer[],
      const uint32_t          f_length,
      const tFuncSendResponse f_funcSendResponse_p,
      const dia_enProtocol    f_protocol               = DIA_EN_PROTOCOL_UDS,
      const enBufferState     f_state                  = holds_request,
      const tCookieType       f_cookie                 = tCookieType (nullptr),
      const bool              f_isInternal             = false,
      const bool              f_isValidationSuppressed = false
      );

   MessageBuffer(
      const std::vector<uint8_t>& f_byteBuffer,
      const tFuncSendResponse     f_funcSendResponse_p,
      const dia_enProtocol        f_protocol               = DIA_EN_PROTOCOL_UDS,
      const enBufferState         f_state                  = holds_request,
      const tCookieType           f_cookie                 = tCookieType (nullptr),
      const bool                  f_isInternal             = false,
      const bool                  f_isValidationSuppressed = false
      );

   //! class constructor
   MessageBuffer(
      std::shared_ptr<ukernel::Message> f_message_sp,
      const tFuncSendResponse           f_funcSendResponse_p = nullptr
      );

   //! class destructor
   ~MessageBuffer() override;

   //! set information about the message buffers internal format
   void setState( const enBufferState state )
   {
      m_state = state;
   }

   //! set information about the message buffers internal format
   enBufferState getState() const
   {
      return m_state;
   }

   //! set information about the message buffers internal format
   void setProtocol( dia_enProtocol const protocol )
   {
      m_protocol = protocol;
   }

   //! set information about the message buffers internal format
   dia_enProtocol getProtocol() const
   {
      return m_protocol;
   }

   // prepare negative respose
   virtual void vSetNegResp( uint8_t const u8NegRespCode ) = 0;

   // prepare positive respose
   virtual void vSetPosResp() = 0;

   // return service ID of msg
   virtual uint8_t u8GetServiceId() const                        = 0;
   virtual uint8_t u8GetSubServiceId( bool const f_maskOutSprBit = false ) const = 0;
   virtual bool isWithSubfunction() const                        = 0;
   virtual uint16_t u16GetDID() const                            = 0;
   virtual uint16_t u16GetRoutineIdentifier() const              = 0;

   // set new length of message buffer for response, convert format format_length_and_data to format_raw
   virtual void vSetDataLength( uint32_t const newLength );

   // return msg data length
   virtual uint32_t u32GetDataLength() const;

   // Prototypes for set msg data length for response

   //! return raw pointer to the message buffer
   virtual uint8_t* u8GetBuffer();  //const;
   virtual uint8_t const* u8GetBuffer() const;

   //! check if the message has data at the given byte buffer position
   virtual bool hasDataU8( uint32_t const pos ) const;

   //! insert a byte value at the given position in the byte buffer
   virtual tDiaResult setDataU8( uint32_t const pos, uint8_t u8Data );

   //! insert a word value at the given position in the byte buffer
   virtual tDiaResult setDataU16( uint32_t const pos, uint16_t const u16Data );

   //! insert a double word value at the given position in the byte buffer
   virtual tDiaResult setDataU32( uint32_t const pos, uint32_t const u32Data );

   //! insert a double word value at the given position in the byte buffer

   //! insert a word value at the given position in the byte buffer in big-endian (motorola) format
   virtual tDiaResult setDataU16BigEndian( uint32_t const pos, uint16_t const u16Data );

   //! insert a double word value at the given position in the byte buffer in big-endian (motorola) format
   virtual tDiaResult setDataU32BigEndian( uint32_t const pos, uint32_t const u32Data );


   virtual tDiaResult setDataArray( size_t const position, size_t const size, std::vector<uint8_t>::iterator data );
   virtual tDiaResult setDataArray( size_t const size, std::vector<uint8_t>::iterator data );

   //! return the specified byte in the message buffer
   virtual uint8_t getDataU8( uint32_t const pos ) const;

   //! return the specified U16 in the message buffer
   virtual uint16_t getDataU16BigEndian( uint32_t const pos ) const;

   //! return the specified U32 in the message buffer
   virtual uint32_t getDataU32BigEndian( uint32_t const pos ) const;


   //temp.: backward compatibility
   //! insert a byte value at the given position in the byte buffer
   virtual tDiaResult vSetDataU8( uint32_t const u32Position, uint8_t const u8Data )
   {
      return setDataU8( u32Position, u8Data );
   }

   //! insert a word value at the given position in the byte buffer
   virtual tDiaResult vSetDataU16( uint32_t const u32Position, uint16_t const u16Data )
   {
      return setDataU16( u32Position, u16Data );
   }

   //! insert a double word value at the given position in the byte buffer
   virtual tDiaResult vSetDataU32( uint32_t const u32Position, uint32_t const u32Data )
   {
      return setDataU32( u32Position, u32Data );
   }

   //!When the mask is set, then the value is returned after masking, It is mainly used when reading a subfunction with SPR bit
   //! return the specified byte in the message buffer
   virtual uint8_t u8GetData( uint32_t const u32Position, uint8_t const mask = 0xFFU ) const
   {
      return getDataU8( u32Position ) & mask;
   }

   virtual void setCookie( tCookieType const cookie )
   {
      m_cookie = cookie;
   }

   virtual tCookieType getCookie() const
   {
      return m_cookie;
   }

   virtual tFuncSendResponse getFuncSendResponse() const
   {
      return m_funcSendResponse_p;
   }

   //! true if request was not sent by any external tester
   virtual bool isRequestInternal() const
   {
      return( m_state == holds_request_internal );
   }

   virtual void vSendResponse();

   virtual void setCallbackFunction( tFuncSendResponse pFuncResponse );

   virtual void attachConfirmationCallback( std::function<void ( uint8_t confResult, const std::shared_ptr<ukernel::Message>& f_message_sp )> cbFunc )
   {
      m_cbConfirmationRep.push_back( cbFunc );
   }

   virtual void onConfirmation( uint8_t confResult )
   {
      if( !m_cbConfirmationRep.empty() )
      {
         for( auto item : m_cbConfirmationRep )
         {
            if( nullptr != item )
            {
               item( confResult, this->getMessage() );
            }
         }
      }
   }

   //
   // deprecated
   //

   //! this method is deprecated. please use method isRequestInternal() instead
   [[deprecated("Use isRequestInternal() instead.")]]
   bool bIsInternalRequest() const
   {
      return( m_state == holds_request_internal );
   }

   virtual void suppressPosResponse( bool /*bSuppress*/ )
   {
      DIA_TR_ERR( "suppressPosResponse() not implemented in base class" );
   }

   virtual bool needToSuppressPosResponse() const
   {
      DIA_TR_ERR( "needToSuppressPosResponse() not implemented in base class" );

      return false;
   }

   //! Function to indicate that any kind of response (Pos or Neg) should be suppressed
   //! This function is used by CommChannel Doip to suppress response to tester
   virtual bool needToSuppressResponse() const
   {
      DIA_TR_ERR( "needToSuppressResponse() not implemented in base class" );

      return false;
   }

   const std::shared_ptr<ukernel::Message> getMessage() const
   {
      return m_message_sp;
   }

   std::shared_ptr<std::vector<uint8_t>> makeShared() const;

   void setIsInternal( bool const f_value )
   {
      if( nullptr != m_message_sp )
      {
         m_message_sp->setInternal( f_value );
      }
      m_isInternal = f_value;
   }

   bool isInternal() const
   {
      if( nullptr != m_message_sp )
      {
         return m_message_sp->isInternal();
      }

      return m_isInternal;
   }

   void setValidationSuppressed( bool const f_value )
   {
      if( nullptr != m_message_sp )
      {
         m_message_sp->setSuppressValidation( f_value );
      }
      m_isValidationSuppressed = f_value;
   }

   bool isValidationSuppressed() const
   {
      if( nullptr != m_message_sp )
      {
         return m_message_sp->isValidationSuppressed();
      }

      return m_isValidationSuppressed;
   }

   uint16_t getTesterAddress() const;

protected:
   //! byte buffer carrying the message
   uint8_t* m_buffer_p { nullptr };
   //! size of the message buffer in bytes
   uint32_t m_bufferSize;

   enBufferState  m_state;
   dia_enProtocol m_protocol;

   tCookieType m_cookie { tCookieType( nullptr ) };

   std::shared_ptr<ukernel::Message> m_message_sp { nullptr };

private:
   //! this function is used to send back the response to the sender of the request
   tFuncSendResponse m_funcSendResponse_p;
   //! marker used for iterating through the message buffer
   uint32_t m_currentPosition;

   //! \TODO refactor and use Message m_message_sp instead
   bool m_isInternal { false };
   //! \TODO refactor and use Message m_message_sp instead
   bool m_isValidationSuppressed { false };

   std::list<std::function<void ( uint8_t confResult, const std::shared_ptr<ukernel::Message>& f_message_sp )>> m_cbConfirmationRep;
};

} // namespace engine

} // namespace dia
#endif // DIA_PLUGIN_ENGINE_DIA_MESSAGE_BUFFER_H_INCLUDED
