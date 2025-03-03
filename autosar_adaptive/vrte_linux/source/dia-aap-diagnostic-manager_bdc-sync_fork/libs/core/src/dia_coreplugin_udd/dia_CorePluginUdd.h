/*!
 * \file
 *
 * \brief      Core Plugin: Udd
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_udd
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_UDD_COREPLUGIN_UDD_H_INCLUDED
#define DIA_COREPLUGIN_UDD_COREPLUGIN_UDD_H_INCLUDED

#include <dia_core.h>
#include <dia_Plugin.h>

namespace dia {

namespace udd {

class CorePluginUdd
   : public ukernel::Plugin
{
public:
   CorePluginUdd();

   ~CorePluginUdd() override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;
};

} // namespace udd

} // namespace dia

#endif // DIA_COREPLUGIN_UDD_COREPLUGIN_UDD_H_INCLUDED
