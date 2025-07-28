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
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DOIP_SERVER_CFG_H
#define DOIP_SERVER_CFG_H

// project headers
#include "doipcommon/DoIP_Types.h"
#include <dia_ConfigurationManager.h>
#include <dia_MicroCore.h>
#include <dia_Factory.h>
#include "doipcommon/DoIP_RoutingActivation.h"

// C++ standard library headers
#include <cstring>
#include <string.h>  // memcpy

// Configure GID and EID numbers
constexpr uint8_t DOIP_EID_BYTE0 { 0x00U };
constexpr uint8_t DOIP_EID_BYTE1 { 0x00U };
constexpr uint8_t DOIP_EID_BYTE2 { 0x00U };
constexpr uint8_t DOIP_EID_BYTE3 { 0x00U };
constexpr uint8_t DOIP_EID_BYTE4 { 0x00U };
constexpr uint8_t DOIP_EID_BYTE5 { 0x0FU };

constexpr uint8_t DOIP_GID_BYTE0 { 0x00U };
constexpr uint8_t DOIP_GID_BYTE1 { 0x00U };
constexpr uint8_t DOIP_GID_BYTE2 { 0x00U };
constexpr uint8_t DOIP_GID_BYTE3 { 0x00U };
constexpr uint8_t DOIP_GID_BYTE4 { 0x00U };
constexpr uint8_t DOIP_GID_BYTE5 { 0x90U };

// DoIP general switches
#define DOIP_CFG_EntityStatusMaxByteFieldUse     true
#define DOIP_CFG_GenericHeaderIgnoreInvalidUDP   true        // required to avoid endless message pingpong in case of multi-DoIP node systems
#if ( DOIP_CFG_EntityStatusMaxByteFieldUse )
constexpr uint32_t DOIP_PAYLOAD_LENGTH_ENTITY_STATUS_RESP { 0x00000007U };
#else
constexpr uint32_t DOIP_PAYLOAD_LENGTH_ENTITY_STATUS_RESP { 0x00000003U };
#endif


// DoIP general values
constexpr uint16_t DOIP_CFG_GIDInvalidityPattern { 85U };
constexpr uint16_t DOIP_CFG_MaxUDPRequestPerMessage { 3U };

// Extra one location is provided for storing NACK when the queue is full
constexpr uint16_t DOIP_CFG_MaxUDPQueueSize { DOIP_CFG_MaxUDPRequestPerMessage + 1U };

//! \TODO make this setting configurable
//! DoIP_NodeType will be used here
#define DOIP_CFG_NodeType   DOIP_NODE
constexpr uint8_t DOIP_CFG_VinInvalidityPattern { 170U };
constexpr uint8_t DOIP_CFG_VinLength { 17U };

namespace dia {

namespace doip {

class DoIP_ConfigType
{
public:
   DoIP_ConfigType( DoIPLocalCfg const& f_localCfg );

   static uint8_t hexToBin( char f_hexNibble );
   static uint8_t hexToBin( char f_hexNibbleHigh, char f_hexNibbleLow );
   uint8_t bcd2byte( char f_highNibble, char f_lowNibble );
   void vSetStaticVIN( uint8_t const f_acVIN_param[], uint8_t f_u8VINlen );

   // If there is a DID with representsVin as true, the VIN is read from a provided factory method.
   // Otherwise, static VIN from DM config json file is used.
   char* vGetActiveVIN();

   // If the internally stored GID value is valid, this function fills f_au8GID_p accordingly and returns true.
   // Alternatively, if the internally stored EID value is valid, this function fills f_au8GID_p accordingly and returns true.
   // Otherwise f_au8GID_p remains unchanged and the function returns false.
   // TODO: Who guarantees that f_au8GID_p has sufficient space for 6 bytes?
   bool bFillGID( uint8_t* f_au8GID_p ) const;

   // If the internally stored EID value is valid, this function fills au8EID accordingly and returns true.
   // Otherwise au8EID remains unchanged and the function returns false.
   // TODO: Who guarantees that f_au8EID_p has sufficient space for 6 bytes?
   bool bFillEID( uint8_t* f_au8EID_p ) const;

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

   void vTrace() const;

   uint16_t getPortNumber() const
   {
      return m_localCfg.portNumber;
   }

   uint8_t u8VehicleIdentification_GetGIDVINStatusByte() const;

   // Function returns the further action byte value in vehicle announcement message
   uint8_t u8VehicleIdentification_GetFurtherActionByte() const;

private:
   DoIPLocalCfg const& m_localCfg;
   uint8_t             m_acEID[6U];
   uint8_t             m_acGID[6U];
   char                m_acStaticVIN[DOIP_CFG_VinLength];
   char                m_acActiveVIN[DOIP_CFG_VinLength];

   // These boolean values indicate if m_acEID, m_acGID respectively m_acVIN are valid values
   bool m_bValidEID { false };
   bool m_bValidGID { false };
   bool m_bValidVIN { false };

public:
   // TODO: Is it sensible to have the testers within this class?
   std::map<uint16_t, DoIP_TesterCfg> m_testers;
};

} // namespace doip

} // namespace dia

#endif // DOIP_SERVER_CFG_H
