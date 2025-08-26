************
Introduction
************

The State Management (STM) is responsible for maintaining the state of an ECU and its components based on environmental and internal conditions. 
It is the central logic for specifying the behavior of an automotive device. State Management largely relies on configurable StateMachines.
State Management interacts with the Execution Management to request Function Group and the Machine State to
enter specific states that are determined by project requirements. StateMachine State might additionally depend on Network Management State.

State Management provides access to its internal state via ara::com services. A particular service implements one of
standardized service interfaces. Some service interfaces have fields for getting current state and other service interfaces are used for requesting
StateMachine State transitions.
AUTOSAR Adaptive Platform Application or Adaptive Application can use those service interfaces for reacting on the system state changes or for 
influencing the system state.

STM is not a typical platform component that is fully configured by the Adaptive AUTOSAR platform vendor.
STM remains a project specific component where the interface and the responsibilities are standardized. The internal logic remains in the 
responsibility of the project. 