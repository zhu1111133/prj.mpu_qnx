/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DOIP_DIA_COMMCHANNEL_DOIP_H_INCLUDED
#define DIA_PLUGIN_DOIP_DIA_COMMCHANNEL_DOIP_H_INCLUDED

#define DIA_NUM_ARR_ELEMS( arr )   ( sizeof( arr ) / sizeof( ( arr )[0] ) )
#define AF_BOSCH_INC_AUTOSAR   PF_INET                  //41 /* AF_INC */

namespace dia {

namespace doip {

class CommChannelDoIP
{
public:
   static std::string s_ethernetName;
   static std::string s_ethernetNameParent;
   static uint8_t     s_routeNumberLocal;
   static uint8_t     s_busNumberEthernet;
   static uint16_t    s_port;
   static uint16_t    s_doIpSaLocal;
   static uint16_t    s_numEchoBytesDiagAckNack;
   static std::string s_eid;
   static std::string s_gid;
   static std::string s_vin;
   static bool        s_isConfirmationRequired;
   static bool        s_isAuthorizationRequired;
   static bool        s_useOemSpecificRoutingActRespBytes;
   static bool        s_useGIDVINStatusByte;
};

} // namespace doip

} // namespace dia

#endif // DIA_PLUGIN_DOIP_DIA_COMMCHANNEL_DOIP_H_INCLUDED
