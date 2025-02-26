/*!
 * \file
 *
 * \brief      Core Plugin: DoIP Stack
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_DOIP_DOIP_STACK_H_INCLUDED
#define DIA_COREPLUGIN_DOIP_DOIP_STACK_H_INCLUDED

// project headers
#include <dia_core.h>
#include "dia_DoIP.h"

// 3rd library headers

// C++ standard library headers

namespace dia {

namespace doip {

class DoIPStack
{
public:
   DoIPStack();

   virtual ~DoIPStack();

   tDiaResult setup( DoIPCfg const& f_Cfg );
   tDiaResult setup( DoIPConfig const& f_Cfg );
   tDiaResult shutdown();

   tDiaResult install();
   tDiaResult deinstall();

   tDiaResult activate();
   tDiaResult deactivate();

protected:
   DoIP* m_Server;
};

} // namespace doip

} // namespace dia

#endif // DIA_COREPLUGIN_DOIP_DOIP_STACK_H_INCLUDED
