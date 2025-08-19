####
 FAQ
####

=================
STM Components 
=================

---------------------------------
What is Component State?
---------------------------------

.. warning:: DISABLED

The component state - as defined by ARA as "fine-grained mode management" - handles the behavior of already running executables. It allows you to sync the behavior of multiple applications in your machine.
To handle the components and their states the ``ComponentState Manager -CM`` has been designed.

----------------------------------------------
What is DomainHandling via DomainManagement?
----------------------------------------------

.. warning:: DISABLED

The design idea of the ``StateManager`` is, that it is only concerned with local applications. Additionally we follow the design idea of rather having a set of coupled statemachines instead of having one huge central statemachine.
For ``DomainManagement`` this results in the design idea to have separate domaincontrol applications on the master domain designed to control one domain each, with the help of the VirtualMachineManager. 
This enables the projects to de-couple the pure state handling of domains from the domain specific interfaces.

As an example let us take the different requirements for domain start-up of an ARA domain and an Android domain. 
These domain specific start-up/control/shutdown requirements are handled in the domaincontrol applications, whereas the interface between StateManager and the domaincontrol applications can remain the same.

=================
STM configuration
=================

---------------------------------
Is the Statemanager ready to use?
---------------------------------

Yes. The source code is compiled once. The project specific configuration is done at ARXML level. 
The configuration is parsed by the STM daemon at startup or during an update session.

------------------------------------------------------------------
Is there a configuration tool to fully configure the StateManager.
------------------------------------------------------------------

Yes. The xAAP STM solution (R24-04) implements the interfaces defined in AUTOSAR 21-11 but the configuration for StateMachines specified since AUTOSAR 22-11
to AUTOSAR 24-11. Via Tooling each project can fully configure at ARXML. The deployed configuration is then parsed by the STM daemon at startup time
or during an update session.

------------------------------------------------------
What items are configurable via arxml Adaptive AUTOSAR 
------------------------------------------------------

StateManager takes some configuration from the MachineManifest and the ExecutionManifests. 
In the current implementation (R24-04) the following items are taken from the flatcfg-configuration:

Based on AUTOSAR TPS Manifest:

 - Software Cluster
 - FunctionGroups
 - and their child elements

Via AdminData 
 - StateMachine and related elements 
 - NetworkHandle to InstanceID to StateMachine mappings
 - several Timeoutvalues

For more details see: 

- :ref:`StateMachine configuration documentation<state_machine_configuration_docu>`
- :ref:`GenericModuleInstantiation configuration<generic_module_instantiation_config>`

----------------------------------------------------
What parts are in the responsibility of the project?
----------------------------------------------------

The project needs to clarify the requirements for StateManager with the customer. This include mainly - but not only - these tasks:

 - Clarify with the customer how the system shall behave
 - Clarify with Project Architects and EXM how your StateMachines and FunctionGroups design shall be
 - Which applications shall get started
 - How are they grouped (FunctionGroups)
 - What FunctionGroupStates do these FunctionGroups have
 - Define your StateMachines
 - From external

   - µC (car networks, DIO’s, BswM/RTE-Modes)
   - For the interaction between the STM StateMachines

See also : :ref:`StateMachine concept complete documentation<state_machine_general_concept>`.

------------------------------------------------------------------
How do I group executables into FunctionGroups and StateMachines?
------------------------------------------------------------------

FunctionGroups represent an entity that provides a certain functionality.

To define different sub-functionalities, or different characteristics of the functionality different states of the FunctionGroup can be defined. These states define what executables of this FunctionGroup are running with what parameters and which are not running.

So if you are able to develop a maintainable and well-arranged FunctionGroup the grouping is OK.

If the FunctionGroup becomes too big and confusing, it's probably better to split the FunctionGroup.

StateMachines give the project the complete control for determine at any point in time the combination of FunctionGroups in defined FunctionGroupStates belonging to the same StateMachine. Since a StateMachine State allows to set FunctionGroups, NmNetworkHandles and (in case of the StateMachine of type Controller) other StateMachines in certain states and even in a certain chronological order.

See also : :ref:`StateMachine concept complete documentation<state_machine_general_concept>`.

