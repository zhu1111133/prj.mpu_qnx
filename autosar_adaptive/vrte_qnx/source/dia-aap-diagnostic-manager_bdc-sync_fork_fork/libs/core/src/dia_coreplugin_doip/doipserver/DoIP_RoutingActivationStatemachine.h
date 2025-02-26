/*!
 * \file
 *
 * \brief      Statemachine for routing activation.
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 * \todo       Replace with FSM in the future
 */
#ifndef DIA_PLUGIN_DOIP_DOIP_ROUTING_ACTIVATION_STATEMACHINE_H_INCLUDED
#define DIA_PLUGIN_DOIP_DOIP_ROUTING_ACTIVATION_STATEMACHINE_H_INCLUDED

// project headers

// 3rd library headers
#include <dia_core_types.h>
#include "doipcommon/DoIP_Types.h"

// C++ standard library headers
#include <cstring>

namespace dia {

namespace doip {

// authenticaton
constexpr uint8_t DOIP_RA_STATUS_AUTH_MASK { 0x07U };
constexpr uint8_t DOIP_RA_STATUS_AUTH_NOT_CHECKED { 0x00U };
constexpr uint8_t DOIP_RA_STATUS_AUTH_SUCCESS { 0x01U };
constexpr uint8_t DOIP_RA_STATUS_AUTH_PENDING { 0x02U };
constexpr uint8_t DOIP_RA_STATUS_AUTH_FAILED { 0x04U };

// confirmation
constexpr uint8_t DOIP_RA_STATUS_CONF_MASK { 0x38U };
constexpr uint8_t DOIP_RA_STATUS_CONF_NOT_CHECKED { 0x00U };
constexpr uint8_t DOIP_RA_STATUS_CONF_SUCCESS { 0x08U };
constexpr uint8_t DOIP_RA_STATUS_CONF_PENDING { 0x10U };
constexpr uint8_t DOIP_RA_STATUS_CONF_FAILED { 0x20U };

// activation
constexpr uint8_t DOIP_RA_STATUS_ROUTE_ACTIVE_MASK { 0x40U };
constexpr uint8_t DOIP_RA_STATUS_ROUTE_ACTIVE { 0x40U };
constexpr uint8_t DOIP_RA_STATUS_ROUTE_NOT_ACTIVE { 0x00U };

// registration
constexpr uint8_t DOIP_RA_STATUS_ROUTE_REG_MASK { 0x80U };
constexpr uint8_t DOIP_RA_STATUS_ROUTE_REGISTERED { 0x80U };
constexpr uint8_t DOIP_RA_STATUS_ROUTE_NOT_REG { 0x00U };

// response
constexpr uint16_t DOIP_PAYLOAD_TYPE_ROUTING_ACTIVATION_RESP { 0x0006U };
constexpr uint32_t DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_RESP_9 { 0x00000009U };
constexpr uint32_t DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_RESP_13 { 0x0000000DU };

constexpr uint8_t s_statusInit { DOIP_RA_STATUS_AUTH_NOT_CHECKED | DOIP_RA_STATUS_CONF_NOT_CHECKED | DOIP_RA_STATUS_ROUTE_NOT_REG |
                                 DOIP_RA_STATUS_ROUTE_NOT_ACTIVE };

constexpr uint8_t DOIP_ROUTING_ACTIVATION_TYPE_DEFAULT { 0x00U };
constexpr uint8_t DOIP_ROUTING_ACTIVATION_TYPE_WWH_OBD { 0x01U };
constexpr uint8_t DOIP_ROUTING_ACTIVATION_TYPE_CENTRAL_SECURITY { 0xE0U };

class DoIP_RoutingActivationMessage
{
public:
   DoIP_RoutingActivationMessage()
   {
   }

   virtual ~DoIP_RoutingActivationMessage()
   {
   }

   void reset()
   {
      m_testerAddress  = 0U;
      m_activationType = DOIP_ROUTING_ACTIVATION_TYPE_DEFAULT;

      m_iso[0U] = 0U;
      m_iso[1U] = 0U;
      m_iso[2U] = 0U;
      m_iso[3U] = 0U;

      m_oem[0U] = 0U;
      m_oem[1U] = 0U;
      m_oem[2U] = 0U;
      m_oem[3U] = 0U;

      m_hasOem = false;
   }

   void setTesterAddress( uint16_t const f_value )
   {
      m_testerAddress = f_value;
   }

   uint16_t getTesterAddress() const
   {
      return m_testerAddress;
   }

   void setActivationType( uint8_t const f_value )
   {
      m_activationType = f_value;
   }

   uint8_t getActivationType() const
   {
      return m_activationType;
   }

   void setHasOem( bool const f_value )
   {
      m_hasOem = f_value;
   }

   bool getHasOem() const
   {
      return m_hasOem;
   }

   uint8_t* getIso()
   {
      return m_iso;
   }

   uint8_t* getOem()
   {
      return m_oem;
   }

   uint8_t const* getOem() const
   {
      return m_oem;
   }

protected:
   // \todo Needed for RuleOfFive SCA Warning but the solution below leads to A.6.2 which is unclear to solve
   //DoIP_RoutingActivationMessage( DoIP_RoutingActivationMessage const& ) = default;
   //DoIP_RoutingActivationMessage( DoIP_RoutingActivationMessage&& ) = default;
   //DoIP_RoutingActivationMessage& operator=( DoIP_RoutingActivationMessage const& ) = default;
   //DoIP_RoutingActivationMessage& operator=( DoIP_RoutingActivationMessage&& )      = default;

private:
   uint16_t m_testerAddress { 0U };
   uint8_t  m_activationType { 0U };
   uint8_t  m_iso[4U] { 0U };
   uint8_t  m_oem[4U] { 0U };
   bool     m_hasOem { false };
};

class DoIP_Connection;

class DoIP_RoutingActivationStatemachine
{
public:
   enum class State : uint8_t
   {
      idle                = 0x00U,
      received            = 0x01U,
      waitForAliveCheck   = 0x02U,
      readyToSend         = 0x03U,
      waitForConfirmation = 0x04U,
      pending             = 0x05U,
      invalid             = 0xFFU
   };

   DoIP_RoutingActivationStatemachine( DoIP_Connection* f_connection_p )
      : m_connection_p( f_connection_p )
   {
      reset();
   }

   virtual ~DoIP_RoutingActivationStatemachine()
   {
   }

   inline void reset()
   {
      resetToIdle();

      m_receivedMessage.reset();
      m_type = DOIP_ROUTING_ACTIVATION_TYPE_DEFAULT;
   }

   // \todo Check if reset() and resetToIdle() could be merged to one method
   inline void resetToIdle()
   {
      m_status            = s_statusInit;
      m_stateMachineState = State::idle;
      m_testerAddress     = DOIP_TESTER_ADDRESS_INIT;
   }

   inline void setTesterAddress( uint16_t const f_value )
   {
      m_testerAddress = f_value;
   }

   inline uint16_t getTesterAddress() const
   {
      return m_testerAddress;
   }

   inline uint8_t* getBuffer()
   {
      return m_buffer;
   }

   inline uint8_t getResponseCode() const
   {
      return m_buffer[DOIP_HEADER_SIZE + 4U];
   }

   inline void setType( uint8_t const f_value )
   {
      m_type = f_value;
   }

   inline uint8_t getType() const
   {
      return m_type;
   }

   inline void setRAStatus( uint8_t const f_value )
   {
      m_status = f_value;
   }

   void setRAAuthenticationStatus( uint8_t const f_authenticationStatus )
   {
      DIA_TR_SCOPE();
      m_status &= static_cast<uint8_t>( ~DOIP_RA_STATUS_AUTH_MASK );
      m_status |= static_cast<uint8_t>( f_authenticationStatus & DOIP_RA_STATUS_AUTH_MASK );
   }

   void setRAConfirmationStatus( uint8_t const f_confirmationStatus )
   {
      m_status &= static_cast<uint8_t>( ~DOIP_RA_STATUS_CONF_MASK );
      m_status |= static_cast<uint8_t>( f_confirmationStatus & DOIP_RA_STATUS_CONF_MASK );
   }

   void updateRAStatus( bool const f_isActive, bool const f_isRegistered )
   {
      m_status &= static_cast<uint8_t>( ~( DOIP_RA_STATUS_ROUTE_REG_MASK | DOIP_RA_STATUS_ROUTE_ACTIVE_MASK ) );

      if( f_isActive )
      {
         m_status |= DOIP_RA_STATUS_ROUTE_ACTIVE;
      }
      else
      {
         m_status |= DOIP_RA_STATUS_ROUTE_NOT_ACTIVE;
      }

      if( f_isRegistered )
      {
         m_status |= DOIP_RA_STATUS_ROUTE_REGISTERED;
      }
      else
      {
         m_status |= DOIP_RA_STATUS_ROUTE_NOT_REG;
      }
   }

   inline uint8_t getRAStatus() const
   {
      return m_status;
   }

   bool checkRAAuthenticationStatus( uint8_t const f_authenticationStatus )
   {
      return( ( m_status & DOIP_RA_STATUS_AUTH_MASK ) == ( f_authenticationStatus & DOIP_RA_STATUS_AUTH_MASK ) );
   }

   inline uint8_t* getOemBufferReq()
   {
      return m_oemBufferReq;
   }

   inline uint8_t* getOemBufferResp()
   {
      return m_oemBufferResp;
   }

   inline void setState( State const f_value )
   {
      m_stateMachineState = f_value;
   }

   inline State getState() const
   {
      return m_stateMachineState;
   }

   inline DoIP_RoutingActivationMessage & getReceivedMessage()
   {
      return m_receivedMessage;
   }

   void prepareResponse( uint8_t const f_responseCode, uint8_t const* f_oem_p, uint16_t const f_nodeAddress, bool const f_useOemSpecificRoutingActRespBytes, uint8_t const f_doIpProtocolVersion, uint8_t const f_doIpProtocolVersionInv );

   bool isValid( uint16_t const f_testerAddress ) const;

   bool isSourceAddressRegistered( uint16_t const f_sourceAddr ) const
   {
      return( ( m_testerAddress == f_sourceAddr ) && ( ( m_status & DOIP_RA_STATUS_ROUTE_REG_MASK ) == DOIP_RA_STATUS_ROUTE_REGISTERED ) );
   }

   bool isConnectionAlreadyAssignedToOtherTesterAddress( uint16_t const f_testerAddress ) const
   {
      return ( m_testerAddress != DOIP_TESTER_ADDRESS_INIT ) && ( m_testerAddress != f_testerAddress );
   }

   bool isSourceAddressRegisteredToConnectionWithAnotherActivationType( uint16_t const f_sourceAddr, uint8_t const f_activationType ) const
   {
      return( ( m_testerAddress == f_sourceAddr ) &&
              ( m_type != f_activationType ) &&
              ( ( m_status & DOIP_RA_STATUS_ROUTE_REG_MASK ) == DOIP_RA_STATUS_ROUTE_REGISTERED ) );
   }

   void routingActivationAuthenticationResp( bool const f_authentified, uint8_t const* f_authenticationResData_p )
   {
      DIA_TR_SCOPE();

      if( DOIP_RA_STATUS_AUTH_PENDING == ( m_status & DOIP_RA_STATUS_AUTH_MASK ) )
      {
         (void) memcpy( m_oemBufferResp, f_authenticationResData_p, 4U );

         DIA_TR_INF( "authentified=%u", f_authentified );

         if( f_authentified )
         {
            setRAAuthenticationStatus( DOIP_RA_STATUS_AUTH_SUCCESS );
         }
         else
         {
            setRAAuthenticationStatus( DOIP_RA_STATUS_AUTH_FAILED );
         }
      }
   }

   /// @brief Checks if registation status is equal to f_registrationStatus
   /// @param f_registrationStatus Status to compare with m_status
   /// @return true if bit is same, otherwise false
   bool checkRoutingActivationRegistrationStatus( uint8_t const f_registrationStatus ) const
   {
      return( f_registrationStatus == ( m_status & DOIP_RA_STATUS_ROUTE_REG_MASK ) );
   }

   void vFsmRxHandleRequest( void* );
   void vFsmRoutingActivationPollResults( void* );

   void vCheckRoutingAuthentication( uint16_t f_sourceAddr, uint8_t f_activationType );
   void vSetRoutingActivationStatus( bool f_active, bool f_registered, uint16_t f_sourceAddr, uint8_t f_activationType );

protected:
   DoIP_RoutingActivationStatemachine( DoIP_RoutingActivationStatemachine const& ) = default;

   DoIP_RoutingActivationStatemachine( DoIP_RoutingActivationStatemachine&& ) = default;

   DoIP_RoutingActivationStatemachine& operator=( DoIP_RoutingActivationStatemachine const& ) = default;
   DoIP_RoutingActivationStatemachine& operator=( DoIP_RoutingActivationStatemachine&& )      = default;

   DoIP_Connection*              m_connection_p { nullptr };
   DoIP_RoutingActivationMessage m_receivedMessage { DoIP_RoutingActivationMessage() };
   uint16_t                      m_testerAddress { 0U };   // address of tester
   uint8_t                       m_type { DOIP_ROUTING_ACTIVATION_TYPE_DEFAULT };
   uint8_t                       m_status { 0U };          // TODO rename
private:
   static const uint8_t s_bufferSize { DOIP_HEADER_SIZE + DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_RESP_13 };
   uint8_t              m_buffer[s_bufferSize] {};
   uint8_t              m_oemBufferReq[4U] {};
   uint8_t              m_oemBufferResp[4U] {};
   State                m_stateMachineState { State::idle };
};

} // namespace doip

} // namespace dia

#endif // DIA_PLUGIN_DOIP_DOIP_ROUTING_ACTIVATION_STATEMACHINE_H_INCLUDED
