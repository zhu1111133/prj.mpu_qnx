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
#ifndef DIA_COREPLUGIN_DOIP_DOIPSERVER_ETHERNET_H_INCLUDED
#define DIA_COREPLUGIN_DOIP_DOIPSERVER_ETHERNET_H_INCLUDED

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
    #include <netinet6/in6.h>
#endif // QNX

#include <unistd.h>
#include <sys/types.h>
#include <netdb.h>
#include <pthread.h>


namespace dia {

namespace doip {

class DoIP_Protocol;
class DoIPServerBase;
class DoIPLocalCfg;
class DoIP_Factory;

class tclEthernetBus
{
   // Must not be copied or assigned to prevent multiple delete calls
   // for pszDeviceName member in destructor.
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
      return poDoIP_Protocol;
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
      return bValidMacAddress;
   }

   virtual uint8_t* pu8GetMacAddress()
   {
      return au8MacAddress;
   }

   virtual const char* pszGetDeviceName()
   {
      return pszDeviceName == NULL ? "" : pszDeviceName;
   }

   virtual void setEnableTickTimer( bool doHandle )
   {
      bHandleTickTimer = doHandle;
   }

   virtual bool isTickTimerEnabled()
   {
      return bHandleTickTimer;
   }

   virtual DoIP_Lock& getLock()         = 0;
   virtual bool bEnterCriticalSection() = 0;
   virtual bool bLeaveCriticalSection() = 0;

   virtual bool bCheckIPAddress();

   virtual bool bIsIPv4Allocated();

   virtual bool bIsListenToAllDevicesRequested()
   {
      return bListenToAllDevices;
   }

protected:

   char*   pszDeviceName;
   uint8_t au8MacAddress[6] {};
   bool    bValidMacAddress { false };

   struct sockaddr_in  IPv4;
   struct sockaddr_in  IPv4_bcast;
   struct sockaddr_in6 IPv6;
   bool                bIPv4allocated { false };
   bool                bIPv6allocated { false };
   bool                bListenToAllDevices { false };

private:
   DoIP_Protocol* poDoIP_Protocol;
   bool           bHandleTickTimer { false };

private:
   static int32_t s32CurrentTime;
};

} // namespace doip

} // namespace dia

#endif // DIA_COREPLUGIN_DOIP_DOIPSERVER_ETHERNET_H_INCLUDED
