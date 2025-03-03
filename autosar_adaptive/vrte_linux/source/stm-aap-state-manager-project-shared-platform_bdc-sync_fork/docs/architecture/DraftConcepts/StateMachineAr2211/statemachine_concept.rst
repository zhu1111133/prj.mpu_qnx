**********************************************
State Machine Configuration based on AR-22-11
**********************************************

Motivation
-------------

The configuration of State Machines at the levels FunctionGroup, ComponentManager and OperationalStateManagement is an essencial part
of the XAAP State Management business logic.

Before AUTOSAR 22-11 there was no possibility to configure the State Machines via ARXML configuration, and therefore a hard-coded
solution was implemented, where the State Machine and its allowed transitions were hard coded in the State Management source code.
In that way, for each configuration change, or new project configuration, part of the State Management source code had to be re-compiled 
and deployed in the target.

.. uml:: diagrams/component/config_before_22_11.puml

After AUTOSAR 22-11 the configuration of State Machines can be done at ARXML level. This big improvement allows that the State Management
source code is compiled and deployed once, since it concetrates in the generic implementation of the State Management, leaving the 
project specific configuration for State Machines to be modelled at ARXML level. The configuration is then converted to Flatbuffers and 
parsed during runtime by the State Management daemon.

.. uml:: diagrams/component/config_after_22_11.puml

Current solution until AUTOSAR 22-11 migration 
-----------------------------------------------

The preparations for the AUTOSAR 22-11 migration already started. Therefore, the configuration of Machine States via ARXML will be 
possible even using the XAAP State Management with AUTOSAR 21-11 as base. The following sections describe how to model such configuration.

-----------------------------------
State machine ARXML configuration
-----------------------------------

.. toctree::
    :maxdepth: 3

    statemachine_config.rst

---------------------------------------
State Machine Manager (SMM) concept
---------------------------------------

.. toctree::
    :maxdepth: 3

    smm_concept.rst

