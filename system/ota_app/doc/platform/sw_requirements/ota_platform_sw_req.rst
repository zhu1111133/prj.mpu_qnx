OTA Platform Software Requirements
=================================

OTA (SYSTEM::OTA) Platform Software Requirements

This module contains the Platform requirements pertaining to OTA, this is application
component which is responsible to parse the content of SW package incoming from the Cloud or OTA Master (Gateway) 
and burn the SW images into each storage partition according to the defined partition layout and flash sequence.

OTA Platform Software Requirements Summary
-----------------------------

.. needtable::
   :types: req-sw
   :style: datatable
   :columns: id as "ID", title as "Requirement Heading", da_safety_integrity as "Safety Integrity", da_status as "Requirement Status"
   :filter: "FV_IF_OTA" in id

.. toctree::
    :maxdepth: 2

    ota_generic.rst
    ucm.rst
    ucmm.rst
