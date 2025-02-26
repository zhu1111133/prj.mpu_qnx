#########################
Product Documentation
#########################

************
Introduction
************
The Platform Health Management (PHM) is responsible to supervise the execution of applications, monitor their status
and accordingly notify the State Manager about the status or trigger a watchdog action in case there is no response
from State Manager.

***********
Interaction
***********
.. image:: images/interactionphmdoc.png

******************************
Features/ Main Functionalities
******************************

Supervision of applications
============================

To supervise the execution of applications, Adaptive AUTOSAR defines
several supervision mechanisms (Alive Supervision, Deadline Supervision
and Logical Supervision). These supervisions can be carried out based on
application, reporting various points in its program referred to as
checkpoints.

**Note**: Health Channel Monitoring is now deprecated in PHM and would be
removed from future AUTOSAR Specifications.

**Deadline Supervision**

This supervision checks whether the execution time between two
Checkpoints is within configured minimum and maximum time limit.

**Note**: Consecutive reporting of Source Checkpoints without reporting of
target Checkpoint in between will be considered as a supervision failure.

**Alive Supervision**

This supervision checks whether the reported alive indications are within
configured minimum and maximum alive indications.

**Logical Supervision**

This supervision checks whether the reported checkpoints follow a predefined
control flow graph. This graph includes initial checkpoints, final checkpoints as well as
allowed transitions.

**Collection of supervisions - Local Supervision**

Local Supervision is the collection of supervisions (e.g. a supervised entity).
It can be one or multiple instance of all 3 supervision types (alive,
deadline and logical).

Local Supervision status is
  - OK if, there is no failure in any of the deadline,
    alive or logical supervision that is configured for the Supervised entity.
  - FAILED if, one of the configured alive supervisions is failed but still can heal
    AND all other configured supervisions are ok. 
  - EXPIRED if, there is a failure in at least one of the deadline,
    alive or logical supervision configured for the Supervised entity.

**Note**: Once a local supervision is EXPIRED, it cannot go back to OK.

**Collection of local supervisions - Global Supervision**

It summarizes the Local Supervision Status of a configured group of
Supervised Entities pertaining to a software subsystem.

Due to this, there can be one or more Global supervision status.

A Global Supervision status is:
  - OK (=0) if, Local Supervision status of the configured group of
    Supervised entities are OK.
  - EXPIRED (=2) if, Local Supervision status of at least one of the
    Supervised entity in the configured group is EXPIRED.

**Note**: Once a global supervision is EXPIRED, it cannot go back to OK.

*********
API List
*********

Public APIs
============

.. toctree::
    :maxdepth: 1

    ../include/ara/phm/docs/interface.rst

GMock APIs (testing)
====================

.. toctree::
    :maxdepth: 1

    ../include/ara/phm/docs/interface_mocks.rst

*****************************
Configuration and Integration
*****************************
Configuration information/hint for application developers (SE interface arxml)
==============================================================================

The tooling which generates the PHM configuration files validates the following constraints:

- Logical Supervision
    - Set of initial checkpoints is not empty
    - Set of final checkpoints is not empty
    - Set of transitions is not empty
    - Each initial checkpoint is a source checkpoint of at least one transition
    - Each final checkpoint is a target checkpoint of at least one transition
    - Each transition is on a path from an initial checkpoint to a final checkpoint
    - The source checkpoint of each transition is not a final checkpoint

  Note: The source checkpoint of a transitions can be identical to the target checkpoint.

Similar documentation for the following PHM features are in work:
  - Alive Supervision
  - Deadline Supervision
  - Local Supervision
  - Global Supervision
  - Recovery Notification

Example configurations are available in "tests/VRTE_BT/manual_test/model".

Configuration information/hint for Integrator
==================================================

Following points to be considered:

  - SupervisionModeCondition must be configured for every Global supervision 
  - Function group state must be configured and referenced in every SupervisionModeCondition
  - All supervisions will be activated regardless the configured SupervisionModeCondition (See section Supervision Mode in :doc:`known_limitations` )


Deadline, Alive, Logical and Local Supervision configurations
=============================================================

All supervisions for a supervised entity shall
be configured in the arxmls (based on TPS Manifest specification).

Examples can also be found in "tests\VRTE_BT\manual_test".

Each Supervised entity can have zero, one or many Deadline and Local Supervisions.

Global Supervision configuration
================================

Global Supervisions configurations are to be done in arxml files and will be converted to ecucfg file.
Example arxml configurations are provided in folder "tests\VRTE_BT\manual_test\model".

Global Supervision aggregates Local Supervisions of a group of Supervised Entities.

.. _Watchdog Usage:

Watchdog Usage
===============

The PHM Daemon can optionally be configured to service one or multiple watchdog devices.
Only simple kicker-watchdogs are supported, no window watchdogs.
The watchdog devices are configured via the PHM Daemon Configuration (see below for details).

PHM Daemon Configuration
========================

The behavior of PHM Daemon can optionally be further configured by an integrator with parameters that are not defined by the AUTOSAR standard. This configuration is based on SDG ARXML elements.
The aim of this configuration is to fill any gaps in the AUTOSAR standard (e.g. watchdog configuration) but also fine-tune the behavior for PHM Daemon according to the
current usage scenario (e.g. increasing/decreasing buffer sizes).

These configuration options include:

* Configuration of PHM Watchdog servicing
* Configuration of PHM internal buffer sizes and periodicity
* Configuration of PHM shutdown behavior

PHM Daemon Configuration in detail
----------------------------------

The PHM Daemon uses several buffers internally to evaluate the reported checkpoints once every daemon cycle.
The buffers need to be large enough to store checkpoints until they are evaluated. This timespan is determined by the `periodicity` parameter.
If `periodicity` is set to 20ms, the buffers need to be large enough to store all checkpoints that may be reported in a 20ms timespan.

**bufferSizeSupervisedEntity**

The `bufferSizeSupervisedEntity` specifies the maximum number checkpoints that can be stored for a SupervisedEntity in between PHM Daemon cycles.
Each SupervisedEntity will have its own buffer with the configured size.

.. NOTE::
  Currently, the `bufferSizeSupervisedEntity` parameter is not supported.

**bufferSizeAliveSupervision**, **bufferSizeDeadlineSupervision**, **bufferSizeLogicalSupervision** 

Each configured supervision maintains its own buffer within the PHM Daemon that is used for sorting checkpoints according to timestamp and for checkpoint evaluation.
Again, the buffer size specifies the maximum number of checkpoints that need to be stored for any Alive-, Deadline-, Logical supervision in between PHM Daemon cycles.

**bufferSizeLocalSupervision**, **bufferSizeGlobalSupervision**

The Local-, Global supervision buffers store changes of underlying supervisions in between Phm Daemon cycles.
Each Local- and Global supervision instance maintains its own buffer.
The Local supervision buffer stores the changes of any underlying Alive-, Deadline-, Logical supervision that was configured for this Supervised Entity.
Similarly, the Global Supervision buffer stores the changes of its Local Supervisions in between daemon cycles.
The buffer size specifies the maximum number of supervision changes that can be stored in between PHM daemon cycles.

**periodicity**

The `periodicity` specifies the PHM Daemon cycle time in ms. The PHM Daemon will do the evaluation of all supervisions once every daemon cycle.
The default `periodicity` is 10ms if not otherwise configured.

.. NOTE::

  The `periodicity` has an impact on the failure detection time and the resource consumption.
  A smaller `periodicity` leads to supervisions being evaluated more often, such that any failures are detected earlier.
  More frequent evaluation will require more CPU resources, but PHM buffer sizes can be reduced since checkpoints need to be stored for a smaller time period.
  A larger `periodicity` leads to supervisions being evaluated less often, such that failures are detected later.
  In this case less CPU resources are needed, but the buffer sizes need to be larger. PHM Daemon needs to store checkpoints for a larger time period until evaluation.

**enableTerminationRequest**

If `enableTerminationRequest` is true, the PHM Daemon can be shutdown by a SIGTERM signal.
By default, the PHM daemon will ignore SIGTERM, SIGINT or other termination signals and cannot be shutdown.

Example configuration steps:

1. Determine the `periodicity` configuration of PHM Daemon based on project requirements and available resources
2. Identify the worst case scenario that leads to highest frequency of checkpoints being reporting for any Supervised Entity

  - The `bufferSizeSupervisedEntity` must be set at least to the highest number of checkpoints reported within the `periodicity` time period for any SupervisedEntity

3. Identify the worst case scenario for any of Alive-, Deadline-, Logical supervisions

  - The `bufferSizeAlive/Deadline/Logical` must be set at least to the highest number of checkpoints reported within the `periodicity` time period for the respective supervision type

4. Identify the worst case scenario for any supervision state transitions

  - Example: Alive supervision might change from OK->FAILED->OK, all supervision types may change between OK->DEACTIVATED->OK in case of process restarts
  - The `bufferSizeLocal/GlobalSupervision` should be set to the maximum number of state transitions that may happen within the `periodicity` time period

The PHM Daemon can be optionally configured to service one or multiple watchdogs.
Each watchdog configuration includes the following parameters:

**deviceFilePath**

The full file path to a device file that is used for interfacing with a watchdog device. Example: /dev/watchdog

**maxTimeout**

The maximum timeout of the watchdog device in ms. PHM Daemon will reconfigure the watchdog device to this timeout if the watchdog is not already configured to this timeout.

.. NOTE::

  The PHM Daemon executes in cycles and will service each watchdog once every cycle.
  Therefore, the PHM Daemon cycle time (set by the `periodicity` parameter) must be less than the `maxTimeout` value of any watchdog.
  Due to timer tolerances and minor variations in the PHM Daemon cycle time that may occur under high load, it is recommended to configure the `maxTimeout` > 2 * `periodicity`. 
  As of now no window watchdogs are supported, therefore no `minTimeout` parameter is available.

**deactivateOnShutdown**

If `deactivateOnShutdown` parameter is set to true, the watchdog device will be deactivated when PHM Daemon shuts down.
Deactivation of the watchdog device is done by setting option `WDIOS_DISABLECARD` on the watchdog device and closing the file descriptor to the device file.

.. NOTE::

  By default, PHM Daemon is deactivating the watchdog device on shutdown if not configured otherwise.
  If PHM Daemon shutdown is disabled (see `enableTerminationRequest` below), configuring `deactivateOnShutdown` to true does not make sense and will lead to a warning.

**requireMagicClose**

If `requireMagicClose` is true, PHM Daemon will write the magic close character 'V' to the watchdog device when deactivating the device.

.. NOTE::

  In case `deactivateOnShutdown` is false, PHM will not deactivate the watchdog device. 
  In this case, specifying `requireMagicClose` to true does not make sense and will lead to a warning.


PHM Daemon Configuration in ARXML
---------------------------------

Prerequisite: For using Adaptive Studio, you need to load the PHM SDG definitions to add support for PHM Daemon configuration elements.

The PHM Daemon configuration is done by extending the `Machine` definition in ARXML.
Within Adaptive Studio, you can add a `GenericModuleInstantiation` as a child element to a `Machine` to specify buffer sizes, periodicity and shutdown behavior in xAAP editor.

An example definition in ARXML looks as follows::

    <MACHINE>
      <SHORT-NAME>testframework_machine</SHORT-NAME>
      <MODULE-INSTANTIATIONS>
        <GENERIC-MODULE-INSTANTIATION>
          <SHORT-NAME>PhmModuleInstantiation</SHORT-NAME>
          <ADMIN-DATA>
            <SDGS>
              <SDG GID="xAAP">
                <SDG GID="PhmConfig">
                  <SD GID="bufferSizeAliveSupervision">10</SD>
                  <SD GID="bufferSizeDeadlineSupervision">20</SD>
                  <SD GID="bufferSizeGlobalSupervision">16</SD>
                  <SD GID="bufferSizeLocalSupervision">15</SD>
                  <SD GID="bufferSizeLogicalSupervision">50</SD>
                  <SD GID="bufferSizeSupervisedEntity">100</SD>
                  <SD GID="periodicity">20</SD>
                  <SD GID="enableTerminationRequest">true</SD>
                </SDG>
              </SDG>
            </SDGS>
          </ADMIN-DATA>
        </GENERIC-MODULE-INSTANTIATION>
      </MODULE-INSTANTIATIONS>
    </MACHINE>


For adding watchdog configurations to the PHM Daemon, an `xAAP` child element can be added to the `Machine` followed by a `Watchdogs` child element.
Any number of watchdog configurations can be added as children to the `Watchdogs` element.

An example definition in ARXML with a single watchdog looks as follows::

      <MACHINE>
        <SHORT-NAME>testframework_machine</SHORT-NAME>
        <ADMIN-DATA>
          <SDGS>
            <SDG GID="xAAP">
              <SDG-CAPTION>
                <SHORT-NAME>xAAP_0</SHORT-NAME>
              </SDG-CAPTION>
              <SDG GID="Watchdogs">
                <SDG-CAPTION>
                  <SHORT-NAME>Watchdogs_0</SHORT-NAME>
                </SDG-CAPTION>
                <SDG GID="Watchdog">
                  <SDG-CAPTION>
                    <SHORT-NAME>Watchdog_0</SHORT-NAME>
                  </SDG-CAPTION>
                  <SD GID="deviceFilePath">/dev/watchdog</SD>
                  <SD GID="maxTimeout">100</SD>
                  <SD GID="deactivateOnShutdown">true</SD>
                  <SD GID="requireMagicClose">false</SD>
                </SDG>
              </SDG>
            </SDG>
          </SDGS>
        </ADMIN-DATA>
      <MACHINE>

*******************
Known Limitations
*******************

For the known limitations of the PHM Functional Cluster, please refer file ''known_limitations.rst'' :doc:`known_limitations`

***************
Miscellaneous
***************

Scheduling PHM Daemon
======================

- PHM daemon process (rb-phmd) is scheduled using the Execution Manager.
- PHM daemon process periodicity can be set as part of the machine configuration.

VRTE_ara_phm_example Application
=================================

The VRTE_ara_phm_example is a demo example that provides a sample configuration and sample application.
It is available under https://dev.azure.com/bosch-denso-common/VRTE-AdaptiveTooling/_git/vrte-adaptive-examples?path=/VRTE_ara_phm_example.
**Note:** The example app is not yet updated to the AR21-11 version.
For further details refer to the VRTE_ara_phm_example/README.md.
