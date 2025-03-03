.. _INSTANCE_SPECIFIER:

******************
Instance specifier
******************

**Instance specifiers** are used to uniquely identify ports. As AUTOSAR adaptive supports multiple instantiations, 
the port name itself is not sufficient [1]_. 
Therefore, the instance specifier is the "short name path" from the executable to the port prototype, following the pattern: 
*Executable.shortName/RootSwComponentPrototype.shortName/SwComponentPrototype.shortName/.../PortPrototype.shortName*

Instance specifiers are used at design time in the meta-model and implementation to abstract from run-time specifics 
(like in COM, abstracting from the network binding) 
or enable dynamic (deployment time) binding (like constructing supervised entities in PHM by defining ``RPortPrototypes`` 
in adaptive applications).

In the following example, software component *SWC* is instantiated twice, so the port cannot uniquely be identified.
With the qualified path in the composition hierarchy, the port can be identified precisely - already at design time.

.. figure:: images/instance-specifier/Instance_Specifier.png
   :width: 300pt
   :align: center
   :alt: Instance specifier
   :name: instance-specifier

   *Figure:* Example: Instance Specifier

----

.. [1] precisely: they are used to identify service port prototype instances within the AUTOSAR meta-model

AUTOSAR Application Structure
=============================

An *executable* is the top-level element in the AUTOSAR application structure. It contains the *RootSwComponentPrototype*
which is of type *SwComponentType*. A *SwComponentType* could either be a *CompositionSwComponentType* or a *AdaptiveApplicationSwComponentType* 
(in this context). As *CompositionSwComponentType* aggregates  *SwComponentPrototype* which is of type *SwComponentType*, a component hierarchy can be created 
(see following picture). 

For more details see *Application Structure* in [2]_.

.. figure:: images/instance-specifier/Application_Structure.png
   :width: 400pt
   :align: center
   :alt: Application Structure
   :name: application-structure

   *Figure:* Application Structure

With that, you can easily derive the instance specifier for the following example (see B5 in [2]_):

.. figure:: images/instance-specifier/Application_Structure_Example.png
   :width: 400pt
   :align: center
   :alt: Instance specifier
   :name: application-structure-example
   
   *Figure:* Application Structure Example


Correlation to Instance Identifiers in ara::com
===============================================

Instance identifier are run-time elements from ara::com. They are specified in the deployment manifest and assign a 
specific network binding to the respective service port. With that, AUTOSAR provides the possibility to decouple service
definition from the specific and deployment dependent network binding. See chapter 4.8.1, *Instance Identifiers and Instance 
Specifiers* in [3]_ for more details.

In the example above (Figure `Example: Instance Specifier <instance-specifier>`_) different network bindings can be assigned, e.g.:

- *executable/SWC_Instance1/P* -> SOME/IP 
- *executable/Composition_Instance/SWC_Instance2/P* -> IPC 

More detailed information how to specify the deployment mapping, see 
`ipc deployment example <https://docs.platform.ara.bosch-cloudia.com/develop/VRTE-Communication/com-communication-manager/latest/docs/product_documentation/howTos/ipc_rollout/ipc-deployment-configuration.html>`_.

Instance Identifiers in other AUTOSAR platform function clusters
================================================================

Instance identifiers are also used in other AUTOSAR platform function clusters.

Crypto
    identify application specific key slots, certificates and crypto provider (see *7.4.1 Crypto Provider*, [4]_)

Diagnostics
    identify application specific diagnostic interface to dynamically (deployment time) provide diagnostic services (see [5]_)

Intrusion Detection System
    to identify software and function clusters, if they generate generate security events (see *7.2 Event Generation*, [6]_)

Log and Trace
    to identify the application specific logger instance (see *7.3.2.1 Log message model*, [7]_)

Persistency
    to identify the application specific key-value and/or file storage (see *7.2.2.1 Handling of General Errors*, [8]_)

Platform Health Management
    to identify the application specific supervised entity and/or health channel (see *Multiple processes and multiple instances*, [9]_)

----

.. [2] AUTOSAR_AP_TPS_ManifestSpecification
.. [3] AUTOSAR_AP_EXP_ARAComAPI
.. [4] AUTOSAR_AP_SWS_Cryptography
.. [5] AUTOSAR_AP_SWS_Diagnostics
.. [6] AUTOSAR_AP_SWS_IntrusionDetectionSystemManager
.. [7] AUTOSAR_AP_SWS_LogAndTrace
.. [8] AUTOSAR_AP_SWS_Persistency
.. [9] AUTOSAR_AP_SWS_PlatformHealthManagement
