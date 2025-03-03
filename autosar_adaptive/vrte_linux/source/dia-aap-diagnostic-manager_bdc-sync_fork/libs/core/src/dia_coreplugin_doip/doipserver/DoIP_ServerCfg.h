/*!
 * \file
 *
 * \brief      static configurations of DoIP protocol library for a server
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2018 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DOIP_SERVER_CFG_H
#define DOIP_SERVER_CFG_H

 #include <cstring>

#include "doipcommon/DoIP_Types.h"

#include <dia_Logger.h>


/*Configure GID and EID numbers */
#define DOIP_EID_BYTE0                           0x00
#define DOIP_EID_BYTE1                           0x00
#define DOIP_EID_BYTE2                           0x00
#define DOIP_EID_BYTE3                           0x00
#define DOIP_EID_BYTE4                           0x00
#define DOIP_EID_BYTE5                           0x0F

#define DOIP_GID_BYTE0                           0x00
#define DOIP_GID_BYTE1                           0x00
#define DOIP_GID_BYTE2                           0x00
#define DOIP_GID_BYTE3                           0x00
#define DOIP_GID_BYTE4                           0x00
#define DOIP_GID_BYTE5                           0x90

//DoIP general switches
#define DOIP_CFG_EntityStatusMaxByteFieldUse     true
#define DOIP_CFG_GenericHeaderIgnoreInvalidUDP   true        // required to avoid endless message pingpong in case of multi-DoIP node systems
#if ( DOIP_CFG_EntityStatusMaxByteFieldUse )
#define DOIP_PAYLOAD_LENGTH_ENTITY_STATUS_RESP   0x00000007U
#else
#define DOIP_PAYLOAD_LENGTH_ENTITY_STATUS_RESP   0x00000003U
#endif


//DoIP general values
#define DOIP_CFG_GIDInvalidityPattern      85U
#define DOIP_CFG_MaxUDPRequestPerMessage   3U
/*Extra one location is provided for storing NACK when the queue is full*/
#define DOIP_CFG_MaxUDPQueueSize           ( DOIP_CFG_MaxUDPRequestPerMessage + 1U )

//! \TODO make this setting configurable
//! DoIP_NodeType will be used here
#define DOIP_CFG_NodeType               DOIP_NODE
#define DOIP_CFG_VinInvalidityPattern   170U

#include <string.h>  // memcpy
#include "doipcommon/DoIP_RoutingActivation.h"

namespace dia {

namespace doip {

class DoIP_ConfigType
{
public:
   DoIP_ConfigType( DoIPLocalCfg const& localCfg )
      : m_localCfg( localCfg )
   {
      DIA_TR_SCOPE();

      const char* pszEID = ( localCfg.eid.length() > 0U ) ? localCfg.eid.c_str() : nullptr;
      const char* pszGID = ( localCfg.gid.length() > 0U ) ? localCfg.gid.c_str() : nullptr;

      DIA_TR_INF( "port=%u srcaddr=0x%02X EID=%s GID=%s",
                  localCfg.portNumber,
                  localCfg.localTargetSA,
                  ( ( nullptr != pszEID ) ? pszEID : "" ),
                  ( ( nullptr != pszGID ) ? pszGID : "" ) );

      // convert EID
      m_bValidEID = false;  // mark as invalid. Only if valid pszEID exists, this will be changed to true
      // initialize with default values.
      // TODO: Is this really needed, because it is marked as invalid anyway
      m_acEID[0U] = DOIP_EID_BYTE0;
      m_acEID[1U] = DOIP_EID_BYTE1;
      m_acEID[2U] = DOIP_EID_BYTE2;
      m_acEID[3U] = DOIP_EID_BYTE3;
      m_acEID[4U] = DOIP_EID_BYTE4;
      m_acEID[5U] = DOIP_EID_BYTE5;

      if( nullptr != pszEID )
      {
         if( strlen( pszEID ) == 12U )
         {
            uint8_t au8EID[6];
            au8EID[0] = hexToBin( pszEID[0], pszEID[1] );
            au8EID[1] = hexToBin( pszEID[2], pszEID[3] );
            au8EID[2] = hexToBin( pszEID[4], pszEID[5] );
            au8EID[3] = hexToBin( pszEID[6], pszEID[7] );
            au8EID[4] = hexToBin( pszEID[8], pszEID[9] );
            au8EID[5] = hexToBin( pszEID[10], pszEID[11] );

            std::memcpy( m_acEID, au8EID, sizeof( m_acEID ) );
            m_bValidEID = true;
         }
         else
         {
            DIA_TR_ERR( "EID=%s must define exactly 6 bytes", pszEID );
         }
      }

      // convert GID
      m_bValidGID = false;  // mark as invalid. Only if valid pszGID exists, this will be changed to true
      // initialize with default values
      // TODO: Is this really needed, because it is marked as invalid anyway
      m_acGID[0U] = DOIP_GID_BYTE0;
      m_acGID[1U] = DOIP_GID_BYTE1;
      m_acGID[2U] = DOIP_GID_BYTE2;
      m_acGID[3U] = DOIP_GID_BYTE3;
      m_acGID[4U] = DOIP_GID_BYTE4;
      m_acGID[5U] = DOIP_GID_BYTE5;

      if( nullptr != pszGID )
      {
         if( strlen( pszGID ) == 12U )
         {
            uint8_t au8GID[6];
            au8GID[0] = bcd2byte( pszGID[0], pszGID[1] );
            au8GID[1] = bcd2byte( pszGID[2], pszGID[3] );
            au8GID[2] = bcd2byte( pszGID[4], pszGID[5] );
            au8GID[3] = bcd2byte( pszGID[6], pszGID[7] );
            au8GID[4] = bcd2byte( pszGID[8], pszGID[9] );
            au8GID[5] = bcd2byte( pszGID[10], pszGID[11] );

            memcpy( m_acGID, au8GID, sizeof( m_acGID ) );
            m_bValidGID = true;
         }
         else
         {
            DIA_TR_ERR( "GID=%s must define exactly 6 bytes", pszGID );
         }
      }

      // assign default VIN
      memset( m_acVIN, static_cast<int>( DOIP_CFG_VinInvalidityPattern ), sizeof( m_acVIN ) );
      m_bValidVIN = false;
   }

   static inline uint8_t hexToBin( char hexNibble )
   {
      if( hexNibble >= '0' && hexNibble <= '9' )
      {
         return (uint8_t) ( hexNibble - '0' );
      }

      if( hexNibble >= 'A' && hexNibble <= 'F' )
      {
         return (uint8_t) ( hexNibble - 'A' + 10 );
      }

      if( hexNibble >= 'a' && hexNibble <= 'f' )
      {
         return (uint8_t) ( hexNibble - 'a' + 10 );
      }

      return 0U;
   }

   static inline uint8_t hexToBin( char hexNibbleHigh, char hexNibbleLow )
   {
      return (uint8_t) ( hexToBin( hexNibbleHigh ) << 4 ) | hexToBin( hexNibbleLow );
   }

   uint8_t bcd2byte( char highNibble, char lowNibble )
   {
      uint8_t byteValue = 0U;

      if( highNibble < '0' || highNibble > '9' || lowNibble < '0' || lowNibble > '9' )
      {
         DIA_TR_ERR( "BCD value out of range High: %c Low: %c . Return 0 instead", highNibble, lowNibble );
      }
      else
      {
         byteValue  = (uint8_t) ( ( highNibble - '0' ) << 4 );
         byteValue |= (uint8_t) ( lowNibble - '0' );
      }

      return byteValue;
   }

   // TODO: can acVIN_param be given as reference or is it already a reference?
   void vSetVIN( uint8_t const acVIN_param[], uint8_t u8VINlen )
   {
      if( 0U != u8VINlen &&
          u8VINlen <= sizeof( m_acVIN ) )
      {
         memcpy( m_acVIN, acVIN_param, u8VINlen );
         m_bValidVIN = true;
      }
   }

   // If the internally stored GID value is valid, this function fills au8GID accordingly and returns true.
   // Alternatively, if the internally stored EID value is valid, this function fills au8GID accordingly and returns true.
   // Otherwise au8GID remains unchanged and the function returns false.
   // TODO: Who guarantees that au8GID has sufficient space for 6 bytes?
   bool bFillGID( uint8_t* au8GID ) const
   {
      bool bValidValues = false;

      // Check if GID is configured
      if( m_bValidGID )
      {
         memcpy( au8GID, m_acGID, 6U );
         bValidValues = true;
      }
      else if( m_bValidEID )
      {
         // EID should be used as GID
         memcpy( au8GID, m_acEID, 6U );
         bValidValues = true;
      }

      // TODO: Value is not changed if config does not contain valid values.

      // Is this ok or should we deliver default values? DOIP_GID_BYTE0, etc.
      return bValidValues;
   }

   // If the internally stored EID value is valid, this function fills au8EID accordingly and returns true.
   // Otherwise au8EID remains unchanged and the function returns false.
   // TODO: Who guarantees that au8EID has sufficient space for 6 bytes?
   bool bFillEID( uint8_t* au8EID ) const
   {
      if( m_bValidEID )
      {
         memcpy( au8EID, m_acEID, 6U );
      }

      return m_bValidEID;
   }

   bool bIsGIDValid() const
   {
      return m_bValidGID;
   }

   bool bIsEIDValid() const
   {
      return m_bValidEID;
   }

   bool bIsVINValid() const
   {
      return m_bValidVIN;
   }

   bool isConfirmationRequired() const
   {
      // TODO: return configuration flag if this is completely implemented
      // For the time being we return true

      // return m_localCfg.m_bIsConfirmationRequired;
      return true;
   }

   bool isAuthorizationRequired() const
   {
      // TODO: return authorization flag if authentication is completely implemented
      // For the time being we return false

      // return localCfg.m_bIsAuthorizationRequired;
      return false;
   }

   // use 13 bytes if this is true and 9 bytes otherwise
   bool useOemSpecificRoutingActRespBytes() const
   {
      return m_localCfg.m_bUseOemSpecificRoutingActRespBytes;
   }

   // use 33 bytes if this is true and 32 bytes otherwise
   bool useGIDVINStatusByte() const
   {
      return m_localCfg.m_bUseGIDVINStatusByte;
   }

   void vTrace() const
   {
      DIA_TR_INF( "\t\tDoIPConfig: port=%u EID=%02X%02X%02X%02X%02X%02X GID=%02X%02X%02X%02X%02X%02X",
                  m_localCfg.portNumber,
                  m_acEID[0], m_acEID[1], m_acEID[2], m_acEID[3], m_acEID[4], m_acEID[5],
                  m_acGID[0], m_acGID[2], m_acGID[2], m_acGID[3], m_acGID[4], m_acGID[5] );

      std::map<uint16_t, DoIP_TesterCfg>::const_iterator tester;

      for( tester = oTesters.begin(); tester != oTesters.end(); ++tester )
      {
         DIA_TR_INF( "\t\t\tTesterCfg: addr=0x%02X numEchoBytesDiagAckNack=%u priority=%u", tester->first, tester->second.numEchoBytesDiagAckNack, tester->second.priority );

         std::map<uint8_t, DoIP_RoutingActivationCfg>::const_iterator route;

         for( route = tester->second.oRouteActCfg.begin(); route != tester->second.oRouteActCfg.end(); ++route )
         {
            DIA_TR_INF( "\t\t\t\tRouteCfg: actNum=0x%02X authReq=%u", route->first, route->second.bAuthRequ );

            std::list<DoIP_RoutingActivationTarget>::const_iterator target;

            for( target = route->second.targetCfg.begin(); target != route->second.targetCfg.end(); ++target )
            {
               DIA_TR_INF( "\t\t\t\t\tTargetCfg: type=%u bus=%u addr=0x%02X baseAddr=0x%X addrExt=0x%X",
                           target->type, target->busNumber, target->targetSA, target->targetBaseAddr, target->targetAddrExt );
            }
         }
      }
   }

   uint16_t getPortNumber() const
   {
      return m_localCfg.portNumber;
   }

   uint8_t u8VehicleIdentification_GetGIDVINStatusByte() const
   {
      // initialize return value with DOIP_VIN_GID_NOT_SYNCHRONIZED
      uint8_t statusVINSync = DOIP_VIN_GID_NOT_SYNCHRONIZED;

      // Check if Dcm_GetVIN was successful
      // or if this node it GID-master
      if( bIsVINValid() ||
          bIsGIDValid() )
      {
         statusVINSync = DOIP_VIN_GID_SYNCHRONIZED;
      }

      return statusVINSync;
   }

   // Function returns the further action byte value in vehicle announcement message
   uint8_t u8VehicleIdentification_GetFurtherActionByte( void ) const
   {
      // If central security is not configured, further action byte value is set to 0x00
      uint8_t furtheraction_u8 = DOIP_ROUTEACTIVE_NO_FURTHER_ACTION;

      std::map<uint16_t, DoIP_TesterCfg>::const_iterator tester;

      for( tester = oTesters.begin(); tester != oTesters.end(); ++tester )
      {
         std::map<uint8_t, DoIP_RoutingActivationCfg>::const_iterator route;

         for( route = tester->second.oRouteActCfg.begin(); route != tester->second.oRouteActCfg.end(); ++route )
         {
            /* Check whether at least one routing activation with central security is possible*/
            if( route->first == DOIP_CENTRAL_SECURITY_ID )
            {
               furtheraction_u8 = DOIP_ROUTENOTACTIVE_INIT_CENTRAL_SECURITY;
               break;
            }
         }
      }

      return furtheraction_u8;
   }

private:
   DoIPLocalCfg const& m_localCfg;
   uint8_t             m_acEID[6];
   uint8_t             m_acGID[6];
public:
   char m_acVIN[17];
private:
   // These bool values indicate if m_acEID, m_acGID respectively m_acVIN are valid values
   bool m_bValidEID;
   bool m_bValidGID;
   bool m_bValidVIN;

public:
   // TODO: Is it sensible to have the testers within this class?
   std::map<uint16_t, DoIP_TesterCfg> oTesters;
};

} // namespace doip

} // namespace dia

#endif
