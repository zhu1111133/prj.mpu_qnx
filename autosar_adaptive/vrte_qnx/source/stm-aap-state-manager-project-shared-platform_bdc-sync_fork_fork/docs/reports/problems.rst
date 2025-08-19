

Requirement has the wrong status
---------------------------------

It is not one of: ``new/changed``, ``in clarification``, ``accepted``, ``rejected``, ``obsolete``, ``implemented``, ``verified``

.. needtable::
    :filter:  status != 'new/changed' and status != 'accepted' and status != 'in clarification' and status != 'rejected' and status != 'obsolete' and status != 'implemented' and status != 'verified'
    :types: sw_req


No safety rating requirements 
------------------------------


.. needtable::
   :filter: safety_level == '' and status != 'rejected' and status != 'in clarification'
   :types: sw_req
   :style: table
   :columns: id;status;title;tags;



All verified requirements without test
--------------------------------------

.. needtable::
   :filter: status == 'verified' and len(tests_back)==0
   :types: sw_req
   :style: table



All implemented/verified requirements without an architecture element
---------------------------------------------------------------------

.. needtable::
    :filter: (status == 'implemented' or status == 'verified') and len(satisfied_by)==0
    :types: sw_req
    :style: table


All accepted/implemented/verified requirements without verification criteria
----------------------------------------------------------------------------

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
                   #We found a valid verification criteria
                   found_valid_verification_criteria = True
            if False == found_valid_verification_criteria:
               # we did not found a valid verification criteria, append need to finding list.
               results.append(need)

All requirements without the security attribute
-----------------------------------------------

.. needtable::
   :filter: securityrelevant == ''
   :types: sw_req
   :style: table