/*!
 * \file
 *
 * \brief      Configuration Item Data Element Part
 *
 * \details
 *
 * \component  UT
 *
 * \ingroup    dia_ukernel
 *
 * \copyright  (c) 2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef DIA_UKERNEL_CONFIGURATION_ITEM_DATA_H_INCLUDED
#define DIA_UKERNEL_CONFIGURATION_ITEM_DATA_H_INCLUDED

#include "dia_core.h"
#include "gmock/gmock.h"

namespace dia {

namespace ukernel {

//! Base Class for our Any implementation
//! \TODO: this shall be replace with c++17
class AnyTypeBase
{
public:
   //! Destructor needs override later
   virtual ~AnyTypeBase() = 0;
};

// ----------------------------------------------------------------------------

inline AnyTypeBase::~AnyTypeBase()
{
}

//! Concrect implementation for all types which we need
//! \TODO: this shall be replace with c++17 (since it will provide an any implementation)
template<class T>
class AnyType
   : public AnyTypeBase
{
public:
   //! Constructor
   //!
   //! \param[in] f_InputData -- Data of this object
   explicit AnyType( T const& f_InputData )
      : m_TypeData( f_InputData )
   {
   }

   // Constructor
   AnyType()
   {
   }

   //! Data itself
   T m_TypeData;
};

//! Data part of the configuration item object. This object can hold any data type and any number of attributes.
//!
//!
class ConfigurationItemData
{
public:
   //! constructor
   ConfigurationItemData( std::string const& )
   {
   };
   ConfigurationItemData()
   {
   };
   ConfigurationItemData( const ConfigurationItemData& )
   {
   };
   //! destructor
   virtual ~ConfigurationItemData()
   {
   };

   // cannot mock template functions
   template<class T>
   tDiaResult setAttributeByID( UID const& f_attrID, T f_attrValue )
   {
      return DIA_SUCCESS;
   }

   template<class T>
   tDiaResult setAttributeByID( std::string const& f_attrID, T f_attrValue )
   {
      //DIA_TR_SCOPE( );
      //DIA_TR_INF( "Own Implementation of setAttributeById" );
      return DIA_SUCCESS;
   }

   // To expect calls on the template
   MOCK_CONST_METHOD2( getAttributeByIDint32, tDiaResult( std::string const& f_attrIDString, uint32_t & f_attrValue ) );
   MOCK_CONST_METHOD2( getAttributeByIDint16, tDiaResult( std::string const& f_attrIDString, uint16_t & f_attrValue ) );
   MOCK_CONST_METHOD2( getAttributeByIDint8, tDiaResult( std::string const& f_attrIDString, uint8_t & f_attrValue ) );
   MOCK_CONST_METHOD2( getAttributeByIDbool, tDiaResult( std::string const& f_attrIDString, bool& f_attrValue ) );
   MOCK_CONST_METHOD2( getAttributeByIDString, tDiaResult( std::string const& f_attrIDString, std::string& f_attrValue ) );
   MOCK_CONST_METHOD2( getAttributeByIDvectorint8, tDiaResult( std::string const& f_attrIDString, std::vector<uint8_t>& f_attrValue ) );
   MOCK_CONST_METHOD2( getAttributeByIDvectorint32, tDiaResult( std::string const& f_attrIDString, std::vector<uint32_t>& f_attrValue ) );

   template<class T>
   tDiaResult getAttributeByID( std::string const&, T& ) const
   {
      return DIA_SUCCESS;
   }

   static void initStaticMembers( void );

   MOCK_CONST_METHOD0( getName, const std::string& ( void ) );

   static uint8_t s_busNumberEthernet;
   static uint8_t s_routeNumberLocal;
   static uint8_t s_servRouteNumber;
   static uint8_t s_servBusNumber;

   static uint16_t s_doIpProtocolVersion;
   static uint16_t s_doIpProtocolVersionInv;
   static uint16_t s_doIpSaLocal;
   static uint16_t s_port;
   static uint16_t s_servNumEchoBytesDiagAckNack;
   static uint16_t s_servTesterSa;
   static uint16_t s_servTrgtSa;
   static uint16_t s_servTrgtRouting;
   static uint32_t s_servTrgtBaseAddr;

   static int32_t s_tcpBuffSize;                  // hard coded in dia_ConfigParserVrteJson.cpp
   static int32_t s_tcpMaxReqSize;                // hard coded in dia_ConfigParserVrteJson.cpp
   static int32_t s_udpBuffSize;                  // hard coded in dia_ConfigParserVrteJson.cpp
   static int32_t s_servAliveCheckRespTimeout;    // hard coded in dia_ConfigParserVrteJson.cpp
   static int32_t s_servGenInactvTime;            // hard coded in dia_ConfigParserVrteJson.cpp
   static int32_t s_servInitlInactvTime;          // hard coded in dia_ConfigParserVrteJson.cpp
   static int32_t s_servInitlVehAnnounceTime;     // hard coded in dia_ConfigParserVrteJson.cpp
   static int32_t s_servVehAnnounceInterval;      // hard coded in dia_ConfigParserVrteJson.cpp
   static int32_t s_servVehAnnounceRep;           // hard coded in dia_ConfigParserVrteJson.cpp

   static std::string s_ethernetName;
   static std::string s_ethernetNameParent;
   static std::string s_eid;
   static std::string s_gid;
   static std::string s_vin;

   static bool s_gidVinStatusByteUsed;
   static bool s_oemSpecRoutActRespBytesUsed;

   static uint8_t s_tcpBuffSizeCallCnt;
   static uint8_t s_tcpMaxReqSizeCallCnt;
   static uint8_t s_udpBuffSizeCallCnt;
   static uint8_t s_routeNumberCallCnt;
   static uint8_t s_trgtSaCallCnt;
   static uint8_t s_busNumberCallCnt;
   static uint8_t s_trgtRoutingCallCnt;
   static uint8_t s_numEchoBytesDiagAckNackCallCnt;
   static uint8_t s_testerSaCallCnt;

   static uint32_t s_MaxTimeValidationAndConfirmation;
   static uint32_t s_MaxTimeWaitConfAndQuit;

   static bool s_unexpectedCall;

protected:
//   //! Map for search UID -- Name (std::string)
//   std::map<UID, std::string> m_UIDmap;
//   //! Reverse Map Name (std::string) -- UID
//   std::map<std::string, UID> m_UIDmapRev;
//
//   //! Attribute map -- can hold Data from Type Any, identified via UID
//   std::map<UID, std::unique_ptr<AnyBase>> m_AnyMap;

private:
   tDiaResult setAttributeByIDuint32( std::string const& f_attrID, uint32_t f_attrValue );
   tDiaResult setAttributeByIDuint16( std::string const& f_attrID, uint16_t f_attrValue );
   tDiaResult setAttributeByIDuint8( std::string const& f_attrID, uint8_t f_attrValue );
   tDiaResult setAttributeByIDint32( std::string const& f_attrID, int32_t f_attrValue );
   tDiaResult setAttributeByIDstring( std::string const& f_attrID, std::string f_attrValue );
   tDiaResult setAttributeByIDbool( std::string const& f_attrID, bool f_attrValue );
};

template< >
inline tDiaResult ConfigurationItemData::setAttributeByID( std::string const& f_attrIDString, uint32_t f_attrValue )
{
   return setAttributeByIDuint32( f_attrIDString, f_attrValue );
}

template< >
inline tDiaResult ConfigurationItemData::setAttributeByID( std::string const& f_attrIDString, uint16_t f_attrValue )
{
   return setAttributeByIDuint16( f_attrIDString, f_attrValue );
}

template< >
inline tDiaResult ConfigurationItemData::setAttributeByID( std::string const& f_attrIDString, uint8_t f_attrValue )
{
   return setAttributeByIDuint8( f_attrIDString, f_attrValue );
}

template< >
inline tDiaResult ConfigurationItemData::setAttributeByID( std::string const& f_attrIDString, int32_t f_attrValue )
{
   return setAttributeByIDint32( f_attrIDString, f_attrValue );
}

template< >
inline tDiaResult ConfigurationItemData::setAttributeByID( std::string const& f_attrIDString, std::string f_attrValue )
{
   return setAttributeByIDstring( f_attrIDString, f_attrValue );
}

template< >
inline tDiaResult ConfigurationItemData::setAttributeByID( std::string const& f_attrIDString, bool f_attrValue )
{
   return setAttributeByIDbool( f_attrIDString, f_attrValue );
}

template< >
inline tDiaResult ConfigurationItemData::getAttributeByID( std::string const& f_attrIDString, uint32_t& f_attrValue ) const
{
   return getAttributeByIDint32( f_attrIDString, f_attrValue );
}

template< >
inline tDiaResult ConfigurationItemData::getAttributeByID( std::string const& f_attrIDString, uint16_t& f_attrValue ) const
{
   return getAttributeByIDint16( f_attrIDString, f_attrValue );
}

template< >
inline tDiaResult ConfigurationItemData::getAttributeByID( std::string const& f_attrIDString, uint8_t& f_attrValue ) const
{
   return getAttributeByIDint8( f_attrIDString, f_attrValue );
}

template< >
inline tDiaResult ConfigurationItemData::getAttributeByID( std::string const& f_attrIDString, std::string& f_attrValue ) const
{
   return getAttributeByIDString( f_attrIDString, f_attrValue );
}

template< >
inline tDiaResult ConfigurationItemData::getAttributeByID( std::string const& f_attrIDString, bool& f_attrValue ) const
{
   return getAttributeByIDbool( f_attrIDString, f_attrValue );
}

template< >
inline tDiaResult ConfigurationItemData::getAttributeByID( std::string const& f_attrIDString, std::vector<uint8_t>& f_attrValue ) const
{
   return getAttributeByIDvectorint8( f_attrIDString, f_attrValue );
}

template< >
inline tDiaResult ConfigurationItemData::getAttributeByID( std::string const& f_attrIDString, std::vector<uint32_t>& f_attrValue ) const
{
   return getAttributeByIDvectorint32( f_attrIDString, f_attrValue );
}

} // namespace ukernel

} // namespace dia

#endif // DIA_UKERNEL_CONFIGURATION_ITEM_DATA_H_INCLUDED
