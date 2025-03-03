/*!
 * \file
 *
 * \brief      utilities for unit-tests of doip
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef UT_UTILS_H
#define UT_UTILS_H

#include "gtest/gtest.h"

#include <stdint.h>
#include <vector>
#include <list>
#include "stdio.h"

// \todo Substitute this ugly hack which is necessary for DoIP UTs by i.e. adapter classes
#define private     public
#define protected   public
#include "DoIP_ServerCfg.h"

namespace dia {

namespace doip {

class ut
{
public:
   static uint64_t getUxx( uint8_t const* data, uint8_t numBytes );

   static uint8_t getU8( uint8_t const* data )
   {
      return (uint8_t) getUxx( data, 1U );
   }

   static uint16_t getU16( uint8_t const* data )
   {
      return (uint16_t) getUxx( data, 2U );
   }

   static uint32_t getU32( uint8_t const* data )
   {
      return (uint32_t) getUxx( data, 4U );
   }

   static void setUxx( uint64_t val, uint8_t numBytes, uint8_t* data );

   static void setU8( uint8_t val, uint8_t* data )
   {
      return setUxx( val, 1U, data );
   }

   static void setU16( uint16_t val, uint8_t* data )
   {
      return setUxx( val, 2U, data );
   }

   static void setU32( uint32_t val, uint8_t* data )
   {
      return setUxx( val, 4U, data );
   }

   static void addUxx( uint64_t val, uint8_t numBytes, std::vector<uint8_t>& data );

   static void addU8( uint8_t val, std::vector<uint8_t>& data )
   {
      return addUxx( val, 1U, data );
   }

   static void addU16( uint16_t val, std::vector<uint8_t>& data )
   {
      return addUxx( val, 2U, data );
   }

   static void addU32( uint32_t val, std::vector<uint8_t>& data )
   {
      return addUxx( val, 4U, data );
   }

   static std::vector<uint8_t> add( std::vector<uint8_t> const& to, std::vector<uint8_t> const& what )
   {
      std::vector<uint8_t> res = to;

      res.insert( res.end(), what.begin(), what.end() );

      return res;
   }

   static bool checkBuff( char const* comment, uint32_t wantLen, uint32_t gotLen, uint8_t* want, uint8_t* got );
};


struct DoipBytes
{
   virtual bool parse( uint8_t const* data, uint32_t len ) = 0;
   virtual uint32_t serialize( uint8_t* data )             = 0;
   virtual uint32_t getLen()                               = 0;
   virtual uint16_t getPayloadType()                       = 0;

   virtual uint32_t serialize( std::vector<uint8_t>& data )
   {
      uint8_t* tmp = new uint8_t[getLen()];

      DOIP_ASSERT( nullptr != tmp );
      serialize( tmp );
      copy( tmp, tmp + getLen(), back_inserter( data ) );
      delete[]tmp;

      return getLen();
   }
};

class DoipHeader
   : public DoipBytes
{
public:
   DoipHeader()
      : m_protocolVersion( 0x02U ),
        m_protocolVersionInv( 0xFDU ),
        m_payloadType( 0U ),
        m_payloadLength( 0U )
   {
   }

   DoipHeader( DoipBytes* doipBytes )
      : m_protocolVersion( 0x02U ),
        m_protocolVersionInv( 0xFDU ),
        m_payloadType( doipBytes->getPayloadType() ),
        m_payloadLength( doipBytes->getLen() )
   {
   }

   virtual uint16_t getPayloadType()
   {
      return 0U;
   }

   virtual uint32_t getLen()
   {
      return 8U;
   }

   virtual bool parse( uint8_t const* data, uint32_t len )
   {
      if( len != 8U )
      {
         return false;
      }
      m_protocolVersion = ut::getU8( data );

      if( m_protocolVersion != 0x02U )
      {
         return false;
      }
      m_protocolVersionInv = ut::getU8( data + 1U );

      if( m_protocolVersionInv != 0xFDU )
      {
         return false;
      }
      m_payloadType   = ut::getU16( data + 2U );
      m_payloadLength = ut::getU32( data + 4U );

      return true;
   }

   virtual uint32_t serialize( uint8_t* f_data_p )
   {
      ut::setU8( m_protocolVersion, f_data_p + 0U );
      ut::setU8( m_protocolVersionInv, f_data_p + 1U );
      ut::setU16( m_payloadType, f_data_p + 2U );
      ut::setU32( m_payloadLength, f_data_p + 4U );

      return 8U;
   }

private:
   uint8_t  m_protocolVersion;
   uint8_t  m_protocolVersionInv;
   uint16_t m_payloadType;
   uint32_t m_payloadLength;
};


struct RoutingActivationRequest
   : public DoipBytes
{
   RoutingActivationRequest()
      : m_hasOem( false ),
        m_testerAddress( 0U ),
        m_activationType( 0U ),
        // DOIP_ROUTING_ACTIVATION_TYPE_DEFAULT
        m_reserved{ 0U, 0U, 0U, 0U },
        m_oem{ 0U, 0U, 0U, 0U }
   {
   }

   virtual uint32_t getLen()
   {
      return m_hasOem ? 11U : 7U;
   }

   virtual uint16_t getPayloadType()
   {
      return 0x0005U;
   }

   bool hasOem()
   {
      return m_hasOem;
   }

   virtual bool parse( uint8_t const* data, uint32_t len )
   {
      if( len == 4U )
      {
         m_hasOem = false;
      }
      else if( len == 11U )
      {
         m_hasOem = true;
      }
      else
      {
         return false;
      }
      m_testerAddress  = ut::getU16( data );
      m_activationType = ut::getU8( data + 2U );
      memcpy( &m_reserved, data + 3U, 4U );

      if( m_hasOem )
      {
         memcpy( &m_oem, data + 7U, 4U );
      }

      return true;
   }

   virtual uint32_t serialize( uint8_t* data )
   {
      ut::setU16( m_testerAddress, data );
      ut::setU8( m_activationType, data + 2U );
      memcpy( data + 3U, m_reserved, 4U );

      if( m_hasOem )
      {
         memcpy( data + 7U, m_oem, 4U );

         return 11U;
      }

      return 7U;
   }

   bool     m_hasOem;
   uint16_t m_testerAddress;
   uint8_t  m_activationType;
   uint8_t  m_reserved[4];
   uint8_t  m_oem[4];
};


struct RoutingActivationResponse
   : public DoipBytes
{
   RoutingActivationResponse()
      : m_hasOem( false ),
        m_testerAddress( 0U ),
        m_targetAddress( 0U ),
        m_responseCode( 0U ),
        m_reserved{ 0U, 0U, 0U, 0U },
        m_oem{ 0U, 0U, 0U, 0U }
   {
   }

   virtual uint16_t getPayloadType()
   {
      return 0x0006U;
   }

   virtual uint32_t getLen()
   {
      return m_hasOem ? 13U : 9U;
   }

   bool hasOem()
   {
      return m_hasOem;
   }

   virtual bool parse( uint8_t const* data, uint32_t len )
   {
      if( len == 9U )
      {
         m_hasOem = false;
      }
      else if( len == 13U )
      {
         m_hasOem = true;
      }
      else
      {
         return false;
      }
      m_targetAddress = ut::getU16( data );
      m_testerAddress = ut::getU8( data + 2U );
      memcpy( &m_reserved, data + 5U, 4U );

      if( m_hasOem )
      {
         memcpy( &m_oem, data + 9U, 4U );
      }

      return true;
   }

   virtual uint32_t serialize( uint8_t* data )
   {
      ut::setU16( m_testerAddress, data );
      ut::setU16( m_targetAddress, data + 2U );
      ut::setU8( m_responseCode, data + 4U );
      memcpy( data + 5U, m_reserved, 4U );

      if( m_hasOem )
      {
         memcpy( data + 9U, m_oem, 4U );

         return 13U;
      }

      return 9U;
   }

   bool     m_hasOem;
   uint16_t m_testerAddress;
   uint16_t m_targetAddress;
   uint8_t  m_responseCode;
   uint8_t  m_reserved[4];
   uint8_t  m_oem[4];
};


struct DiagnosticMessage
   : public DoipBytes
{
   DiagnosticMessage()
      : mSrcAddress( 0U ),
        mDstAddress( 0U )
   {
      mUserData.clear();
   }

   virtual uint16_t getPayloadType()
   {
      return 0x8001U;
   }

   virtual uint32_t getLen()
   {
      return (uint32_t) ( 4U + (uint32_t) mUserData.size() );
   }

   virtual bool parse( uint8_t const* data, uint32_t len )
   {
      if( len < 4U )
      {
         return false;
      }
      mSrcAddress = ut::getU16( data );
      mDstAddress = ut::getU16( data + 2U );
      mUserData.clear();
      copy( data + 4U, data + len, back_inserter( mUserData ) );

      return true;
   }

   virtual uint32_t serialize( uint8_t* data )
   {
      ut::setU16( mSrcAddress, data );
      ut::setU16( mDstAddress, data + 2U );
      memcpy( data + 4U, &mUserData[0], mUserData.size() );

      return getLen();
   }

   uint16_t             mSrcAddress;
   uint16_t             mDstAddress;
   std::vector<uint8_t> mUserData;
};


struct DiagnosticMessageAck
   : public DoipBytes
{
   DiagnosticMessageAck()
      : m_targetAddress( 0U ),
        m_testerAddress( 0U ),
        mAckCode( 0U )
   {
      m_echo.clear();
   }

   virtual uint16_t getPayloadType()
   {
      return 0x8002U;
   }

   virtual uint32_t getLen()
   {
      return (uint32_t) ( 5U + (uint32_t) m_echo.size() );
   }

   virtual bool parse( uint8_t const* data, uint32_t len )
   {
      if( len < 5U )
      {
         return false;
      }
      m_targetAddress = ut::getU16( data );
      m_testerAddress = ut::getU16( data + 2U );
      mAckCode        = ut::getU8( data + 4U );
      m_echo.clear();
      copy( data + 5U, data + len, back_inserter( m_echo ) );

      return true;
   }

   virtual uint32_t serialize( uint8_t* data )
   {
      ut::setU16( m_targetAddress, data );
      ut::setU16( m_testerAddress, data + 2U );
      ut::setU8( mAckCode, data + 4U );
      memcpy( data + 5U, &m_echo[0], m_echo.size() );

      return (uint32_t) ( 5U + m_echo.size() );
   }

   uint16_t             m_targetAddress;
   uint16_t             m_testerAddress;
   uint8_t              mAckCode;
   std::vector<uint8_t> m_echo;
};

struct DiagnosticMessageNack
   : public DoipBytes
{
   DiagnosticMessageNack()
      : m_targetAddress( 0U ),
        m_testerAddress( 0U ),
        m_nackCode( 0U )
   {
      m_echo.clear();
   }

   virtual uint16_t getPayloadType()
   {
      return 0x8003U;
   }

   virtual uint32_t getLen()
   {
      return (uint32_t) ( 5U + (uint32_t) m_echo.size() );
   }

   virtual bool parse( uint8_t const* data, uint32_t len )
   {
      if( len < 5U )
      {
         return false;
      }
      m_targetAddress = ut::getU16( data );
      m_testerAddress = ut::getU16( data + 2U );
      m_nackCode      = ut::getU8( data + 4U );
      m_echo.clear();
      copy( data + 5U, data + len, back_inserter( m_echo ) );

      return true;
   }

   virtual uint32_t serialize( uint8_t* data )
   {
      ut::setU16( m_targetAddress, data );
      ut::setU16( m_testerAddress, data + 2U );
      ut::setU8( m_nackCode, data + 4U );
      memcpy( data + 5U, &m_echo[0], m_echo.size() );

      return (uint32_t) ( 5U + m_echo.size() );
   }

   uint16_t             m_targetAddress;
   uint16_t             m_testerAddress;
   uint8_t              m_nackCode;
   std::vector<uint8_t> m_echo;
};


struct SocketReturn
{
   ssize_t    m_res;
   uint32_t   m_requestLen;
   uint32_t   m_responseLen;
   DoipBytes* m_doIpBytes_p;
   bool       m_valid;
   SocketReturn()
      : m_valid( false )
   {
   }

   SocketReturn( DoipBytes* doipBytes )
      : m_res( doipBytes->getLen() ),
        m_requestLen( doipBytes->getLen() ),
        m_responseLen( doipBytes->getLen() ),
        m_doIpBytes_p( doipBytes ),
        m_valid( true )
   {
   }

   void setRes( ssize_t res )
   {
      m_res = res;
   }

   void setReqestLen( uint32_t requestLen )
   {
      m_requestLen = requestLen;
   }

   void setResponseLen( uint32_t responseLen )
   {
      m_responseLen = responseLen;
   }
};

} // namespace doip

} // namespace dia

#endif
