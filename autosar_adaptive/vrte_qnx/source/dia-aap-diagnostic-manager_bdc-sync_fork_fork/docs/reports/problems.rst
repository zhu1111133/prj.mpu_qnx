..
   @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

Problems
========

All accepted/implemented/verified requirements without a Safety Level
---------------------------------------------------------------------

Count: :need_count:`type == 'sw_req' and (status == 'accepted' or status == 'implemented' or status == 'verified') and safety_level == ''`

.. needtable::
   :filter: (status == 'accepted' or status == 'implemented' or status == 'verified') and safety_level == ''
   :types: sw_req
   :style: table

All accepted/implemented/verified requirements without a Security relevance
---------------------------------------------------------------------------

Count: :need_count:`type == 'sw_req' and (status == 'accepted' or status == 'implemented' or status == 'verified') and securityrelevant == ''`

.. needtable::
   :filter: (status == 'accepted' or status == 'implemented' or status == 'verified') and securityrelevant == ''
   :types: sw_req
   :style: table

All accepted/implemented/verified requirements without verification criteria
----------------------------------------------------------------------------

Count: :need_count:`type == 'sw_req' and (status == 'accepted' or status == 'implemented' or status == 'verified') and not parent_needs_back`

.. needtable::
   :filter: (status == 'accepted' or status == 'implemented' or status == 'verified') and not parent_needs_back
   :types: sw_req
   :style: table

All implemented/verified requirements without an architecture element
---------------------------------------------------------------------

Count: :need_count:`type == 'sw_req' and (status == 'implemented' or status == 'verified') and not satisfied_by`

.. needtable::
   :filter: (status == 'implemented' or status == 'verified') and not satisfied_by
   :types: sw_req
   :style: table

All verified requirements without test
--------------------------------------

Count: :need_count:`type == 'sw_req' and status == 'verified' and len(tests_back)==0`

.. needtable::
   :filter: status == 'verified' and not tests_back
   :types: sw_req
   :style: table


Missing verification criteria:
------------------------------

.. needtable::
   :style: table

   results = []
   needs_dict = {x['id']: x for x in needs}
   for need in needs:
      #check the verification criteria for all sw_req in status accepted | implemented | verified
      if (need['type'] == 'sw_req')and((need['status'] == 'accepted')or(need['status'] == 'implemented')or(need['status'] == 'verified')):
         if (len(need['parent_needs_back'])==0):
            # no child need available -> verification criteria is missing
            results.append(need)
         else:
            found_valid_verification_criteria = False
            for child_id in need['parent_needs_back']:
                #check if child is a verification criteria and content is not empty / default content
                if (needs_dict[child_id]['type'] == 'verify') and (needs_dict[child_id]['content'] != '') and (needs_dict[child_id]['content'] != '<Verification criteria text>'):
                   #We found a valied verification criteria
                   found_valid_verification_criteria = True
            if False == found_valid_verification_criteria:
               # we did not found a valid verification criteria, append need to finding list.
               results.append(need)


Accepted requirements without a work item
-----------------------------------------

Related work items with an implements relation:

.. needtable::
   :types: sw_req
   :filter: status == 'accepted' and not implemented_by_back
   :style: table
