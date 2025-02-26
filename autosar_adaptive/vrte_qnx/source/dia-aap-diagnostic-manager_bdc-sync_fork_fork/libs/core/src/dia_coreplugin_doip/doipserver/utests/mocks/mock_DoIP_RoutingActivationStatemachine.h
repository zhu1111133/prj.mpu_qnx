/*!
 * \file
 *
 * \brief      mock for RoutingActivationStatemachine
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DOIP_DOIPSERVER_MOCKS_MOCK_DOIP_ROUTINGACTIVATIONSTATEMACHINE_H_INCLUDED
#define DIA_PLUGIN_DOIP_DOIPSERVER_MOCKS_MOCK_DOIP_ROUTINGACTIVATIONSTATEMACHINE_H_INCLUDED

// project headers
#include "DoIP_RoutingActivationStatemachine.h"

// 3rd library headers
#include "gmock/gmock.h"

namespace dia {

namespace doip {

class Mock_DoIP_RoutingActivationStatemachine
   : public DoIP_RoutingActivationStatemachine
{
public:
   Mock_DoIP_RoutingActivationStatemachine( DoIP_Connection* connection_p )
      : DoIP_RoutingActivationStatemachine( connection_p )
   {
      DIA_TR_SCOPE();
   }

   ~Mock_DoIP_RoutingActivationStatemachine() override
   {
      DIA_TR_SCOPE();
   }

   // access method for the protected member m_connection_p
   DoIP_Connection* & access_m_connection_p()
   {
      return m_connection_p;
   }

   DoIP_RoutingActivationMessage & access_m_receivedMessage()
   {
      return m_receivedMessage;
   }

   uint16_t & access_m_testerAddress()
   {
      return m_testerAddress;
   }

   uint8_t & access_m_type()
   {
      return m_type;
   }

   uint8_t & access_m_status()
   {
      return m_status;
   }
};

} // namespace doip

} // namespace dia


#endif // DIA_PLUGIN_DOIP_DOIPSERVER_MOCKS_MOCK_DOIP_ROUTINGACTIVATIONSTATEMACHINE_H_INCLUDED
