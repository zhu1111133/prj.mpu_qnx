..
   #=============================================================================
   # C O P Y R I G H T
   #-----------------------------------------------------------------------------
   # copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
   #
   # The reproduction, distribution and utilization of this file as
   # well as the communication of its contents to others without express
   # authorization is prohibited. Offenders will be held liable for the
   # payment of damages. All rights reserved in the event of the grant
   # of a patent, utility model or design.
   #=============================================================================

.. _watchdog-interaction-concept:

Watchdog Interaction
====================

Terms and Abbreviations
-----------------------

===================  ============================================
Term / Abbreviation  Description
===================  ============================================
BSP                  Board Support Package
EM                   Execution Management
FC                   Function Cluster
FTTI                 Fault Tolerant Time Interval
PHM                  Platform Health Management
SAF                  Safety
SDK                  Software Development Kit
SM                   State Management
xAAP                 extended AUTOSAR Adaptive Platform. Name of the AUTOSAR AP framework from Bosch/Denso.
===================  ============================================

Goal
----

This concept describes how the PHM is interacting with the watchdog.
The concept is based upon the standard AUTOSAR Adaptive release 21-11.
If there is a deviation from this release it is mentioned explicitly.

Requirements
------------

Requirements which have to be covered by the concept
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

* Linux based OS shall be supported
* QNX OS shall be supported
* The PHM daemon shall be monitored by the watchdog.

  Source: AOU_PHM_001 ([rb_xaap_saf_2208]_: chapter 5.6.3)
* It shall be avoided that the PHM (daemon) services the watchdog by accident correct in time and/or correct in value.

  Source: [autosar_fo_r2111]_: chapter 6.1.4.2
* The PHM shall support timeout watchdogs.

  Source: RS_HM_09244 ([autosar_rshm_r2111]_: chapter 6.1.4)
* The PHM shall support window watchdogs.

  Source: RS_HM_09245 ([autosar_rshm_r2111]_: chapter 6.1.4)
* The PHM shall support support question-answer watchdogs

  Source: RS_HM_09246 ([autosar_rshm_r2111]_: chapter 6.1.4)
* The PHM shall support modes of the hardware watchdogs. By modes it is meant the set of HW options like timeout values.

  Source: RS_HM_09247 ([autosar_rshm_r2111]_: chapter 6.1.4)
* The PHM shall support different watchdog realizations. E.g. internal HW watchdog (in the uC), external HW watchdog,
  special ASIC or an application on a separate uC/uP.

  Source: RS_HM_09248 ([autosar_rshm_r2111]_: chapter 6.1.4)
* The PHM shall support multiple watchdogs of the same or different type with same or different configuration.

  Source: RS_HM_09028 ([autosar_rshm_r2111]_: chapter 6.1.4)
* The PHM shall trigger a watchdog reset if the supervision of the State Management fails.

  Source: RS_SAF_21102 ([autosar_rssaf_r2111]_: chapter 4.3.1.1)
* The PHM shall trigger a watchdog reset if the supervision of the Execution Management fails.

  Source: RS_SAF_21103 ([autosar_rssaf_r2111]_: chapter 4.3.1.1)
* The PHM shall stop calling WatchdogInterface::AliveNotification and call WatchdogInterface::FireWatchdogReaction if
  SM is not reacting on recovery notification before timeout.

  Source: SWS_PHM_00104 ([autosar_swsphm_r2111]_: chapter 7.6.1)
* The PHM shall call WatchdogInterface::AliveNotification if no Global Supervision Status corresponding to SM or EM has
  reached the state GLOBAL_STATUS_STOPPED and notification to SM has not failed.

  Source: SWS_PHM_00106 ([autosar_swsphm_r2111]_: chapter 7.6.2)
* The PHM shall stop calling WatchdogInterface::AliveNotification and call WatchdogInterface::FireWatchdogReaction if
  Global Supervision Status corresponding to SM or EM has reached the state GLOBAL_STATUS_STOPPED.

  Source: SWS_PHM_00105 ([autosar_swsphm_r2111]_: chapter 7.6.2)
* The PHM is the only Functional Cluster with an interface to the watchdog.

  Source: [autosar_swsphm_r2111]_: chapter 7.6.2
* The WatchdogInterface functionality shall provide the API "void AliveNotification()".

  Source: [autosar_swsphm_r2111]_: chapter C.1.1 / [autosar_exp_r2111]_: chapter 9.6.1.1.3
* The WatchdogInterface functionality shall provide the API "void FireWatchdogReaction()".

  Source: [autosar_swsphm_r2111]_: chapter C.1.2 / [autosar_exp_r2111]_: chapter 9.6.1.1.3
* It shall be ensured that the watchdog is already enabled by the OS prior to the start of EM by the use of
  the WatchdogInterface functionality.

  Source: [autosar_exp_r2111]_: chapter 10.2.1
* The PHM shall disable the watchdog by use of the WatchdogInterface functionality when PHM daemon is terminating.

  Source: [autosar_exp_r2111]_: chapter 10.2.2
* The configuration of the watchdogs are "mode dependent settings" and therefore shall be changeable after SW
  is build.

  Source: [autosar_fo_r2111]_: chapter 8.1

Requirements replaced by assumptions/design decisions due to their poor maturity level
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

* The configuration attribute for the alive notification cycle time (with respect to PHM sending AliveNotification
  to watchdog interface) is not specified for this release.

  Source: UID 851 ([autosar_relover_r2111]_: chapter 4.4)

Assumptions
-----------

Technique specific
^^^^^^^^^^^^^^^^^^

* PHM shall be used for none-safety system and safety system.
* In xAAP controlling the watchdogs is only done by the PHM.
* xAAP support the following variants:

  - no watchdog
  - SW watchdog (aka virtual watchdog)
  - simple HW watchdog
  - advanced HW watchdog (like window watchdog with challenge-response communication)
* Resource manager and Linux kernel device driver communicate with watchdog only on
  request when device file (e.g. /dev/watchdog) is accessed. That means no internal
  queueing of watchdog control request is done.

None-technique specific
^^^^^^^^^^^^^^^^^^^^^^^

* HW related SW components, like QNX resource managers or Linux kernel device drivers, are not provided by the xAAP.
  Instead they are delivery by (HW) vendor or BSP team(s).

Know-How
--------

QNX specific
^^^^^^^^^^^^

* A watchdog can be controlled indirectly by interacting with a device file (like /dev/watchdog) which is provided by a
  resource manager.
  The resource manager "talks" to the watchdog by reading and writing to watchdog HW memory mapped
  into the memory space.
* A watchdog can be controlled directly by reading and writing to watchdog HW memory mapped
  into the memory space.
  This is done by the **wdtkick** executables provided inside QNX SDK.
* A single resource manager can be responsible for multiple files (like /dev/watchdog1, /dev/watchdog2)

Linux specific
^^^^^^^^^^^^^^
* A watchdog can be controlled indirectly by interacting with a device file (like /dev/watchdog) which is provided by a
  kernel module (device driver). The kernel module "talks" to the watchdog by reading and writing to watchdog HW memory.

Approches
---------

QNX with use of resource manager
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. uml:: component-diagram_approach-qnx.puml

QNX with direct access to watchdog memory
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. uml:: component-diagram_approach-qnx-mem.puml

Linux with use of kernel module
^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^

.. uml:: component-diagram_approach-linux.puml

Common to all approaches
^^^^^^^^^^^^^^^^^^^^^^^^

Parameters which are relevant for PHM to control the watchdogs:

* Min. time delay which shall be passed before the watchdog is serviced again
* Max. time delay which shall not expired before the watchdog is serviced again
* Activation of the watchdog. Hint: If the watchdog is already activated before OS is started then there
  is no need for further activation.
* Deactivation of the watchdog. Hint: There are watchdogs available which cannot be deactivated once they
  have been activated.

The watchdog interface library provides the following interface:

.. uml::  class-diagram_watchdog-if-library.puml

Design Decisions
----------------

* Approach "QNX with use of resource manager" shall be used.
  Rationale: Architecture of Watchdog Interface library is the same on QNX and Linux.
* Resource manager and Linux kernel device driver do not belong to xAAP.
  Note: They are in responsibility of BSP team, Solution team or HW vendor.
  Rationale: xAAP shall not include HW related SW.
* The WatchdogInterface functionality is implemented in the Watchdog Interface library.
  Rationale: A library is used because there are 2 executables which make use of the
  watchdog interface functionality. Furthermore the library can be provided by another package
  (e.g. another team is responsible for delivery/maintenance).
* The Watchdog Interface library is always bind to the PHM daemon.
  Rationale: Neither additional PHM binary variant is needed nor dynamically loaded library
  mechanism has to be supported by PHM to load the library on demand.
* The Watchdog Interface library only controls watchdogs which are configured for their use.
  Rationale: Not all watchdogs which are available for the OS instance has to be configured or used by
  the library.
* A Watchdog Interface library configuration without a configured watchdog is a valid configuration.
  In that case no communication to the driver will be established.
  Rationale: The library and binaries which depend on it shall run on OS instances without
  any watchdogs. That also means we do not have to provide a virtual watchdog to run the PHM.
* PHM does not know any details about the used watchdogs. It has to know:

  - if there is a watchdog setup done by the Watchdog Interface library
  - max. period between calls to the Watchdog Interface library "process requests" function

  Rationale: PHM is independent of the used watchdogs.
* The Watchdog Interface library has to handle the following watchdog functionalities:

  - simple timeout watchdog
  - the watchdog max. timeout shall be in the range \[100 ms; 30 s\]
  - window watchdog
  - watchdog with challenge/response communication
  - once watchdog enabled no possibility to disable it again (aka no-way-out)
  - disable watchdog only by additional magic close write operation

  Rationale: The library shall be usable for available systems. The given timeout range matches
  to the FTTI specified in xAAP for safety use cases (100 ms) and a useful timeout value for
  reliability in none-safety use cases.
* The PHM does not call the "disable" interface of the Watchdog Interface library if it is not
  terminated gracefully. E.g. a PHM exit due to the kill signal is not a graceful termination.
  Rationale: Only when the safe state is ensured during shutdown the watchdog shall be disabled.
* The binary "watchdog-init" calls the "enable" interface of the Watchdog Interface library if
  the watchdog has to be enabled before EM is started.
  Rationale: PHM is running after EM is started. Therefore a separate binary is necessary if
  the watchdogs are not already enabled before OS is started. As resource manager and
  Linux kernel device driver are not part of xAAP we cannot assume that it will setup or enable
  the watchdogs nor it can read, evaluate and apply xAAP watchdog configuration.

.. uml:: seq-diagram_watchdog-control.puml

Open Questions
--------------

* What watchdog configuration should the PHM do?
  - Configuring a timeout?
  - Only verifying the timeout value and aborting if it does not match?
  - Checking if the configured feature flags (e.g. magic close) match the current watchdog options?
* How to add support for window watchdog?
  - The Device interface seems to only support a single timeout value and not two values.
  - I found a window watchdog in the linux kernel: https://github.com/torvalds/linux/blob/master/drivers/watchdog/rti_wdt.c#L88 But also that only takses a single timeout value as input and handles the window internally.
* Mismatch between linux timeout value and QNX timeout value. Linux timeout seems to be configured in (integer) seconds, QNX in milliseconds
  - Do we require support millisecond timeouts in Linux?
* How to add the PHM Watchdog configuration?
  - Extend/Add flatcfg for PHM?
  - Use Environment Variables?
* Trigger watchdog in a separate thread according to watchdog config, or only when PHM actually confirms it is running properly (i.e. by calling NotifyAliveness)
  - Additional watchdog triggers with a separate thread support also watchdog configurations that do not match the cycle time. But those watchdog trigger provide not much additional value
  - Without additional thread, the watchdog configuration is limited by the PHM cycle time
* How to do binary testing for watchdog interaction on Linux?
  - I think there is no way around a minimal wachdog driver implementation that does some logging we can assert in tests
* When fireing the watchdog, should we set the timeout to 0 or should we use one of the predefined watchdog device settings like "WDIOF_OVERHEAT" (may be misleading though)?
* Do we really need to check during configureDevice if the device file is accessible and read/writable? The only systemcalls I found that do these checks without actually trying to open the file are discouraged because of security vulnerabilites
  - IMHO we could simply remove those checks, as this will be checked during the next call to ``enable`` the watchdog anyway
* Is watchdog configuration optional or mandatory? I.e. should PHM Daemon initialization fail if no watchdog is configured?
* How to handle graceful shutdown when watchdog is configured with no-way-out? I think we need another configuration option to
  specify a timeout that should be set for the watchdog before terminating.

Design Idea Backlog
-------------------

The following design would allow to easily add custom watchdog implementations without changing any existing code.
However, it is currently unclear if this degree of flexibility is really needed and the additional complexity really pays off.

.. uml::  generic-watchdog-component-design-idea.puml


Bibliography
------------

.. [autosar_fo_r2111] Specification of Health Monitoring, AUTOSAR Foundation R21-11
.. [autosar_rshm_r2111] Requirements on Health Monitoring, AUTOSAR Foundation R21-11
.. [autosar_rssaf_r2111] Safety Requirements for AUTOSAR Adaptive Platform and AUTOSAR Classic Platform, AUTOSAR Foundation R21-11
.. [autosar_swsphm_r2111] Specification of Platform Health Management, AUTOSAR Adaptive Platform R21-11
.. [rb_xaap_saf_2208] xAAP Safety 22-08
.. [autosar_exp_r2111] Explanation of Adaptive Platform Software Architecture, AUTOSAR Adaptive Platform R21-11
.. [autosar_relover_r2111] Adaptive Platform Release Overview, AUTOSAR Adaptive Platform R21-11
