OTA CPJ_NISSAN Software Requirements
=================================

OTA (SYSTEM::OTA) CPJ_NISSAN Software Requirements

This module contains the CPJ_NISSAN requirements pertaining to OTA, this is application
component which is responsible to parse the content of SW package incoming from the Cloud or OTA Master (Gateway) 
and burn the SW images into each storage partition according to the defined partition layout and flash sequence.

OTA CPJ_NISSAN Software Requirements Summary
-----------------------------

.. needtable::
   :types: req-sw
   :style: datatable
   :columns: id as "ID", title as "Requirement Heading", da_safety_integrity as "Safety Integrity", da_status as "Requirement Status"
   :filter: "CPJ_NISSAN_OTA" in id

.. toctree::
    :maxdepth: 2

    otaclient.rst
    otaclient_diagprovider.rst
    otaclient_diagprovider_read_data_by_identifier.rst
    otaclient_diagprovider_routine_control_service.rst
    otaclient_diagprovider_upload_download_service.rst
    otaclient_diagprovider_write_data_by_identifier.rst
    otaclient_nissanstatemachine.rst
