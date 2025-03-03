======
Extras
======

In this folder all plugins and external interfaces (via ara::com) are stored that the project needs to implement the project requirements.

plugins
-------

Plugins are functionalities that are loaded at start-up, using the PluginManager :need:`SC_STM_PLUGINMANAGER`

ara::com interfaces
-------------------

Here all project specific messaging interfaces are stored. AUTOSAR
Statemanager SWS requires the Statemanager to provide these project
specific interfaces \* TriggerOut \* RequestState \* UpdateAllowed \* UpdateRequest

The definition of these interfaces is done via arxml, the implementation of these interfaces is done here.


