*********************************************
ComponentManager - generic User Documentation
*********************************************

The Component Manager (CM) controls the state of `0` to `n` connected "components".

-----------------
Introduction
-----------------
.. role:: cpp(code)
  :language: cpp

A component is anything that implements the :cpp:`ComponentStateRequest` interface to receive state transition requests as well as the :cpp:`ComponentStateStatus` to propagate its current state.
A single process can contain multiple components. A component is uniquely defined by its name.

-----------------
Component diagram
-----------------

.. image:: cm_component_diagram_detailed.png

-------------------------------
State change sequence
-------------------------------
.. role:: cpp(code)
  :language: cpp

1. The **Component State Request** server offers the service :cpp:`TriggerOut_ComponentStateRequest` via a call of the ARA::COM method :cpp:`OfferService()`.
2. The **Component State Client** XYZ detects the offered service of the Component State Request server and starts to offer the service :cpp:`TriggerOut_ComponentStateStatus` via a call of the ARA::COM method :cpp:`OfferService()`.
3. The **Component State Status** client detects the offered service of the Component State Client XYZ. Along with the detection of the offered service it gets the current value of the :cpp:`ComponentStateStatus` property and sends the STM event EV_EH_REQUEST_COMPONENT_STATE_SUCCESS to the :cpp:`CComponentManager` object.
4. The :cpp:``CComponentManager`` object receives the event EV_EH_REQUEST_COMPONENT_STATE_SUCCESS and as this component is not yet known it...

   ... retrieves the statemachine plugin with the same name as the just registered component state client XYZ.

   ... creates a new CComponent object XYZ and inserts it into the std::map :cpp:`Components`.

   ... registers the just created :cpp:`CComponent` object at the plugin-manager to be informed about a re-loading of this plugin.

5. The just created :cpp:`CComponent` object XYZ registers itself for state changes from the statemachine plugin XYZ at the :cpp:`CComponentPluginBase` object via a call of :cpp:`registerComponent()`.
6. The :cpp:`CComponentManager` object receives a generic event which is forwarded to all statemachine plugins (including :cpp:`CComponentFsmPlugin` object XYZ) via a call of :cpp:`acceptEvent()`.
7. The :cpp:`CComponentFsmPlugin` object XYZ receives an event which is evaluated by the statemachine and which in turn requests the next to be entered component state at the :cpp:`CComponent` object XYZ via a call of `requestState()`.
8. The :cpp:`CComponent` XYZ object pushes the component state request into a message queue and translates it into the event XYZ EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY which is send to the :cpp:`Component State Request` server.
9. The **Component State Request** server receives the event EV_CM_REQUEST_COMPONENT_STATE_VOLUNTARY along with the component name and state.

   It changes the state of the :cpp:`ComponentStateRequest` property accordingly and broadcasts this information to all registered clients via a call of the ARA::COM method :cpp:`Update()`.

10. The Component State Client XYZ detects an update of :cpp:`ComponentStateRequest` property and internally performs all necessary actions for this component state change.

    It sets the state of :cpp:`ComponentStateStatus` property accordingly and confirms the state change via a call of the ARA::COM method :cpp:`Update()`.

11. The **Component State Status** client detects the update of the :cpp:`ComponentStateStatus` property and sends the STM event EV_EH_REQUEST_COMPONENT_STATE_SUCCESS to the :cpp:`CComponentManager` object.
12. The :cpp:`CComponentManager` object receives the event EV_EH_REQUEST_COMPONENT_STATE_SUCCESS. As this component is already registered it calls the :cpp:`onStateChangedMethod()` for :cpp:`CComponent` object XYZ.
13. The :cpp:`CComponent` object XYZ reads the top most component state request from the front of the message queue and calls the :cpp:`requestCallback()` method of the related :cpp:`CComponentFsmPlugin` object XYZ.
14. The :cpp:`CComponentFsmPlugin` object XYZ is called with method :cpp:`requestCallback()` and forwards this information to the statemachine to finish the component state change.

-----------------------
Available functionality
-----------------------
The CM provides a possibility to add any number of plugins, where  the state of the an internal state machine (FSM) is synchronized with a set of controlled components.

-------------------
External Interfaces
-------------------
For detailed description of the interfaces please refer to the Adaptive AUTOSAR specification [AUTOSAR_SWS_StateManagement.pdf] or the *SWCDD_STM_ComponentManager.docx* stored in Rhapsody.

* `ComponentStateRequest`

This interface is used by the CM to tell components in which state they shall transition.
The state transition can be voluntarily or forced.

* `ComponentStateStatus`

This interface is used by components to tell CM in which state they transitioned.
This interface is also used to get to know from STM perspective which component have been actively registered at STM and only when all registered components have responded that the requested state change has been performed CM can send back Success to OSM.

--------------------
Create a new project
--------------------
In order to configure the CM for a new project we have to subclass `bosch::vrte::stm::cm::CComponentManager` and create plugins for our components.

- Subclassing `CComponentManager`

The CM requires a project specifying the components that it has as well as to which process they belong.
On process level a project can also specify events that are sent to OSM once all components made their requested state changes.

.. code-block:: cpp

   #include "bosch/vrte/stm/cm/componentmanager.hpp"

   using namespace bosch::vrte::stm;

   class CComponentManagerMyProject : public cm::CComponentManager
   {
   public:
      CComponentManagerMyProject(eh::CIEventHandler& f_eh, pluginmanager::CIPluginManager& f_plugins)
      : CComponentManager(f_eh) {}

      ~CComponentManagerMyProject();
   private:
      // Custom logic in case of a component registering.
      void onComponentRegistered(std::shared_ptr<CIComponent> f_component) override;

      // Custom logic in case of component changing its state.
      void onComponentChangedState(std::shared_ptr<CIComponent> f_component) override;

      // Custom logic for event handling.
      // Needs to call CComponentManager::handleEvent(f_event) when overridden.
      void handleEvent(uint64_t f_event, const std::string& f_data) override;
   };

- Creating Component Plugins

.. role:: cpp(code)
  :language: cpp

CM plugins need to derive from :cpp:`bosch::vrte::stm::cm::CIComponentPlugin`.
For convenience a :cpp:`bosch::vrte::stm::cm::CComponentPluginBase` class is provided, that already provides the handling of corresponding components and requesting state changes on them.

For every component, CM expects to find a plugin with the same name returned by :cpp:`CIComponentPlugin::getName()` as the component reports via the `ComponentStateStatus` interface.

If no such plugin could be found, it will use a plugin with the name :cpp:`default`, which also has to be provided by the project. If no default plugin is provided the component will be ignored.

This is how a very simple plugin could look like that will request all mapped components to switch to :cpp:`kOn` when the event :cpp:`42` is received.

.. code-block:: cpp
   :caption: MyPlugin.hpp

   #include "bosch/vrte/stm/cm/componentpluginbase.hpp"

   using namespace bosch::vrte::stm;

   class MyPlugin : public CComponentPluginBase
   {
      MyPlugin();

      void acceptEvent(const uint64_t f_event) override;
   };

.. code-block:: cpp
   :caption: MyPlugin.cpp

   #include "MyPlugin.hpp"

   STM_PLUGIN(MyPlugin)

   MyPlugin::MyPlugin(const std::string&             f_name,
                     uint32_t                       f_version,
                     pluginmanager::plugin_type_e   f_type,
                     pluginmanager::server_plugin_e f_server,
                     const CComponentConfig&        f_compConfig)
   : CComponentPluginBase(f_name, f_version, f_type, f_server, f_compConfig)
   {

   }

   void MyPlugin::acceptEvent(const uint64_t f_event)
   {
      switch (f_event):
      {
      case 42:
      {
         requestState("kOn", kVoluntary, 1, std::chrono::milliseconds(1000),
                                 [](const std::string& f_state, EStdReturnType f_status) {
                                    if (EStdReturnType::NOT_OK == f_status)
                                    {
                                       LOG_ERROR() << "State change request failed (state: " << quote(f_state)
                                                   << ", status: " << static_cast<int>(f_status) << ").";
                                    }
                                 });
      }
         break;
      default: 
         break;
      }
   }
