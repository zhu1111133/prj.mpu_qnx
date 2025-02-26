/*!
 * \file
 *
 * \brief      Routine Control Class for Executing System Commands
 *
 * \details    Routine to execute system commands
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ROUTINES_DIA_ROUTINE_CTRL_EXECUTE_SYSTEM_COMMAND_H_INCLUDED
#define DIA_PLUGIN_ROUTINES_DIA_ROUTINE_CTRL_EXECUTE_SYSTEM_COMMAND_H_INCLUDED

#include <dia_Routine.h>
#include <dia_SubProcess.h>

namespace dia {

namespace routines {

class RoutineCtrlExecuteSystemCommand
   : public Routine,
     public engine::SubProcess::IListener
{
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( RoutineCtrlExecuteSystemCommand );

public:
   enum class ConfigBits
   {
      CFG_DEFAULT                  = 0,
      CFG_PARAMS_SUPPORTED         = 0x01, //!< additional uds-payload will be added to system-call
      CFG_REQUEST_RESULT_SUPPORTED = 0x02, //!< routine supports REQUEST_RESULT
      CFG_STOP_SUPPORTED           = 0x04, //!< routine supports STOP
      CFG_CAPTURE_STDOUT           = 0x08, //!< stdout of system-call will be added to routine-result
      CFG_CAPTURE_STDERR           = 0x10, //!< stderr of system-call will be added to routine-result
      CFG_HIDE_EXIT_CODE           = 0x20, //!< exit-code of system-call will not be added to routine-result
      CFG_EXIT_CODE_TO_STATUS_NOK  = 0x40  //!< exit-code != 0 of system-call will lead to COMPLETED_NOT_OK
   };

   static bool getConfig( ConfigBits f_CfgBit, ConfigBits f_CfgMask )
   {
      return ( static_cast<uint32_t>( f_CfgBit ) & static_cast<uint32_t>( f_CfgMask ) ) != 0;
   }

   bool getConfig( ConfigBits f_CfgBit )
   {
      return getConfig( f_CfgBit, m_cfgMask );
   }

   static RoutineType getRoutineType( ConfigBits f_CfgMask )
   {
      RoutineType retValue { RoutineType::UNKNOWN };

      if( getConfig( ConfigBits::CFG_REQUEST_RESULT_SUPPORTED, f_CfgMask ) )
      {
         DIA_TR_INF( "LONG (REQUEST_RESULT_SUPPORTED)" );

         retValue = RoutineType::LONG_TERM;
      }
      else if( getConfig( ConfigBits::CFG_STOP_SUPPORTED, f_CfgMask ) )
      {
         DIA_TR_INF( "LONG (STOP_SUPPORTED)" );

         retValue = RoutineType::LONG_TERM;
      }
      else
      {
         DIA_TR_INF( "SHORT" );

         retValue = RoutineType::SHORT_TERM;
      }

      return retValue;
   }

   enum State
   {
      STARTING,    //!< wait for state running form subprocess
      STARTED,     //!< wait for request result to confirm start of routinge
      RUNNING,     //!< subprocess is running
      STOPPING,    //!< wait for subprocess to be stopped
      STOPPED_PRE, //!< subprocess is stopped, but result is not sent
      STOPPED,     //!< subprocess is stopped
      DONE,        //!< subprocess has ended normally
      NOTRUN,      //!< routine has never run
   };

   static char const* stateToString( State f_State );
   void setState( State f_newState );

   // SubProcess is active object.
   // In thread-function the child-process is spawned.

public:
   RoutineCtrlExecuteSystemCommand( std::string const&              f_Name,
                                    uint16_t const                  f_UdsID,
                                    const std::string&              f_CmdName,
                                    ConfigBits                      f_CfgMask   = ConfigBits::CFG_DEFAULT,
                                    std::vector<std::string> const& f_FixedArgs = std::vector<std::string>( ) );


   RoutineCtrlExecuteSystemCommand( std::string const& f_Name,
                                    uint16_t const     f_UdsID,
                                    const std::string& f_CmdName,
                                    RoutineType        f_RoutineType = RoutineType::SHORT_TERM );

   RoutineCtrlExecuteSystemCommand() = delete;

   ~RoutineCtrlExecuteSystemCommand() override;

   State getState() const
   {
      return m_state;
   }

   //! start the specified routine
   tDiaResult start( std::vector<uint8_t>& f_Params, uint8_t f_TimerValue = DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE ) override;
   tDiaResult stop( std::vector<uint8_t>& f_Params ) override;

   //! return control back to the ECU for the specified signal
   tDiaResult requestResult( std::vector<uint8_t>& f_Results ) override;

   void vOnServiceTimeout() override
   {
      DIA_TR_SCOPE();
      vInitialize();
   }

   void onSubProcessState( engine::SubProcess::State f_newState ) override; // Subprocess::IListener

   void setCommand( const std::string& f_CmdName )
   {
      m_commandName = f_CmdName;
   }

protected:
   //! setup (create objects,...)
   tDiaResult setup() override;

   //! tear down (destroy objects,...)
   //lint -sem(dia::RoutineCtrlExecuteSystemCommand::tearDown,cleanup)
   virtual tDiaResult tearDown();

   //! initialize the routine before we start processing
   void vInitialize() override;

   //! evaluate the parameters passed to this start routine method
   virtual tDiaResult evaluateStartParameters( std::vector<uint8_t> const& f_Params, std::vector<std::string>& f_Args );

   //! evaluate the exit code, fill answer (without RoutineStatus)
   virtual RoutineStatus evaluateCommandResponse( std::vector<uint8_t>& f_Results );

   // stop the system-command, assumes the params is empty, otherwise method has to be
   // overwritten
   virtual tDiaResult stopSystemCommand( std::vector<uint8_t>& f_Params );

   virtual int getExitCode();
   void onSubProcessRunning();
   void onSubProcessDone();
   void onSubProcessStopped();


   // hooks for unit-testing
   virtual void createSubProcess( std::string const& f_CommandName, std::vector<std::string> const& f_Args, bool f_CaptureStdOut, bool f_CaptureStdErr );
   virtual void deleteSubProcess();

   virtual void notifyManager();

   void stringTail( std::string& f_Str, size_t f_MaxLen );

   //! Get a default result elements depending on the configuration. It is possible to suppress the exit code.
   //!
   //! \param[out] f_Results -- Output result (with exit code or not, depending on configuration)
   virtual void getDefaultResult( std::vector<uint8_t>& f_Results );

protected:
   std::string         m_commandName;
   engine::SubProcess* m_subProcess { nullptr };

   ConfigBits const         m_cfgMask;
   std::vector<std::string> m_fixedArgs;
   State                    m_state;

   // max respone-len:
   // limit of ISO-TP: 4095 bytes
   // fixed content: SID (1 Byte), routine-type (1 Byte), routine-ID (2Byte), routine-status (1 byte) shell-exit-code (1 Byte) -> 6 byte.
   size_t const m_MaxOutputLen { 4089 }; // 4095 - 6
};

inline RoutineCtrlExecuteSystemCommand::ConfigBits operator |( RoutineCtrlExecuteSystemCommand::ConfigBits lhs, RoutineCtrlExecuteSystemCommand::ConfigBits rhs )
{
   return static_cast<RoutineCtrlExecuteSystemCommand::ConfigBits>
          (
      static_cast<std::underlying_type<RoutineCtrlExecuteSystemCommand::ConfigBits>::type>( lhs )
      | static_cast<std::underlying_type<RoutineCtrlExecuteSystemCommand::ConfigBits>::type>( rhs )
          );
}

} // namespace routines

} // namespace dia

#endif // DIA_PLUGIN_ROUTINES_DIA_ROUTINE_CTRL_EXECUTE_SYSTEM_COMMAND_H_INCLUDED
