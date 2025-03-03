############
Binary Tests
############

.. toctree::
   :maxdepth: 1

   LogCfgAdaptorDaemonMode_BT/LogCfgAdaptorDaemonMode_BT.rst
   LogCfgAdaptorDefaultConfig_BT/LogCfgAdaptorDefaultConfig_BT.rst
   LogCfgAdaptorLoadMultipleClusters_BT/LogCfgAdaptorLoadMultipleClusters_BT.rst
   LogCfgAdaptorMisMatchConfig_BT/LogCfgAdaptorMisMatchConfig_BT.rst


*******************
Binary-Test Results
*******************

Statistics
==========

- **Test suites:** :need_count:`'BT' in tags and type == 'testsuite'`
- **Test cases:** :need_count:`'BT' in tags and type == 'testcase'`
- **Failed test cases:** :need_count:`'BT' in tags and 'failure' == result and type == 'testcase'`
- **Skipped test cases:** :need_count:`'BT' in tags and 'skipped' == result and type == 'testcase'`

Test Specifications
===================

.. needtable::
   :filter: "BT" in tags
   :types: testfile
   :style: table
   :columns: id;title

Test Cases
==========

.. needtable::
   :filter: "BT" in tags
   :types: testcase
   :style: table
   :columns: result;id;title
   :style_row: needs_[[copy("result")]]
