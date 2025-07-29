############
Requirements
############

************************
AUTOSAR SWS AdaptiveCore
************************
.. toctree::
   :maxdepth: 1

   AUTOSAR_SWS_AdaptiveCore/AUTOSAR_SWS_AdaptivePlatformCore.rst

********************************
AUTOSAR SWS Core Types Extension
********************************
.. toctree::
   :maxdepth: 1

   AUTOSAR_SWS_CoreTypes_Ext/AUTOSAR_SWS_CoreTypes_Ext.rst

***************
Status Overview
***************

.. needpie::
   :labels: verified, accepted, in clarification, new/changed, implemented, rejected, obsolete
   :explode: 0.2, 0.2, 0.2, 0.2, 0.2, 0.2, 0.2
   :colors: coral, gold, mediumblue, midnightblue, darkgreen, grey, crimson

   type == 'sw_req' and status == 'verified'
   type == 'sw_req' and status == 'accepted'
   type == 'sw_req' and status == 'in clarification'
   type == 'sw_req' and status == 'new/changed'
   type == 'sw_req' and status == 'implemented'
   type == 'sw_req' and status == 'rejected'   
   type == 'sw_req' and status == 'obsolete'

******************************
Status and Traceability Checks
******************************

Incomplete verified state
=========================

.. note::
   The condition "No Satisfied_by link(s) to one or more Software Binary in state accepted"
   is not required by the current process (Version 2.4)

.. note::
   CoreTypes defines the defacto data types to be used by all platform services and applications
   in the Adaptive Autosar stack. Due to their nature of being standalone independent type classes
   defined in templated header implementations,they cannot be tested in CTs or BTs. However, they
   are fully qualified under the UTs and documented in a valid test-spec because they do have a
   mapping with the Requirements directly.

Filter rule:
   - Status is verified
   - AND one of the following conditions is met

     - No Child verification criteria
     - No Satisfied_by link(s) to one or more Software Binary in state accepted
     - No Satisfied_by link(s) to one or more Software Component in state accepted
     - No Tested_by link(s) to Binary (currently disabled), Component or Unit TestSpecification(s)

       - Todo: Change to at least one linked TestSpecification has no passed result.

.. needtable::
   :columns: id, status, title, tags, parent_needs_back, tests_back, satisfied_by
   :style: table
   :style_row: needs_red_border

   results = []
   needs_dict = {x['id']: x for x in needs}

   for need in needs:
      if need['type'] == 'sw_req' and need['status'] == 'verified':
         hasVerificationCriteria = False
         linkedToBinary = False
         linkedToComponent = False
         linkedToTestSpec = False
         for child in need['parent_needs_back']:
            if needs_dict[child]['type'] == 'verify':
               hasVerificationCriteria = True
         for links_id in need['satisfied_by']:
            if needs_dict[links_id]['type'] == 'sw_bin' and needs_dict[links_id]['status'] == 'accepted':
               linkedToBinary = True
            if needs_dict[links_id]['type'] == 'sw_comp' and needs_dict[links_id]['status'] == 'accepted':
               linkedToComponent = True
         for links_id in need['tests_back']:
            if 'TS_UNIT' in needs_dict[links_id]['id']:
               linkedToTestSpec = True
            if 'TS_CT' in needs_dict[links_id]['id']:
               linkedToTestSpec = True
            if 'TS_BT' in needs_dict[links_id]['id']:
               linkedToTestSpec = True
         # if not hasVerificationCriteria or not linkedToBinary or not linkedToComponent or not linkedToTestSpec:
         if not hasVerificationCriteria or not linkedToComponent or not linkedToTestSpec:
            results.append(need)

Missing Reject Reason
=====================

Filter rule:
   - Status obsolete, rejected
   - No reject_reason defined

.. needtable::
   :filter: type == 'sw_req' and (status == 'obsolete' or status == 'rejected') and not reject_reason
   :style: table
   :style_row: needs_red_border
   :columns: id, status, title, reject_reason, parent_needs_back, tests_back, satisfied_by

****************
Requirement Data
****************

Verified
========

.. needtable::
   :filter: type == 'sw_req' and status == 'verified'
   :style: table
   :columns: id, status, title, parent_needs_back, tests_back, satisfied_by

Implemented
===========

.. needtable::
   :filter: type == 'sw_req' and status == 'implemented'
   :style: table
   :columns: id, status, title, parent_needs_back, tests_back, satisfied_by

Accepted
========

.. needtable::
   :filter: type == 'sw_req' and status == 'accepted'
   :style: table
   :columns: id, status, title, parent_needs_back, tests_back, satisfied_by

In Clarification
================

.. needtable::
   :filter: type == 'sw_req' and status == 'in clarification'
   :style: table
   :columns: id, status, title, parent_needs_back, tests_back, satisfied_by

New / Changed
=============
.. needtable::
   :filter: type == 'sw_req' and status == 'new/changed'
   :style: table
   :columns: id, status, title, parent_needs_back, tests_back, satisfied_by

Obsolete
========

.. needtable::
   :filter: type == 'sw_req' and status == 'obsolete'
   :style: table
   :columns: id, status, reject_reason, title, parent_needs_back, tests_back, satisfied_by

Rejected
========

.. needtable::
   :filter: type == 'sw_req' and status == 'rejected'
   :style: table
   :columns: id, status, reject_reason, title, parent_needs_back, tests_back, satisfied_by
