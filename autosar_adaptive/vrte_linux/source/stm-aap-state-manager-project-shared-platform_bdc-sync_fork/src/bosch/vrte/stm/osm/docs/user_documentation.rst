------------------------------------------------
Operational State Manager OSM User Documentation
------------------------------------------------

**Introduction**

In order to understand the responsibility of the StM subcomponent "Operational State Manager" refer to :ref:`StateHierarchy<state_hierarchy-reference-lavel>`
and note that OSM is a crosscutting state representation over all state hierarchies of the VRTE Statemanagement beginning at low level Component states up to the Machine-FunctionGroup State.

OSM subcomponent is used in multiple types of systems where a StM entity is running. General examples are mono-domain (bare metal) and multi-domain systems. 
When running in a multi-domain system, the OSM entity running in HouseKeeping (HK) has the role of the main State Machine in the system, but OSM only manages the state of the StM (Operational State) which contains it.
The other OSM entities inside their respective StMs (which reside inside the domains) are independent and handle their internal Operational States by themselves.
Despite the autonomy of the StM modules running in each virtualized domain, it is possible that they get events from the StM in HK (via direct interface or through the communication framework).
Those events could influence the Operational State in the domains but not necessarily control them. 

**Available functionality**

OSM is main state machine in StM and is responsible for:

   * Operational State Management - handling cross-hierarchical states.
   * Handle incoming events sent by other StM subcomponents, the events can or cannot trigger a new Operational State.
   * Handle incoming events sent by other SW Component Clusters (via [Event Handler - EH]) within the same domain, the events may or may not trigger a new Operational State.
   * Broadcast its actual state in the interest of other StM subcomponents, only registered subcomponents will get the state update.
   * Inform registered application about the OSM state via OSM-State-Notifier external interface.
   * Report internal errors that can't be fixed by OSM itself.

OSM is *NOT* responsible for:

   * Application/process state management.
   * Component Management (CM)
   * Function Group Management (FGM)


**Operational State Management - Handling cross-hierarchical states**

The OSM modifies the actual Operational State based on its project specific logic, events received from other subcomponents to which it is registered at. 
The subcomponents with which OSM interacts can be part of StM or other SW Component Clusters.
The transitions between multiple Operational states are configured in a specific way inside each project, the OSM provides a high configurable base to allow the desired project flexibility. 
OSM is only aware of Operational States, it does NOT have any knowledge about Function Groups, SW components, processes or any of their states. 

When OSM changes the Operational State, it will notify to other SW components (which registered for the update) to know to actual Operational State.

**Handle incoming events**

The interfaces provided by OSM can be used to send events to it. By receiving events, OSM can determine and change the actual Operational State. 
OSM is in charge of handling the required transitions triggered by events from other subcomponents like EH, FGM or CM. 
Nevertheless, OSM can get also events from other SW Component Clusters e.g. UCM through the EH in order represent the OSM state Update. 
Not all the events received by OSM will trigger an Operational State change, it is possible that an event does NOT trigger any Operational State change, this behavior depends on how the OSM is configured.

**Broadcast the Operational State**

Due to that the OSM is the only subcomponent in StM that knows and handles the Operational State, it is necessary that OSM makes this state somehow available to other StM subcomponents so they can use it for their functionality. 
For that OSM throws an internal event each time it changes its Operational State. On its own interest, every StM subcomponents can register to receive this notification, non-StM components can register via OSM-State-Notifier interface. 
New Operational states are broadcasted to ``ara::com`` clients via ``TriggerOut_OsmState`` service interface.

Some StM subcomponents like CM, FGM will acknowlege to OSM when they have reached a defined state related to the given Operational State.

**OSM configuration**

The OSM configuration holds the different Operational State transitions (and sub-states transitions when they exist) as well as the events related to each of them.
It also mentions when an internal error must be raised and how it should be handled. For the internal error handling, some mechanisms, timeouts and/or retry attempts can be defined. 
OSM can get its configuration in the following ways:

  * At build time using pre-defined configuration files. The fsm-plugin mechanism is used for that.
  * At the integration time, using information from the Machine and/or Execution Manifest. As OSM states by itself are not defined n Autosar this only refers to timeout values.
  

**Limitations**

*  Not yet supported other state machine models than SMC.
*  with current version OSM supports only one state machine 

**Project specific configuration**

OSM Business logic configuration is intended to be configuarble per plugins.
In our reference implementation we provide only one OSM Statemachine business logic defined in the following plugin src code.

.. code::

  extras/plugins/osm/fsmmanagerosm/smcosmvrte.fsm
  extras/plugins/src-gen/smcosmvrte/smcosmvrte.cpp
  extras/plugins/src-gen/smcosmvrte/smcosmvrte.h 
  src/bosch/vrte/stm/osm/operationalstatemanagerproject.cpp
  extras/plugins/osm/fsmmanagerosm/fsmmanagerosm.cpp
  extras/plugins/osm/fsmmanagerosm/fsmmanagerosm.hpp

What needs to be configured:

**SMC state machine configuration**

* Configure machine states in the fsm file ``smcosmvrte.fsm``
  
  - This is input for SMC generator to generate project specific state machine which OSM is managing. When compiling project, `smc-generator` will generate it into source code which are `smcosmvrte.cpp` and `smcosmvrte.h`.
  - Configure states, events, state transitions and actions when state/event reached.
  - Follow instruction ``SMC-Overview.ppt`` and ``MiniHowTo.txt`` to know how to configure and generate source code from fsm file.

**Create subclass of ``COperationalStateManager``**

In order to handle events for a specific project, in `operationalstatemanagerproject.cpp`, class `COperationalStateManagerProject` is derived from class `COperationalStateManager`.

* This class will be responsible for forwarding received events to FSM plugin or Event Handler.
* Whenever a project requires to add new event, event id should be added to method ``handleEvent()``.

For example:

.. code-block:: c++

  void COperationalStateManagerProject::handleEvent(uint64_t f_event, const std::string& f_data)
  {
      static_cast<void>(f_data);
      switch (f_event)
      {

      case MS_REQ_STATE_RESTART:
      case MS_REQ_STATE_SHUTDOWN:
      case EV_EH_DIAG_ACTIVITY_ACTIVE:
      ...
      {
        auto spPluggedFSMLocked = spPluggedFSM.lock();
        if (spPluggedFSMLocked != nullptr)
        {
            spPluggedFSMLocked->acceptEvent(f_event, f_data);
        }
      }
      ...
      case EV_OSM_INIT:
      case EV_OSM_RUN_ENTERED:
      case EV_OSM_RUN_REACHED:
      ...
      {
        m_eh.acceptEvent(f_event);
      }
      ...


**Create FSM Plugin for OSM**

* Create FSM Plugin by deriving from class `FsmBehaviour` and class `CIPluginFsmBase` in order to:

  * Implement actions, guards, entry, exit functions which defined by ``SMC state machine`` 
  * Implement required APIs for a plugin.
  * Mapping events defined from state machine ``smcosmvrte.fsm`` with event id defined in project.

* Plugin machanism is mentioned at [Plugin - State Machine - How to implement and configure]
* Refer to implementation of Plugin as example: ``fsmmanagerosm.cpp`, `fsmmanagerosm.hpp``


.. note::
  OSM is not a stand alone running process, it is part of the StM process.