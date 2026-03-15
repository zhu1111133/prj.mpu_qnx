DIAGNOSTICS Software Requirements
=================================

DIAGNOSTICS (SYSTEM::DIAG_APP) Software Requirements

This module contains the requirements pertaining to DIAGNOSTICS, this is application
component which is responsible to read data from the DID.

Software Requirements Summary
-----------------------------

.. needtable::
   :types: req-sw
   :style: datatable
   :columns: id as "ID", title as "Requirement Heading", da_safety_integrity as "Safety Integrity", da_status as "Requirement Status"
   :filter: "DIAG" in id

.. toctree::
    :maxdepth: 2

    diagnostics_generic.rst
    diagnostics_mpu_mcu_ipc.rst
    diagnostic-ecu-reset-service.rst
    diagnostic-security_service.rst
    diagnostic-routine-control-service.rst
    diagnostic-read-data-by-identifier.rst
    diagnostic-write-data-by-identifier.rst
