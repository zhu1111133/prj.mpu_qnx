*******************************
State Manager (project-daemon)
*******************************

The XaaP- State Management (STM) consists of two packages maintained in two different repostories. 

1. repository: stm-aap-state-mananger builds into stm-generic-lib packages

2. repository: stm-aap-state-management-project-shared-platform builds stm-project-daemon packages

This repository contains the project-specific code parts of the STM for the XaaP platform project.
For the generic parts of the STM on which this repository depends refer to [stm-aap-state-manager]<https://dev.azure.com/bosch-denso-common/VRTE-StateManagement/_git/stm-aap-state-manager>.

================================
Project specific implementations
================================

The idea behind the project-daemon is that every project gets this platform reference implementation providing the functionality specified in AUTOSAR_SWS_StateManagement
and based on that each project can modify and extend this implementation to their own needs in a forked repository.
The reference implementation is used to demonstrate that XaaP-STM fulfills the required features of

  - AUTOSAR SWS Statemanagement
  - AUTOSAR SWS Statemanagement_Ext
  - Show how the Statemanager can be configured
  - show an example of all possible configuration options
  - show the correct usage of StateManager components for different use-cases


The project-specific part of the STM configures the generic STM sub-components by

- subclassing in `src/` and `include/`,
- providing additional project specific StM components in `src/` and `include/`
- providing state machine plugins in `extras/plugins/`, and
- implementing glue code for external interfaces in `extras/external_interfaces`.


For detailed information about the sub-components refer to their corresponding documentation at:

.. toctree::
   :maxdepth: 1
   :caption: Subcomponents

   extras/README.rst
   extras/plugins/cm/README.rst
   extras/plugins/eh/README.rst
   extras/plugins/fgm/README.md
   extras/plugins/osm/README.md
