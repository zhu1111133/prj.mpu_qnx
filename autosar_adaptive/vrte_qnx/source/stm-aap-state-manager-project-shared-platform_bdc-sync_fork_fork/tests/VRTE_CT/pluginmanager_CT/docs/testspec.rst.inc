.. test_spec:: load_oneLibraryWithoutInit_onlyOnePlugin
   :id: TS_COMPONENT_PLUGINMANAGER_LOAD_ONELIBRARYWITHOUTINIT_ONLYONEPLUGIN
   :status: accepted
   :tags: test_req_based, test_equi_class
   :tests: SC_STM_PLUGINMANAGER,
           SC_STM_LOGGING, 
           SWS_SM_00001


   **Test Design**

      | This test checks behaviour of PluginManager depending on Plugin structure
      | Following two plugins are in the plugin folder: One has the required function "plugin_init" and the other one has not.
      | Expected result:  loading of plugin without plugin_init() is rejected and not no previously found symbol is returned

   **Test Details**

   .. uml::

        box StateManagement #LightBlue
        participant Test
        participant PluginManager
        end box
        participant POSIX

 
        group Test execution
        Test -> PluginManager: load(<dir>)
 
        activate PluginManager 
        PluginManager -> POSIX: dlopen("librb-sm-plugin-withinit.so")
        activate POSIX
        return good_plugin

        PluginManager -> POSIX: dlsym(good_plugin, "plugin_init")
        activate POSIX
        return function_ptr

        PluginManager -> POSIX: dlopen("librb-sm-plugin-withoutinit.so")
        activate POSIX
        return bad_plugin

        PluginManager -> POSIX: dlsym(bad_plugin, "plugin_init")
        activate POSIX
        return nullptr
        return

        Test -> PluginManager: getAll()
        activate PluginManager
        return [good_plugin]
        end group
