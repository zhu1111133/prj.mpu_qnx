/*!
 * \file
 *
 * \brief      Subprocess running in Active Object and providing asyn updates
 *
 * \details    Routine to execute system commands
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_DIA_SUBPROCESS_H_INCLUDED
#define DIA_PLUGIN_ENGINE_DIA_SUBPROCESS_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_ActiveObject.h>
#include <dia_RefCounter.h>

// 3rd library headers

// C++ standard library headers
#include <vector>
#include <algorithm>
#include <atomic>


namespace dia {

namespace engine {

class SubProcess
   : public ukernel::ActiveObject,
     public ukernel::RefCountableImpl
{
public:
   enum class State
   {
      INITIAL,
      RUNNING,
      STOPPING,
      STOPPED,
      DONE,
      KILLED,
   };

   // message to ourself to make sure that we call the listener
   // in the context of the engine-thread
   struct MsgStateChanged
   {
      MsgStateChanged( SubProcess::State f_newState )
         : m_newState( f_newState )
      {
      }

      SubProcess::State m_newState;
   };
   class IListener
   {
public:
      virtual void onSubProcessState( SubProcess::State f_newState ) = 0;
   };

public:
   SubProcess( IListener*                      f_listener,
               std::string const&              f_cmd,
               std::vector<std::string> const& f_args,
               bool                            f_captureStdOut = false,
               bool                            f_captureStdErr = false );

   ~SubProcess() override;

   std::string const& getCommand() const
   {
      return m_cmd;
   }

   std::vector<std::string> const& getArgs() const
   {
      return m_args;
   }

   virtual std::string const& getOutput() const
   {
      return m_output;
   }

   // virtual for mocking
   virtual tDiaResult start();

   virtual int getExitCode() const
   {
      DIA_TR_INF( "m_exitCode=%i", m_exitCode );

      return m_exitCode;
   }

   // kill the subprocess (without further notifications to listener)
   // virtual for mocking
   virtual void kill();

   // virtual for mocking
   virtual void stop();

   tDiaResult onMsg( MsgStateChanged f_msg );

protected:
   void doKill();

   void setState( State f_newState );

   // virtual for ut-hook
   virtual void notifySelf();

   void vThreadEntrypointObject() override;
   virtual int spawnChild();

protected:
   IListener*                   m_listener { nullptr };
   std::string                  m_cmd;
   std::vector<std::string>     m_args;
   bool                         m_captureStdOut { false };
   bool                         m_captureStdErr { false };
   int                          m_exitCode { 0 };
   State                        m_state { State::INITIAL };
   int                          m_pid { 0 };
   std::string                  m_output;
   static constexpr size_t      m_readChunkSize { 4096 };
   static std::atomic<uint32_t> m_createCount;
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_DIA_SUBPROCESS_H_INCLUDED
