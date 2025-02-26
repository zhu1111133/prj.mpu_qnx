==========================
PlatformFG - FunctionGroup
==========================
-------------
State diagram
-------------

.. uml:: fsmplatformfg.plantuml


This plugin is part of the StateManager configuration option.

This plugin sets the behavior of the PlatformFunctionGroup.

PlatformFG is intended to use for separating UCM and Diag processes from MachineFG to gain considerable startup performance.

It is not intended that projects add any process except UCM and Diag to the PlatformFG. It should only be used for Platform setup.