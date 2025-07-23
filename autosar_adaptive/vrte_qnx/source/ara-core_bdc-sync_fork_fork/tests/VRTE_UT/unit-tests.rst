#############
SW Unit Tests
#############

************************
Unit-Test Specifications
************************

.. toctree::
   :maxdepth: 1

   Abort_UT/Abort_UT.rst
   Array_UT/Array_UT.rst
   Byte_UT/Byte_UT.rst
   CoreErrorDomain_UT/CoreErrorDomain_UT.rst
   ErrorCode_UT/ErrorCode_UT.rst
   ErrorDomain_UT/ErrorDomain_UT.rst
   Exception_UT/Exception_UT.rst
   Future_UT/Future_UT.rst
   FutureErrorDomain_UT/FutureErrorDomain_UT.rst
   InitDeinit_UT/InitDeinit_UT.rst
   InstanceSpecifier_UT/InstanceSpecifier_UT.rst
   Map_UT/Map_UT.rst
   Mutex_UT/Mutex_UT.rst
   Optional_UT/Optional_UT.rst
   PMR_UT/PMR_UT.rst
   Promise_UT/Promise_UT.rst
   Result_UT/Result_UT.rst
   Span_UT/Span_UT.rst
   SteadyClock_UT/SteadyClock_UT.rst
   String_UT/String_UT.rst
   StringView_UT/StringView_UT.rst
   Utility_UT/Utility_UT.rst
   Variant_UT/Variant_UT.rst
   Vector_UT/Vector_UT.rst


*****************
Unit-Test Results
*****************

Code Coverage
=============

- `Code Coverage Reports <../../_codecoverage_reports/index.html>`_

.. note::
   By default, the code coverage report is running with code coverage annotation/justification support enabled.
   In order to get the code coverage without annotations, the CMake option ``UT_COVERAGE_ANNOTATION`` can be disabled.

Statistics
==========

- **Test suites:** :need_count:`'UT' in tags and type == 'testsuite'`
- **Test cases:** :need_count:`'UT' in tags and type == 'testcase'`
- **Failed test cases:** :need_count:`'UT' in tags and 'failure' == result and type == 'testcase'`
- **Skipped test cases:** :need_count:`'UT' in tags and 'skipped' == result and type == 'testcase'`

Test Specifications
===================

.. needtable::
   :filter: "UT" in tags 
   :types: testfile
   :style: table
   :columns: id;title

Test Cases
==========

.. needtable::
   :filter: "UT" in tags 
   :types: testcase
   :style: table
   :columns: result;id;title
   :style_row: needs_[[copy("result")]]
