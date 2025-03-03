====================
DefaultFunctionGroup
====================

--------------------
State diagram
--------------------

.. uml:: fsmdefaultfg.plantuml

This plugin is part of the StateManager configuration option.

This plugin sets the behavior of the DefaultFunctionGroup.

As per VRTE-requirement this FunctionGroup is intended to allow projects to easily add their own applications to the system.

Projects can configure applications to be part of the DefaultFunctionGroup. These applications will then be automatically started by StateManager when the system starts.
The DefaultFG can be seen as playground for projects without the need for further configuration. Just by assigning sample process(s) to DefaultFG- FunctionGroup states.
After the basic principles of working and configuring processes to the DefaultFG has been understood these applications can be moved to other project-specific FunctionGroups.