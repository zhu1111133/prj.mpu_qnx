:sectnum:


################
Requirement Data
################

************************
Product scope violations
************************

Filter rule:
   - Software Requirement NOT in state rejected, obsolete
   - AND one of the following conditions is met:
      - Status NOT verified but linked to Feature Work Item with tag "product_feature*"
      - NO link to Feature Work Item

.. needtable::
   :columns: id, implemented_by_back, status, section_name, title, tests_back
   :style: datatable
   :style_row: needs_red_border

   results = []
   needs_dict = {x['id']: x for x in needs}

   for need in needs:
      if need['type'] == 'sw_req' and not (need['status'] == 'rejected' or need['status'] == 'obsolete') :
         hasLinkToFeature = True
         isProductRelevant = False
         isProductRelevantAndVerified = True

         if not need['implemented_by_back']:
            hasLinkToFeature = False
         else:
            for workItem in need['implemented_by_back']:
               for tag in needs_dict[workItem]['tags']:
                  if "product_feature" in tag:
                     isProductRelevant = True
         
         if isProductRelevant:
            if need['status'] != 'verified':
               isProductRelevantAndVerified = False
         
         if not hasLinkToFeature or not isProductRelevantAndVerified:
            results.append(need)

****************
In product scope
****************

Filter rule:
   - Software Requirement NOT in state rejected, obsolete
   - AND linked to Feature Work Item with tag "product_feature*"

.. needtable::
   :columns: id, implemented_by_back, status, section_name, title, tests_back
   :style: datatable

   results = []
   needs_dict = {x['id']: x for x in needs}

   for need in needs:
      if need['type'] == 'sw_req' and not (need['status'] == 'rejected' or need['status'] == 'obsolete') :
         isProductRelevant = False
 
         for workItem in need['implemented_by_back']:
            for tag in needs_dict[workItem]['tags']:
               if "product_feature" in tag:
                  isProductRelevant = True
         
         if isProductRelevant:
            results.append(need)

********************
Out of product scope
********************

Filter rule:
   - Software Requirement NOT in state rejected, obsolete
   - AND NO linked to Feature Work Item with tag "product_feature*"

.. needtable::
   :columns: id, implemented_by_back, status, section_name, title, tests_back
   :style: datatable

   results = []
   needs_dict = {x['id']: x for x in needs}

   for need in needs:
      if need['type'] == 'sw_req' and not (need['status'] == 'rejected' or need['status'] == 'obsolete') :
         isProductRelevant = False
 
         for workItem in need['implemented_by_back']:
            for tag in needs_dict[workItem]['tags']:
               if "product_feature" in tag:
                  isProductRelevant = True
         
         if not isProductRelevant:
            results.append(need)

******
Status
******

Verified
========

.. needtable::
   :filter: type == 'sw_req' and status == 'verified'
   :style: table
   :columns: id, status, title, tags, safety_level, securityrelevant, parent_needs_back, tests_back, satisfied_by

Implemented
===========

.. needtable::
   :filter: type == 'sw_req' and status == 'implemented'
   :style: table
   :columns: id, status, title, tags, safety_level, securityrelevant, parent_needs_back, tests_back, satisfied_by

Accepted
========

.. needtable::
   :filter: type == 'sw_req' and status == 'accepted'
   :style: table
   :columns: id, status, title, tags, safety_level, securityrelevant, parent_needs_back, tests_back, satisfied_by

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


######################
Documentation Warnings
######################

- `Sphinx warnings log <../_sphinx_reports/_sphinx_warnings.log>`_
- `Doxygen warnings log <../_sphinx_reports/_doxygen_warnings.log>`_


##############
Code ToDo List
##############

.. doxygenpage:: todo
   :project: Platform_Health_Management


##########
Work Items
##########

Requirements with an "implemented by" relation:

.. needtable::
    :types: sw_req
    :columns: id;status;implemented by
    :style: datatable
    :sort: status

Work items with an "implements" relation:

.. needtable::
    :types: work_item
    :columns: id;wi_id;title;status;tags;implements;wi_link
    :style: datatable
    :sort: status
