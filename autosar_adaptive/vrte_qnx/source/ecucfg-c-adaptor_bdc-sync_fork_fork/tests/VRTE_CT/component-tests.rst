################
Components Tests
################

.. toctree::
   :maxdepth: 1

   LogCfgAdaptor_CT/LogCfgAdaptor_CT.rst


**********************
Component-Test Results
**********************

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
