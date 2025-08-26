##################
SW Component Tests
##################

*****************************
Component-Test Specifications
*****************************

.. toctree::
   :maxdepth: 1

   ConsoleEquivalence_CT/ConsoleEquivalence_CT_spec.rst
   core_fifo_CT/core_fifo_CT_spec.rst
   core_flatcfg_CT/core_flatcfg_CT_spec.rst
   DisableLogging_CT/DisableLogging_CT_spec.rst
   Flatcfg_CT/Flatcfg_CT_spec.rst
   Injection_CT/Injection_CT_spec.rst
   RemoteSink_CT/RemoteSink_CT_spec.rst


**********************
Component-Test Results
**********************

Test Execution Log
==================

.. literalinclude:: ../../_test_reports/_ct_reports/pytest_execution_report.xml
   :language: none

Statistics
==========

- **Test suites:** :need_count:`'CT' in tags and type == 'testsuite'`
- **Test cases:** :need_count:`'CT' in tags and type == 'testcase'`
- **Failed test cases:** :need_count:`'CT' in tags and 'failure' == result and type == 'testcase'`
- **Skipped test cases:** :need_count:`'CT' in tags and 'skipped' == result and type == 'testcase'`

Test Specifications
===================

.. needtable::
   :filter: "CT" in tags
   :types: testfile
   :style: table
   :columns: id;title

Test Cases
==========

.. needtable::
   :filter: "CT" in tags
   :types: testcase
   :style: table
   :columns: result;id;title
   :style_row: needs_[[copy("result")]]
