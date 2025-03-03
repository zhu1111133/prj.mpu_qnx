/*!
 * \file
 *
 * \brief      Statemachine for alive check.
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
#ifndef DIA_PLUGIN_DOIP_DOIP_ALIVE_CHECK_STATEMACHINE_H_INCLUDED
#define DIA_PLUGIN_DOIP_DOIP_ALIVE_CHECK_STATEMACHINE_H_INCLUDED

// project headers

// 3rd library headers
#include <dia_core_types.h>
#include "doipcommon/DoIP_Types.h"
#include "DoIP_Buffer.h"

// C++ standard library headers

namespace dia {

namespace doip {

class DoIP_AliveCheckStatemachine
{
public:
   enum class State : uint8_t
   {
      idle                = 0x00U,
      requested           = 0x01U,
      readyToSend         = 0x02U,
      waitForConfirmation = 0x03U,
      waitForResponse     = 0x04U,
      received            = 0x05U
   };

   DoIP_AliveCheckStatemachine()
   {
      m_buffer.init( DOIP_ALIVECHECK_BUFFERSIZE );
   }

   virtual ~DoIP_AliveCheckStatemachine()
   {
   }

   inline DoIpBuffer & getBuffer()
   {
      return m_buffer;
   }

   inline void setState( State const f_value )
   {
      m_state = f_value;
   }

   inline State getState() const
   {
      return m_state;
   }

   inline uint16_t getSourceAddress() const
   {
      return m_buffer.getU16( DOIP_MSG_POS_CONTENT );
   }

protected:
   // \todo Needed for RuleOfFive SCA Warning but the solution below leads to A.6.2 which is unclear to solve
   //DoIP_AliveCheckStatemachine( DoIP_AliveCheckStatemachine const& ) = default;
   //DoIP_AliveCheckStatemachine( DoIP_AliveCheckStatemachine&& ) = default;
   //DoIP_AliveCheckStatemachine& operator=( DoIP_AliveCheckStatemachine const& ) = default;
   //DoIP_AliveCheckStatemachine& operator=( DoIP_AliveCheckStatemachine&& )      = default;

private:
   static constexpr uint32_t DOIP_ALIVECHECK_BUFFERSIZE { DOIP_HEADER_SIZE + DOIP_PAYLOAD_LENGTH_ALIVE_CHECK_RESP };

   DoIpBuffer m_buffer;

   State m_state { State::idle };
};

} // namespace doip

} // namespace dia

#endif // DIA_PLUGIN_DOIP_DOIP_ALIVE_CHECK_STATEMACHINE_H_INCLUDED
