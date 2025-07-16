******************************************
ComponentManager [CM] - User Documentation
******************************************

.. _componentmanager-usermanual-reference-label:

The project-specific implementation of the CM is based on the generic CM - see:

.. toctree::

    user_documentation_from_generic.rst


Project-specific are the provided state machine plugins for components and the logic in the `CComponentManagerProject` subclass of the generic `CComponentManager`.

------------------------
ComponentManager Plugins
------------------------

Component plugins are loaded by the STM and configure the behaviour of a component.
The implementations of the plugins can be found in `extras/plugins/cm`.

The plugin name (`<Plugin>::getName()`) has to match the component name (provided via `ComponentStateStatus`).
Only if both names match (case-sensitive), a plugin will control the behaviour of that component.

The component name "default" must not be used by components. It is used as a wildcard for the default component plugin.
The default component plugin implements basic state handling for all components which do not have a matching plugin.

- SMC State Machines

A ComponentManager Statemachine plugin ``e.g. librb-sm-plugin-cm-examplecomponent.so`` contain a state machine that is defined in an FSM file. The FSM files are compiled to C++ using the SMC - StateMachineCompiler https://rb-artifactory.bosch.com/artifactory/list/vrte-snapshot-local/Tools/smc-generator/

- Component Groups

Components can be grouped in order to send two group events.

  1. AllComponentsRegistered  
  This event is sent once all components of a group have been registered.
  2. AllComponentsReachedFirstState  
  This event is sent once all components of a group finished their first state transition.

- Operational States  

  Events received from the OSM will trigger an overall state change of all components (all components are requested to change their state).
  Once all components reached this new state an event is sent.
  Example: When `EV_OSM_RUN_ENTERED` is received, all components will be requested to go to "kOn". As soon as all components reached "kOn" the mapped event `EV_CM_ALL_COMP_OSM_RUN` is sent.

- Shutdown Use-Case

  The ComponentManagerProject will ignore the `EV_OSM_PREPARE_SHUTDOWN_ENTERED` event if an "on reason" was provided that prohibits going into shutdown (e.g. `EV_EH_PDMCC_DOMAIN_ON_REASON_SW_UPDATE`).

An example component configuration via plugin can be found here:

.. toctree::

     ../../../../../../extras/plugins/cm/fsmexamplecomponent/README.rst