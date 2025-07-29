***********************************
Health Monitoring API specification
***********************************

This chapter specifies the API of `Health Monitoring`_ that is referred in other document parts. It is defined in
generic/abstract way, so that it can be implemented on different platforms. For exact API name and semantics please
refer to corresponding Platform specific documents ([`DOC_SWS_2d_WatchdogManager`_] in case of Classic Platform and
[`DOC_SWS_2d_PlatformHealthManagement`_] in case of Adaptive platform).


Provided API
============


Reporting `Checkpoint`_
-----------------------

_`ReportCheckpoint` `Health Monitoring`_ provides a method to report the current code location, represented by a
Checkpoint


.. code-block::

   ReportCheckpoint(CheckpointID id)


Reporting health status
-----------------------

_`ReportHealthStatus` `Health Monitoring`_ provides a method to report the health status information


.. code-block::

   ReportHealthStatus(HealthStatusID id, HealthStatus status)


Forwarding information between health monitoring components
-----------------------------------------------------------

`Health Monitoring`_ provides a method to report the information collected and determined by one `Health Monitoring`_
component, so that they can be forwarded to another `Health Monitoring`_ component.


.. code-block::

   ReportHealthMonitoring(HealthMonitoring monitoringData)


Init / DeInit
-------------

`Health Monitoring`_ provides a method to initialize the service.


.. code-block::

   Init()

`Health Monitoring`_ provides a method to deinitialize the service.


.. code-block::

   DeInit()


Retrieving Supervision Status from application
----------------------------------------------

`Health Monitoring`_ provides a method to report the Local Status of a `Supervised Entity`_ to the application.


.. code-block::

   GetLocalStatus(LocalStatusType* LocalStatus)

`Health Monitoring`_ provides a method to report the Global Status to which the specified `Supervised Entity`_ belongs
to the application.


.. code-block::

   GetGlobalStatus(GlobalStatusType* GlobalStatus)


Assumed API
===========

This section specified an API that is used by `Health Monitoring`_.


Triggering error handling
-------------------------

`Health Monitoring`_ provides a method to trigger a defined error handler, providing the identifier of this error.


.. code-block::

   TriggerErrorHandler(ErrorID id)


Controlling watchdog
--------------------

`Health Monitoring`_ provides a method to control the watchdog drivers.


.. code-block::

   ControlWatchdog(ControlData control)

