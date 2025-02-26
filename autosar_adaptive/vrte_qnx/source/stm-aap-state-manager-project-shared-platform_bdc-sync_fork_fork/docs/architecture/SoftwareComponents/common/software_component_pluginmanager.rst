*************
PluginManager
*************

.. sw_comp:: pluginmanager
    :id: SC_STM_PLUGINMANAGER
    :status: accepted
 
    

        ``pluginmanager`` manages loading and unloading of all (generic AND project-specific) plugins

        **Detailed Design**

        * follow this :ref:`link<common_detailed_design-reference-label>`

.. uml:: ../../SequenceDiagrams/internal/08_04_PluginManager_Usecases.puml

.. des_dec:: Pluginmanager functionality
    :id: DD_STM_PLUGINMANAGER
    :status: accepted
    :relates_to:  SC_STM_PLUGINMANAGER

    This is how :need:`SC_STM_PLUGINMANAGER` works internally

    The ``PluginManager`` can load all STM plugins inside a directory. This is done at startup. Since plugins must be reloaded during VerifyUpdate,
    subsequent calls to `load()` are allowed and will skip already loaded plugins.

    During an update, plugins can be unloaded (e.g. During PrepareUpdate). Since other STM subcomponents might still hold a reference to the plugin,
    the ``PluginManager`` only provides weak pointers which will become invalid when the original object was freed.

    Plugins are loaded in a two step approach:
    1. Every plugin only needs to provide a "plugin_init()" function. This will be called and return the base `CPlugin` object.
    2. When an STM subcomponents wants to use a plugin, it has to cast the plugin object to the correct subclass (e.g. `CIFunctionGroupPlugin`)
       and call `create()` in order to instantiate the actual plugin implementation.

    Plugins have simple version numbers, which are checked during loading to make sure that the plugin is compatible with the STM binary.

    Plugins are separated by ``Server`` (``FGM``, ``CM``, ``EH``, or ``STM``) and by ``Type`` (``StateMachine``, ``ExternalInterfaceDefault`` or ``ExternalInterfaceConfig``).
    There is an additional type which is currently unused: ``Debug``. This type of plugin was meant to add features to the STM that are not used in a productive system.

    Static plugins are not really plugins, because they are not loaded from shared objects but created in the STM binary itself.
    In order to use the same interface as the real plugins, they are also registered in the ``PluginManager`` and therefore called "static plugins".