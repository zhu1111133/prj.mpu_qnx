========================
UpdateFG - FunctionGroup
========================
-------------
State diagram
-------------

.. uml:: fsmupdatefg.plantuml


This plugin can be treated in the same manner as the DefaultFunctionGroup. 
The function group UpdateFG contains the mandatory states Off and Verify, as well as 
On and ErrorState, so that it can support update sessions according to AUTOSAR workflow.

This plugin sets the behavior of the UpdateFG function group.

As per VRTE-requirement this FunctionGroup is intended to allow projects to easily add their own applications to the system 
and test an update session. Note: the DefaultFunctionGroup could be also used for the same purpose. So that even more complex
scenarios can be tested by having two function groups capable to support update sessions.

Projects can configure applications to be part of the UpdateFG in the same manner as they can do with the DefaultFunctionGroup.