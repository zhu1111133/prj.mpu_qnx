############
Requirements
############

********************************
AUTOSAR SWS Time Synchronization
********************************
.. toctree::
   :maxdepth: 1

   AUTOSAR_SWS_TimeSynchronization/AUTOSAR_SWS_TimeSynchronization.rst

****************
Status Overview
****************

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

| **Software Requirments:** :need_count:`type=='sw_req'`
| **AUTOSAR Software Requiremnts:** :need_count:`type=='sw_req' and 'SWS' in id and not 'EXT' in id or id=='ID_NOT_DEFINED'`
| **AUTOSAR Software Requiremnts Extentions:** :need_count:`type=='sw_req' and 'EXT' in id`

RT_4
====

**Impl/Impl+Veryf:** :need_count:`type=='sw_req' and status=='implemented' ? type=='sw_req' and status=='implemented' or status=='verified'` % target is smaller 5 percent `see <https://docs.platform.ara.bosch-cloudia.com/develop-vrte/VRTE-Infrastructure/process-work-instructions/docs/management/release_management/release_management_strategy.html?highlight=rt_4#release-management-strategy>`_

verified
========

| **Software Requirments:** :need_count:`status=='verified' and type=='sw_req'`
| **AUTOSAR Software Requiremnts:** :need_count:`status=='verified' and type=='sw_req' and 'SWS' in id and not 'EXT' in id or id=='ID_NOT_DEFINED'`
| **AUTOSAR Software Requiremnts Extentions:** :need_count:`status=='verified' and type=='sw_req' and 'EXT' in id`

accepted
========

| **Software Requirments:** :need_count:`status=='accepted' and type=='sw_req'`
| **AUTOSAR Software Requiremnts:** :need_count:`status=='accepted' and type=='sw_req' and 'SWS' in id and not 'EXT' in id or id=='ID_NOT_DEFINED'`
| **AUTOSAR Software Requiremnts Extentions:** :need_count:`status=='accepted' and type=='sw_req' and 'EXT' in id`

in clarification
================

| **Software Requirments:** :need_count:`status=='in clarification' and type=='sw_req'`
| **AUTOSAR Software Requiremnts:** :need_count:`status=='in clarification' and type=='sw_req' and 'SWS' in id and not 'EXT' in id or id=='ID_NOT_DEFINED'`
| **AUTOSAR Software Requiremnts Extentions:** :need_count:`status=='in clarification' and type=='sw_req' and 'EXT' in id`

new/changed
===========

| **Software Requirments:** :need_count:`status=='new/changed' and type=='sw_req'`
| **AUTOSAR Software Requiremnts:** :need_count:`status=='new/changed' and type=='sw_req' and 'SWS' in id and not 'EXT' in id or id=='ID_NOT_DEFINED'`
| **AUTOSAR Software Requiremnts Extentions:** :need_count:`status=='new/changed' and type=='sw_req' and 'EXT' in id`

implemented
===========

| **Software Requirments:** :need_count:`status=='implemented' and type=='sw_req'`
| **AUTOSAR Software Requiremnts:** :need_count:`status=='implemented' and type=='sw_req' and 'SWS' in id and not 'EXT' in id or id=='ID_NOT_DEFINED'`
| **AUTOSAR Software Requiremnts Extentions:** :need_count:`status=='implemented' and type=='sw_req' and 'EXT' in id`

rejected
========

| **Software Requirments:** :need_count:`status=='rejected' and type=='sw_req'`
| **AUTOSAR Software Requiremnts:** :need_count:`status=='rejected' and type=='sw_req' and 'SWS' in id and not 'EXT' in id or id=='ID_NOT_DEFINED'`
| **AUTOSAR Software Requiremnts Extentions:** :need_count:`status=='rejected' and type=='sw_req' and 'EXT' in id`

   - Todo: Check that naming conventions for TestSpecification ID is followed, refine filter accordindly.
           Currently "'TS\_' in needs_dict[links_id]['id']:" condition is checked.

obsolete
========

| **Software Requirments:** :need_count:`status=='obsolete' and type=='sw_req'`
| **AUTOSAR Software Requiremnts:** :need_count:`status=='obsolete' and type=='sw_req' and 'SWS' in id and not 'EXT' in id or id=='ID_NOT_DEFINED'`
| **AUTOSAR Software Requiremnts Extentions:** :need_count:`status=='obsolete' and type=='sw_req' and 'EXT' in id`

******************************
Status and Traceability Checks
******************************

Incomplete verified state
=========================

.. note::
   The condition "No Satisfied_by link(s) to one or more Software Binary in state accepted"
   is not required by the current process (Version 2.4)

Filter rule:
   - Status is verified
   - AND one of the following conditions is met

     - No Child verification criteria
     - No Satisfied_by link(s) to one or more Software Component in state accepted
     - No Tested_by link(s) to TestSpecification(s)

       - Todo: Change to at least one linked TestSpecification has no passed result.

       - Todo: Check that naming conventions for TestSpecification ID is followed, refine filter accordindly.
               Currently "'TS\_' in needs_dict[links_id]['id']:" condition is checked.

.. needtable::
   :columns: id, status, title, tags, parent_needs_back, tests_back, satisfied_by
   :style: table
   :style_row: needs_red_border

   results = []
   needs_dict = {x['id']: x for x in needs}

   for need in needs:
      if need['type'] == 'sw_req' and need['status'] == 'verified':
         hasVerificationCriteria = False
         linkedToComponent = False
         linkedToTestSpec = False
         for child in need['parent_needs_back']:
            if needs_dict[child]['type'] == 'verify':
               hasVerificationCriteria = True
         for links_id in need['satisfied_by']:
            if needs_dict[links_id]['type'] == 'sw_comp' and needs_dict[links_id]['status'] == 'accepted':
               linkedToComponent = True
         for links_id in need['tests_back']:
            if 'TS_BT_' in needs_dict[links_id]['id']:
               linkedToTestSpec = True
            if 'TS_BINARY_' in needs_dict[links_id]['id']:
               linkedToTestSpec = True
            if 'TS_SCT_' in needs_dict[links_id]['id']:
               linkedToTestSpec = True
            if 'TS_COMPONENT_' in needs_dict[links_id]['id']:
               linkedToTestSpec = True
         if not hasVerificationCriteria or not linkedToComponent or not linkedToTestSpec:
            results.append(need)

****************
Requirement Data
****************

Taged
=====

.. note::
   A tag can be currently anything.

Filter rule:

   - software requirement contains a tag

.. needtable::
   :filter: tags
   :style: table
   :style_row: needs_red_border
   :columns: id, status, title, reject_reason, tags, parent_needs_back, tests_back, satisfied_by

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


*********************
Technical Debt Tables
*********************

This section has the single purpose to tackle technical debt.
A needtable can be created to check specific traceability deviations.
"Hits" can be "crossed off" the list with dedicated stories.

- Hit: an entry in a needtable where a "find a specific traceability deviation" filter was applied to
- Crossed off: the traceability is established in accordance with the process

All present tables in this section are derived based on the `Process work instructions <https://docs.platform.ara.bosch-cloudia.com/develop-vrte/VRTE-Infrastructure/process-work-instructions/index.html>`_ version 2.4.


SWS is linked to UT specification
=================================

Filter rule:

   - SWS is linked to test specification with id TS_UNIT_*

.. needtable::
   :columns: id, status, title, tags, parent_needs_back, tests_back, satisfied_by
   :style: table
   :style_row: needs_red_border

   results = []
   needs_dict = {x['id']: x for x in needs}

   for need in needs:
      if need['type'] == 'sw_req':
         linkedToTestSpec = False
         for links_id in need['tests_back']:
            if 'TS_UNIT_' in needs_dict[links_id]['id']:
               linkedToTestSpec = True
         if linkedToTestSpec:
            results.append(need)


SWS is *NOT* linked to BT or SCT specification
==============================================

Filter rule:

   - SWS is *NOT* linked to test a specification with id TS_BT_*, TS_BINARY_*, TS_SCT_* or TS_COMPONENT_*

.. needtable::
   :columns: id, status, title, tags, parent_needs_back, tests_back, satisfied_by
   :style: table
   :style_row: needs_red_border

   results = []
   needs_dict = {x['id']: x for x in needs}

   for need in needs:
      if need['type'] == 'sw_req':
         linkedToTestSpec = False
         for links_id in need['tests_back']:
            if 'TS_BT_' in needs_dict[links_id]['id']:
               linkedToTestSpec = True
            if 'TS_BINARY_' in needs_dict[links_id]['id']:
               linkedToTestSpec = True
            if 'TS_SCT_' in needs_dict[links_id]['id']:
               linkedToTestSpec = True
            if 'TS_COMPONENT_' in needs_dict[links_id]['id']:
               linkedToTestSpec = True
            if 'TS_UNIT_' in needs_dict[links_id]['id']: # The above filter includes this case, it is not considered in this table.
               linkedToTestSpec = True
         if not linkedToTestSpec:
            results.append(need)

Missing .. verify:: need
=========================

Filter rule:
   - software requirement is missing a .. verify:: need

.. needtable::
   :columns: id, status, title, tags, parent_needs_back, tests_back, satisfied_by
   :style: table
   :style_row: needs_red_border

   results = []
   needs_dict = {x['id']: x for x in needs}

   for need in needs:
      if need['type'] == 'sw_req':
         hasVerificationCriteria = False
         for child in need['parent_needs_back']:
            if needs_dict[child]['type'] == 'verify':
               hasVerificationCriteria = True
         if not hasVerificationCriteria:
            results.append(need)

Verification Criteria is "<Verification criteria text>"
=======================================================

Filter rule:
   - software requirement verification criteria is "<Verification criteria text>"

.. needtable::
   :columns: id, status, title, tags, parent_needs_back, tests_back, satisfied_by
   :style: table
   :style_row: needs_red_border

   results = []
   needs_dict = {x['id']: x for x in needs}

   for need in needs:
      if need['type'] == 'sw_req':
         hasTemplateVerificationCriteriaText = False
         for child in need['parent_needs_back']:
            if '<Verification criteria text>' in needs_dict[child]['content']:
               hasTemplateVerificationCriteriaText = True
         if hasTemplateVerificationCriteriaText:
            results.append(need)


linkedToComponent = False
=========================

Filter rule:
   - software requirement has no link to a component

.. needtable::
   :columns: id, status, title, tags, parent_needs_back, tests_back, satisfied_by
   :style: table
   :style_row: needs_red_border

   results = []
   needs_dict = {x['id']: x for x in needs}

   for need in needs:
      if need['type'] == 'sw_req':
         linkedToComponent = False
         for links_id in need['satisfied_by']:
            if needs_dict[links_id]['type'] == 'sw_comp':
               linkedToComponent = True
         if not linkedToComponent:
            results.append(need)


Missing Reject Reason
=====================

Filter rule:
   - Status rejected
   - No reject_reason defined

.. needtable::
   :filter: type == 'sw_req' and status == 'rejected' and not reject_reason
   :style: table
   :style_row: needs_red_border
   :columns: id, status, title, reject_reason, tags, parent_needs_back, tests_back, satisfied_by
