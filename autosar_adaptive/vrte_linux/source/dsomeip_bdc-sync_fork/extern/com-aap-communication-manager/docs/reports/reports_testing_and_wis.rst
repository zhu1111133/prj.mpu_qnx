Overall Test Status
===================


.. warning::

   These reports are some early trials and need refactoring.

Test case status
-----------------

.. needpie:: Test case status
   :labels: passed, failure

   type == 'testcase' and result == 'passed'
   type == 'testcase' and result == 'failure'

Failing test cases:
---------------------

.. needtable::
   :filter: result == 'failure'
   :types: testcase
   :style: table
   :columns: id;title;tags;verfied_by_back


Work Items and Requirements
===========================

Requirements with an implemented by relation
---------------------------------------------

.. needtable::
    :types: sw_req
    :filter: len(implemented_by_back) != 0
    :columns: id;status;implemented by
    :style: datatable
    :sort: status

Work items with an implements relation:
----------------------------------------

.. needtable::
    :types: work_item
    :columns: id;wi_id;status;implements;title;wi_link
    :style: datatable
    :sort: status
