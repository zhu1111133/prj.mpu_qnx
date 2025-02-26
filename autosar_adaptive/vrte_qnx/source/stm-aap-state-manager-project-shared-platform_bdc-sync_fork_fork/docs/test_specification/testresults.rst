************
Test Results
************

Test Files:

.. needtable::
   :types: testfile
   :style: table
   :columns: id;title

Test Cases:

.. needtable::
   :types: testcase
   :style: table
   :columns: id;title;result

Failing test cases:

.. needtable::
   :filter: result == 'failure'
   :types: testcase
   :style: table
   :columns: id;title

==========
UT results
==========

..
   .. include:: ../../_test_reports/_ut_reports/ut/results_ut.rst