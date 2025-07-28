/*!
 * \file
 *
 * \brief      Implementation of class DoIP_ConfigType
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// Project headers
#include "DoIP_ServerCfg.h"
#include <dia_Logger.h>

namespace dia {

namespace doip {

DoIP_ConfigType::DoIP_ConfigType( DoIPLocalCfg const& f_localCfg )
   : m_localCfg( f_localCfg )
{
   DIA_TR_SCOPE();

   const char* pszEID { ( f_localCfg.eid.length() > 0U ) ? f_localCfg.eid.c_str() : nullptr };
   const char* pszGID { ( f_localCfg.gid.length() > 0U ) ? f_localCfg.gid.c_str() : nullptr };

   DIA_TR_INF( "port=%u srcaddr=0x%02X EID=%s GID=%s",
               f_localCfg.portNumber,
               f_localCfg.localTargetSA,
               ( ( nullptr != pszEID ) ? pszEID : "" ),
               ( ( nullptr != pszGID ) ? pszGID : "" ) );

   // convert EID
   m_bValidEID = false;     // mark as invalid. Only if valid pszEID exists, this will be changed to true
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
         uint8_t au8EID[6U];
         au8EID[0U] = hexToBin( pszEID[0U], pszEID[1U] );
         au8EID[1U] = hexToBin( pszEID[2U], pszEID[3U] );
         au8EID[2U] = hexToBin( pszEID[4U], pszEID[5U] );
         au8EID[3U] = hexToBin( pszEID[6U], pszEID[7U] );
         au8EID[4U] = hexToBin( pszEID[8U], pszEID[9U] );
         au8EID[5U] = hexToBin( pszEID[10U], pszEID[11U] );

         std::memcpy( m_acEID, au8EID, sizeof( m_acEID ) );
         m_bValidEID = true;
      }
      else
      {
         DIA_TR_ERR( "EID=%s must define exactly 6 bytes", pszEID );
      }
   }

   // convert GID
   m_bValidGID = false;     // mark as invalid. Only if valid pszGID exists, this will be changed to true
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
         uint8_t au8GID[6U];
         au8GID[0U] = bcd2byte( pszGID[0U], pszGID[1U] );
         au8GID[1U] = bcd2byte( pszGID[2U], pszGID[3U] );
         au8GID[2U] = bcd2byte( pszGID[4U], pszGID[5U] );
         au8GID[3U] = bcd2byte( pszGID[6U], pszGID[7U] );
         au8GID[4U] = bcd2byte( pszGID[8U], pszGID[9U] );
         au8GID[5U] = bcd2byte( pszGID[10U], pszGID[11U] );

         memcpy( m_acGID, au8GID, sizeof( m_acGID ) );
         m_bValidGID = true;
      }
      else
      {
         DIA_TR_ERR( "GID=%s must define exactly 6 bytes", pszGID );
      }
   }

   // assign default VIN
   memset( m_acActiveVIN, static_cast<int>( DOIP_CFG_VinInvalidityPattern ), sizeof( m_acActiveVIN ) );
   memset( m_acStaticVIN, static_cast<int>( DOIP_CFG_VinInvalidityPattern ), sizeof( m_acStaticVIN ) );
   m_bValidVIN = false;
}

uint8_t DoIP_ConfigType::hexToBin( char f_hexNibble )
{
   if( f_hexNibble >= '0' && f_hexNibble <= '9' )
   {
      return static_cast<uint8_t>( f_hexNibble - '0' );
   }

   if( f_hexNibble >= 'A' && f_hexNibble <= 'F' )
   {
      return static_cast<uint8_t>( f_hexNibble - 'A' + 10 );
   }

   if( f_hexNibble >= 'a' && f_hexNibble <= 'f' )
   {
      return static_cast<uint8_t>( f_hexNibble - 'a' + 10 );
   }

   return 0U;
}

uint8_t DoIP_ConfigType::hexToBin( char f_hexNibbleHigh, char f_hexNibbleLow )
{
   return static_cast<uint8_t>( ( hexToBin( f_hexNibbleHigh ) << 4U ) | hexToBin( f_hexNibbleLow ) );
}

uint8_t DoIP_ConfigType::bcd2byte( char f_highNibble, char f_lowNibble )
{
   uint8_t byteValue { 0U }; // Initialize the byte value to 0 using brace initialization

   // Check if the high and low nibbles are valid decimal digits
   if( f_highNibble < '0' || f_highNibble > '9' || f_lowNibble < '0' || f_lowNibble > '9' )
   {
      // If not, log an error and return 0
      DIA_TR_ERR( "BCD value out of range High: %c Low: %c . Return 0 instead", f_highNibble, f_lowNibble );
   }
   else
   {
      // Convert the high nibble from ASCII to binary and shift it to the high 4 bits of the byte
      byteValue = static_cast<uint8_t>( ( f_highNibble - '0' ) << 4U );
      // Convert the low nibble from ASCII to binary and combine it with the high nibble
      byteValue |= static_cast<uint8_t>( f_lowNibble - '0' );
   }

   return byteValue; // Return the resulting byte value
}

// TODO: can acVIN_param be given as reference or is it already a reference?

/**
 * Sets the static Vehicle Identification Number (VIN).
 *
 * @param acVIN_param An array containing the VIN to be set.
 * @param u8VINlen The length of the VIN. Must be less than or equal to the size of m_acStaticVIN.
 *
 * If u8VINlen is not zero and less than or equal to the size of m_acStaticVIN,
 * this function copies u8VINlen bytes from acVIN_param to m_acStaticVIN and sets m_bValidVIN to true.
 */
void DoIP_ConfigType::vSetStaticVIN( uint8_t const f_acVIN_param[], uint8_t f_u8VINlen )
{
   if( ( 0U != f_u8VINlen ) &&
       ( f_u8VINlen <= sizeof( m_acStaticVIN ) ) )
   {
      memcpy( m_acStaticVIN, f_acVIN_param, f_u8VINlen );
      m_bValidVIN = true;
   }
}

// If there is a DID with representsVin as true, the VIN is read from a provided factory method.
// Otherwise, static VIN from DM config json file is used.
char* DoIP_ConfigType::vGetActiveVIN()
{
   DIA_TR_SCOPE();

   std::string dynamicVinFactoryMethodName { "" };

   if( DIA_SUCCESS == ukernel::ConfigurationManagerHelper::readConfigValue( { "DoIP" }, "DynamicVinFactoryMethodName", dynamicVinFactoryMethodName ) )
   {
      // uCore
      ukernel::MicroCore* const microCore_p { ukernel::getInstanceOfMicroCore() };

      if( ( nullptr != microCore_p ) && ( false == dynamicVinFactoryMethodName.empty() ) )
      {
         // get reference to Factory
         ukernel::Factory& factory { microCore_p->getFactoryRef() };

         DIA_TR_INF( "Call custom read dynamic VIN method." );
         auto const retCodeCallCustom { factory.callFactoryMethodGeneric<std::string>( dynamicVinFactoryMethodName ) };

         // check if we could call the factory method
         if( DIA_SUCCESS == retCodeCallCustom.first )
         {
            std::string VINfromDID { retCodeCallCustom.second };
            memcpy( m_acActiveVIN, VINfromDID.c_str(), VINfromDID.length() );
            DIA_TR_INF( "Dynamic VIN retrieved from factory method: %s", VINfromDID.c_str() );
         }
         else
         {
            memcpy( m_acActiveVIN, m_acStaticVIN, sizeof( m_acActiveVIN ) );
            DIA_TR_WRN( "Call of custom read dynamic VIN method failed, use static or default VIN value" );
         }
      }
      else
      {
         memcpy( m_acActiveVIN, m_acStaticVIN, sizeof( m_acActiveVIN ) );
         DIA_TR_INF( "cannot get factory method name, use static or default VIN value" );
      }
   }
   else
   {
      memcpy( m_acActiveVIN, m_acStaticVIN, sizeof( m_acActiveVIN ) );
      DIA_TR_INF( "readConfigValue for 'dynamicVinFactoryMethodName' failed, use static or default VIN value" );
   }

   return m_acActiveVIN;
}

// If the internally stored GID value is valid, this function fills f_au8GID_p accordingly and returns true.
// Alternatively, if the internally stored EID value is valid, this function fills f_au8GID_p accordingly and returns true.
// Otherwise f_au8GID_p remains unchanged and the function returns false.
// TODO: Who guarantees that f_au8GID_p has sufficient space for 6 bytes?
bool DoIP_ConfigType::bFillGID( uint8_t* f_au8GID_p ) const
{
   bool bValidValues = false;

   // Check if GID is configured
   if( m_bValidGID )
   {
      memcpy( f_au8GID_p, m_acGID, 6U );
      bValidValues = true;
   }
   else if( m_bValidEID )
   {
      // EID should be used as GID
      memcpy( f_au8GID_p, m_acEID, 6U );
      bValidValues = true;
   }

   // TODO: Value is not changed if config does not contain valid values.

   // Is this ok or should we deliver default values? DOIP_GID_BYTE0, etc.
   return bValidValues;
}

// If the internally stored EID value is valid, this function fills au8EID accordingly and returns true.
// Otherwise au8EID remains unchanged and the function returns false.
// TODO: Who guarantees that f_au8EID_p has sufficient space for 6 bytes?
bool DoIP_ConfigType::bFillEID( uint8_t* f_au8EID_p ) const
{
   if( m_bValidEID )
   {
      memcpy( f_au8EID_p, m_acEID, 6U );
   }

   return m_bValidEID;
}

void DoIP_ConfigType::vTrace() const
{
   DIA_TR_INF( "\t\tDoIPConfig: port=%u EID=%02X%02X%02X%02X%02X%02X GID=%02X%02X%02X%02X%02X%02X",
               m_localCfg.portNumber,
               m_acEID[0U], m_acEID[1U], m_acEID[2U], m_acEID[3U], m_acEID[4U], m_acEID[5U],
               m_acGID[0U], m_acGID[2U], m_acGID[2U], m_acGID[3U], m_acGID[4U], m_acGID[5U] );

   std::map<uint16_t, DoIP_TesterCfg>::const_iterator tester;

   for( tester = m_testers.begin(); tester != m_testers.end(); ++tester )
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

uint8_t DoIP_ConfigType::u8VehicleIdentification_GetGIDVINStatusByte() const
{
   // initialize return value with DOIP_VIN_GID_NOT_SYNCHRONIZED
   uint8_t statusVINSync { DOIP_VIN_GID_NOT_SYNCHRONIZED };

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
uint8_t DoIP_ConfigType::u8VehicleIdentification_GetFurtherActionByte() const
{
   // If central security is not configured, further action byte value is set to 0x00
   uint8_t furtheraction_u8 { DOIP_ROUTEACTIVE_NO_FURTHER_ACTION };

   std::map<uint16_t, DoIP_TesterCfg>::const_iterator tester;

   for( tester = m_testers.begin(); tester != m_testers.end(); ++tester )
   {
      std::map<uint8_t, DoIP_RoutingActivationCfg>::const_iterator route;

      for( route = tester->second.oRouteActCfg.begin(); route != tester->second.oRouteActCfg.end(); ++route )
      {
         /* Check whether at least one routing activation with central security is possible*/
         if( DOIP_CENTRAL_SECURITY_ID == route->first )
         {
            furtheraction_u8 = DOIP_ROUTENOTACTIVE_INIT_CENTRAL_SECURITY;
            break;
         }
      }
   }

   return furtheraction_u8;
}

} // namespace doip

} // namespace dia
