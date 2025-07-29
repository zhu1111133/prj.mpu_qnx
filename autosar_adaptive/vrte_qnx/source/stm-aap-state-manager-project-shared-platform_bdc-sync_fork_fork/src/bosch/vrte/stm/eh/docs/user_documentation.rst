------------------------------------
Eventhandler EH - User Documentation
------------------------------------

.. note::

    The EH is not a stand alone running process, it is part of the StM process
    Project specific class will be linked with EH generic.


Eventhandler functionality
^^^^^^^^^^^^^^^^^^^^^^^^^^

* Uses ARA::LOG
* Registers a callback with DiagnosticConversation interface offered by ara::diag library to get updates of 'ActivityStatus'

  * On DIAG ActivityStatus kActive, EH triggers the PREVENT_SHUTDOWN mode at OSM
  * On DIAG ActivityStatus kInactive, EH triggers the deactivation of PREVENT_SHUTDOWN mode at OSM if active

* Provides following ara::com service interfaces
  * TriggerInOut_StateDefaultFG interface based on Adaptive AUTOSAR 21-11 Specification
  * TriggerInOut_StateMachineState interface based on Adaptive AUTOSAR 21-11 Specification
  * TriggerOut_ComponentStateRequest and uses TriggerOut_ComponentStateStatus interfaces for the handling of components and their states. The states are managed by CM (STM SW component)
  * TriggerOut_OsmState interface to broadcast the OSM states to registered clients via Notifier Field
  * TriggerIn_Generic interface to accept triggers from external applications to change OSM state and Component State
  * UpdateRequest interface to UCM for mastering update sessions

Available ara::com interfaces
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

**TriggerInOut\_{StateGroup}**

This interface is implemented in accordance with SWS_SM_91009 of State Management AUTOSAR AP R21-11. This interface provides following two fields:
    1. Trigger : This field is used to set (request) a new state. The field supports only a 'set' operation.
    2. Notifier: This field is used to send the result of a state transition. If the transition is successful, the field contains the last successful changed state. If an error occurs during the state transition, an error code is sent as specified by AR 20-11. The field is also supports 'get' operation to enable clients to query the current function group state asynchronously.

A concrete implementation of this interface is done per required function group as per project requirements. Currently, following two instances of this interface are available:

+------------------------------+--------------------------------+-------------------------+
|       FunctionGroup          |       Provided interface       |    Provided instance id |
+==============================+================================+=========================+
| Default Function Group       | TriggerInOut_StateDefaultFG    |             "1"         |
+------------------------------+--------------------------------+-------------------------+
| MachineFG Function Group     | TriggerInOut_StateMachineState |             "1"         |
+------------------------------+--------------------------------+-------------------------+
| UpdateFG Function Group      | TriggerInOut_StateUpdateFG     |             "1000"      |
+------------------------------+--------------------------------+-------------------------+

The configured Instance ID's can be found in ``include/bosch/vrte/stm/eh/aracominstanceidentifier.hpp``

.. code-block:: c++

    ARACOM_INSTANCEID_TRIGGEROUT_OSMSTATE              = "1";
    ARACOM_INSTANCEID_TRIGGERINOUT_STATEDEFAULTFG      = "1";
    ARACOM_INSTANCEID_TRIGGERINOUT_STATEUPDATETFG      = "1000";
    ARACOM_INSTANCEID_TRIGGERINOUT_STATEMACHINESTATE   = "1";
    ARACOM_INSTANCEID_TRIGGERIN_GENERIC                = "1";
    ARACOM_INSTANCEID_TRIGGEROUT_COMPONENTSTATEREQUEST = "1";
    ARACOM_INSTANCEID_UPDATE_REQUEST                   = "1";

**TriggerOut_ComponentStateRequest/Status**

Both interfaces together are part of the component management functionality in STM. These interfaces have to be used as a couple, otherwise, components won't be handled correctly.
EH provides ComponentRequest interface (skeleton) and uses the ComponentStatus interface (proxy). 
ComponentRequest interface offers a field via which STM requests the subscribed components to change their state, the interface sends component name, state and mode. 
In the other hand, ComponentStatus interface must be provided by each of the components that are subscribed at the ComponentRequest interface. 
Components will send updates about their states via its own ComponentStatus interface, which offers a field that contains component name, state and status.

For more information about this interface, please consult Component Manager documentation here :ref:`ComponentManager-user-manual<componentmanager-usermanual-reference-label>`

**TriggerOut_OsmState**

STM offers TriggerOut_OsmState service interface. Clients can register themselves over this interface to receive notification on OSM State changes. This interface provides only the Notifier field with get and notify operations.

**TriggerIn_Generic**

STM offers TriggerIn_Generic service interface. Clients can register themselves over this interface and can use it to trigger state changes in OSM or any registered Component via Component Manager. 
For OSM, the interface allows a trigger for State "Diagnostic" , "Run" and "Calibrate" only. Any other state cannot be triggered over this interface. 
Acceptance of a trigger is decided by the osm state machine. The interface is configured to accept triggers for "ExampleComponent" to state "Off", "On", "MemoryTest" and "Update". Any request for any other component/state will be ignored.
See interface definition in the ``stm-aap-state-manager-triggerin_generic.hadl`` file for more details about interface structure.

**DiagnosticMonitor (ara::diag::Monitor) Interface**

This interface is specified by Diagnostic Manager (DM). It allows an adaptive application to report errors to DM which can be read out later by a tester. In the current version, STM supports error reporting for following three cases:

1. Failed state transition of Default Function Group.
2. Failed state transition of Machine State Function Group.
3. Failed Component state change

A kFailed event is sent to DM, if an error is detected by STM. A kPassed event is only forwarded to DM if an error was reported previously, otherwise it is not forwarded and ignored.
STM currently implements the **AR21-11** variant of ara::diag::Monitor Interface.
Details about the interface can be found in "Specification of Diagnostics AUTOSAR AP R21-11 Sec. 7.5.1.2 and 8.3.1.4".

**DiagMonitor Interface configuration and deployment**

For each required DTC, one required port of interface ara::diag::Monitor is created in component description. One object of ara::diag::Monitor is created per configured rport. 
The instance specifier used to create the object is derived from rport defined in component description which in turn is referenced by STM Process in its execution manifest. 
An instance-specifier corresponding to an rport is created as follows:

.. code::

    <short_name_root_sw_component_prototype>/<short_name_required_port>
    //e.g.
    RootSwComponentPrototype_stm/RP_DiagnosticMonitor_DefaultFG


Furthermore, DiagnosticServiceNeeds are created using the DiagnosticServiceNeeds Editor provided by VRTE Adaptive Studio. The steps to configure the service needs are described https://inside-docupedia.bosch.com/confluence/display/VRTE/Diagnostic+Service+Needs+Editor+R21-08+-+AR1911 .
In the editor "DiagnosticNeed" of type "DiagnosticEventNeeds" are configured. Please follow the steps as described in the referenced document.
Further step is to configure the Diagnostic Extract (DEXT) with the DiagnosticEventToPortMapping. This is done using the DEXT Editor (also provided by VRTE Adaptive Studio). 
This step is required to configure Diagnostic Manager. Based on this configuration, DM establishes the connection with the interface instantiated by STM. Configuration of DEXT is normally done during the integration phase.

Mapping of error categories to required ports is as follows:

+-------------------------------+--------------------------------------+
| Error Category                | Name of required port                |
+===============================+======================================+
|    Default Function Group     |    RP_DiagnosticMonitor_DefaultFG    |
+-------------------------------+--------------------------------------+
|   Machine State Function Group|  RP_DiagnosticMonitor_MachineFG      |
+-------------------------------+--------------------------------------+
|         Component Manager     |   RP_DiagnosticMonitor_CM            |
+-------------------------------+--------------------------------------+


.. warning:: 
    Limitations: It is not possible to report error events to DM which are generated before DM is fully functional.



.. note::

    The files related to the ARA::COM interfaces are located in arxml/ folder.
    For interfaces on which stm depends on, the necessary arxml files are downloaded from the dependency artifacts (UCM and DIAG) using corresponding conan packags.


**External interface (ara::com) Plugins**

As per intention the ara::com interfaces are implemented as Plugins. This gives a project the flexibility to load or unload interfaces on demand.
STM looks for the plugins in the path as set by the following environment variable

.. code::

    LOAD_STM_PLUGINS_PATH=/opt/vrte/stm-aap-state-manager-project/lib


External interface plugin are classified into following categories:

1. Default plugins (pluginmanager::EPluginType::externalInterfaceDefault): The plugins of this category are loaded if they are found in the path set by ``LOAD_STM_PLUGINS_PATH`` environment variable. Such plugins can be enabled/disabled via deployment.
2. Configured plugins (pluginmanager::EPluginType::externalInterfaceConfig): This class of plugins is associated with the interface implemented for FunctionGroups namely, ``TriggerInOut_{StateGroup}`` interface. 

These plugins are loaded if they are available in the path set by ``LOAD_STM_PLUGINS_PATH`` environment variable. Additionally, the flag ``FGStateInterfaceAvailable`` as configured in flatcfg for a function group is checked. 
If the flag is set to false, then the plugin is not loaded.
Refer to config manager documentation for more information regarding configuration of the flag. :ref:`Plugin-user-manual<plugin-handling-user-doc-reference-label>`

**Creating External interface (ara::com) plugins**

In principle, following is required to create the plugin:

   1. ARXML files defining the ara::com interface
   2. Implementation of a class handling the interface (Proxy or Skeleton)

The implementation class along with the ara::com proxy/skeleton classes and the plugin wrapper (generated by the CMakeModule) are compiled togther and shared library ``*.so`` file is built. 
The call to this CMakeModule is written in a separate CMakeLists.txt and should be added to the parent CMakeLists.txt.

.. note:: 
    
    The Platform_types arxml defining the Autosar Std Types (uint8_t, uint16_t, etc.) is provided by the vrte_fs tool. It does not need to be provided explicitly to the tooling.

**Implementing TriggerInOut Function Group interface**

A generic implementation of the TriggerInOut interface is available. This class takes in the ara::com interface class as a template parameter and instantiates the object of the class and offers the interface. 
Since ara::com interfaces cannot be created at run-time, this class needs to be compiled and instantiated along with the ara::com interfaces. 
The advantage of this generic implementation is that for every function group, the handling of the Trigger and Notifier fields need not be repeated. 
This class only requires a Function Group specific configuration mentioned as follows:

   1. A dictionary of valid states (represented as std::string) as configured in ecucfg. On receiving a request to set a state, this dictionary is looked up and if the state is found, a generic set-state event with the requested state as event-payload is triggered.
   2. A list of generic function group events notifying the result of state transition. FGM broadcasts the results of a function group transition through one of the generic result events with the name of the FG present in the data field.

An instantiation of the template class can be done in a plugin. To implement the plugin, create a class which derives from the base class and provide implementation of the "createExternalInterfaces" method. 
The implementation of this method typically provides the configuration data as mentioned in the previous paragraphs.
An example to instantiate the template class is presented below:

.. code::

    // Header implementation

    #include "bosch/vrte/stm/pluginmanager/plugin.hpp"
    #include "bosch/vrte/stm/pluginmanager/pluginexternalinterface.hpp"

    #include <memory>

    <enclosing_namespace>
    {
    // forward declaration
    class CIEventHandler;
    class cm::CIComponentManager;
    class <Class_Name> : public pluginmanager::CIPluginExternalInterfaceBase, public pluginmanager::CPlugin
    {
    public:
        // Constructor
        <Class_Name>(const std::string& f_name, uint32_t f_version, pluginmanager::EPluginType f_type, pluginmanager::EServerPlugin f_server);

        // Provide the config of the FG in this method
        void createExternalInterfaces(CIEventHandler& f_eh) override;
    private:
        // list of all the interfaces instantiated in this class
        std::unique_ptr<CIExternalInterface> m_impl;
    };
    }
    ----------------------------------------------------------------------------------------------------------------------------------
    // Source Implementation

    #include "triggerinout_defaultfgplugin.h"  // Include the header file created in the previuos step
    #include "ara/sm/default_fg/triggerinout_statedefaultfg_skeleton.h"  // Header file of the ara::com interface (skeleton)
    #include "triggerinoutwrapper.hpp" // Generic implementation of TrigerInOut Interface
    // Additional header files providing the definition of internal events

    // define the plugin
    STM_PLUGIN(bosch::vrte::stm::eh::<Class_Name>)

    <enclosing_namespace>
    {

    // Instantiate the triggerinout template. A typedef is created from the template instantiation
    using CTriggerInOutWrapper_ExampleFG =
        CTriggerInOutWrapper<ara::sm::example::skeleton::TriggerInOut_StateExampleFGSkeleton,
                            ara::sm::FunctionGroupStateResultType,
                            ara::sm::FunctionGroupStateType>;

    // Instantiation of template class with ara::sm::example::skeleton::TriggerInOut_StateExampleFGSkeleton class
    template class CTriggerInOutWrapper<ara::sm::example::skeleton::TriggerInOut_StateExampleFGSkeleton,
                                        ara::sm::FunctionGroupStateResultType,
                                        ara::sm::FunctionGroupStateType>;
    // The above two statements instantiate the template class. The parameters are
    // 1. ara::com skeleton class
    // 2. Return type of Notifier field
    // 3. Parameter type of Trigger field

    // Constructor. Pass all the params to the parent class
    <Class_Name>::<Class_Name>()
    : CPlugin("librb-sm-plugin-if-<lib_name>.so", 1, pluginmanager::EPluginType::externalInterfaceConfig, pluginmanager::EServerPlugin::eh)
    {
    }

    void <Class_Name>::createExternalInterfaces(CIEventHandler& f_eh, ecucfg::CIConfigManager& f_ecucfg, persistency::CIPersistencyHandler& f_persistency)
    {
        static_cast<void>(f_persistency);

        if (!m_impl)
        {
            static const std::string fgName = "Example_FGTest";

            // Create instance of the ara::com skeleton class
            auto skeleton = std::make_unique<ara::sm::example::skeleton::TriggerInOut_StateExampleFGSkeleton>("1");
            // Inject the skeleton instance in the constructor of TriggerInOut Wrapper class
            auto triggerinout = std::make_unique<CTriggerInOutWrapper_ExampleFG>(f_eh, fgName, std::move(skeleton));

            bool found = false;
            for (const auto& fgInfo : f_ecucfg.getFGDataInfoList())
            {
                if (fgInfo.m_fgName == fgName)
                {
                    triggerinout->configureFGDataInfo(fgInfo);
                    found = true;
                    break;
                }
            }

            if (!found)
            {
                LOG_ERROR() << "Not found the information of " << fgName << " in the ecucfg";
            }

            m_impl = std::move(triggerinout);
        }
    }


.. code::

    # CMakeLists.txt

    # Include the CMakeModule for ara::com interface generator
    include(vrteb_fs_cli)

    # call the vrteb_fs_cli generator
    vrteb_generate_comapi(
        SERVICE      <Name_of_Service_Interface>
        FLATTEN_NAMESPACE ON
        OUTDIR       ${CMAKE_BINARY_DIR}/_gen
        SKELETON_LIB <Skeleton_Lib_Name>  # this or
        PROXY_LIB    <Proxy_Lib_Name>     # this library to be generated
        ARXML        <List_of_Arxmls>
        FTL_PATH     ${COM_FTL_DIR})

    add_plugin(
        TARGET          <CMake_Target_Name>
        TYPE            MODULE
        SOURCES         <PluginSources>
        LIBRARIES       <Skeleton|Proxy_Lib_Name>

        FORCE_STATIC                ${BUILD_STATIC_LIBS}
        FORCE_STATIC_LINK_TARGET    ${DAEMON_BINARY_NAME}
        GENERATE_MAPFILE            ${GENERATE_MAPFILE}
    )

Put all the above files in a directory and add the directory to the parent CMakeLists.txt

.. note::

    The ARA services will be offered after the interface factory creates the interface objects and provide them an event handler pointer, without which  ara::com interfaces can not connect to stm, meaning that they are useless