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
 * \copyright  (c) 2012-2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_DIA_MESSAGE_BUFFER_UDS_H_INCLUDED
#define DIA_PLUGIN_ENGINE_DIA_MESSAGE_BUFFER_UDS_H_INCLUDED

// project headers
#include <dia_core.h>
#include "dia_defsUds.h"
#include "dia_Message.h"
#include "dia_MessageBuffer.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace engine {

class MessageBufferUDS
   : public MessageBuffer
{
public:
   enum class AddressingMode : uint8_t
   {
      PHYSICAL = 0,
      FUNCTIONAL
   };

   // ResponseSent Status - ConfirmationStatusType
   enum class enConfirmationStatusType :uint8_t
   {
      EN_RES_POS_OK = 0,
      EN_RES_POS_NOK,
      EN_RES_NEG_OK,
      EN_RES_NEG_NOK,
      EN_RES_POS_SUPPRESSED,
      EN_RES_NEG_SUPPRESSED,
      EN_RES_CANCELLED,
      EN_RES_NO_PROCESSING
   };

   MessageBufferUDS(
      const uint8_t     byteBuffer[],
      uint32_t          length,
      tFuncSendResponse funcResponseSend         = nullptr,
      enBufferState     enState                  = holds_request,
      tCookieType       cookie                   = tCookieType (nullptr),
      const bool        f_IsInternal             = false,
      const bool        f_IsValidationSuppressed = false
      );

   MessageBufferUDS(
      const std::vector<uint8_t>& byteBuffer,
      tFuncSendResponse           funcResponseSend         = nullptr,
      enBufferState               enState                  = holds_request,
      tCookieType                 cookie                   = tCookieType (nullptr),
      const bool                  f_IsInternal             = false,
      const bool                  f_IsValidationSuppressed = false
      );

   MessageBufferUDS(
      std::shared_ptr<ukernel::Message> f_pMsg,
      const tFuncSendResponse           pFuncResponseSend = nullptr
      );

   ~MessageBufferUDS() override;

   // Prototypes for Message responses
   void vSetNegResp( uint8_t u8NegRespCode ) override;
   void vSetPosResp() override;

   //! returns true if the buffer contains a NRC
   bool containsNRC() const
   {
      return( ( m_bufferSize > 0U ) && ( nullptr != m_buffer_p ) && ( m_buffer_p[0U] == defsUds::DIA_C_U8_UDS_SID_NEGATIVE_RESPONSE ) );
   }

   //! Determines and returns NRC
   //!
   //! \retval NRC --> if NRC is available
   //! \retval 0   --> if NRC is NOT available
   uint8_t getNRC() const;

   uint8_t u8GetServiceId() const override;

   //! Get SubService ID
   uint8_t u8GetSubServiceId( bool const f_maskOutSprBit = false ) const override;
   bool isWithSubfunction() const override;
   uint16_t u16GetDID() const override;
   uint16_t u16GetRoutineIdentifier() const override;

   //! returns the request Service id (SIDRQ) of an response message
   //!
   //! Hint: assumes that the MessageBuffer contains a response message
   //!
   uint8_t u8GetRequestServiceId() const;

   virtual void setAddressingMode( const AddressingMode& f_mode )
   {
      mAddrMode = f_mode;
   }

   virtual AddressingMode getAddressingMode() const
   {
      return mAddrMode;
   }

   virtual bool isFunctionalAddressed() const
   {
      return( AddressingMode::FUNCTIONAL == mAddrMode );
   }

   void suppressPosResponse( bool f_suppress = true ) override
   {
      mSPR = f_suppress;
   }

   bool needToSuppressPosResponse() const override
   {
      return mSPR;
   }

   //! Function to indicate that any kind of response (Pos or Neg) should be suppressed
   //! This function is used by CommChannel DoIp to suppress response to tester
   bool needToSuppressResponse() const override
   {
      return m_SuppressResponse;
   }

   virtual bool isResponsePendingNRCSent() const;

   void vSendResponse() override;

   //! set method for m_ConfirmationStatusType
   virtual void setConfirmationStatusType( enConfirmationStatusType const f_reponseType )
   {
      m_ConfirmationStatusType = f_reponseType;
   }

   //! get method for m_ConfirmationStatusType
   enConfirmationStatusType getConfirmationStatusType() const
   {
      return m_ConfirmationStatusType;
   }

   //! deprecated default constructor without implementation
   MessageBufferUDS() = delete;

protected:
   AddressingMode mAddrMode;          //!< address mode (physical or functional)
   bool           mSPR;               //!< suppress positive response bit
   bool           m_SuppressResponse; //!< suppress  response information that is used by CommChannelDoIP to suppress response

   enConfirmationStatusType m_ConfirmationStatusType;
};

} // namespace engine

} // namespace dia
#endif //  DIA_PLUGIN_ENGINE_DIA_MESSAGE_BUFFER_UDS_H_INCLUDED
