=======================================
Common functionality User Documentation
=======================================


STM - Common functionality contains Logging, Plugin-handling, Persistency- and Configuration handling.

-----------
STM Logging
-----------

STM logging configuration needs to be described here! -- todo

**How to view logs on DLT-Viewer**

*Prerequisite:* Ensure ``ara-log`` and ``dlt-daemon`` are available on the target.

1. Start QNX virtual machine. 
2. The ``dlt-daemon`` will be started automatically by ExM. Make sure ``dlt-daemon`` is already started as following:
 
  .. code-block:: shell

   $ pidin | grep dlt 
     229396   1 ./rb-dltd            1r   SIGWAITINFO
     229396   2 ./rb-dltd            1r   NANOSLEEP
     229398   1 ./dlt-qnx-system    10r   SIGWAITINFO
     229398   2 ./dlt-qnx-system    10r   SIGWAITINFO
     229398   3 ./dlt-qnx-system    10r   NANOSLEEP

3. Configure connection of target with *DLT-Viewer* as following:
   
   * *Hostname*: localhost (or IP address of host).
   * *IP Port*: 3490 (It can be different if the host port forwarding is used).
   

4. View StM logs on *DLT-Viewer*.
   
  .. figure:: ../../../../../../docs/images/DLT_Viewer_Log.png

  Focus on current Ecuid and Appid is StM, ComponentID in this example snippet is OSM

.. _plugin-handling-user-doc-reference-label:

-------
Plugins
-------

**What is a plugin**

* A plugin is typically code compiled into a shared object that can become part of a program under that program's control. For C and C++ programs plugins are typically implemented as shared libraries that are dynamically loaded (and sometimes unloaded) by the main program.
* Shared libraries were located in ``/opt/vrte/stm-aap-state-manager/lib`` folder.
* the STM-Plugin Manager will load all plugins from that folder
* ``rb-stm daemon`` gets plugins from plugin manager by input StM subcomponent name(OSM,EH,FGM) and plugin name.
* PluginManager will return plugins pointer to ``rb-stm daemon`` for further handling.

**idea and benefit of plugins**

Current STM implementation (AR21-11) supports two different plugin types. So called fsm-statemachine plugins and if-interface plugins. Both types are derived from ``CIPlugin`` base class 
but differ in the specific methods supporting either statemachine handling or interface handling.
The rationale of separating statemachine logic and interface implementations into plugins is mainly driven by the ability to exchange, load or unload these functionality easily even at runtime. 
Modifications of plugins are possible without the necceassity to recompile the daemon. Projects can design their own logic and interfaces and add (or remove) them to the platform reference implementation easily.

key advantages are:
  
  * Keep one rb-stm binary for all domains.
  * If there is an update, change belong to plugin(e.g, there is a update in one domain and another is not), just update plugin. No need to change rb-stm binary.
  * Easy to add, change, or remove plugins without affecting the rb-stm binary.

**How to add a new plugin**

The most convinient way would be to take the provided plugins as template for any newly created plugin. 
So please have a look into:

- for interface plugins https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?path=/extras/plugins/external_interfaces
- for statemachine plugins https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform?path=/extras/plugins/fgm

--------------
Plugin Manager
--------------

* Plugin Manager is an internal subcomponent of StM and provides APIs for other StM subcomponents to access the delpoyed plugins at runtime. 
* Provides the ability to add additional StateMachines and replace existing StateMachines via Update without the need of modifying the rb-stm binary.

Loading and accessing plugins
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

**Using dynamic linking, load plugin from .so file**

1. ``rb-stm daemon`` creates an instance of pluginmanager before other StM subcomponents.
2. Pluginmanager searches for StM's plugins in path 
   1. Default location: ``/opt/vrte/stm-aap-state-manager/lib``.
   2. Change default location by overwriting environment variable ``LOAD_STM_PLUGINS_PATH``
   3. Get path by calling  ``::getenv("LOAD_STM_PLUGINS_PATH")``
3. Pluginmanager will load all plugins in specified path by calling function: ``pluginManager.load(<Path_of_folder_contains_plugins>)``
4. If the .so files has ``rb-sm-plugin`` prefix, it will be opened.
5. Pluginmanager then checks for symbol name ``plugin_init`` in the opened .so files.
6. If ``plugin_init`` is not found in that library, it will be closed and ignored.
7. Pluginmanager triggers ``plugin_init`` of each found plugin to create the plugin object and add to a plugins pool for further usages.
    * plugin pool: a mapping table between plugin_server, plugin name, plugin type. Contain all plugins which were loaded by PluginManager
8. Whenever a StM subcomponent wants to get one of its plugin, API ``get()`` of the pluginmanager needs to be called.
9. In order to get the list of all plugins of the associated StM subcomponent, API ``getAll()`` needs to be called.
10. The StM subcomponent that wants to communicate with plugin first needs to register the pointer to object itself, and the pointer to its member interface functions.

.. note:: ``load()`` method supports incremental invoking. If a plugin is already loaded, it will be ignored to load next time.


**Using static linking, plugins will be built and included in ``main.cpp``**

1. ``rb-stm daemon`` creates an instance of pluginmanager before other StM subcomponents.
2. relevant plugins will be linked statically into main.cpp.
3. Pluginmanager will load plugins by using function `loadPluginStatic()`. E.g. for OSM state machine plugin CFsmManagerOSM:
   
    3.1. ``pluginManager.loadPluginStatic(std::make_shared<CFsmManagerOSM>())``
    3.2. Plugin ``FsmManagerOSM`` will be added into plugin pool: a mapping table between plugin_server, plugin name, plugin type. Contain all plugins which were loaded by PluginManager.

4. Whenever a StM subcomponent wants to get one of its plugins, API `get()` of the pluginmanager needs to be called.
5. In order to get the list of all plugins of the associated StM subcomponent, API `getAll()` needs to be called.
6. The StM subcomponent that wants to communicate with plugin first needs to register the pointer to object itself, and the pointer to its member interface functions.

-----------
Plugin APIs
-----------

1. ``get(EServerPlugin f_server, const std::string& f_name)``
   * Get the pointer to an existing plugin object in Pluginmanager plugins list.
   * ``f_server`` the StM subcomponent that will use the requested plugin. Defined in enum class ``EServerPlugin``.
   * ``f_name`` the full name of exact requested plugin.

2. ``getAll(EServerPlugin f_server, EPluginType f_type)``
   * Get the list of pointers to the existing plugin objects in Pluginmanager plugins list.
   * ``f_server`` the StM subcomponent that will use list of the requested plugins. Defined in enum class ``EServerPlugin``.
   * ``f_type`` type of those requested plugin. Currently support **STATEMACHINE_PLUGIN** type of plugin for all StM subcomponent. Defined in enum class ``EPluginType``.
  
3. ``load(const std::string& f_plugins_path)``
   * Scan the LOAD_STM_PLUGINS_PATH directory for shared libraries starting with "rb-sm-plugin" and load all matched
   plugins into a mapping list. This method will support incremental invoking.
   * ``f_plugins_path`` path to the directory where the plugins are. 
  
4. ``loadPluginStatic(std::shared_ptr<CIPlugin> f_static_plugin)``
   * Load plugin statically into plugins list. This method should be used when STM_USES_STATIC_LINKING is enabled.
   * ``f_static_plugin`` pointer to plugin object. 
  
5. ``unload(EServerPlugin f_server, const std::string& f_name)``
   * Remove an plugin object from Plugin Manager plugins list.
   * ``f_server`` the StM subcomponent that will use the requested plugin. Defined in enum class ``EServerPlugin``.
   * ``f_name`` the full name of exact requested plugin.

6. ``unload(EServerPlugin , EPluginType f_type)``
   * Remove a list of existing plugin objects from Plugin Manager plugins list.
   * ``f_server`` the StM subcomponent that will use list of the requested plugins. Defined in enum class ``EServerPlugin``.
   * ``f_type`` type of those requested plugin. Currently support **STATEMACHINE_PLUGIN** type of plugin for all StM subcomponent. Defined in enum class ``EPluginType``.

7. ``unloadAll()``
   * Remove all existing plugin objects from Plugin Manager plugins list.
  
8. ``registerCallback(EServerPlugin f_server, const std::string& f_name, callback_t f_callback)``
   * Register callback for corresponding plugin.
   * ``f_server`` the StM subcomponent that will use the requested plugin. Defined in enum class ``EServerPlugin``.
   * ``f_name`` the full name of exact requested plugin.
   * ``f_callback`` callback will be registered.

9.  ``initVersionTable()``
    * Initialize current plugin version for each StM subcomponents in Plugin Manager.

**Configurable defines**


.. code::

  static constexpr const char*    PLUGIN_INIT_SYMBOL          = "plugin_init"
  static constexpr const char*    DEFAULT_LOAD_PLUGINS_PATH   = "/opt/vrte/stm-aap-state-manager/lib"
  static constexpr const char*    PLUGIN_STM_SIGNATURE        = "rb-sm-plugin"


 Plugin - State Machine - How to implement and configure
 ^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^


1. The interface ``bosch::vrte::stm::pluginmanager::CIPluginFsmBase`` is provided.
  
  .. image:: ../../../../../../docs/images/PluginFsmBase.png

2. Derive from ``bosch::vrte::stm::pluginmanager::CIPluginFsmBase``
   
   .. image:: ../../../../../../docs/images/FsmManagerOSM.png

3. Initiate in the constructor of plugin for its unique information

.. code::

   public:
      CFsmManagerOSM(const std::string &f_pluginName,               // --> name of plugin
                     uint32_t f_pluginVersion,                      // --> version of plugin must match with current defined STM State Machine
                     pluginmanager::EPluginType f_pluginType,       // --> specific type of this plugin. Currently support **STATEMACHINE_PLUGIN**
                     pluginmanager::EServerPlugin f_pluginServer);  // --> server component which this plugin intends to interact with in STM


4. Implement all APIs in derived plugin class

.. code::
  
    virtual void                         create(eh::CIEventHandler& f_eh, CIFunctionGroupManager& f_fgm, CIFunctionGroup& f_fg) = 0;
    virtual void                         destroy() = 0;
    virtual void                         acceptEvent(const uint64_t f_event, const std::string& f_data = std::string()) = 0; // --> get event from STM component

5. Build as SHARED .so lib and install to path ``/opt/vrte/stm-aap-state-manager-project-shared-platform/lib``, or path set in environment variable `LOAD_STM_PLUGINS_PATH`, on target.


.. _persistency-handling-user-doc-reference-label:

-----------------------------------------
STM Persistency - Usage and configuration
-----------------------------------------

State Management requires persisting data between power cycles. This is achieved by using the persistency functionality provided by ara::per Function cluster.
StM provides component PersistencyHandler which encapsulates the usage of ara::per APIs. Within StM, any sub-component/plugin can get a reference to the instance of PersistencyHandler object and persist data in physical storage.
Details of the functions provided by PersistencyHandler can be found in the https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager/include/bosch/vrte/stm/persistency/ipersistencyhandler.hpp

**Important**
ara::per doesn't provide an automatic sync of data from RAM to physical storage for KeyValue Storage. It has to be explicitly triggered. 
The PersistencyHandler provides a function which triggers ara::per to sync storage. This function should be called normally during the last steps of machine shutdown. It could be ideally placed in OSM.

Apart from the Autosar specified requirements for persistency, a project can also have some additional requirements. Therefore, the configuration of key-value database is done in context of a stm-project.
A key-value database is configured using Adaptive Studio. Refer [here](https://inside-docupedia.bosch.com/confluence/display/VRTE/Harmony+Application+Design+PER+Interface+R21-06) for the procedure to create database.
Apart from the database configuration, a required port is also created for the RootSw Component which is referenced by the stm process. The name given to this port is used to establish connection with ara::per.

.. code::

  import AUTOSAR.StdTypes.string

  package RB.VRTE {
    interface <PerKeyValueDatabase> stm_database {
      minimumSustainedSize = 10
      redundancy = REDUNDANT 
      updateStrategy = KEEP_EXISTING 
      dataElement FsmDefaultFgState of string 
      dataElement FsmMachineFgState of string
    }
    component SwComponentType_stm {
      require rb_stm_db_port for stm_database {		
        FsmDefaultFgState    = "null"
        FsmMachineFgState = "null"	
      }		
    } 
  }


The above description creates a database with two keys and values (both of type string). The component description defines a required port with name ``rb_stm_db_port``. 
This string is passed as parameter to instantiate an object of class CPersistencyHandler as depicted below:

``CPersistencyHandler per("rb_stm_db_port");`` 

The initial values for the keys are also provided in the component description.
After creating interface and component description, a deployment configuration is created to generate the ecucfg for ara::per. The deployment is done using the `Persistency Deployments Creation Wizard` provided by Adaptive Studio. Refer to [this](https://inside-docupedia.bosch.com/confluence/display/VRTE/Persistency+Deployments+Creation+Wizard+R21-06+-+AR1911) document for usage.
Once the deployment configuration is done, ecucfg is created and deployed on the target and can be used.

**StM currently uses ar21-11 version of ara::per.**

## Read/Write data from/to storage

The following code-snippet describes an example for reading/writing data using PersistencyHandler module.

.. code::

  CPersistencyHandler per("rb_stm_db_port"); // create object
  per.writeToFile("FsmDefaultFgState", "Update"); // set value
  per.flush(); //  trigger syncToStorage
  std::string outVal;
  per.readFromFile("FsmDefaultFgState", outVal); // read previously persisted data

.. _config-handling-user-doc-reference-label:

---------------------
ConfigManager
---------------------

Load Configuration Data from VRTE- FlatConfiguration
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

The general workflow how configuration data are configured, compiled and read by STM Softwarecomponent is given in :ref:`configuration-workflow<configuration-workflow-reference-label>`
This section only describes how the configuration data are read and parsed with our ConfigManager subcomponent to make them available inside STM.

1. Create Flatcfg object ``flatcfg::FlatCfg myFlatCfg("stm");``
2. read configuration information into a STM-Flatbuffer structure in a loop over all SWClusters. (currently only one SWCL configured and supported) ``configResult = myFlatCfg.load(swClusterToLoad);``
3. parse STM-Flatbuffer in 3 steps  

    .. code::
      
      loadFunctionGroupInfo(stmFB);
      loadStmConfiguration(stmFB);
      loadAliveSupervision(stmFB);



Reload Configuration Data from FlatConfiguration
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

* For dynamic SOTA use cases where new SoftwareCluster or FunctionGroups are added to the system it is required to parse the information of an update ECUCFG of STM
* Use method ``reloadEcuCfg()`` to get new data information



STM FLATCFG Configuration with VRTE Adaptive Studio (AR 21-11)
--------------------------------------------------------------

 Prerequisites

* VRTE Adaptive Studio Support AR 21-11
* AUTOSAR_TPS_ManifestSpecification 21-11.pdf 

The following figures show how to configure FunctionGroups and Software Cluster within Adaptive Studio 20-11. 
But this should look very similar for Adaptive Studio 21-11.

**Function Group Setup**

Create the AR Project with opening the AR Explorer view (Window -> Show View -> Other... -> Search for AR Explorer)

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_1.png

Create Function Group Set via (Right click) Software -> Create Adaptive SW -> Create Adaptive General -> Elements | Function Group Set

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_2.png

Example of [TPS_MANI_01330]{DRAFT} Definition of machine function group

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_3.png

Refresh the project on AR Explore view and double click on MachineFG node, a editor will open

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_4.png

Create the Function Group Mode Declaration via (right click) Software -> Create Infrastructure -> Create Mode Declaration -> Elements | Mode Declaration Group

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_5.png

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_6.png

Create the child Mode Declaration

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_7.png

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_8.png

Add the Function Group Mode Declaration to MachineFG

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_9.png

**SoftwareCluster Setup**

Create a Software Cluster Design

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_10.png

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_11.png

Create a Software Cluster

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_12.png

Create The Platform Core SWC [TPS_MANI_01331]{DRAFT}

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_13.png

Create The Platform SWC [TPS_MANI_01331]{DRAFT}

Create The APPLICATION_LAYER SWC [TPS_MANI_01331]{DRAFT}

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_14.png

Link the SWC to the SWC Design

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_15.png

Add MachineFG to SWC Platform Core

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_16.png

Add the depend of all SWC to a Root SWC (eg: VRTE_SWC has 3 sub SWC: PlatformCore, Platform & ApplicationLayer)

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_17.png

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_18.png

**Diagnostic Address**

Created by SWC > Child Doip Diagnostic Address

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_19.png

Configure the AddressSemantics & Address

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_20.png

**VRTE extension ECUCFG configuration**

Made via the ARXML tag ADMIN-DATA

.. code::

  <MODE-DECLARATION-GROUP>
    <SHORT-NAME>MyModeDeclGroup1</SHORT-NAME>
      <ADMIN-DATA>
        <SDGS>
          <SDG GID="RB:VRTE">
            <SDG GID="STM">
              <SDF GID="timeout"><VALUE>123</VALUE></SDF>
              <SDF GID="maxRetires"><VALUE>45</VALUE></SDF>
              <SDF GID="FGStateInterfaceAvailable"><VALUE>1</VALUE></SDF>
            </SDG>
          </SDG>
        </SDGS>
      </ADMIN-DATA>


**Generate ECUCFG Structure for STM**

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_21.png

The output for "Generate EcuCfg Structure Config Files":

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_22.png

Generate ECUCFG Data for STM

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_23.png

The output for "Generate EcuCfg Config Files":

.. figure:: ../../../../../../docs/images/ecucfg/ecucfg_config_24.png



