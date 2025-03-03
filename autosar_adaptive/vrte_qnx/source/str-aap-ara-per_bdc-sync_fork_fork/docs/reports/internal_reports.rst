################
Internal Reports
################

.. note::
   These reports are created from the team for the team - they do not adhere to standards but try to ease the work.

************
Requirements
************

.. needpie:: Requirement overview
   :labels: Verified, Implemented, Accepted, in clarification, obsolete, other
   :explode: 0.2, 0.1, 0, 0, 0, 0
   :colors:  #7cef25, #77ff44, #f7ff00, #ffd022, #bbbbbb, #ff6060

   type == 'sw_req' and status == 'verified'
   type == 'sw_req' and status == 'implemented'
   type == 'sw_req' and status == 'accepted'
   type == 'sw_req' and status == 'in clarification'
   type == 'sw_req' and status == 'obsolete'
   type == 'sw_req' and not (status == 'verified' or status == 'implemented' or status == 'accepted' or status == 'in clarification' or status == 'obsolete')

.. needpie:: Requirements with tests
   :labels: Reqs with test, Reqs without test
   :explode: 0.2, 0
   :colors: #00ff00, #ff0000

   type == 'sw_req' and tests_back
   type == 'sw_req' and not tests_back

.. needpie:: Implemented Requirements
   :labels: Reqs with WorkItem, Reqs without WorkItem
   :explode: 0.2, 0
   :colors: #00ff00, #ff0000

   type == 'sw_req' and implemented_by_back
   type == 'sw_req' and not implemented_by_back


Found errors
============

Missing Reject Reason
*********************

.. needtable::
   :filter: type == 'sw_req' and (status == 'rejected') and not reject_reason
   :style: table
   :style_row: needs_red_border
   :columns: id, status, title, tags


Missing verification criteria
*****************************

.. needtable::
   :columns: id, status, tests_back, satisfied_by, implemented by
   :style: table
   :style_row: needs_red_border

   results = []
   needs_dict = {x['id']: x for x in needs}

   for need in needs:
      # check the verification criteria for all sw_req in status accepted | implemented | verified
      if (need['type'] == 'sw_req') and ((need['status'] == 'accepted') or (need['status'] == 'implemented') or (need['status'] == 'verified')):
         if (len(need['parent_needs_back']) == 0):
            # no child need available -> verification criteria is missing
            results.append(need)
         else:
            found_valid_verification_criteria = False
            for child_id in need['parent_needs_back']:
               # check if child is a verification criteria and content is not empty / default content
               if (needs_dict[child_id]['type'] == 'verify') and (needs_dict[child_id]['content'] != '') and (needs_dict[child_id]['content'] != '<Verification criteria text>'):
                  # We found a valid verification criteria
                  found_valid_verification_criteria = True
            if False == found_valid_verification_criteria:
               # we did not find a valid verification criteria, append need to finding list.
               results.append(need)


Status is 'verified' but test missing
*************************************

.. needtable::
   :columns: id, status, tests_back, satisfied_by, implemented by
   :style: table
   :style_row: needs_red_border
   :filter: status == 'verified' and not tests_back


Status is 'implemented' or 'verified' but Software Component missing
********************************************************************

.. needtable::
   :columns: id, status, tests_back, satisfied_by, implemented by
   :style: table
   :style_row: needs_red_border
   :filter: (status == 'verified' or status == 'implemented') and not satisfied_by


Coverage per Requirement
========================

New Requirements
****************

.. needtable::
   :filter: status == 'new'
   :types: sw_req
   :style: table
   :columns: id;title;tags;status


Changed Requirements
********************

.. needtable::
   :filter: status == 'changed'
   :types: sw_req
   :style: table
   :columns: id;title;tags;status


Requirements In Clarification
*****************************

.. needtable::
   :filter: status == 'in clarification'
   :types: sw_req
   :style: table
   :columns: id;title;tags;status


*************
Software Test
*************

.. note:: UT values are expected to be 0 as they are specified directly within the source code
   and do not have a separate test specification (and thus no ID to filter them)

Reports
=======

.. needpie:: Test case status
   :labels: passed, failure
   :colors: green, red
   :explode: 0.1, 0.1

   type == 'testcase' and result == 'passed'
   type == 'testcase' and result == 'failure'


Failing test cases:

.. needtable::
   :filter: result == 'failure'
   :types: testcase
   :style: table
   :style_row: needs_red_border
   :columns: id;title;tags;verified_by_back


.. needpie:: Test specifications (Types)
   :labels: BinaryTests, ComponentTests, UnitTests
   :explode: 0.2, 0.2, 0.2
   :colors: lightblue, turquoise, lightgreen

   type == 'test_spec' and 'TS_BINARY' in id
   type == 'test_spec' and 'TS_COMPONENT' in id
   type == 'test_spec' and 'TS_UT' in id


.. needpie:: Test results (Types)
   :labels: BinaryTests, ComponentTests, UnitTests
   :explode: 0.2, 0.2, 0.2
   :colors: lightblue, turquoise, lightgreen

   type == 'testcase' and ('BT_' in id or 'BINARY' in id or 'QT_' in id)
   type == 'testcase' and ('SCT_' in id or 'COMPONENT' in id)
   type == 'testcase' and 'UT_' in id



*****************
Requirements data
*****************

Verified
========

.. needtable::
   :filter: type == 'sw_req' and status == 'verified'
   :style: datatables
   :columns: id, status, title, parent_needs_back, tests_back, satisfied_by

Implemented
===========

.. needtable::
   :filter: type == 'sw_req' and status == 'implemented'
   :style: datatables
   :columns: id, status, title, parent_needs_back, tests_back, satisfied_by

Accepted
========

.. needtable::
   :filter: type == 'sw_req' and status == 'accepted'
   :style: datatables
   :columns: id, status, title, parent_needs_back, tests_back, satisfied_by

In Clarification
================

.. needtable::
   :filter: type == 'sw_req' and status == 'in clarification'
   :style: datatables
   :columns: id, status, title, parent_needs_back, tests_back, satisfied_by

New / Changed
=============

.. needtable::
   :filter: type == 'sw_req' and status == 'new/changed'
   :style: datatables
   :columns: id, status, title, parent_needs_back, tests_back, satisfied_by

Obsolete
========

.. needtable::
   :filter: type == 'sw_req' and status == 'obsolete'
   :style: datatables
   :columns: id, status, reject_reason, title, parent_needs_back, tests_back, satisfied_by

Rejected
========

.. needtable::
   :filter: type == 'sw_req' and status == 'rejected'
   :style: datatables
   :columns: id, status, reject_reason, title, parent_needs_back, tests_back, satisfied_by

Delegated
=========

.. needtable::
   :filter: type == 'sw_req' and status == 'delegated'
   :style: datatables
   :columns: id, status, reject_reason, title, parent_needs_back, tests_back, satisfied_by

ASIL Requirements
=================

.. needtable::
   :filter: type == 'sw_req' and safety_level != 'QM' and status != 'obsolete'
   :style: datatables
   :columns: id, status, safety_level, title, parent_needs_back, tests_back, satisfied_by

Security Requirements
=====================

.. needtable::
   :filter: type == 'sw_req' and securityrelevant == 'True'
   :style: datatables
   :columns: id, status, securityrelevant, title, parent_needs_back, tests_back, satisfied_by

Other
=====
.. needtable::
   :filter: type == 'sw_req' and not (status == 'verified' or status == 'implemented' or status == 'accepted' or status == 'in clarification' or status == 'new/changed' or status == 'rejected' or status == 'obsolete' or status == 'delegated')
   :style: datatables
   :columns: id, status, reject_reason, title, parent_needs_back, tests_back, satisfied_by


