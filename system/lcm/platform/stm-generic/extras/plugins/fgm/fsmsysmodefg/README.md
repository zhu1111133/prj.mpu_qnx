- [SysModeFunctionGroup](#sysmodefunctiongroup)
  - [statemachine diagram](#statemachine-diagram)
  - [intention](#intention)

# SysModeFunctionGroup
## statemachine diagram
![state diagram for SysMode FunctionGroup](fsmsysmodefunctiongroup.png "state diagram for SysMode FunctionGroup")
## intention
This plugin is part of the StateManager configuration option.

This plugin sets the behavior of the SysModeFunctionGroup.

As per VRTE-requirement this FunctionGroup is intended to allow projects to easily add their own applications to the system.

Projects can configure applications to be part of the SysModeFunctionGroup. These applications will then be automatically started by StateManager when the system starts.

Later on these applications shall be moved to specific FunctionGroups.