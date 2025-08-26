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
// project headers
#include <dia_Logger.h>
#include "DoIP_ServerCfg.h"
#include "DoIP_Protocol.h"
#include "DoIP_DoIPServerBase.h"
#include "DoIP_Factory.h"
#include "DoIP_Channel.h"

// 3rd library headers

// C++ standard library headers
#include <ifaddrs.h>
#include <netinet/in.h>
#include <time.h>
#include <arpa/inet.h>

// RB_BUILD_DIAG_FOR_QNX should be remove ... we should use default defines
#if defined ( __QNXNTO__ ) || defined ( RB_BUILD_DIAG_FOR_QNX )
   #define AF_PACKET   SOCK_RAW

struct sockaddr_ll
{
   unsigned short sll_family;
   unsigned short sll_protocol;
   int            sll_ifindex;
   unsigned short sll_hatype;
   unsigned char  sll_pkttype;
   unsigned char  sll_halen;
   unsigned char  sll_addr[8];
};
#elif defined ( __linux__ )
   #include <linux/if_packet.h>
#endif

#include <stdio.h>
#include <string.h>
#include <stdlib.h>


namespace dia {

namespace doip {

int32_t tclEthernetBus::s_currentTime = 0;

tclEthernetBus::tclEthernetBus( uint8_t f_number, const char* f_deviceName_p )
   : cu8BusNumber( f_number ),
     m_pszDeviceName( nullptr ),
     m_doIPProtocol_p( nullptr )
{
   DIA_TR_SCOPE();

   if( nullptr != f_deviceName_p )
   {
      m_pszDeviceName = new char[strlen( f_deviceName_p ) + 1];

      strcpy( m_pszDeviceName, f_deviceName_p );

      // If empty device name has been set, we want to listen on any device (0.0.0.0)
      if( 0U == strlen( f_deviceName_p ) )
      {
         m_listenToAllDevices = true;
      }

      memset( &m_IPv4, 0, sizeof( m_IPv4 ) );
      memset( &m_IPv4_bcast, 0, sizeof( m_IPv4_bcast ) );
      memset( &m_IPv6, 0, sizeof( sockaddr_in6 ) );
   }
   else
   {
      DIA_TR_ERR( "f_deviceName_p is null" );
   }
}

tclEthernetBus::tclEthernetBus( uint8_t f_number, sockaddr_in f_rAddr )
   : cu8BusNumber( f_number ),
     m_pszDeviceName( nullptr ),
     m_doIPProtocol_p( nullptr )
{
   DIA_TR_SCOPE();
   m_IPv4 = f_rAddr;
   memset( &m_IPv4_bcast, 0, sizeof( m_IPv4_bcast ) );
   memset( &m_IPv6, 0, sizeof( m_IPv6 ) );
}

tclEthernetBus::~tclEthernetBus()
{
   delete[]m_pszDeviceName;
   m_pszDeviceName = nullptr;

   delete m_doIPProtocol_p;
   m_doIPProtocol_p = nullptr;
}

void tclEthernetBus::shutdown()
{
   DIA_TR_SCOPE();

   if( nullptr != m_doIPProtocol_p )
   {
      m_doIPProtocol_p->shutdown();
   }
}

void tclEthernetBus::vTraceStackDump() const
{
   char addressBuffer[INET_ADDRSTRLEN] = "???";

   inet_ntop( AF_INET, &m_IPv4.sin_addr, addressBuffer, INET_ADDRSTRLEN );

   DIA_TR_INF( "\t#%d: %s MAC=%02X:%02X:%02X:%02X:%02X:%02X IP=%s",
               cu8BusNumber, ( ( nullptr != m_pszDeviceName ) ? m_pszDeviceName : "(nul)" ),
               m_au8MacAddress[0], m_au8MacAddress[1], m_au8MacAddress[2], m_au8MacAddress[3],
               m_au8MacAddress[4], m_au8MacAddress[5], addressBuffer );

   if( nullptr != m_doIPProtocol_p )
   {
      m_doIPProtocol_p->vTraceStackDump();
   }
}

/**
 * @brief Starts the Ethernet bus.
 *
 * This function starts the Ethernet bus by performing the following steps:
 * 1. Acquires the lock to ensure thread safety.
 * 2. Checks the IP address.
 * 3. If the DoIP protocol object is not nullptr, it calls the vLocalIpAddrAssignmentChg function
 *    of the DoIP protocol object with the appropriate parameters based on the IP version.
 *
 * @return always true
 */
bool tclEthernetBus::bStart()
{
   DoIP_LockScope lockScope( getLock() );

   (void) bCheckIPAddress();

   if( nullptr != m_doIPProtocol_p )
   {
      if( m_ipv4allocated )
      {
         m_doIPProtocol_p->vLocalIpAddrAssignmentChg( true, m_IPv4, m_IPv4_bcast, m_IPv6 );
      }
   }

   return true;
}

/**
 * @brief Stops the Ethernet bus.
 *
 * @return always true
 */
bool tclEthernetBus::bStop()
{
   DoIP_LockScope lockScope( getLock() );

   if( nullptr != m_doIPProtocol_p )
   {
      m_doIPProtocol_p->vLocalIpAddrAssignmentChg( false, m_IPv4, m_IPv4_bcast, m_IPv6 );
   }

   return true;
}

void tclEthernetBus::checkIPAssignment()
{
   // check for address changes and notify DoIP server in case
   if( bCheckIPAddress() )
   {
      // address changed!
      if( nullptr != m_doIPProtocol_p )
      {
         m_doIPProtocol_p->vLocalIpAddrAssignmentChg( m_ipv4allocated || m_ipv6allocated, m_IPv4, m_IPv4_bcast, m_IPv6 );
      }
   }
}

DoIP_Protocol* tclEthernetBus::poSetDoIPConfig( DoIPLocalCfg const& localCfg, DoIP_Factory& oFactory )
{
   if( nullptr != m_doIPProtocol_p )
   {
      delete m_doIPProtocol_p;
      m_doIPProtocol_p = nullptr;
   }

   m_doIPProtocol_p = oFactory.createProtocol( *this, localCfg );

   return m_doIPProtocol_p;
}

bool tclEthernetBus::bCheckIPAddress()
{
   DIA_TR_SCOPE();

   if( !DoIP_Protocol::getEnableCommunication() )
   {
      DIA_TR_INF( "communication is disabled" );

      if( m_ipv4allocated || m_ipv6allocated )
      {
         m_ipv4allocated = false;
         m_ipv6allocated = false;

         return true;
      }

      return false;
   }

   struct ifaddrs* ifAddrStruct { nullptr };
   struct ifaddrs* ifa { nullptr };
   void* tmpAddrPtr { nullptr };
   bool  bIPchanged { false };
   bool  bIPfound { false };

   if( bIsListenToAllDevicesRequested() )
   {
      if( !m_ipv4allocated )
      {
         m_IPv4.sin_family      = AF_INET;
         m_IPv4.sin_addr.s_addr = INADDR_ANY;
         DIA_TR_INF( "Empty device name. Listen on all m_IPv4 addresses/devices (0.0.0.0)" );
         m_ipv4allocated = true;
         bIPchanged      = true;
      }

      if( !m_ipv6allocated )
      {
         m_IPv6.sin6_family = AF_INET6;
         m_IPv6.sin6_addr   = in6addr_any;
         DIA_TR_INF( "Empty device name. Listen on all m_IPv6 addresses/devices (::)" );
         m_ipv6allocated = true;
         bIPchanged      = true;
      }

      return bIPchanged;
   }

   determine_ifaddrs( ifAddrStruct );

   for( ifa = ifAddrStruct; ifa != nullptr; ifa = ifa->ifa_next )
   {
      if( nullptr != ifa->ifa_addr )
      {
         char addressBuffer[INET6_ADDRSTRLEN]      = "???";
         char addressBufferBcast[INET6_ADDRSTRLEN] = "!!!";

         if( AF_INET == ifa->ifa_addr->sa_family )
         {
            // is a valid IP4 Address
            tmpAddrPtr = &( (struct sockaddr_in*) ifa->ifa_addr )->sin_addr;

            if( ( nullptr != m_pszDeviceName ) && ( strcmp( ifa->ifa_name, m_pszDeviceName ) == 0 ) )
            {
               // XML configuration defines an ethernet device - extract the IP and broadcast IP from it
               bIPfound = true;
               m_IPv4   = *( (struct sockaddr_in*) ifa->ifa_addr );
               // calculate broadcast address from IP and netmask
               m_IPv4_bcast                  = m_IPv4;
               m_IPv4_bcast.sin_addr.s_addr |= ~( ( (struct sockaddr_in*) ifa->ifa_netmask )->sin_addr.s_addr );

               if( !m_ipv4allocated )
               {
                  DIA_TR_INF( "changed: found device-name m_ipv4allocated -> TRUE" );
                  bIPchanged = true;
               }
               m_ipv4allocated = true;
            }
            else if( ( nullptr == m_pszDeviceName ) && ( memcmp( tmpAddrPtr, &m_IPv4.sin_addr, sizeof( m_IPv4.sin_addr ) ) == 0 ) )
            {
               // XML configuration defines an IP address - address is allocated
               bIPfound = true;
               // fill the name
               m_pszDeviceName = new char[strlen( ifa->ifa_name ) + 1U];
               strcpy( m_pszDeviceName, ifa->ifa_name );

               // calculate broadcast address from IP and netmask
               m_IPv4_bcast                  = m_IPv4;
               m_IPv4_bcast.sin_addr.s_addr |= ~( ( (struct sockaddr_in*) ifa->ifa_netmask )->sin_addr.s_addr );

               if( !m_ipv4allocated )
               {
                  bIPchanged = true;
                  DIA_TR_INF( "changed:  new m_pszDeviceName m_ipv4allocated -> TRUE" );
               }
               m_ipv4allocated = true;
            }

            if( bIPchanged )
            {
               inet_ntop( AF_INET, &m_IPv4.sin_addr, addressBuffer, INET_ADDRSTRLEN );
               inet_ntop( AF_INET, &m_IPv4_bcast.sin_addr, addressBufferBcast, INET_ADDRSTRLEN );
               DIA_TR_INF( "changed %s (%s/%s)", ifa->ifa_name, addressBuffer, addressBufferBcast );
            }
         }
         else if( AF_INET6 == ifa->ifa_addr->sa_family )
         {
            // is a valid IP6 Address
            tmpAddrPtr = &( (struct sockaddr_in6*) ifa->ifa_addr )->sin6_addr;

            if( ( nullptr != m_pszDeviceName ) && ( strcmp( ifa->ifa_name, m_pszDeviceName ) == 0 ) )
            {
               // XML configuration defines an ethernet device - extract the IPv6 from it
               bIPfound = true;
               m_IPv6   = *( (struct sockaddr_in6*) ifa->ifa_addr );

               if( !m_ipv6allocated )
               {
                  DIA_TR_INF( "changed: found device-name m_ipv6allocated -> TRUE" );

                  bIPchanged = true;
               }
               m_ipv6allocated = true;
            }
            else if( ( nullptr == m_pszDeviceName ) && ( memcmp( tmpAddrPtr, &m_IPv6.sin6_addr, sizeof( m_IPv6.sin6_addr ) ) == 0 ) )
            {
               // XML configuration defines an IPv6 address - address is allocated
               bIPfound = true;

               if( !m_ipv6allocated )
               {
                  bIPchanged = true;
                  DIA_TR_INF( "changed: new device-name m_ipv6allocated -> TRUE" );
               }
               m_ipv6allocated = true;
            }
         }
         else if( AF_PACKET == ifa->ifa_addr->sa_family )
         {
            if( ( nullptr != m_pszDeviceName ) && ( strcmp( ifa->ifa_name, m_pszDeviceName ) == 0 ) )
            {
               // extract the MAC for defined ethernet device
               struct sockaddr_ll* s = (struct sockaddr_ll*) ifa->ifa_addr;
               memcpy( m_au8MacAddress, s->sll_addr, ( s->sll_halen > 6 ) ? 6 : s->sll_halen );
               m_validMacAddress = true;
            }
         }
      }
   }

   if( nullptr != ifAddrStruct )
   {
      free_ifaddrs( ifAddrStruct );
   }

   if( m_ipv4allocated && !bIPfound )
   {
      m_ipv4allocated = false;
      DIA_TR_INF( "changed: !bIPfound m_ipv4allocated -> FALSE" );
      bIPchanged = true;
   }

   if( m_ipv6allocated && !bIPfound )
   {
      m_ipv6allocated = false;
      DIA_TR_INF( "changed: !bIPfound m_ipv6allocated -> FALSE" );
      bIPchanged = true;
   }

   return bIPchanged;
}

bool tclEthernetBus::bRegister( DoIPServerBase* poServer, char const* acVIN, uint8_t u8VINlen )
{
   if( nullptr != m_doIPProtocol_p )
   {
      m_doIPProtocol_p->vSetStaticVIN( reinterpret_cast<uint8_t*>( const_cast<char*>( acVIN ) ), u8VINlen );

      return m_doIPProtocol_p->bRegister( poServer );
   }

   return false;
}

bool tclEthernetBus::bRemove( DoIPServerBase* poServer )
{
   if( nullptr != m_doIPProtocol_p )
   {
      return m_doIPProtocol_p->bRemove( poServer );
   }

   return false;
}

bool tclEthernetBus::bIsIPv4Allocated()
{
   return m_ipv4allocated;
}

int32_t tclEthernetBus::s32GetTimestamp()
{
   return s_currentTime;
}

void tclEthernetBus::vUpdateTimestamp()
{
   struct timespec rElapsedTime;

   clock_gettime( CLOCK_MONOTONIC, &rElapsedTime );
   s_currentTime = ( ( rElapsedTime.tv_sec * 1000 ) + ( rElapsedTime.tv_nsec / 1000000 ) ) & 0x7FFFFFFF; // suppress negative values!
}

/**
 * Fills the address structure with network interface information.
 *
 * @param f_ifaddrs_pp A pointer to the address structure pointer.
 * @return The result of the getifaddrs function.
 */
int tclEthernetBus::determine_ifaddrs( struct ifaddrs*& f_ifaddrs_p )  noexcept
{
   DIA_TR_SCOPE();

   // Create a linked list of struct ifaddrs' structures, one for each network interface on the host machine.
   // If successful, store the list in *f_ifaddrs_pp and return 0. On errors, return -1 and set errno'.
   // The storage returned in *f_ifaddrs_pp is allocated dynamically and can
   // only be properly freed by passing it to `free_ifaddrs'.
   return getifaddrs( &f_ifaddrs_p );
}

/**
 * @brief Frees the memory allocated for the ifaddrs structure.
 *
 * This function frees the memory allocated for the ifaddrs structure
 * pointed to by f_addressStruct_pp and sets the pointer to nullptr.
 *
 * @param f_addressStruct_pp A pointer to a pointer to the ifaddrs structure.
 */
void tclEthernetBus::free_ifaddrs( struct ifaddrs*& f_addressStruct_p )  noexcept
{
   DIA_TR_SCOPE();
   freeifaddrs( f_addressStruct_p );
   f_addressStruct_p = nullptr;
}

} // namespace doip

} // namespace dia
