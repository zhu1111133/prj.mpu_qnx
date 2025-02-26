/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2017-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DOIP_DOIPSERVER_DOIP_ETHERNET_BUS_H_INCLUDED
#define DIA_COREPLUGIN_DOIP_DOIPSERVER_DOIP_ETHERNET_BUS_H_INCLUDED

// project headers
#include "DoIP_ServerCfg.h"
#include "DoIP_Lock.h"

// 3rd library headers

// C++ standard library headers
#include <list>
#include <map>

#include <string>
#include <stdio.h>
#include <sys/socket.h>

#if defined ( __QNXNTO__ ) // QNX
    #include <netinet/in.h>
 //   #include <netinet6/in6.h>
#endif // QNX

#include <unistd.h>
#include <sys/types.h>
#include <netdb.h>
#include <pthread.h>

// forward declarations
struct ifaddrs; // from ifaddrs.h

namespace dia {

namespace doip {

class DoIP_Protocol;
class DoIPServerBase;
class DoIPLocalCfg;
class DoIP_Factory;

class tclEthernetBus
{
   // Must not be copied or assigned to prevent multiple delete calls
   // for m_pszDeviceName member in destructor.
   tclEthernetBus( const tclEthernetBus& f_obj ) = delete;

   tclEthernetBus& operator =( const tclEthernetBus& f_obj ) = delete;

public:
   tclEthernetBus( uint8_t u8Number, const char* pszDevice );

   tclEthernetBus( uint8_t u8Number, sockaddr_in rAddr );

   //! must be called before destroying the instance of EthernetBus
   virtual void shutdown();

   virtual ~tclEthernetBus();

   virtual void vTraceStackDump( void ) const;

   DoIP_Protocol* poSetDoIPConfig( DoIPLocalCfg const& localCfg, DoIP_Factory& oFactory );

   virtual DoIP_Protocol* poGetDoIPProtocol()
   {
      return m_doIPProtocol_p;
   }

   /*!
    * \brief   Starts the CAN bus to DOWN mode. State changes may be requested
    *          from now on. (see vCommReq)
    *          Client registrations are now allowed.
    */
   virtual bool bStart();

   /*!
    * \brief   Stops the CAN bus and sets it to INITIALIZED mode.
    */
   virtual bool bStop();


   virtual bool bRegister( DoIPServerBase* poServer, char const* acVIN, uint8_t u8VINlen );
   virtual bool bRemove( DoIPServerBase* poServer );

   static int32_t s32GetTimestamp();
   static void vUpdateTimestamp();

   virtual void checkIPAssignment( void );

   const uint8_t cu8BusNumber;

   virtual bool bHasValidMacAddress()
   {
      return m_validMacAddress;
   }

   virtual uint8_t* pu8GetMacAddress()
   {
      return m_au8MacAddress;
   }

   virtual const char* pszGetDeviceName()
   {
      return nullptr == m_pszDeviceName ? "" : m_pszDeviceName;
   }

   virtual void setEnableTickTimer( bool doHandle )
   {
      m_handleTickTimer = doHandle;
   }

   virtual bool isTickTimerEnabled()
   {
      return m_handleTickTimer;
   }

   virtual DoIP_Lock& getLock()         = 0;
   virtual bool bEnterCriticalSection() = 0;
   virtual bool bLeaveCriticalSection() = 0;

   virtual bool bCheckIPAddress();

   virtual bool bIsIPv4Allocated();

   virtual bool bIsListenToAllDevicesRequested()
   {
      return m_listenToAllDevices;
   }

protected:

   // needed for possibility to mock these system calls in unit tests
   virtual int determine_ifaddrs( struct ifaddrs*& f_addressStruct_p )  noexcept;
   virtual void free_ifaddrs( struct ifaddrs*& f_addressStruct_p )  noexcept;

   char*   m_pszDeviceName { nullptr };
   uint8_t m_au8MacAddress[6] {};
   bool    m_validMacAddress { false };

   struct sockaddr_in  m_IPv4 {};
   struct sockaddr_in  m_IPv4_bcast {};
   struct sockaddr_in6 m_IPv6 {};
   bool m_ipv4allocated { false };
   bool m_ipv6allocated { false };
   bool m_listenToAllDevices { false };

   DoIP_Protocol* m_doIPProtocol_p { nullptr };
   bool           m_handleTickTimer { false };

private:
   static int32_t s_currentTime;
};

} // namespace doip

} // namespace dia

#endif // DIA_COREPLUGIN_DOIP_DOIPSERVER_DOIP_ETHERNET_BUS_H_INCLUDED
