COM SWS Reports
===================

Requirement Engineering
-----------------------

Requirement status for COM SWS

.. needpie:: Requirement Status COM SWS
   :labels: verified, accepted, in clarification, new/changed, implemented, rejected, obsolete, delegated
   :explode: 0.2, 0.2, 0.2, 0.2, 0.2, 0.2, 0.2, 0.2
   :colors: coral, gold, mediumblue, lightblue, lightgreen, grey, crimson, lightgrey

   type == 'sw_req' and status == 'verified' and docname == 'docs/requirements/AUTOSAR_SWS_CommunicationManagement/AUTOSAR_SWS_CommunicationManagement'
   type == 'sw_req' and status == 'accepted' and docname == 'docs/requirements/AUTOSAR_SWS_CommunicationManagement/AUTOSAR_SWS_CommunicationManagement'
   type == 'sw_req' and status == 'in clarification' and docname == 'docs/requirements/AUTOSAR_SWS_CommunicationManagement/AUTOSAR_SWS_CommunicationManagement'
   type == 'sw_req' and status == 'new/changed' and docname == 'docs/requirements/AUTOSAR_SWS_CommunicationManagement/AUTOSAR_SWS_CommunicationManagement'
   type == 'sw_req' and status == 'implemented' and docname == 'docs/requirements/AUTOSAR_SWS_CommunicationManagement/AUTOSAR_SWS_CommunicationManagement'
   type == 'sw_req' and status == 'rejected' and docname == 'docs/requirements/AUTOSAR_SWS_CommunicationManagement/AUTOSAR_SWS_CommunicationManagement'
   type == 'sw_req' and status == 'obsolete' and docname == 'docs/requirements/AUTOSAR_SWS_CommunicationManagement/AUTOSAR_SWS_CommunicationManagement'
   type == 'sw_req' and status == 'delegated' and docname == 'docs/requirements/AUTOSAR_SWS_CommunicationManagement/AUTOSAR_SWS_CommunicationManagement'


Tested requirements not marked verified in COM SWS

.. needtable::
   :filter: status != 'verified' and tests_back and docname == 'docs/requirements/AUTOSAR_SWS_CommunicationManagement/AUTOSAR_SWS_CommunicationManagement'
   :types: sw_req
   :style: table
   :columns: id;status;tests_back

Tested requirements without verification criteria in COM SWS

.. needtable::
   :style: table

   results = []
   needs_dict = {x['id']: x for x in needs}

   for need in needs:
      break
      #check the verification criteria
      if need['type'] == 'sw_req' and need['docname'] == 'docs/requirements/AUTOSAR_SWS_CommunicationManagement/AUTOSAR_SWS_CommunicationManagement':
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

Verified requirements in COM SWS

.. needtable::
   :filter: status == 'verified' and docname == 'docs/requirements/AUTOSAR_SWS_CommunicationManagement/AUTOSAR_SWS_CommunicationManagement'
   :types: sw_req
   :style: table
   :columns: id;status;tests_back


Verified requirements that have no associated tests in COM SWS

.. needtable::
   :filter: status == 'verified' and not tests_back and (docname == 'docs/requirements/AUTOSAR_SWS_CommunicationManagement/AUTOSAR_SWS_CommunicationManagement')
   :types: sw_req
   :style: table
   :columns: id;status;tests_back
