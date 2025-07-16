/*!
 * \file
 *
 * \brief      Routine Control Class for Executing a Shell Command
 *
 * \details    Routine to Execute a shell command
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ROUTINES_DIA_ROUTINE_CTRL_EXECUTE_SHELL_COMMAND_H_INCLUDED
#define DIA_PLUGIN_ROUTINES_DIA_ROUTINE_CTRL_EXECUTE_SHELL_COMMAND_H_INCLUDED

#include <dia_RoutineCtrlExecuteSystemCommand.h>
#include <cstdio>
#include <dia_File.h>

namespace dia {

namespace routines {

class RoutineCtrlExecuteShellCommand
   : public RoutineCtrlExecuteSystemCommand
{
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( RoutineCtrlExecuteShellCommand );

public:
   RoutineCtrlExecuteShellCommand( std::string const&              f_Name,
                                   uint16_t                        f_Did,
                                   ConfigBits                      f_CfgMask,
                                   std::vector<std::string> const& f_FixedArgs = std::vector<std::string>( ) )
      : ukernel::Object(),
        RoutineCtrlExecuteSystemCommand( f_Name, f_Did, "/bin/sh", f_CfgMask, f_FixedArgs )
   {
      DIA_TR_SCOPE();
   }

   RoutineCtrlExecuteShellCommand() = delete;

   ~RoutineCtrlExecuteShellCommand() override
   {
   }

   tDiaResult evaluateStartParameters( std::vector<uint8_t> const& f_Params, std::vector<std::string>& f_Args ) override;
};

} // namespace routines

} // namespace dia

#endif // DIA_PLUGIN_ROUTINES_DIA_ROUTINE_CTRL_EXECUTE_SHELL_COMMAND_H_INCLUDED
