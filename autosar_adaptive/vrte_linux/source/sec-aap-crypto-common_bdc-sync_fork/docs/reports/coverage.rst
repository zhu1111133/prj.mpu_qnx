:sectnum:

###################
Requirement Reports
###################

***************
Status Overview
***************

.. needpie:: Requirement overview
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

Filter rule:
   - Status is verified
   - AND one of the following conditions is met
  
     - No Child verification criteria
     - No Satisfied_by link(s) to one or more Software Binary in state accepted
     - No Satisfied_by link(s) to one or more Software Component in state accepted
     - No Tested_by link(s) to Binary or Component TestSpecification(s)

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
            if 'TS_BINARY' in needs_dict[links_id]['id']:
               linkedToTestSpec = True
            if 'TS_COMPONENT' in needs_dict[links_id]['id']:
               linkedToTestSpec = True
         if not hasVerificationCriteria or not linkedToBinary or not linkedToComponent or not linkedToTestSpec:
            results.append(need)

Missing tags
============

Filter rule:
   - Status accepted, implemented or verified
   - No tags (used for linking to Azure WI)

.. needtable::
   :filter: type == 'sw_req' and (status == 'accepted' or status == 'implemented' or status == 'verified') and not tags
   :style: table
   :style_row: needs_red_border
   :columns: id, status, title, tags, parent_needs_back, tests_back, satisfied_by

Missing Reject Reason
=====================

Filter rule:
   - Status obsolete, rejected
   - No reject_reason defined

.. needtable::
   :filter: type == 'sw_req' and (status == 'obsolete' or status == 'rejected') and not reject_reason
   :style: table
   :style_row: needs_red_border
   :columns: id, status, title, reject_reason, tags, parent_needs_back, tests_back, satisfied_by

****************
Requirement Data
****************

Verified
========

.. needtable::
   :filter: type == 'sw_req' and status == 'verified'
   :style: table
   :columns: id, status, title, tags, parent_needs_back, tests_back, satisfied_by

Implemented
===========

.. needtable::
   :filter: type == 'sw_req' and status == 'implemented'
   :style: table
   :columns: id, status, title, tags, parent_needs_back, tests_back, satisfied_by

Accepted
========

.. needtable::
   :filter: type == 'sw_req' and status == 'accepted'
   :style: table
   :columns: id, status, title, tags, parent_needs_back, tests_back, satisfied_by

In Clarification
================

.. needtable::
   :filter: type == 'sw_req' and status == 'in clarification'
   :style: table
   :columns: id, status, title, tags, parent_needs_back, tests_back, satisfied_by

New / Changed
=============

.. needtable::
   :filter: type == 'sw_req' and status == 'new/changed'
   :style: table
   :columns: id, status, title, tags, parent_needs_back, tests_back, satisfied_by

Obsolete
========

.. needtable::
   :filter: type == 'sw_req' and status == 'obsolete'
   :style: table
   :columns: id, status, reject_reason, title, tags, parent_needs_back, tests_back, satisfied_by

Rejected
========

.. needtable::
   :filter: type == 'sw_req' and status == 'rejected'
   :style: table
   :columns: id, status, reject_reason, title, tags, parent_needs_back, tests_back, satisfied_by