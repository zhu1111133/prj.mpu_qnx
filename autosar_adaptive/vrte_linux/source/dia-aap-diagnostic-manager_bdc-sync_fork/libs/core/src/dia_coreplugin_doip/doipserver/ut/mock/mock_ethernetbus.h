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
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#ifndef MOCK_ETHERNETBUS_H
#define MOCK_ETHERNETBUS_H
#include "gmock/gmock.h"
#include "mock_types.h"


#include "ethernetbus.h"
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
   };
   virtual bool bEnterCriticalSection()
   {
      return true;
   }

   virtual bool bLeaveCriticalSection()
   {
      return true;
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

   ~Mock_tclEthernetBus() override
   {
   };

   MOCK_CONST_METHOD0( vTraceStackDump, void() );

   MOCK_METHOD2( poSetDoIPConfig, DoIP_Protocol * ( DoIPLocalCfg const& /*localCfg */, DoIP_Factory* ) );

   MOCK_METHOD0( poGetDoIPProtocol, DoIP_Protocol * ( ) );

   MOCK_METHOD0( bStart, bool() );
   MOCK_METHOD0( bStop, bool() );
   MOCK_METHOD0( checkIPAssignment, void() );

   MOCK_METHOD3( bRegister, bool (DoIPServerBase* /* poServer */, char const* /* acVIN */, uint8_t /* u8VINlen */) );
   MOCK_METHOD1( bRemove, bool (DoIPServerBase*) );
   MOCK_METHOD1( setEnableTickTimer, void (bool) );
   MOCK_METHOD0( vCommonTimerTick, void() );

   MOCK_METHOD0( bHasValidMacAddress, bool() );
   MOCK_METHOD0( pu8GetMacAddress, uint8_t * ( ) );

   MOCK_METHOD0( bEnterCriticalSection, bool() );
   MOCK_METHOD0( bLeaveCriticalSection, bool() );
   MOCK_METHOD0( bIsIPv4Allocated, bool() );
   MOCK_METHOD0( bIsListenToAllDevicesRequested, bool() );

   virtual DoIP_Lock& getLock()
   {
      DIA_TR_INF( "Mock_tclEthernetBus::getLock()" );

      return mLock;
   }

   Dummy_Lock mLock;
};

} // namespace doip

} // namespace dia

#endif
