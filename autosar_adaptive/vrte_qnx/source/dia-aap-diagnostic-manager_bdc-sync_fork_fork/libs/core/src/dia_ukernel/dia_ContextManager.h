/*!
 * \file
 *
 * \brief      ContextManager Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_CONTEXT_MANAGER_H_INCLUDED
#define DIA_UCORE_CONTEXT_MANAGER_H_INCLUDED
// project headers
#include <dia_ContextManagerTypes.h>
#include <dia_ObjectWithUID.h>
#include <dia_error.h>
#include <dia_Configuration.h>
#include <dia_ContextManagerFSM.h>
#include <dia_Singleton.h>

// 3rd library headers

// C++ standard library headers
#include <map>
#include <list>
#include <functional>
#include <memory>

namespace dia {

namespace ukernel {

using FactoryMethod_t = std::pair<UID, std::function<tDiaResult ( UID f_uid )>>;

/**
 * @brief The ContextManager maintains a collection of contexts. It has the responsibility to support
 *        addition, removal and an update of contexts. Update means that an existing context is removed
 *        and afterwards recreated.
 *        ContextManager should not know about any concrete information of object (e.g. the concrete type)
 *        to not introduce any dependencies. So we should not use methods that assume the existence of
 *        certain objects to have a generic solution.
 *
 */
class ContextManager
   : public dia_ContextManagerFSM::FsmBehaviour,
     public Singleton<ContextManager>
{
   //! Singleton can create this Manager
   friend Singleton;

public:

   //! creates a context
   tDiaResult createContext
   (
      std::string const&      f_name,
      loadFunction_t const&   f_loadFunction_fp,
      removeFunction_t const& f_removeFunction_fp,
      UID&                    f_ctxtId
   );

   //! removes the context with the UID f_ctxtId in case that it exists in the context repo
   tDiaResult removeContext( UID f_ctxtId );

   // \todo What to update here ?
   tDiaResult updateContext( UID f_ctxtId );

   //! query method for the context from context repo with the UID f_ctxtId
   std::shared_ptr<Context> queryContext( UID f_ctxtId );

   //! register factory method (install) for the uid which will be derived from the plugin/adapter name (f_name)
   //! inside this method
   tDiaResult registerFactoryMethodInstall( std::string const& f_name, std::function<tDiaResult (UID f_ctxtId)> const& f_factoryMethod_fp );

   //! register factory method (activate) for the uid which will be derived from the plugin/adapter name (f_name)
   //! inside this method
   tDiaResult registerFactoryMethodActivate( std::string const& f_name, std::function<tDiaResult (UID f_ctxtId)> const& f_factoryMethod_fp );

   //! register factory method (deinstall) for the uid which will be derived from the plugin/adapter name (f_name)
   //! inside this method
   tDiaResult registerFactoryMethodDeinstall( std::string const& f_name, std::function<tDiaResult (UID f_ctxtId)> const& f_factoryMethod_fp );

   //! register factory method (deactivate) for the uid which will be derived from the plugin/adapter name (f_name)
   //! inside this method
   tDiaResult registerFactoryMethodDeactivate( std::string const& f_name, std::function<tDiaResult (UID f_ctxtId)> const& f_factoryMethod_fp );

   virtual tDiaResult setup();
   virtual tDiaResult tearDown();

   // FSM
   void vFsmResetErrorCode( void* ) override;
   void vFsmInstall( void* ) override;
   void vFsmActivate( void* ) override;
   void vFsmDeactivate( void* ) override;
   void vFsmDeinstall( void* ) override;
   void vFsmHandleError( void* ) override;

   virtual tDiaResult getErrorStatus() const
   {
      return m_errorStatus;
   }

   tDiaResult activate();
   tDiaResult deactivate();
   tDiaResult install();
   tDiaResult deinstall();

protected:
   //! constructor
   ContextManager();

   //! destructor
   ~ContextManager() override;

   //! Execute the factory methods in f_factoryMethods. After execution, 
   //! clear the f_factoryMethods vector
   //! In case of an error the m_errorStatus will be set to failed.
   //!
   //! \retval DIA_SUCCESS -- alwayse
   tDiaResult performFactoryMethods( std::vector<FactoryMethod_t>& f_factoryMethods );

   //! repository for context elements
   std::map<UID, std::shared_ptr<Context>> m_contextRepo {};

private:
   //! this method is used to stimulate the FSM with events
   virtual tDiaResult acceptEvent( dia_ContextManagerFSM::FsmEvent f_event, void* f_arg_p = nullptr ) const;

   tDiaResult m_errorStatus { DIA_E_NO_ERROR };

   //! pointer to the state FSM
   std::unique_ptr<dia_ContextManagerFSM::Fsm> m_fsm_p { nullptr };

   //! vector of registered factory methods for install phase
   std::vector<FactoryMethod_t> m_factoryMethodsInstall {};

   //! vector of registered factory methods for activate phase
   std::vector<FactoryMethod_t> m_factoryMethodsActivate {};

   //! vector of registered factory methods for deactivate phase
   std::vector<FactoryMethod_t> m_factoryMethodsDeactivate {};

   //! vector of registered factory methods for deinstall phase
   std::vector<FactoryMethod_t> m_factoryMethodsDeinstall {};
};

ContextManager* getInstanceOfContextManager();
void releaseInstanceOfContextManager();

using t_ContextManagerFP = ContextManager * ( * ) ();
using t_voidFP           = void ( * ) ();

extern t_ContextManagerFP g_getInstanceOfContextManagerFP;
extern t_voidFP           g_releaseInstanceOfContextManagerFP;

void setContextManagerFunctionPointers
(
   t_ContextManagerFP getInstanceOfContextManager,
   t_voidFP           releaseInstanceOfContextManager
);

} // ukernel

} // namespace
#endif // DIA_UCORE_CONTEXT_MANAGER_H_INCLUDED
