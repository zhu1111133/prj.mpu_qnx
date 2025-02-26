/*!
 * \file
 *
 * \brief      mock for tclEthernetBus
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DOIP_MOCK_DOIP_ETHERNETBUS_H_INCLUDED
#define DIA_PLUGIN_DOIP_MOCK_DOIP_ETHERNETBUS_H_INCLUDED
// project headers

// 3rd library headers
#include "gmock/gmock.h"

// C++ standard library headers
#include "DoIP_EthernetBus.h"
#include "DoIP_Lock.h"

namespace dia {

namespace doip {

class Dummy_Lock
   : public DoIP_Lock
{
public:
   Dummy_Lock()
   {
      DIA_TR_SCOPE();
   }

   ~Dummy_Lock()
   {
      DIA_TR_SCOPE();
   }

   bool lock() override
   {
      DIA_TR_SCOPE();

      return true;
   }

   bool unlock() override
   {
      DIA_TR_SCOPE();

      return true;
   }

   bool amIOwner() override
   {
      DIA_TR_SCOPE();

      return m_setAmIOwnerUT;
   }

   bool m_setAmIOwnerUT = false;
};

class Dummy_tclEthernetBus
   : public tclEthernetBus
{
public:
   Dummy_tclEthernetBus( uint8_t u8Number, const char* pszDevice )
      : tclEthernetBus( u8Number, pszDevice )
   {
   }

   ~Dummy_tclEthernetBus()
   {
   }

   virtual bool bEnterCriticalSection()
   {
      return true;
   }

   virtual bool bLeaveCriticalSection()
   {
      return true;
   }

   bool &access_bIPv4allocated()
   {
      return m_ipv4allocated;
   }

   bool &access_bIPv6allocated()
   {
      return m_ipv6allocated;
   }

   bool &access_bListenToAllDevices()
   {
      return m_listenToAllDevices;
   }

   void set_bIPv4allocated( bool f_val )
   {
      m_ipv4allocated = f_val;
   }

   virtual DoIP_Lock& getLock()
   {
      DIA_TR_INF( "Dummy_tclEthernetBus::getLock()" );

      return mLock;
   }

   Dummy_Lock mLock;
};

class Mock_tclEthernetBus
   : public tclEthernetBus
{
public:
   Mock_tclEthernetBus( uint8_t u8Number, const char* pszDevice )
      : tclEthernetBus( u8Number, pszDevice )
   {
   }

   MOCK_METHOD( void, shutdown, ( ) );
   MOCK_METHOD( void, vTraceStackDump, ( ), ( const ) );
   MOCK_METHOD( DoIP_Protocol*, poSetDoIPConfig, ( DoIPLocalCfg const& localCfg, DoIP_Factory & oFactory ) );
   MOCK_METHOD( DoIP_Protocol*, poGetDoIPProtocol, ( ) );
   MOCK_METHOD( bool, bEnterCriticalSection, ( ) );
   MOCK_METHOD( bool, bLeaveCriticalSection, ( ) );
   MOCK_METHOD( bool, bIsIPv4Allocated, ( ) );
   MOCK_METHOD( bool, bIsListenToAllDevicesRequested, ( ) );
   MOCK_METHOD( bool, bHasValidMacAddress, ( ) );
   MOCK_METHOD( uint8_t*, pu8GetMacAddress, ( ) );
   MOCK_METHOD( bool, bStart, ( ) );
   MOCK_METHOD( bool, bStop, ( ) );
   MOCK_METHOD( void, checkIPAssignment, ( ) );
   MOCK_METHOD( bool, bRegister, ( DoIPServerBase * poServer, char const* acVIN, uint8_t u8VINlen ) );
   MOCK_METHOD( bool, bRemove, ( DoIPServerBase * poServer ) );
   MOCK_METHOD( void, setEnableTickTimer, ( bool ) );
   MOCK_METHOD( void, vCommonTimerTick, ( ) );
   MOCK_METHOD( bool, bCheckIPAddress, ( ) );
   MOCK_METHOD( int, determine_ifaddrs, ( struct ifaddrs*& f_addressStruct_p ), ( noexcept ) );
   MOCK_METHOD( void, free_ifaddrs, ( struct ifaddrs*& f_addressStruct_p ), ( noexcept ) );

   //MOCK_METHOD( DoIP_Lock&, getLock, ( ) );

   DoIP_Protocol** access_m_doIPProtocol_p()
   {
      return &m_doIPProtocol_p;
   }

   bool &access_bIPv4allocated()
   {
      return m_ipv4allocated;
   }

   bool &access_bIPv6allocated()
   {
      return m_ipv6allocated;
   }

   struct sockaddr_in &access_m_IPv4()
   {
      return m_IPv4;
   }

   struct sockaddr_in6 &access_m_IPv6()
   {
      return m_IPv6;
   }

   // proprietary extension
   virtual DoIP_Lock& getLock()
   {
      DIA_TR_INF( "Mock_tclEthernetBus::getLock()" );

      return mLock;
   }

   Dummy_Lock mLock;
};

} // namespace doip

} // namespace dia

#endif // DIA_PLUGIN_DOIP_MOCK_DOIP_ETHERNETBUS_H_INCLUDED
