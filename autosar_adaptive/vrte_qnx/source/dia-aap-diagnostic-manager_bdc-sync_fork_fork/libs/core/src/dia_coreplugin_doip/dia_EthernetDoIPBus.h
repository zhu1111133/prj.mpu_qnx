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
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DOIP_DIA_ETHERNETDOIPBUS_H_INCLUDED
#define DIA_PLUGIN_DOIP_DIA_ETHERNETDOIPBUS_H_INCLUDED

// project headers
#include <doipserver/DoIP_EthernetBus.h>
#include "doipserver/DoIP_Lock.h"
#include <dia_Lock.h>
#include <dia_CentralLock.h>

namespace dia {

namespace doip {

class EthernetDoIPBus
   : public tclEthernetBus
{
public:
   EthernetDoIPBus( uint8_t u8Number, char const* device, ukernel::Lock& lock );

   EthernetDoIPBus( uint8_t u8Number, sockaddr_in rAddr, ukernel::Lock& lock );

   ~EthernetDoIPBus() override
   {
   }

   void shutdown() override;
   bool bStart() override;
   bool bStop() override;

   virtual DoIP_Lock& getLock() override
   {
      return m_doipLock;
   }

protected:
   bool bEnterCriticalSection() override;
   bool bLeaveCriticalSection() override;

private:
   CentralLock m_doipLock;
};

} // namespace doip

} // namespace dia

#endif // DIA_PLUGIN_DOIP_DIA_ETHERNETDOIPBUS_H_INCLUDED
