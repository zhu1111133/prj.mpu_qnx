************************
Configuration Parameters
************************

This chapter specifies a configuration model of `Health Monitoring`_. The options defined here are referenced/used in
chapter `Functional specification`_.

This configuration, which is abstract and platform-independent is supposed to be implemented/instantiated by the
specific platforms, e.g. by AUTOSAR AP.


.. _chap_3a_Oveall_conion__4fbce9d3:

Overall configuration
=====================

The configuration of a `Machine`_ (representing MCU, virtual machine, partition) is split into two
categories:

#. `ModeIndependentSettings`_ - containing only static information: what are possible `SupervisedEntity`_\ s and possible
   `Health Channel`_
#. `ModeDependentSettings`_ - containing all supervision function configurations.

It means all supervision configuration is fully mode-dependent.

A system is made of several `Machine`_. Therefore, `Health Monitoring`_ is allocated to a specific `Machine`_.

It is possible that there are several independent suppliers of software for the same `Machine`_. Therefore, each of
suppliers can supply any part of the configuration, for any configuration classes.

`ModeDependentSettings`_ contains also the configuration of watchdogs - but this part is not standardized (marked in
blue).

The definitions of `Machine`_ (machines/virtual machines/partitions) are assumed to be provided externally (by other
specifications) therefore they are only referenced here.

.. _fig_3a_HM_Configuration:

.. figure:: img/HM_Configuration.png
   
   Overall configuration
   

Mode-independent settings
=========================

_`ModeIndependentSettings` `ModeIndependentSettings`_ contain static information: what are possible
`SupervisedEntity`_\ s and possible `Health Channel`_.

Implementation hint: This part of configuration is typically used to generate the type-safe API to Applications.


.. _chap_3a_Supsed_Entity__e55a421e:

`Supervised Entity`_
--------------------

_`SupervisedEntity` A `SupervisedEntity`_ is a collection of `Checkpoint`_ s that can occur during the runtime of a
software.

A `SupervisedEntity`_ has the following options:

#. _`Name`: Globally unique name identifier, used by Applications
#. _`ID`\: Globally unique identifier (number)

Note that on AUTOSAR AP, the uniqueness of the name can be ensured by using a namespace as a part of the identification.

A `Checkpoint`_ has the following options:

#. `Name`_: Name, used by Applications, unique within the `SupervisedEntity`_.
#. `ID`_: Identifier of the `Checkpoint`_, unique within the `SupervisedEntity`_.

.. _fig_3a_HM_SupervisedEntity:

.. figure:: img/HM_SupervisedEntity.png
   
   `Supervised Entity`_
   
Note: On AUTOSAR AP, a `Supervised Entity`_ results with an enum, named after the `Supervised Entity`_ namespace and
name, with the enumerations corresponding to the checkpoints.


Mode-dependent settings
=======================

_`ModeDependentSettings` `ModeDependentSettings`_ contain all supervision function configurations.

Implementation hint: This part of configuration is typically used by non-generated code to perform the supervision at
runtime.


.. _chap_3a_Alive_Supion__5c5b5a39:

`Alive Supervision`_
--------------------

_`AliveSupervision` `AliveSupervision`_ checks the amount of reported alive indications within the
`AliveReferenceCycle`_, which is to be within `ExpectedAliveIndications`_ - `MinMargin`_ and
`ExpectedAliveIndications`_ + `MaxMargin`_.

`AliveSupervision`_ has the following options:

#. _`AliveReferenceCycle`\ `AliveReferenceCycle`_: time period at which the `Alive Supervision`_ mechanism compares the
   amount of received `Alive Indication`_ of the `Checkpoint`_ against the expected/configured amount.
#. _`ExpectedAliveIndications`\ `ExpectedAliveIndications`_: the amount of expected alive indications of the `Checkpoint`_
   within `AliveReferenceCycle`_
#. _`MaxMargin`\ `MaxMargin`_: amount of acceptable missing alive indications within `AliveReferenceCycle`_
#. _`MinMargin`\ `MinMargin`_: amount of acceptable additional alive indications within `AliveReferenceCycle`_
#. _`FailedReferenceCyclesTolerance`\ `FailedReferenceCyclesTolerance`_: acceptable amount of `AliveReferenceCycle`_\ s
   with incorrect/failed alive supervision

A `Checkpoint`_ uniquely identifies a specific location in source code. Different executions of the same
code (e.g. due to multithreading or running the same application in several instances) share the same Checkpoint
identification.

.. _fig_3a_HM_AliveSupervision:

.. figure:: img/HM_AliveSupervision.png
   
   `Alive Supervision`_
   

.. _chap_3a_Deaine_Supion__fc6c97e2:

`Deadline Supervision`_
-----------------------

_`DeadlineSupervision` `DeadlineSupervision`_ has the following options:

#. _`MaxDeadline`\ `MaxDeadline`_: longest time span allowed.
#. _`MinDeadline`\ `MinDeadline`_: shortest time span allowed.

.. _fig_3a_HM_Deadline_20_Supervision:

.. figure:: img/HM_DeadlineSupervision_v2.png
   
   `Deadline Supervision`_
   

.. _chap_3a_Logcal_Supion__87297f95:

`Logical Supervision`_
----------------------

_`LogicalSupervision` `LogicalSupervision`_ is a collection of `CheckpointTransition`_\ s.

**A LogicalSupervision can be seen one graph**.

As `LogicalSupervision`_ represents a graph, so it is possible to configure the initial and/or the final `Checkpoint`_\
s by referring to those `Checkpoint`_\ s.

_`CheckpointTransition` A `CheckpointTransition`_ has its _`Source`\ `Source`_ and _`Target`\ `Target`_ `Checkpoint`_.
One `Checkpoint`_ can have multiple Transitions - this way it is possible to configure merges and forks in the graph
(e.g. from A you can go to B or to C).

.. _fig_3a_HM_LogicalSupervision:

.. figure:: img/HM_LogicalSupervision_v2.png
   
   `Logical Supervision`_
   

Global Supervision
------------------

_`GlobalSupervision` A `GlobalSupervision`_ is an overall state of a software subsystem. There can be one or a few
`GlobalSupervision`_\ s per `Machine`_.

`GlobalSupervision`_ is a "worst-of" of all contained `LocalSupervision`_\ s.

_`LocalSupervision` `LocalSupervision`_ represents the state of a `SupervisedEntity`_. It comprises of all
AliveSupervisions, DeadlineSupervisions and LogicalSupervisions pertaining to a SupervisedEntity.

