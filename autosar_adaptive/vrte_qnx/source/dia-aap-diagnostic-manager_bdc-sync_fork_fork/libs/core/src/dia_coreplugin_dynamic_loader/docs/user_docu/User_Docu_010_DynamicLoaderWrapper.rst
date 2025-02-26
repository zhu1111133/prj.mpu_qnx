..
   @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

Dynamic Loader Wrapper
======================

We support dynamic loading and dynamic linking of our μCore-Plugin libraries. Therefore, each Plugin
library will create a global object during **loading** of the library.


Here you can the mechanism of the registration process during library loading:

   The global object :code:`Dyn_Plugin` is created while the library is loaded by the linker. This can 
   triggered when a program that was linked against a shared object is started or when our 
   :code:`dia::dynamic_loader::DynamicLoaderManager` requests that a shared object be dynamically loaded.


Header-File:

.. code-block:: c++
   
   //! This method can be used for handling the init of this plugin
   //! during loading.
   //!
   //! \return pointer to the entry object of this plugin
   std::shared_ptr<ukernel::PluginEntryObject> makeEntryObject( );

   //! This method will provide manifest information to the plugin 
   //! loader.
   //!
   //! \return pointer to the manifest of this plugin
   std::shared_ptr<ukernel::PluginManifest> makeManifest( );

   // ---------------------------------------------------------------- //

   //! Wrapper used for automation registration of the Plugin
   class Dyn_Plugin
   {
   public:
   //! Constructor
   //! Will register this plugin <b>during library loading</b> into
   //! global maps handled by our dia::ukernel
   Dyn_Plugin( )
   {
         DIA_TR_SCOPE( );
         DIA_TR_INF( "g_PluginName: %s ", g_PluginName );

         dia::ukernel::PluginManager* p_PluginMgr{ dia::ukernel::getInstanceOfPluginManager( ) };

         if ( nullptr != p_PluginMgr )
         {
            // register manifest function for this Plugin during loading this library
            //   we add this Plugin into the global manifest std::map handled by µCore
            p_PluginMgr->registerPlugin( g_PluginName, makeManifest, makeEntryObject );
         }
         else
         {
            DIA_TR_WRN( "dia::ukernel::getInstanceOfPluginManager( ) returned a nullptr." );
         }
      }
   }

   virtual ~Dyn_Plugin( ) noexcept
   {
      DIA_TR_SCOPE( );
   }
   };


CPP-File:

.. code-block:: none

   //! This object is only used for automated registration of this plugin.
   //! Inside the constructor of this object we
   //! will add this plugin into the global factory array (entryObject and
   //! manifest handler)
   Dyn_Plugin o_Proxy;

   //! Name of the Library which will be registered during loading this
   //! library if we link this library or for DynamicLoader-Plugin
   //! \attention The name of the Plugin MUST be unique
   constexpr char g_PluginName[]{ "myPlugin" };
   //! Filename of the Library
   constexpr char g_LibDiagExtensionsName[]{ "libmyPlugin.so" };

   // --------------------------------------------------------------------------------------------- //

   std::shared_ptr<dia::ukernel::PluginEntryObject> g_LibDiagExtensionsPluginEntryObjPtr{ nullptr };
   std::shared_ptr<dia::ukernel::PluginManifest>    g_LibDiagExtensionsPluginManifestPtr{ nullptr };

   // --------------------------------------------------------------------------------------------- //

   std::shared_ptr<dia::ukernel::PluginManifest> makeManifest( )
   {
      DIA_TR_SCOPE( );

      if ( nullptr == g_LibDiagExtensionsPluginManifestPtr )
      {
         const std::vector<std::string> plugin_libName{ g_LibDiagExtensionsName };
         const std::string              plugin_version{ "0.0.1" };
         const std::vector<std::string> plugin_dependencies{ "myDependencyPlugin1" };

         // create Manifest for Plugin
         g_LibDiagExtensionsPluginManifestPtr =
               std::make_shared<dia::ukernel::PluginManifest>( g_PluginName, plugin_libName, plugin_version,
               plugin_dependencies );
      }
      else
      {
         DIA_TR_WRN( "g_LibDiagExtensionsPluginManifestPtr is not a nullptr!" );
      }

      return g_LibDiagExtensionsPluginManifestPtr;
   }

   // ------------------------------------------------------------------------------------------ //

   std::shared_ptr<dia::ukernel::PluginEntryObject> makeEntryObject( )
   {
      DIA_TR_SCOPE( );

      if ( nullptr == g_LibDiagExtensionsPluginEntryObjPtr )
      {
         g_LibDiagExtensionsPluginEntryObjPtr =
            std::make_shared<dia::ukernel::PluginEntryObject>( g_LibDiagExtensionsName );

         if ( nullptr == g_LibDiagExtensionsPluginEntryObjPtr )
         {
            DIA_TR_WRN( "std::make_shared failed for g_LibDiagExtensionsPluginEntryObjPtr!" );
         }
         else
         {
            DIA_TR_INF( "g_LibDiagExtensionsPluginEntryObjPtr created." );
            g_LibDiagExtensionsPluginEntryObjPtr->m_pPlugin = std::make_unique<myPlugin>( );
         }
      }
      else
      {
         DIA_TR_WRN( "g_LibDiagExtensionsPluginEntryObjPtr is not a nullptr!" );
      }

      return g_LibDiagExtensionsPluginEntryObjPtr;
   }

   // ------------------------------------------------------------------------------------------ //
