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
#ifndef DIA_PLUGIN_DOIP_DIA_CENTRALLOCK_H_INCLUDED
#define DIA_PLUGIN_DOIP_DIA_CENTRALLOCK_H_INCLUDED

// project headers
#include "doipserver/DoIP_Lock.h"
#include <dia_Lock.h>

namespace dia {

namespace doip {

/*
 * We have to derive our eth-implementation from tclEthernetBus, since methods for locking are pure virtual.
 * We use standard locking of fc_diagnosis
 */

class CentralLock
   : public DoIP_Lock
{
public:
   CentralLock( ukernel::Lock& f_lock )
      : DoIP_Lock(),
        m_diaLock( f_lock )
   {
   }

   bool lock() override
   {
      return( DIA_SUCCESS == m_diaLock.lock() );
   }

   bool unlock() override
   {
      return( DIA_SUCCESS == m_diaLock.unlock() );
   }

   bool amIOwner() override
   {
      return m_diaLock.amIOwner();
   }

private:
   ukernel::Lock& m_diaLock;
};

} // namespace doip

} // namespace dia

#endif // DIA_PLUGIN_DOIP_DIA_CENTRALLOCK_H_INCLUDED
