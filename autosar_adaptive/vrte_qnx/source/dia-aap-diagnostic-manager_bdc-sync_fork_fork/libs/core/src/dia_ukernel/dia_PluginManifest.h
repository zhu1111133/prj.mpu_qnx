/*!
 * \file
 *
 * \brief      Base Classes for Dynamic Loading of Plugins, Configuration and Manifest
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_PLUGIN_MANIFEST_H_INCLUDED
#define DIA_UCORE_PLUGIN_MANIFEST_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_Plugin.h>

// 3rd library headers

// C++ standard library headers
#include <functional>
#include <memory> // for shared pointer


// dmdm: Commented out, will be used later
// currently not used, will be added later if we support version and conditional loading
// #include <common/framework/application/dia_VersionInfo.h>
// #include <common/framework/dynamicloader/dia_DynamicLoaderCondition.h>

constexpr uint32_t DIA_C_U32_DYNLOAD_LAZY { 0x00000001U };
constexpr uint32_t DIA_C_U32_DYNLOAD_NOW { 0x00000002U };
constexpr uint32_t DIA_C_U32_DYNLOAD_GLOBAL { 0x00000004U };
constexpr uint32_t DIA_C_U32_DYNLOAD_LOCAL { 0x00000008U };
constexpr uint32_t DIA_C_U32_DYNLOAD_NO_DELETE { 0x00000010U };
constexpr uint32_t DIA_C_U32_DYNLOAD_NO_LOAD { 0x00000020U };
constexpr uint32_t DIA_C_U32_DYNLOAD_DEEPBIND { 0x00000040U };

// TODO: This will be set via configuration file later. Currently we are using DIA_C_U32_DYNLOAD_NOW for all loaded libs
// One of the following two values must be included in flag:
// RTLD_LAZY
//    Perform lazy binding. Only resolve symbols as the code that references them is executed. If the symbol is never referenced, then it is never
//    resolved. (Lazy binding is only performed for function references; references to variables are always immediately bound when the library is
//    loaded.)
// RTLD_NOW
//    If this value is specified, or the environment variable LD_BIND_NOW is set to a nonempty string, all undefined symbols in the library are
//    resolved before dlopen() returns. If this cannot be done, an error is returned.
// Zero or more of the following values may also be ORed in flag:
// RTLD_GLOBAL
//    The symbols defined by this library will be made available for symbol resolution of subsequently loaded libraries.
// RTLD_LOCAL
//    This is the converse of RTLD_GLOBAL, and the default if neither flag is specified. Symbols defined in this library are not made available to
//    resolve references in subsequently loaded libraries.
// RTLD_NODELETE (since glibc 2.2)
//    Do not unload the library during dlclose(). Consequently, the library's static variables are not reinitialized if the library is reloaded with
//    dlopen() at a later time. This flag is not specified in POSIX.1-2001.
// RTLD_NOLOAD (since glibc 2.2)

namespace dia {

namespace ukernel {

//! Dynamic loading plugin manifest
//!
class PluginManifest
{
protected:
   //! Default copy constructor
   PluginManifest( const PluginManifest& obj ) = default;

   //! Deprecated assignment operator (no implementation)
   PluginManifest& operator =( const PluginManifest& obj ) = delete;

public:
   static std::shared_ptr<PluginManifest> createPluginManifest( std::string const& f_Name, std::vector<std::string> const& f_LibNames, std::string const& f_Version,
                                                                std::vector<std::string> const& f_Dependencies = std::vector<std::string>( ) );
   static void setCreatorHook( std::function<std::shared_ptr<PluginManifest>( std::string const&, std::vector<std::string> const&, std::string const&,
                                                                              std::vector<std::string> const& )> );
   static void removeCreatorHook();

   //!  Construct a new Dynamic Loader Configuration object
   //!
   //! \param[in] f_Name     -- Name of the dynamic Plugin
   //! \param[in] f_LibNames -- Libraries for this Plugin (currently not used)
   //! \param[in] f_Version  -- Version of this Plugin
   //! \param[in] f_Dependencies -- List of used/needed Plugin(s) which have to be installed/activated before this Plugin.
   //!
   PluginManifest( std::string const f_Name, std::vector<std::string> const& f_LibNames, std::string const& f_Version,
                   std::vector<std::string> const& f_Dependencies = std::vector<std::string>( ) );

   //! Destroy the Dynamic Loader Configuration object
   virtual ~PluginManifest() noexcept;

   //! Getter for version of this Plugin
   //!
   //! \return version string
   std::string const& getVersion() const
   {
      return m_Version;
   }

   //! Getter for version of this Plugin
   //!
   //! \return name of this Plugin
   std::string const& getName() const
   {
      return m_Name;
   }

   //! Getter for libraries of this Plugin
   //!
   //! \return vector of library names
   std::vector<std::string> const& getLibNames() const
   {
      return m_LibNames;
   }

   //! Getter for dependencies of this Plugin
   //!
   //! \return vector of library names
   std::vector<std::string> const& getDependency() const
   {
      return m_Dependencies;
   }

private:
   std::string const              m_Name;         //!< Name of this plugin
   std::vector<std::string> const m_LibNames;     //!< Name of the shared libraries for this plugin
   std::string const              m_Version;      //!< Version of this plugin
   std::vector<std::string> const m_Dependencies; //!< Dependencies of this plugin

   static std::function<std::shared_ptr<PluginManifest>( std::string const&, std::vector<std::string> const&, std::string const&,
                                                         std::vector<std::string> const& )> m_factoryMethod;
};

//! Dynamic loading plugin access point
//!
//!
class PluginEntryObject
{
protected:
   //! Deprecated copy constructor (no implementation)
   PluginEntryObject( const PluginEntryObject& obj ) = delete;

   //! Deprecated assignment operator (no implementation)
   PluginEntryObject& operator =( const PluginEntryObject& obj ) = delete;

public:
   static std::shared_ptr<PluginEntryObject> createPluginEntryObject( std::string const& f_Name );
   static void setCreatorHook( std::function<std::shared_ptr<PluginEntryObject>( std::string const& )> );
   static void removeCreatorHook();

   //! Construct a new Dynamic Loader Module Manifest object
   //!
   //!
   PluginEntryObject();

   //! Construct a new Dynamic Loader Module Manifest object
   //!
   //! \param[in] f_Name -- Name of the shared Library
   //!
   PluginEntryObject( std::string const& f_Name );

   //! Construct a new Dynamic Loader Module Manifest object
   //!
   //! \param f_Name[in] -- Name of the shared Library
   //!
   PluginEntryObject( char const* f_Name );

   //! Destructor
   virtual ~PluginEntryObject() noexcept;

   //! Get Name of the corresponding shared library file including Path
   const std::string& getFileName() const
   {
      return m_FileName;
   }

   // void setFileName ( const char* filename ) { m_fileName = filename; }

   //! Set the Name of shared library
   //!
   //! \param f_FileName[in] -- Name of the shared Library
   //!
   void setFileName( std::string const& f_FileName )
   {
      m_FileName = f_FileName;
   }

   //! Get the Loader Flag used for loading shared library
   //!
   //! \return uint32_t -- Loading Flags
   //!
   uint32_t getLoaderFlags() const
   {
      return m_LoaderFlags;
   }

   //! Set the Loader Flags used for loading shared library
   //!
   //! \param[in] f_LoaderFlags -- Flag for loading shared library
   void setLoaderFlags( uint32_t const f_LoaderFlags )
   {
      m_LoaderFlags = f_LoaderFlags;
   }

   // dmdm: Commented out, will be used later
   // const VersionInfo& getRequestedVersion ( void ) const { return mRequestedVersion; }
   // void setVersionInfo ( const VersionInfo& version ) { mRequestedVersion = version; }

   // dmdm: Commented out, will be used later
   // //! Add a new item to the item repository
   // tDiaResult addItem( const std::shared_ptr<DynamicLoaderItem>& f_Item );

   // dmdm: Commented out, will be used later
   // //! Get information about all items provided by the dynamic module
   // const std::map<dia::UID, std::map<std::shared_ptr<DynamicLoaderItem>, std::shared_ptr<DynamicLoaderItem>>> getItems( ) const { return m_ItemRep;
   // }

   // dmdm: Commented out, will be used later
   // //! Provide information about the item provided by the dynamic module associated with the given UID
   // //!
   // //! \param[in] f_uid -- ID which will be used to search Item Map
   // //!
   // //! \return
   // //!
   // const std::map<std::shared_ptr<DynamicLoaderItem>, std::shared_ptr<DynamicLoaderItem>>* getItems( const dia::UID f_UID ) const;

   //! Get the Plugin object
   //!
   //! \return unique pointer to the plugin
   //!
   std::unique_ptr<ukernel::Plugin> getPlugin()
   {
      return std::move( m_pPlugin );
   };

   std::unique_ptr<ukernel::Plugin> m_pPlugin { nullptr };

protected:
   //! shared library filename including path
   std::string m_FileName;
   //! flags to configure loader behaviour
   uint32_t m_LoaderFlags { DIA_C_U32_DYNLOAD_NOW };
   //! requested version info of the diagnosis core
   // VersionInfo mRequestedVersion;

   // dmdm: Commented out, will be used later
   // //! repository of items provided by the dynamic module
   // std::map<dia::UID, std::map<std::shared_ptr<DynamicLoaderItem>, std::shared_ptr<DynamicLoaderItem>>> m_ItemRep;

   static std::function<std::shared_ptr<PluginEntryObject>( std::string const& )> m_factoryMethod;
};

} // namespace ukernel

} // namespace dia

/*
   // This is an example of an Manifest file. We think about supporting Manifest files also. Therefore, i left this example in the code.


   <diagnosis_manifest name="unittest_diagextensions" type="dynamic_library">
   <manifest_info>
      <manifest_version major=1 minor=0 path=0 />
      <core_version major=1 minor=0 path=0 />
   </manifest_info>

   <dynload_conditions>
      <dynload_condition name="DIA_DYNLOAD_COND_RUNLEVEL_1 />
      <dynload_condition name="DIA_DYNLOAD_COND_RUNLEVEL_2 />
      <dynload_condition name="DIA_DYNLOAD_COND_NORMAL_STATE />
      <dynload_condition name="DIA_DYNLOAD_COND_SESSION_CHANGE" value="0x60" />
      <dynload_condition name="DIA_DYNLOAD_ON_DEMAND" />
   </dynload_conditions>

   <content>
      <sessions type="DIA_DYNLOAD_MODULE_SESSIONS">
         <session name="production2" id="0x62" engine="DIA_NAME_ENGINE_PRODUCTION_UDS">
            <description>Session "production2" is a session that is assumed to be not part of a normal delivery</description>
         </session>
      </sessions>

      <security_levels type="DIA_DYNLOAD_MODULE_SECURITY_LEVELS">
         <security_level name="myseclevel" seed_id="0x62" key_id="0x63">
            <description>Security level "myseclevel" is assumed to be not part of a normal delivery</description>
         </security_level>
      </security_levels>

      <services type="DIA_DYNLOAD_MODULE_SERVICES" />
         <service sid="0x22" did="0x0815" didlen=2 runlevel=1>
            <sessions>
               <session name="production2"</session>
            </sessions>
            <
      </services>

      <modules type="DIA_DYNLOAD_MODULE_SYSTEM_ADAPTER" />
      <modules type="DIA_DYNLOAD_MODULE_ENGINE" />
      <modules type="DIA_DYNLOAD_MODULE_TEST" />
      <modules type="DIA_DYNLOAD_MODULE_SECURITY" />
   </content>
   </diagnosis_manifest type="dynamic_library">
 */

#endif // DIA_UCORE_PLUGIN_MANIFEST_H_INCLUDED
