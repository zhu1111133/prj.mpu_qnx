Software Requirements
======================

.. important:: This page demonstrates how software requirements can be written using reStructuredText(rst).

This document represents the requirements of the LongEmergencyAdas composite as a blackbox.

Functional and safety requirements which are allocated to the system function VMC by the SystemOfSystems are collected including sensor and actuator requirements.

Software Requirements Summary
-----------------------------

.. needtable::
   :types: req-sw
   :style: table
   :columns: id, da_status as "Requirement Status", da_safety_integrity
   :filter: is_need

Software Requirements Details
-----------------------------

.. req-sw:: Service availability/request
   :id: REQ_SW_SwCps_LongEmergency_Request
   :da_status: Draft
   :da_cfr_index: Low
   :da_verification_criteria: Moving average over last N values shall work for signed integers and floats for 0 < N < 200
   :da_safety_integrity: ASIL_A
   :da_security_relevance: No
   :da_safety_relevance: FUSA
   :derives:
   :da_feature_name: FEATURE_ExampleTACOSoftwareFeatureB

   The service availability/request shall indicate:

   * no request (in case of no LongEmergencyADAS Request)
   * request ok (in case of a valid LongEmergencyADAS Request)

   .. tip::
      The verification criteria below is created as a "part" which allows it to be reused in other contexts, for example,
      a test specification.

   :need_part:`(1) OpenLoop: Target braking event towards dynamic border in front to avoid violating yellow border.`

.. tip::
  The following demonstrates usage of custom/dynamic functions to control values (for example, ``tags``, ``status`` and ``requires`` below)
