..
   (c) 2021 Robert Bosch GmbH. All rights reserved.

Introduction
------------

Diagnostic Management is a Functional Cluster within the
Adaptive Platform Foundation.

As a Functional Cluster, Diagnostic Management comprises a library
linked with Adaptive Applications and a daemon process that implements
the active aspects of Diagnostic Management. The Diagnostic library,
provided as part of xAAP , provides the C++ API to support
Adaptive Application run-time access to Diagnostic Management.

Responsibilities
~~~~~~~~~~~~~~~~

In general, Diagnostics exists to support the monitoring of automotive
E/E systems and thus it provides facilities to detect, warn
and recover from *faults*. To support diagnostics, AUTOSAR Diagnostic
Management provides functions including:

-  Indications of the current system status that can be used both in
   servicing and when the vehicle is in use, such as the “warning
   indicator” lamp.

-  System monitoring Adaptive Applications to recognize undesirable
   conditions and, when faults are detected, the storage by Diagnostic
   Management of a record of when they occurred along with sufficient
   data about the vehicle state to enable fault finding.

-  Diagnostic Event healing – tracking reported faults across operation
   cycles allowing recovery from failure conditions (if possible!) to
   restore the vehicle to a known state.

-  Support for the Unified Diagnostic Services (UDS) protocol for
   communication between diagnostic clients and servers.

Specification Applicable Version
~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

xAAP Diagnostic Management is implemented based on the AUTOSAR R21-11 specification.