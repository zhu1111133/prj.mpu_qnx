SYSTEM::BSW STM Software Requirements
====================================

STM (SYSTEM::BSW STM)

This module contains the requirements pertaining to SYSTEM:: BSW STM, which is a
application component that handles the ECU State Machine.


Software Requirements Summary
-----------------------------

.. needtable::
   :types: req-sw
   :style: datatable
   :columns: id as "ID", title as "Requirement Heading", da_safety_integrity as "Safety Integrity", da_status as "Requirement Status"
   :filter: "BSW_STM" in id

Software Requirements Details
------------------------------

.. toctree::
    :maxdepth: 2

    stm_init_swrs.rst
    stm_on_running_swrs.rst
    stm_on_sleep_kl30_swrs.rst

Feature Details
---------------

.. feature:: FEATURE_SYSTEM_STM
   :id: FEATURE_SYSTEM_STM

   Feature of SYSTEM::BSW STM state machine behavior.
