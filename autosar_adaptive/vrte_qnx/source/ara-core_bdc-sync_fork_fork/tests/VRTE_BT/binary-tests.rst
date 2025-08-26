###############
SW Binary Tests
###############

.. important::

   - Each member/interface of a data-type class (representing a SW Unit) also has a dedicated ``SWS_*`` Requirement ID
     specified. Hence, the **Unit Tests also act as Binary Tests** for data-types offered as header-only implementations
     and part of :need:`SB_CORETYPES`.

   - Dedicated binary-tests are implemented for validating the Public APIs offered by the :need:`SB_CORE-TYPES-LIB` shared
     library and the SW Components contained inside it, found in the `Binary-Test Specifications`_ chapter below.


**************************
Binary-Test Specifications
**************************

.. toctree::
   :maxdepth: 1

   Abort_BT/AbortOperation_BT.rst
   Abort_BT/AbortOperationMultiThread_BT.rst
   Abort_BT/AbortOperationWithoutHandler_BT.rst
   Abort_BT/AbortSignalIsRaised_BT.rst
   Future_BT/Future_BT.rst
   InitDeinit_BT/InitDeinit_BT.rst
   Mutex_BT/Mutex_BT.rst
   PMR_BT/PMR_BT.rst
   TestErrorDomain_BT/TestErrorDomain_BT.rst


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
   :style_row: needs_[[copy('result')]]
