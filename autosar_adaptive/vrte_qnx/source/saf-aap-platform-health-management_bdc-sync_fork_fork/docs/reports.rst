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


.. only:: develop
   
   ******
   Status
   ******

   Verified
   ========

   .. needtable::
      :filter: type == 'sw_req' and status == 'verified'
      :style: datatable
      :columns: id, status, title, tags, safety_level, securityrelevant, parent_needs_back, tests_back, satisfied_by

   Implemented
   ===========

   .. needtable::
      :filter: type == 'sw_req' and status == 'implemented'
      :style: datatable
      :columns: id, status, title, tags, safety_level, securityrelevant, parent_needs_back, tests_back, satisfied_by

   Accepted
   ========

   .. needtable::
      :filter: type == 'sw_req' and status == 'accepted'
      :style: datatable
      :columns: id, status, title, tags, safety_level, securityrelevant, parent_needs_back, tests_back, satisfied_by

   In Clarification
   ================

   .. needtable::
      :filter: type == 'sw_req' and status == 'in clarification'
      :style: datatable
      :columns: id, status, title, tags, parent_needs_back, tests_back, satisfied_by

   New / Changed
   =============

   .. needtable::
      :filter: type == 'sw_req' and status == 'new/changed'
      :style: datatable
      :columns: id, status, title, tags, parent_needs_back, tests_back, satisfied_by

   Obsolete
   ========

   .. needtable::
      :filter: type == 'sw_req' and status == 'obsolete'
      :style: datatable
      :columns: id, status, reject_reason, title, tags, parent_needs_back, tests_back, satisfied_by

   Rejected
   ========

   .. needtable::
      :filter: type == 'sw_req' and status == 'rejected'
      :style: datatable
      :columns: id, status, reject_reason, title, tags, parent_needs_back, tests_back, satisfied_by


################
Test Method Data
################

Report filter functions for reference:

.. automodule:: reports_filter
    :members:
    :show-inheritance:

**********
Unit Tests
**********

Note: Unit test reports are incomplete, since not all unit tests have a test_spec needs element!

.. needpie:: Test Method Status Overview
   :labels: no test methods used, not all required test methods used, all required test methods used
   :filter-func: reports_filter.pie_test_method_filter(ut)

Filter function: :py:func:`pie_test_method_filter(ut)<pie_test_method_filter>`

Unit Tests where no test method is used
=======================================

.. needtable::
   :filter-func: reports_filter.filter_by_test_methods(ut,none)
   :style: datatable
   :style_row: needs_red_border
   :columns: title, id, tags

Filter function: :py:func:`filter_by_test_methods(ut, none)<filter_by_test_methods>`

Unit Tests where not all required test methods are used, but some
=================================================================

.. needtable::
   :filter-func: reports_filter.filter_by_test_methods(ut,incomplete)
   :style: datatable
   :style_row: needs_red_border
   :columns: title, id, tags

Filter function: :py:func:`filter_by_test_methods(ut, incomplete)<filter_by_test_methods>`

Unit Tests where all required test methods are used
===================================================

.. needtable::
   :filter-func: reports_filter.filter_by_test_methods(ut,complete)
   :style: datatable
   :columns: title, id, tags

Filter function: :py:func:`filter_by_test_methods(ut, complete)<filter_by_test_methods>`

***************
Component Tests
***************

.. needpie:: Test Method Status Overview
   :labels: no test methods used, not all required test methods used, all required test methods used
   :filter-func: reports_filter.pie_test_method_filter(sct)

Filter function: :py:func:`pie_test_method_filter(sct)<pie_test_method_filter>`

Component Tests where no test method is used
============================================

.. needtable::
   :filter-func: reports_filter.filter_by_test_methods(sct,none)
   :style: datatable
   :style_row: needs_red_border
   :columns: title, id, tags

Filter function: :py:func:`filter_by_test_methods(sct, none)<filter_by_test_methods>`

Component Tests where not all required test methods are used, but some
======================================================================

.. needtable::
   :filter-func: reports_filter.filter_by_test_methods(sct,incomplete)
   :style: datatable
   :style_row: needs_red_border
   :columns: title, id, tags

Filter function: :py:func:`filter_by_test_methods(sct, incomplete)<filter_by_test_methods>`

Component Tests where all required test methods are used
========================================================

.. needtable::
   :filter-func: reports_filter.filter_by_test_methods(sct,complete)
   :style: datatable
   :columns: title, id, tags

Filter function: :py:func:`filter_by_test_methods(sct, complete)<filter_by_test_methods>`


************
Binary Tests
************

.. needpie:: Test Method Status Overview
   :labels: no test methods used, not all required test methods used, all required test methods used
   :filter-func: reports_filter.pie_test_method_filter(bt)

Filter function: :py:func:`pie_test_method_filter(bt)<pie_test_method_filter>`

Binary Tests where no test method is used
=========================================

.. needtable::
   :filter-func: reports_filter.filter_by_test_methods(bt,none)
   :style: datatable
   :style_row: needs_red_border
   :columns: title, id, tags

Filter function: :py:func:`filter_by_test_methods(bt, none)<filter_by_test_methods>`

Binary Tests where not all required test methods are used, but some
===================================================================

.. needtable::
   :filter-func: reports_filter.filter_by_test_methods(bt,incomplete)
   :style: datatable
   :style_row: needs_red_border
   :columns: title, id, tags

Filter function: :py:func:`filter_by_test_methods(bt, incomplete)<filter_by_test_methods>`

Binary Tests where all required test methods are used
=====================================================

.. needtable::
   :filter-func: reports_filter.filter_by_test_methods(bt,complete)
   :style: datatable
   :columns: title, id, tags

Filter function: :py:func:`filter_by_test_methods(bt, complete)<filter_by_test_methods>`

***********************
Requirement-based Tests
***********************

Rules:

 - If a requirement is solely implemented in a single class, tag the sw_req element with UT_<Comp>-<Class>
 - Such a requirement shall then be tested in the respective UT and does not need to be tested again in SCTs (though still officially verified in BT level)
 - Requirements without such tags shall be considered for testing in every SCT of the linked components (i.e. satisfied_by links)
 - If a requirement was tested with a req-based test on UT or SCT, tag it in the test_spec item with tag test_<req-id> or no_test_<req-id> if intentionally not tested (document a rationale in this case)
 - Note: The tags test_<req-id> or no_test_<req-id> are solely for team-internal reporting, while requirements are still linked via "tests" if they formally verify a requirement
 - All requirements shall be considered on binary test level for official verification (with exceptions being verified on SCT or UT level)
 - If a requirement is officially verified in a UT (though not necessarily tagged with UT_* ), it needs not be considered on further test levels. In that case a req is linked via "tests" in a ut test spec element.

Missing requirements in req-based unit tests
============================================

.. needtable::
   :filter-func: reports_filter.filter_missing_ut_requirements()
   :style: datatable
   :style_row: needs_red_border
   :columns: title;id;tags

Filter function: :py:func:`filter_missing_ut_requirements`


Missing requirements in req-based component tests
=================================================

.. needtable::
   :filter-func: reports_filter.filter_missing_sct_requirements()
   :style: datatable
   :style_row: needs_red_border
   :columns: title;id;tags;satisfied_by

Filter function: :py:func:`filter_missing_sct_requirements`

.. only:: develop
   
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
