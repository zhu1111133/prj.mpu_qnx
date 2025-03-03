*******************************
State Manager (project-daemon)
*******************************

The xAAP- State Management (STM) consists of one package maintained in only one repository. 

1. repository: stm-aap-state-management-project-shared-platform builds stm-project-daemon package

This repository contains the project-specific and generic code parts of the STM for the xAAP platform project.

================================
Project specific implementations
================================

The idea behind the project-daemon is that every project gets this platform reference implementation providing the functionality specified in AUTOSAR_SWS_StateManagement
and based on that each project can configure its behavior to their own needs via ARXML configuration.
The reference implementation is used to demonstrate that xAAP-STM fulfills the required features of

  - AUTOSAR SWS Statemanagement
  - AUTOSAR SWS Statemanagement_Ext
  - AUTOSAR SWS Statemanagement r23-11 for StateMachine related functionality
  - Show how the StateManager can be configured
  - Show an example of all possible configuration options
  - Show the correct usage of StateManager components for different use-cases


The project-specific part of the STM configures the generic STM sub-components by

- subclassing in `src/` and `include/`,
- providing additional project specific STM components in `src/` and `include/`
- providing generic plugins for providing as many interfaces as StateMachines and FunctionGroups found in the project configuration `extras/plugins/`, and
- implementing glue code for external interfaces in `extras/external_interfaces`.


For detailed information about the sub-components refer to their corresponding documentation at:

.. toctree::
   :maxdepth: 1
   :caption: Subcomponents

   extras/README.rst
