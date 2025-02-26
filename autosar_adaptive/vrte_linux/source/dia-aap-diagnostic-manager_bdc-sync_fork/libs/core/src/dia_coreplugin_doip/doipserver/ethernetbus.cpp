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
 * \copyright  (c) 2017 Robert Bosch GmbH. All rights reserved.
 */
// project headers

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

#include "DoIP_ServerCfg.h"
#include "DoIP_Protocol.h"
#include "DoIP_DoIPServerBase.h"
#include "DoIP_Factory.h"
#include "DoIP_Channel.h"

#include <dia_Logger.h>

namespace dia {

namespace doip {

int32_t tclEthernetBus::s32CurrentTime = 0;

tclEthernetBus::tclEthernetBus( uint8_t f_number, const char* f_deviceName_p )
   : cu8BusNumber( f_number ),
     pszDeviceName( nullptr ),
     poDoIP_Protocol( nullptr )
{
   DIA_TR_SCOPE();

   pszDeviceName = new char[strlen( f_deviceName_p ) + 1];
   strcpy( pszDeviceName, f_deviceName_p );

   // If empty device name has been set, we want to listen on any device (0.0.0.0)
   if( ( nullptr != pszDeviceName ) && ( strlen( pszDeviceName ) == 0U ) )
   {
      bListenToAllDevices = true;
   }

   memset( &IPv4, 0, sizeof( IPv4 ) );
   memset( &IPv4_bcast, 0, sizeof( IPv4_bcast ) );
   memset( &IPv6, 0, sizeof( sockaddr_in6 ) );
}

tclEthernetBus::tclEthernetBus( uint8_t f_number, sockaddr_in f_rAddr )
   : cu8BusNumber( f_number ),
     pszDeviceName( nullptr ),
     poDoIP_Protocol( nullptr )
{
   DIA_TR_SCOPE();
   IPv4 = f_rAddr;
   memset( &IPv4_bcast, 0, sizeof( IPv4_bcast ) );
   memset( &IPv6, 0, sizeof( IPv6 ) );
}

tclEthernetBus::~tclEthernetBus()
{
   delete[]pszDeviceName;
   pszDeviceName = nullptr;

   delete poDoIP_Protocol;
   poDoIP_Protocol = nullptr;
}

void tclEthernetBus::shutdown()
{
   DIA_TR_SCOPE();

   if( nullptr != poDoIP_Protocol )
   {
      poDoIP_Protocol->shutdown();
   }
}

void tclEthernetBus::vTraceStackDump() const
{
   char addressBuffer[INET_ADDRSTRLEN] = "???";

   inet_ntop( AF_INET, &IPv4.sin_addr, addressBuffer, INET_ADDRSTRLEN );

   DIA_TR_INF( "\t#%d: %s MAC=%02X:%02X:%02X:%02X:%02X:%02X IP=%s",
               cu8BusNumber, ( ( nullptr != pszDeviceName ) ? pszDeviceName : "" ),
               au8MacAddress[0], au8MacAddress[1], au8MacAddress[2], au8MacAddress[3],
               au8MacAddress[4], au8MacAddress[5], addressBuffer );

   if( nullptr != poDoIP_Protocol )
   {
      poDoIP_Protocol->vTraceStackDump();
   }
}

bool tclEthernetBus::bStart()
{
   DoIP_LockScope lockScope( getLock() );

   bCheckIPAddress();

   if( nullptr != poDoIP_Protocol )
   {
      if( bIPv4allocated )
      {
         poDoIP_Protocol->vLocalIpAddrAssignmentChg( true, IPv4, IPv4_bcast, IPv6 );
      }
   }

   return true;
}

bool tclEthernetBus::bStop()
{
   DoIP_LockScope lockScope( getLock() );

   if( nullptr != poDoIP_Protocol )
   {
      poDoIP_Protocol->vLocalIpAddrAssignmentChg( false, IPv4, IPv4_bcast, IPv6 );
   }

   return true;
}

void tclEthernetBus::checkIPAssignment()
{
   // check for address changes and notify DoIP server in case
   if( bCheckIPAddress() )
   {
      // address changed!
      if( nullptr != poDoIP_Protocol )
      {
         poDoIP_Protocol->vLocalIpAddrAssignmentChg( bIPv4allocated || bIPv6allocated, IPv4, IPv4_bcast, IPv6 );
      }
   }
}

DoIP_Protocol* tclEthernetBus::poSetDoIPConfig( DoIPLocalCfg const& localCfg, DoIP_Factory& oFactory )
{
   if( nullptr != poDoIP_Protocol )
   {
      delete poDoIP_Protocol;
      poDoIP_Protocol = nullptr;
   }

   poDoIP_Protocol = oFactory.createProtocol( *this, localCfg );

   return poDoIP_Protocol;
}

bool tclEthernetBus::bCheckIPAddress()
{
   DIA_TR_SCOPE();

   struct ifaddrs* ifAddrStruct { nullptr };
   struct ifaddrs* ifa { nullptr };
   void* tmpAddrPtr { nullptr };
   bool  bIPchanged { false };
   bool  bIPfound { false };

   if( bIsListenToAllDevicesRequested() )
   {
      if( !bIPv4allocated )
      {
         IPv4.sin_family      = AF_INET;
         IPv4.sin_addr.s_addr = INADDR_ANY;
         DIA_TR_INF( "Empty device name. Listen on all IPv4 addresses/devices (0.0.0.0)" );
         bIPv4allocated = true;
         bIPchanged     = true;
      }

      if( !bIPv6allocated )
      {
         IPv6.sin6_family = AF_INET6;
         IPv6.sin6_addr   = in6addr_any;
         DIA_TR_INF( "Empty device name. Listen on all IPv6 addresses/devices (::)" );
         bIPv6allocated = true;
         bIPchanged     = true;
      }

      return bIPchanged;
   }

   getifaddrs( &ifAddrStruct );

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

            if( ( nullptr != pszDeviceName ) && ( strcmp( ifa->ifa_name, pszDeviceName ) == 0 ) )
            {
               // XML configuration defines an ethernet device - extract the IP and broadcast IP from it
               bIPfound = true;
               IPv4     = *( (struct sockaddr_in*) ifa->ifa_addr );

               // calculate broadcast address from IP and netmask
               IPv4_bcast                  = IPv4;
               IPv4_bcast.sin_addr.s_addr |= ~( ( (struct sockaddr_in*) ifa->ifa_netmask )->sin_addr.s_addr );

               if( !bIPv4allocated )
               {
                  DIA_TR_INF( "changed: found device-name bIPv4allocated -> TRUE" );
                  bIPchanged = true;
               }
               bIPv4allocated = true;
            }
            else if( ( nullptr == pszDeviceName ) && ( memcmp( tmpAddrPtr, &IPv4.sin_addr, sizeof( IPv4.sin_addr ) ) == 0 ) )
            {
               // XML configuration defines an IP address - address is allocated
               bIPfound = true;
               // fill the name
               pszDeviceName = new char[strlen( ifa->ifa_name ) + 1U];
               strcpy( pszDeviceName, ifa->ifa_name );

               // calculate broadcast address from IP and netmask
               IPv4_bcast                  = IPv4;
               IPv4_bcast.sin_addr.s_addr |= ~( ( (struct sockaddr_in*) ifa->ifa_netmask )->sin_addr.s_addr );

               if( !bIPv4allocated )
               {
                  bIPchanged = true;
                  DIA_TR_INF( "changed:  new pszDeviceName bIPv4allocated -> TRUE" );
               }
               bIPv4allocated = true;
            }

            if( bIPchanged )
            {
               inet_ntop( AF_INET, &IPv4.sin_addr, addressBuffer, INET_ADDRSTRLEN );
               inet_ntop( AF_INET, &IPv4_bcast.sin_addr, addressBufferBcast, INET_ADDRSTRLEN );
               DIA_TR_INF( "changed %s (%s/%s)", ifa->ifa_name, addressBuffer, addressBufferBcast );
            }
         }
         else if( AF_INET6 == ifa->ifa_addr->sa_family )
         {
            // is a valid IP6 Address
            tmpAddrPtr = &( (struct sockaddr_in6*) ifa->ifa_addr )->sin6_addr;

            if( ( nullptr != pszDeviceName ) && ( strcmp( ifa->ifa_name, pszDeviceName ) == 0 ) )
            {
               // XML configuration defines an ethernet device - extract the IPv6 from it
               bIPfound = true;
               IPv6     = *( (struct sockaddr_in6*) ifa->ifa_addr );

               if( !bIPv6allocated )
               {
                  DIA_TR_INF( "changed: found device-name bIPv6allocated -> TRUE" );

                  bIPchanged = true;
               }
               bIPv6allocated = true;
            }
            else if( ( nullptr == pszDeviceName ) && ( memcmp( tmpAddrPtr, &IPv6.sin6_addr, sizeof( IPv6.sin6_addr ) ) == 0 ) )
            {
               // XML configuration defines an IPv6 address - address is allocated
               bIPfound = true;

               if( !bIPv6allocated )
               {
                  bIPchanged = true;
                  DIA_TR_INF( "changed: new device-name bIPv6allocated -> TRUE" );
               }
               bIPv6allocated = true;
            }
         }
         else if( AF_PACKET == ifa->ifa_addr->sa_family )
         {
            if( ( nullptr != pszDeviceName ) && ( strcmp( ifa->ifa_name, pszDeviceName ) == 0 ) )
            {
               // extract the MAC for defined ethernet device
               struct sockaddr_ll* s = (struct sockaddr_ll*) ifa->ifa_addr;
               memcpy( au8MacAddress, s->sll_addr, ( s->sll_halen > 6 ) ? 6 : s->sll_halen );
               bValidMacAddress = true;
            }
         }
      }
   }

   if( nullptr != ifAddrStruct )
   {
      freeifaddrs( ifAddrStruct );
   }

   if( bIPv4allocated && !bIPfound )
   {
      bIPv4allocated = false;
      DIA_TR_INF( "changed: !bIPfound bIPv4allocated -> FALSE" );
      bIPchanged = true;
   }

   if( bIPv6allocated && !bIPfound )
   {
      bIPv6allocated = false;
      DIA_TR_INF( "changed: !bIPfound bIPv6allocated -> FALSE" );
      bIPchanged = true;
   }

   return bIPchanged;
}

bool tclEthernetBus::bRegister( DoIPServerBase* poServer, char const* acVIN, uint8_t u8VINlen )
{
   if( nullptr != poDoIP_Protocol )
   {
      poDoIP_Protocol->vSetVIN( (uint8_t*) acVIN, u8VINlen );

      return poDoIP_Protocol->bRegister( poServer );
   }

   return false;
}

bool tclEthernetBus::bRemove( DoIPServerBase* poServer )
{
   if( nullptr != poDoIP_Protocol )
   {
      return poDoIP_Protocol->bRemove( poServer );
   }

   return false;
}

bool tclEthernetBus::bIsIPv4Allocated()
{
   return bIPv4allocated;
}

int32_t tclEthernetBus::s32GetTimestamp()
{
   return s32CurrentTime;
}

void tclEthernetBus::vUpdateTimestamp()
{
   struct timespec rElapsedTime;

   clock_gettime( CLOCK_MONOTONIC, &rElapsedTime );
   s32CurrentTime = ( ( rElapsedTime.tv_sec * 1000 ) + ( rElapsedTime.tv_nsec / 1000000 ) ) & 0x7FFFFFFF; // suppress negative values!
}

} // namespace doip

} // namespace dia
