##################
SW Component Tests
##################

.. important::

   - The concept of SW Components in the traditional sense and interactions between them does not apply to core-types.
     The modelled SW Components are **only** logical collections of the individual data-type classes.

   - Hence, the **Unit Tests also act as Component Tests** for data-types offered as part of :need:`SB_CORETYPES` since
     a Component = group of data-type classes that do not interact directly with one another.

   - The only exceptions to this categorization, which have dedicated `Component-Test Specifications`_ below, are:

       - The interactions between different "units"/constituents of :need:`SC_ARA_CORE_MEMORY_ALLOCATION`
       - A comparative analysis between the QNX Heap Manager and the core-types custom memory allocator
       - The ``Future`` and ``Promise`` data-types, when interacting with a custom memory allocator instance
       - The ``extension::Mutex`` class, when used together with other data-types

   - :need:`SC_ARA_CORE_INIT_FRAMEWORK` and AbortHandler Framework from :need:`SC_ARA_CORE_ERROR_HANDLING` are also
     logically modelled as SW Components, but they are composed of a single SW Unit. Hence, their unit-tests also act as
     component-tests - **BUT** they are verified on ASPICE SWE.6 level with Binary Qualification tests.


*****************************
Component-Test Specifications
*****************************

.. toctree::
   :maxdepth: 1

   Dynamic_Memory_Allocation_CT/Dynamic_Memory_Allocation_CT.rst
   Fragmentation_CT/Fragmentation_CT.rst
   Future_Promise_CT/Future_Promise_CT.rst
   Mutex_CT/Mutex_CT.rst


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
