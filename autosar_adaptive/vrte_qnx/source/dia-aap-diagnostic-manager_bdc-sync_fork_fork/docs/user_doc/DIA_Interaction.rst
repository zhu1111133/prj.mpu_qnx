..
   (c) 2021 Robert Bosch GmbH. All rights reserved.

Interaction
-----------

xAAP Diagnostics (Figure :ref:`diag_architecture <diag_architecture>`) includes the
Diagnostic Manager (DM) process, rb-dm and a library, rb-diag. The Diagnostic
Manager process is responsible for management of Diagnostic :ref:`Events<ARMetaClass_DiagnosticEvent>`, UDS
session control, UDS communication, etc. The library is linked with
Adaptive Applications that interact with xAAP Diagnostics and provides the
API implementations for ara::diag diagnostic interfaces. As the library is linked
with the application the APIs run in the context of the application.

The xAAP Diagnostic Manager (DM) daemon process, must be started by
Execution Management as part of xAAP platform startup.


Diagnostic Applications interact with Diagnostic Management
(Figure :ref:`diag_architecture <diag_architecture>`) through **PortPrototype** categorized by ara::diag
diagnostic interfaces and the ``rb-diag`` library. Interactions can provide access
to data (for external testers and for DTC storage), to report monitoring
of detected faults, to restart operation cycles, etc.

rb-diag interacts with rb-dm via Communication Management.

rb-dm uses Persistency to store DTCs and their associated environmental information (SnapShot records and Extended Data records) in a file on the filesystem.

rb-dm and rb-diag use Log to indicate internal processing logs.

rb-dm and rb-diag read configuration via FLATCFG.

.. figure:: images/AR2111_diag_architecture.png
   :alt: Platform Dependencies and Principle
   :align: center
   :scale: 80%
   :name: diag_architecture