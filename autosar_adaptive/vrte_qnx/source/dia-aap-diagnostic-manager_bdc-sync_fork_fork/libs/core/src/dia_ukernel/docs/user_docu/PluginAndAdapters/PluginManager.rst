..
   (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
   ============== -- H1
   -------------- -- H2
   ~~~~~~~~~~~~~~ -- H3
   ^^^^^^^^^^^^^^ -- H4

=====================================
µCore - Adapter and Plugin Management
=====================================

.. uml:: ../../model/AdapterManager/static_structure_adapter_manager.plantuml
   :caption: Static view of Adapter Management.

.. uml:: ../../model/PluginManager/static_structure_plugin_management.plantuml
   :caption: Static view of Plugin Management.

µCore - Adapter Manager
=======================

The AdapterManager will handle all Adapters added via linking or dynamic loading. Between Adapters
shall no dependencies exist. With Adapters we can adapt the µCore to different OSes, hardware or external
applications.

.. uml:: ../../model/AdapterManager/sequence_AdapterManager_InitDeinit.plantuml
   :caption: µCore Adapter Manager Startup and Shutdown Sequence Diagram

.. doxygenclass:: dia::ukernel::AdapterManager
   :protected-members:
   :members:
   :undoc-members:


µCore - Plugin Manager
======================

The PluginManager will handle all Plugins added via linking or dynamic loading. The Manager will
try to resolve dependencies and will adjust the loading order of the Plugins to fulfill the
dependencies for each Plugin. If dependencies cannot be resolved because of a missing dependency or
a cyclic dependency, this Plugin will be skipped and stays in the state :code:`PendingForDepResolve`
until the dependencies are resolved.

Loading of the Plugins, resolving dependencies, installation and activation processing steps are
triggered from the µCore.

.. uml:: ../../model/PluginManager/sequence_plugin_manager_startup.plantuml
   :caption: µCore Plugin Manager Startup Sequence Diagram

.. uml:: ../../model/PluginManager/sequence_plugin_manager_shutdown.plantuml
   :caption: µCore Plugin Manager Shutdown Sequence Diagram

We get information from a Plugin like version number or special factory method. This is shown in
the following sequence.

.. uml:: ../../model/PluginManager/sequence_plugin_manager_handle_global_config_and_factory.plantuml
   :caption: µCore Loading a Plugin dynamically.

.. doxygenclass:: dia::ukernel::PluginManager
   :protected-members:
   :members:
   :undoc-members:


Adding a Plugin to the µCore
----------------------------

We support different types of loading of a Plugin. We can load a Plugin via linking, thus the Plugin
will always be available:

.. uml:: ../../model/PluginManager/sequence_plugin_manager_loading_during_linking.plantuml
   :caption: µCore Loading a Plugin via Linking.

or we can use dynamic loading of a Plugin (Plugin *dia_coreplugin_dynamic_loader* is needed ).

.. uml:: ../../model/PluginManager/sequence_plugin_manager_loading_dyn_at_runtime.plantuml
   :caption: µCore Plugin Manager Loading of a Plugin dynamically.