******************
User Documentation
******************

.. contents:: Table of Contents
   :backlinks: none
   :depth: 3

Introduction
------------
The FunctionGroupManager - FGM is a STM internal subcomponent used for coordinating function group state change requests coming either from AR-application or Platform SW components.
For that purpose the FGM receives STM internal events, translates them to FSM events to trigger the statemachine logic. FGM gets back a response event from statemachine and triggers the exm::StateClient interface for set/get states
of FunctionGroups towards Execution Manager (ExM). 
The response from ExM (either confirmation of a successful FunctionGroup state transition or an error result) is again translated to an FGM event and corresponding actions are triggered.
This could be setting the notifier field of the triggering request interface or an preconfigured error recovery action.


Available functionality
-----------------------

- Provide the internal interface between StartupManager (SM - StM subcomponent) for activation function group.
- Provide the internal interface between Operation State Manager (OSM - StM subcomponent) for sync with OSM state.
- Provide the internal interface between Event Handler (EH - StM subcomponent) for request/release/update function group state.
- Communicate between StM and ExM for get/set state of FunctionGroup.


Project specific configuration
-------------------------------

The project specific FGM business logic is currently configurable and realized via so called statemachine plugin shared libraries which can be loadad and even updated at runtime.
With the delivered platform reference implementation the function group configuration is given as shown below.

   .. uml:: ../../../../../../docs/architecture/SequenceDiagrams/internal/08_system-partitioning.puml

The configuration of Functiongroups and their states and mapped processes is well defined in Autosar Adaptive 21-11 ff.
How this configuration works is described in chapter ``configuration and integration``.

- MachineFG is a mandatory special function group defined in ARA and usually contains the platform core SW processes.
- PlatformFG contains Diag and UCM processes as Platform core proccesses which are started in second step after MachineFG state Startup has been reached in order to accelarate the basic system startup.
- Optional function group (DefaultFG) is intened to be a playground for customer application processes. The initial state of DefaultFG will be "On" while MachineFG is in StartUp and "Off" while Point of No Return reached.


Plugins for function group
--------------------------

.. toctree::

   ../../../../../../extras/plugins/fgm/fsmmachinefg/README.rst
   ../../../../../../extras/plugins/fgm/fsmplatformfg/README.rst
   ../../../../../../extras/plugins/fgm/fsmdefaultfg/README.rst
   ../../../../../../extras/plugins/fgm/fsmupdatefg/README.rst
    
