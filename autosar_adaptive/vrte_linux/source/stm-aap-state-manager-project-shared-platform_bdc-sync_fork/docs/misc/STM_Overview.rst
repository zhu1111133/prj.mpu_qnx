**************************************
STM architecture principles and design
**************************************

############################################
State hierarchies and related STM-components
############################################

The StateManagement Cluster Software component is responsible to handle states in the system. States can be grouped into 4 different levels - see picture below.
Each level considers a different scope of state handling. The higher level state triggers state changes of the lower level. And vise versa - the higher level statemachine state is only **reached** ´(#events-xxx_entered-vs-xxx_reached)´ when all triggered state changes on the lower level have been completed.

.. _state_hierarchy-reference-lavel:

.. image:: ../images/StateHierarchy.png


---------------------------------
Machine State = Operational State 
---------------------------------

The machine state represents the overall state of the complete machine (or domain). It can only exist one state of the "Machine State" at a time. 
To handle the Machine State the STM internal subcomponent ``OperationalState Manager (OSM)`` has been designed. In STM terminology the ``Machine State`` is called ``Operational State`` of the Machine and shall not be confused with the FunctionGroup State *MachineFG*, which is just a FunctionGroup state as any other.
- The ``OSM`` can also be used to control any other global state.
- The ``OSM`` can handle multiple instances of OSM StateMachines - one for each global state.

-------------------
Functiongroup State
-------------------

A ``Functiongroup state`` - as defined by ARA - controls the behavior of each single one defined FunctionGroup. Every machine can - and should - define any number of FunctionGroups. 
Functiongroup states handle system behavior on executable level. With Functiongroup states it can be controlled which executable is running.
To handle the Functiongroup states the STM internal subcomponent ``Function Group Manager (FGM)`` has been designed.
- The ``FGM`` handles multiple FGM StateMachines - one for each FunctionGroup.

---------------
Component State
---------------

The component state - as defined by ARA as "fine-grained mode management" - handles the behavior of already running executables. It allows you to sync the behavior of multiple applications in your machine.
To handle the components and their states the ``ComponentState Manager -CM`` has been designed.

-----------------------------------
DomainHandling via DomainManagement
-----------------------------------

The design idea of the ``StateManager`` is, that it is only concerned with local applications. Additionally we follow the design idea of rather having a set of coupled statemachines instead of having one huge central statemachine.
For ``DomainManagement`` this results in the design idea to have separate domaincontrol applications on the master domain designed to control one domain each, with the help of the VirtualMachineManager. 
This enables the projects to de-couple the pure state handling of domains from the domain specific interfaces.

As an example let us take the different requirements for domain start-up of an ARA domain and an Android domain. 
These domain specific start-up/control/shutdown requirements are handled in the domaincontrol applications, whereas the interface between StateManager and the domaincontrol applications can remain the same.

-------------------------------
Implementation of Statemachines
-------------------------------
A general concept of the StateManager is that we use many small distributed statemachines instead of having few huge statemachines.
The intention is that each hierachical statemanagement level can contain several state machines, and the different statemachines interact be exchanging events.
To enable the project to do this, the StateManager framework of .. _this_repsoitory: https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager-project-shared-platform,
provides a statemachine interface that must be used to add a project specific statemachine.

Each single statemachine must fulfill this interface,
  * `acceptEvent`

and can send itself events to other StM components by using itself the `acceptEvent` interface of the ``EventHandler (EH)``.
But the implementation of the statemachine is fully up to the project.

--------------------------
SMC statemachine generator
--------------------------

The tool ``StateMachineCompiler - SMC`` is provided by us in our reference implementation **as an example** for a statemachine template. A documentation of the SMC features is available as well.

Latest version of SMC is available as conan package created by this_repository: https://platformara.jfrog.io/ui/repos/tree/General/vrte-rbdn-conan-snapshots-local/vrte-ci/smc-generator .

.. warning:: This SMC generator is provided only so that we are able to generate statemachines efficiently. This is a tool under private license and no support is given.
 
We choose SMC for these reasons:

* no hidden code
* all relevant code is generated
* no linked library
* supported features

  * handling of hierarchical state machines
  * entry/exit/transition actions
  * internal and external transitions
  * ANY transition (default if no other condition matches)
  * deferred events
  
* design for test
  * UnitTests
  * ModuleTests

* easy of use
* clear split of generated and manually written extensions
* well documented
* easily readable text description file
* reviews of changes in description files possible
* easy check if implementation matches the ARC-model
* reviews of logic in description files possible
* easy to create generators from ARC-tool to description file.

It can be used as playground or as an example by any project, but is by no means mandatory.

.. note:: There is no fsm-Editor available, or intended. The fsm-Files are easily readable text files, so any text editor will do.

Any project can decide to use their own - well known - statemachine template, or implement statemachine manually. As long as the used statemachine, processes the events provided via the `acceptEvent`-Interface it works.


Events: xxx_entered vs. xxx_reached
-----------------------------------

StM uses a set of synchronized statemachines.
By design a statemachine .._wikipedia https://en.wikipedia.org/wiki/Finite-state_machine is always in a state, so state transitions are timeless. 
For synchronized statemachines the problem arises that a state is only fully reached when all triggered actions are completed - which might be a recursive scenario.

Here an example:

* An event will be send when statemachine `Machine_A` **enters** state `State_X` `Machine_A_Entered_X`.
* This event triggers further state changes in `Machine_B` to **enter** state `State_Y` _immediately_, and `Machine_C` to **enter** state `State_Z` _immediately_.
* Both statemachines may generate the event `Machine_B_Entered_Y` and `Machine_C_Entered_Z` respectively.
* But both state changes trigger actions that might take some time.
* If the all triggered actions are done, an event shall be generated that is processed by the respective statemachine.
* Only when all actions are done the `Machine_B` and `Machine_C` have **reached** the state `State_Y` and `State_Z` and send the events `Machine_B_Reached_Y` and `Machine_C_Reached_Z` respectively.
* As both `State_Y` and `State_Z` must be **reached** to conclude that now all actions are done for `Machine_A` to have **reached** the state `State_X`, only when the last event for the triggered actions has been received, also `Machine_A` will send the event `Machine_A_Reached_X`.

#########################################################
Statemanagement Subcomponent Structure and Plugin Concept
#########################################################

The design of the overall Statemanagement SW-Component is driven by the idea to separate generic code into a library ``stm-generic`` apart from the project specific code in ``stm-project-daemon``. 
Every new project can take the platform reference implementation as a starting point and may fork into project specific branches or repositories. 
Especially the business logic configuration as well as the provided and required interfaces are separated into plugins. This enables the customer to deploy his own business logic and gives full flexibility with respect to the interfaces intended to be used.
See image below!

.. image:: ../images/STM_project_vs_generic_1.png

The Statemanagement SW-Component consists of several subcomponents as described on architecture level. Here we will give an user documentation of the different subcomponents regardless if the code belongs to generic or project specific repository.

.. toctree::
    :maxdepth: 1
  
    ../../src/bosch/vrte/stm/ecucfg/docs/detailed_design.rst
    ../../src/bosch/vrte/stm/eh/docs/detailed_design.rst
    ../../src/bosch/vrte/stm/fgm/docs/detailed_design.rst
    ../../src/bosch/vrte/stm/osm/docs/detailed_design.rst
    ../../src/bosch/vrte/stm/cm/docs/detailed_design.rst
    ../../src/bosch/vrte/stm/sm/docs/detailed_design.rst
    ../../src/bosch/vrte/stm/nm/docs/detailed_design.rst
    ../../src/bosch/vrte/stm/sh/docs/detailed_design.rst