/*!
 * \file
 *
 * \brief      Plugin, can be handled by PluginManager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_PLUGIN_H_INCLUDED
#define DIA_UCORE_PLUGIN_H_INCLUDED

// project headers
#include <dia_core.h>
#include <dia_PluginState.h>
#include <dia_ObjectWithUID.h>

// 3rd library headers

// C++ standard library headers
#include <list>
#include <vector>

namespace dia {

namespace ukernel {

// ----------------------------------------------------------------------------------------------------------------- //

//! Plugin class used for new Plugins. Plugin class will be used/handled by PluginManager.
//!
class Plugin
   : public ObjectWithUID
{
   Plugin() = delete;

   Plugin( ObjectWithUID const& f_obj ) = delete;

   Plugin& operator=( ObjectWithUID const& f_obj ) = delete;

public:
   //! Constructor
   //!
   //! \param[in] f_name -- name used for UID generation and Logger identification.
   Plugin( std::string const& f_name );

   ~Plugin() override = default;

   //! This method will check the state of the Plugin.
   //! Will be called by the PluginManager.
   tDiaResult setupCheckBefore();

   //! This method will set the state of the Plugin after setup is done.
   //! Will be called by the PluginManager.
   void setupSetStateAfter();

   //! This method will set the state of the Plugin.
   //! Will be called by the PluginManager.
   //! Shall be overridden by the derived Plugin.
   virtual tDiaResult setup();

   //! This method will check the state of the Plugin.
   //! Will be called by the PluginManager.
   tDiaResult shutdownCheckBefore();

   //! This method will set the state of the Plugin after shutdown is done.
   //! Will be called by the PluginManager.
   void shutdownSetStateAfter();

   //! This method will set the state of the Plugin.
   //! Will be called by the PluginManager.
   //! Shall be overridden by the derived Plugin.
   virtual tDiaResult shutdown();

   //! This method will check the state of the Plugin.
   //! Will be called by the PluginManager.
   tDiaResult installCheckBefore();

   //! This method will set the state of the Plugin after install is done.
   //! Will be called by the PluginManager.
   void installSetStateAfter();

   //! This method will register all factory methods for installation and deinstallation
   tDiaResult installRegisterFactoryMethods();

   //! This method will set the state of the Plugin.
   //! Will be called by the PluginManager
   //! Shall be overridden by the derived Plugin.
   virtual tDiaResult install();

   //! This method will check the state of the Plugin.
   //! Will be called by the PluginManager.
   tDiaResult deinstallCheckBefore();

   //! This method will set the state of the Plugin after deinstall is done.
   //! Will be called by the PluginManager.
   void deinstallSetStateAfter();

   //! This method will set the state of the Plugin.
   //! Will be called by the PluginManager
   //! Shall be overridden by the derived Plugin.
   virtual tDiaResult deinstall();

   //! This method will check the state of the Plugin.
   //! Will be called by the PluginManager.
   tDiaResult activateCheckBefore();

   //! This method will set the state of the Plugin after activate is done.
   //! Will be called by the PluginManager.
   void activateSetStateAfter();

   //! This method will register all factory methods for activation and deactivation
   tDiaResult activateRegisterFactoryMethods();

   //! This method will set the state of the Plugin.
   //! Will be called by the PluginManager
   //! Shall be overridden by the derived Plugin.
   virtual tDiaResult activate();

   //! This method will check the state of the Plugin.
   //! Will be called by the PluginManager.
   tDiaResult deactivateCheckBefore();

   //! This method will set the state of the Plugin after deactivate is done.
   //! Will be called by the PluginManager.
   void deactivateSetStateAfter();

   //! This method will set the state of the Plugin.
   //! Will be called by the PluginManager
   //! Shall be overridden by the derived Plugin.
   virtual tDiaResult deactivate();

   //! Adding dependency of this plugin
   //!
   //! \param[in] f_Dependency -- Name of a single dependency
   void addDependency( std::string const& f_Dependency );

   //! Adding dependency of this plugin
   //!
   //! \param[in] f_Dependency -- A vector with names of dependencies
   void addDependency( std::vector<std::string> const& f_Dependency );

   //! Get all dependencies of this Plugin
   //!
   //! \return all dependencies
   std::list<std::string> const& getDependencies() const;

   //! Does this plugin have dependencies.
   //!
   //! \return true, if this Plugin has dependencies, otherwise false.
   bool hasDependencies() const;

   //! Set dependencies are resolved for this Plugin.
   void setDependenciesToResolved();

   //! Check if the dependencies are resolved
   //!
   //! \return true, if solved, otherwise false.
   bool areDependenciesResolved() const;

//protected:
public:
   virtual tDiaResult setupPlugin();
   virtual tDiaResult installPlugin();
   virtual tDiaResult activatePlugin();
   virtual tDiaResult shutdownPlugin();
   virtual tDiaResult deinstallPlugin();
   virtual tDiaResult deactivatePlugin();

protected:
   //! This method is the factory method for install the plugin
   //! Will be called by the ContextManager
   //! Shall be overridden by the derived Plugin
   virtual tDiaResult factoryMethodInstall( UID f_ctxtId );

   //! This method is the factory method for activate the plugin
   //! Will be called by the ContextManager
   //! Shall be overridden by the derived Plugin
   virtual tDiaResult factoryMethodActivate( UID f_ctxtId );

   //! This method is the factory method for deactivate the plugin
   //! Will be called by the ContextManager
   //! Shall be overridden by the derived Plugin
   virtual tDiaResult factoryMethodDeactivate( UID f_ctxtId );

   //! This method is the factory method for deinstall the plugin
   //! Will be called by the ContextManager
   //! Shall be overridden by the derived Plugin
   virtual tDiaResult factoryMethodDeinstall( UID f_ctxtId );

private:
   std::list<std::string> m_dependencies;                                //!< List of dependencies for this Plugin
   bool                   m_depsResolved { false };                      //!< Flag to identify if for this Plugin all dependencies are resolved or not
   PluginState            m_currentState { PluginState::Uninitialized }; //!< Flag to identify the current state of this Plugin
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_PLUGIN_H_INCLUDED
