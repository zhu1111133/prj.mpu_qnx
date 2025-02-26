/*!
 * \file
 *
 * \brief      this is the main protocol handler which implements the UDP
 *             part of DoIP and handles TCP connection requests.
 *             All TCP connections are forked out into DoIP_Connection
 *             entities from here.
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DOIP_DOIP_PROTOCOL_H_INCLUDED
#define DIA_PLUGIN_DOIP_DOIP_PROTOCOL_H_INCLUDED

// project headers

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace doip {

class DoIP_Protocol
{
public:
   class TimeoutVehicleAnnouncement
   {
   };

   class TimeoutCheckIP
   {
   };

   class EventConnectionDead
   {
   };

   // Must not be copied or assigned to prevent multiple close calls
   // for iSocket_* members in destructor.
   DoIP_Protocol( const DoIP_Protocol& obj ) = delete;

   DoIP_Protocol& operator =( const DoIP_Protocol& obj ) = delete;

   // enable or disable communication
   static void setEnableCommunication( bool f_value )
   {
      s_enableCommunication = f_value;
   }

   static bool s_enableCommunication;
};

} // namespace doip

} // namespace dia

#endif // DIA_PLUGIN_DOIP_DOIP_PROTOCOL_H_INCLUDED
