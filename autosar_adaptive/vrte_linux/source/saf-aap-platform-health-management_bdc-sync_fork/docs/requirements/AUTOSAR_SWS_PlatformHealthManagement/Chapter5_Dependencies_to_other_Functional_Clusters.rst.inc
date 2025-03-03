*****************************************
Dependencies to other Functional Clusters
*****************************************

Platform dependencies
=====================

The interfaces within `AUTOSAR Adaptive Platform`_ are not standardized.


Dependencies on Execution Management
------------------------------------

The `Platform Health Management`_ functional cluster is dependent on the Execution Management Interface
[`DOC_SWS_2d_ExecutionManagement`_].

The Platform Health Management functional cluster might need some Process information from Execution Management
Interface [`DOC_SWS_2d_ExecutionManagement`_]. The exact form of the information is vendor specific and therefore not
standardized by AUTOSAR. However it is expected to include process states and function group states.


Dependencies on State Management
--------------------------------

The `Platform Health Management`_ functional cluster has an interface also with the State Management: If a failure is
detected within a `Supervised Entity`_ or via `Health Channel`_, `Platform Health Management`_ notifies State
Management on this failure.


Dependencies on Watchdog Interface
----------------------------------

The `Platform Health Management`_ functional cluster is dependent also on the Watchdog Interface.


Dependencies on other Functional Clusters
-----------------------------------------

It is possible for all functional clusters to use the Supervision mechanisms provided by the `Platform Health
Management`_ by using `Checkpoint`_ and the `Health Channel`_ as the other Applications.


Protocol layer dependencies
===========================

None.

