/*!
 * \file    dia_ConfigurationItemData.cpp
 *
 * \brief
 *
 * \details
 *
 * \component  UT
 *
 * \ingroup    src
 *
 * \copyright  (c) 2021 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */
#include "dia_ConfigurationItemData.h"

namespace dia {

namespace ukernel {

uint8_t     ConfigurationItemData::s_busNumberEthernet { 255U };
uint8_t     ConfigurationItemData::s_routeNumberLocal { 255U };
uint8_t     ConfigurationItemData::s_servRouteNumber { 255U };
uint8_t     ConfigurationItemData::s_servBusNumber { 255U };
uint16_t    ConfigurationItemData::s_doIpProtocolVersion { 255U };
uint16_t    ConfigurationItemData::s_doIpProtocolVersionInv { 0U };
uint16_t    ConfigurationItemData::s_doIpSaLocal { 65535U };
uint16_t    ConfigurationItemData::s_port { 65535U };
uint16_t    ConfigurationItemData::s_servNumEchoBytesDiagAckNack { 65535U };
uint16_t    ConfigurationItemData::s_servTrgtSa { 65535U };
uint16_t    ConfigurationItemData::s_servTesterSa { 65535U };
uint16_t    ConfigurationItemData::s_servTrgtRouting { 65535U };
int32_t     ConfigurationItemData::s_tcpBuffSize { 2147483647 };
int32_t     ConfigurationItemData::s_tcpMaxReqSize { 2147483647 };
int32_t     ConfigurationItemData::s_udpBuffSize { 2147483647 };
int32_t     ConfigurationItemData::s_servAliveCheckRespTimeout { 2147483647 };
int32_t     ConfigurationItemData::s_servGenInactvTime { 2147483647 };
int32_t     ConfigurationItemData::s_servInitlInactvTime { 2147483647 };
int32_t     ConfigurationItemData::s_servInitlVehAnnounceTime { 2147483647 };
int32_t     ConfigurationItemData::s_servVehAnnounceInterval { 2147483647 };
int32_t     ConfigurationItemData::s_servVehAnnounceRep { 2147483647 };
std::string ConfigurationItemData::s_eid { "" };
std::string ConfigurationItemData::s_ethernetName { "" };
std::string ConfigurationItemData::s_ethernetNameParent { "" };
std::string ConfigurationItemData::s_gid { "" };
std::string ConfigurationItemData::s_vin { "" };
bool        ConfigurationItemData::s_gidVinStatusByteUsed { false };
bool        ConfigurationItemData::s_oemSpecRoutActRespBytesUsed { false };
uint8_t     ConfigurationItemData::s_tcpBuffSizeCallCnt { 0U };
uint8_t     ConfigurationItemData::s_tcpMaxReqSizeCallCnt { 0U };
uint8_t     ConfigurationItemData::s_udpBuffSizeCallCnt { 0U };
uint8_t     ConfigurationItemData::s_routeNumberCallCnt { 0U };
uint8_t     ConfigurationItemData::s_trgtSaCallCnt { 0U };
uint8_t     ConfigurationItemData::s_busNumberCallCnt { 0U };
uint8_t     ConfigurationItemData::s_trgtRoutingCallCnt { 0U };
uint8_t     ConfigurationItemData::s_numEchoBytesDiagAckNackCallCnt { 0U };
uint8_t     ConfigurationItemData::s_testerSaCallCnt { 0U };
uint32_t    ConfigurationItemData::s_MaxTimeValidationAndConfirmation { 0U };
uint32_t    ConfigurationItemData::s_MaxTimeWaitConfAndQuit { 0U };

bool ConfigurationItemData::s_unexpectedCall { false };

tDiaResult ConfigurationItemData::setAttributeByIDuint32( std::string const& f_attrID, uint32_t f_attrValue )
{
   //DIA_TR_SCOPE( );
   //DIA_TR_INF( "Own Implementation of setAttributeByIdUint32" );

   if( f_attrID == "AliveCheckResponseTimeout" )
   {
      ConfigurationItemData::s_servAliveCheckRespTimeout = f_attrValue;
   }
   else if( f_attrID == "GeneralInactivityTime" )
   {
      ConfigurationItemData::s_servGenInactvTime = f_attrValue;
   }
   else if( f_attrID == "InitialInactivityTime" )
   {
      ConfigurationItemData::s_servInitlInactvTime = f_attrValue;
   }
   else if( f_attrID == "InitialVehicleAnnouncementTime" )
   {
      ConfigurationItemData::s_servInitlVehAnnounceTime = f_attrValue;
   }
   else if( f_attrID == "VehicleAnnouncementInterval" )
   {
      ConfigurationItemData::s_servVehAnnounceInterval = f_attrValue;
   }
   else if( f_attrID == "TcpBufferSize" )
   {
      ConfigurationItemData::s_tcpBuffSize = f_attrValue;
      ConfigurationItemData::s_tcpBuffSizeCallCnt++;
   }
   else if( f_attrID == "TcpMaxRequestSize" )
   {
      ConfigurationItemData::s_tcpMaxReqSize = f_attrValue;
      ConfigurationItemData::s_tcpMaxReqSizeCallCnt++;
   }
   else if( f_attrID == "UdpBufferSize" )
   {
      ConfigurationItemData::s_udpBuffSize = f_attrValue;
      ConfigurationItemData::s_udpBuffSizeCallCnt++;
   }
   else if( f_attrID == "MaxTimeValidationAndConfirmation" )
   {
      ConfigurationItemData::s_MaxTimeValidationAndConfirmation = f_attrValue;
   }
   else if( f_attrID == "MaxTimeWaitConfAndQuit" )
   {
      ConfigurationItemData::s_MaxTimeWaitConfAndQuit = f_attrValue;
   }
   else
   {
      ConfigurationItemData::s_unexpectedCall = true;
   }

   return DIA_SUCCESS;
}

tDiaResult ConfigurationItemData::setAttributeByIDuint16( std::string const& f_attrID, uint16_t f_attrValue )
{
   //DIA_TR_SCOPE( );
   //DIA_TR_INF( "Own Implementation of setAttributeByIdUint16" );

   if( f_attrID == "DoIpProtocolVersion" )
   {
      ConfigurationItemData::s_doIpProtocolVersion    = f_attrValue;
      ConfigurationItemData::s_doIpProtocolVersionInv = static_cast<uint8_t>( ~f_attrValue );
   }

   if( f_attrID == "DoIpSaLocal" )
   {
      ConfigurationItemData::s_doIpSaLocal = f_attrValue;
   }
   else if( f_attrID == "Port" )
   {
      ConfigurationItemData::s_port = f_attrValue;
   }
   else if( f_attrID == "TargetSa" )
   {
      ConfigurationItemData::s_servTrgtSa = f_attrValue;
      ConfigurationItemData::s_trgtSaCallCnt++;
   }
   else if( f_attrID == "TargetRouting" )
   {
      ConfigurationItemData::s_servTrgtRouting = f_attrValue;
      ConfigurationItemData::s_trgtRoutingCallCnt++;
   }
   else if( f_attrID == "NumEchoBytesDiagAckNack" )
   {
      ConfigurationItemData::s_servNumEchoBytesDiagAckNack = f_attrValue;
      ConfigurationItemData::s_numEchoBytesDiagAckNackCallCnt++;
   }
   else if( f_attrID == "TesterSa" )
   {
      ConfigurationItemData::s_servTesterSa = f_attrValue;
      ConfigurationItemData::s_testerSaCallCnt++;
   }
   else
   {
      ConfigurationItemData::s_unexpectedCall = true;
   }

   return DIA_SUCCESS;
}

tDiaResult ConfigurationItemData::setAttributeByIDuint8( std::string const& f_attrID, uint8_t f_attrValue )
{
   //DIA_TR_SCOPE( );
   //DIA_TR_INF( "Own Implementation of setAttributeByIdUint8" );

   if( f_attrID == "BusNumberEthernet" )
   {
      ConfigurationItemData::s_busNumberEthernet = f_attrValue;
      DIA_TR_INF( "setAttributeByIdUint8 BusNumberEthernet" );
   }
   else if( f_attrID == "RouteNumberLocal" )
   {
      ConfigurationItemData::s_routeNumberLocal = f_attrValue;
   }
   else if( f_attrID == "BusNumber" )
   {
      ConfigurationItemData::s_servBusNumber = f_attrValue;
      ConfigurationItemData::s_busNumberCallCnt++;
   }
   else if( f_attrID == "RouteNumber" )
   {
      ConfigurationItemData::s_servRouteNumber = f_attrValue;
      ConfigurationItemData::s_routeNumberCallCnt++;
   }
   else if( f_attrID == "VehicleAnnouncementRepetition" )
   {
      ConfigurationItemData::s_servVehAnnounceRep = f_attrValue;
   }
   else
   {
      ConfigurationItemData::s_unexpectedCall = true;
   }

   return DIA_SUCCESS;
}

tDiaResult ConfigurationItemData::setAttributeByIDint32( std::string const& /*f_attrID*/, int32_t /*f_attrValue*/ )
{
   //DIA_TR_SCOPE( );
   //DIA_TR_INF( "Own Implementation of setAttributeByIdInt32" );

   ConfigurationItemData::s_unexpectedCall = true;

   return DIA_SUCCESS;
}

tDiaResult ConfigurationItemData::setAttributeByIDstring( std::string const& f_attrID, std::string f_attrValue )
{
   //DIA_TR_SCOPE( );
   //DIA_TR_INF( "Own Implementation of setAttributeByIdString" );

   if( f_attrID.compare( "Eid" ) == 0 )
   {
      ConfigurationItemData::s_eid = f_attrValue;
      //DIA_TR_INF( "call to setAttr eid" );
   }
   else if( f_attrID.compare( "EthernetName" ) == 0 )
   {
      ConfigurationItemData::s_ethernetName = f_attrValue;
      //DIA_TR_INF( "call to setAttr EthernetName" );
   }
   else if( f_attrID.compare( "EthernetNameParent" ) == 0 )
   {
      ConfigurationItemData::s_ethernetNameParent = f_attrValue;
      //DIA_TR_INF( "call to setAttr EthernetName" );
   }
   else if( f_attrID.compare( "Gid" ) == 0 )
   {
      ConfigurationItemData::s_gid = f_attrValue;
      //DIA_TR_INF( "call to setAttr GID" );
   }
   else if( f_attrID.compare( "Vin" ) == 0 )
   {
      ConfigurationItemData::s_vin = f_attrValue;
      //DIA_TR_INF( "call to setAttr VIN" );
   }
   else
   {
      ConfigurationItemData::s_unexpectedCall = true;
   }

   return DIA_SUCCESS;
}

tDiaResult ConfigurationItemData::setAttributeByIDbool( std::string const& f_attrID, bool f_attrValue )
{
   //DIA_TR_SCOPE( );
   //DIA_TR_INF( "Own Implementation of setAttributeByIdBool" );

   if( f_attrID == "OemSpecificRoutingActivationResponseBytesUsed" )
   {
      ConfigurationItemData::s_oemSpecRoutActRespBytesUsed = f_attrValue;
   }
   else if( f_attrID == "GidVinStatusByteUsed" )
   {
      ConfigurationItemData::s_gidVinStatusByteUsed = f_attrValue;
   }
   else
   {
      ConfigurationItemData::s_unexpectedCall = true;
   }

   return DIA_SUCCESS;
}

void ConfigurationItemData::initStaticMembers()
{
   ConfigurationItemData::s_busNumberEthernet           = 255U;
   ConfigurationItemData::s_routeNumberLocal            = 255U;
   ConfigurationItemData::s_servRouteNumber             = 255U;
   ConfigurationItemData::s_servBusNumber               = 255U;
   ConfigurationItemData::s_doIpProtocolVersion         = 255U;
   ConfigurationItemData::s_doIpProtocolVersionInv      = 0U;
   ConfigurationItemData::s_doIpSaLocal                 = 65535U;
   ConfigurationItemData::s_port                        = 65535U;
   ConfigurationItemData::s_servNumEchoBytesDiagAckNack = 65535U;
   ConfigurationItemData::s_servTrgtSa                  = 65535U;
   ConfigurationItemData::s_servTrgtRouting             = 65535U;
   ConfigurationItemData::s_tcpBuffSize                 = 2147483647;
   ConfigurationItemData::s_tcpMaxReqSize               = 2147483647;
   ConfigurationItemData::s_udpBuffSize                 = 2147483647;
   ConfigurationItemData::s_servAliveCheckRespTimeout   = 2147483647;
   ConfigurationItemData::s_servGenInactvTime           = 2147483647;
   ConfigurationItemData::s_servInitlInactvTime         = 2147483647;
   ConfigurationItemData::s_servInitlVehAnnounceTime    = 2147483647;
   ConfigurationItemData::s_servVehAnnounceInterval     = 2147483647;
   ConfigurationItemData::s_servVehAnnounceRep          = 2147483647;
   ConfigurationItemData::s_eid                         = "";
   ConfigurationItemData::s_ethernetName                = "";
   ConfigurationItemData::s_ethernetNameParent          = "";
   ConfigurationItemData::s_gid                         = "";
   ConfigurationItemData::s_vin                         = "";
   ConfigurationItemData::s_gidVinStatusByteUsed        = false;
   ConfigurationItemData::s_oemSpecRoutActRespBytesUsed = false;

   ConfigurationItemData::s_tcpBuffSizeCallCnt               = 0U;
   ConfigurationItemData::s_tcpMaxReqSizeCallCnt             = 0U;
   ConfigurationItemData::s_udpBuffSizeCallCnt               = 0U;
   ConfigurationItemData::s_routeNumberCallCnt               = 0U;
   ConfigurationItemData::s_trgtSaCallCnt                    = 0U;
   ConfigurationItemData::s_busNumberCallCnt                 = 0U;
   ConfigurationItemData::s_trgtRoutingCallCnt               = 0U;
   ConfigurationItemData::s_numEchoBytesDiagAckNackCallCnt   = 0U;
   ConfigurationItemData::s_MaxTimeValidationAndConfirmation = 0U;
   ConfigurationItemData::s_MaxTimeWaitConfAndQuit           = 0U;
   ConfigurationItemData::s_unexpectedCall                   = false;
}

} // namespace ukernel

} // namespace dia
