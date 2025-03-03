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
// project headers
#include <dia_core.h>
#include <dia_Plugin.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace routines {

class RoutineCtrlManager;

class CorePluginRoutines
   : public ukernel::Plugin
{
public:
   CorePluginRoutines( std::string const f_name );

   ~CorePluginRoutines() override;

   tDiaResult setup() override;
   tDiaResult shutdown() override;

protected:
   tDiaResult factoryMethodInstall( UID f_ctxtId ) override;
   tDiaResult factoryMethodActivate( UID f_ctxtId ) override;

private:
   RoutineCtrlManager* mpRoutineMgr { nullptr };
};

} // namespace routines

} // namespace dia

#endif // DIA_COREPLUGINROUTINES_COREPLUGINROUTINES_H_INCLUDED
