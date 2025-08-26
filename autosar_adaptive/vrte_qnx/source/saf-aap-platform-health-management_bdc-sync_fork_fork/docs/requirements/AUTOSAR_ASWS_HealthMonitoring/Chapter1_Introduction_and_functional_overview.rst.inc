************************************
Introduction and functional overview
************************************


Input documents and related standards and norms
===============================================

This document specifies the functionality on the `Health Monitoring`_ and System Health Monitoring.

`Health Monitoring`_ is required by [`DOC_ISO_2d_26262_2d_2_2e_0`_] (under the terms control flow monitoring, external
monitoring facility, watchdog, logical monitoring, temporal monitoring, program sequence monitoring) and this
specification is supposed to address all relevant requirements from this standard.

Health monitoring has the following error detection functions:

#. `Alive Supervision`_ - checking if `Checkpoint`_ happens with a correct frequency
#. `Deadline Supervision`_ - checking the delta time between two `Checkpoint`_
#. `Logical Supervision`_ - checking for correct sequence of execution of `Checkpoint`_

The `Health Monitoring`_ is supposed to be implemented by AUTOSAR classic platform and AUTOSAR adaptive platform. It
may be implemented by other platforms as well.

The `Health Monitoring`_ requirements are specified in [`DOC_RS_2d_RSHealthMonitoring`_].

The System Health Monitoring introduces platform agnostic health monitoring. It aims to abstract the health monitoring
on a system level by sharing of health information between different Adaptive, Classic or non-AUTOSAR platforms. The
health information shall be shared between different platforms using a standardized format of `Health Indicator`_. The
abstract interfaces for exchanging the health information across several platforms are provided in this document.

