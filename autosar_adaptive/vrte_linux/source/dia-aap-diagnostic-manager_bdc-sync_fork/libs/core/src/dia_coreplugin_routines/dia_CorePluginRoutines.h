/*!
 * \file
 *
 * \brief      Routines Base Class
 *
 * \details    Routines Base Class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines
 *
 * \copyright  (c) 2018-2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGINROUTINES_COREPLUGINROUTINES_H_INCLUDED
#define DIA_COREPLUGINROUTINES_COREPLUGINROUTINES_H_INCLUDED

#include <dia_core.h>
#include <dia_Plugin.h>

namespace dia {

namespace routines {

class RoutineCtrlManager;

class CorePluginRoutines
   : public ukernel::Plugin
{
public:
   CorePluginRoutines();

   ~CorePluginRoutines() override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;

protected:
   tDiaResult factoryMethodInstall( UID f_uid ) override;
   tDiaResult factoryMethodActivate( UID f_uid ) override;

private:
   RoutineCtrlManager* mpRoutineMgr { nullptr };
};

} // namespace routines

} // namespace dia

#endif // DIA_COREPLUGINROUTINES_COREPLUGINROUTINES_H_INCLUDED
