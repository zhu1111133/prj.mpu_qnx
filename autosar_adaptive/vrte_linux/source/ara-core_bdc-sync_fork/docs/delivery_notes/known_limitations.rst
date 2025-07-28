#################
Known Limitations
#################

*************
Known Defects
*************

basic_string header from LLVM in QNX SDP 7.1 throws error
=========================================================
.. list-table::
   :widths: 5 20

   * - ID
     - 1131
   * - Status
     - Active
   * - Intended Function
     - The basic_string constructor accepting (size, CharT) can accept an Allocator object as parameter
   * - Error Description
     - A custom Allocator object cannot be injected into the affected constructor
   * - Affected Configurations
     - All
   * - Impact on System
     - String class object created using this constructor will default to std::allocator<CharT>
   * - Workaround
     - Constructor can still be used, without passing a custom Allocator object as argument
   * - Fix planned for
     - An official fix from Blackberry is awaited in the form of a new SDP version available to all consumers

**************************
Incomplete Functionalities
**************************

Implementation defined memory allocation behavior
=================================================
.. list-table::
   :widths: 5 20

   * - ID
     - 3645
   * - Status
     - Known
   * - Detailed Description
     - Safe Allocator: Concept for Implementation & Verification
   * - Problem Context
     - Missing Implementation
   * - Impact
     - Pre-allocated memory is not available
   * - Workaround
     - Nothing
   * - Fix planned for
     - PI_2023-IV

ara::core::Optional
===================
.. list-table::
   :widths: 5 20

   * - ID
     - 33208
   * - Status
     - Known
   * - Detailed Description
     - .. raw:: html

          <div>
           Refactor ara::core::Optional class to behave like to std::optional. This enables to check return value and types during runtime.
            <br><br>
            Related SWS: <br>
            [SWS_CORE_01030] [SWS_CORE_01031]
            <br>
          </div>
   * - Problem Context
     - Missing Implementation
   * - Impact
     - Few return types not available at runtime
   * - Workaround
     - Nothing
   * - Fix planned for
     - PI_2023-III

Handling of failed allocations
==============================
.. list-table::
   :widths: 5 20

   * - ID
     - 18075
   * - Status
     - Known
   * - Detailed Description
     - .. raw:: html

          <div>
           Failed allocations must be treated as a Violation
            <br><br>
            Related SWS: <br>
            [SWS_CORE_00005] [SWS_CORE_00040]
            <br>
          </div>
   * - Problem Context
     - Missing Implementation
   * - Impact
     - None
   * - Workaround
     - Nothing
   * - Fix planned for
     - PI_2023-III

Result API
==========
.. list-table::
   :widths: 5 20

   * - ID
     - 3692
   * - Status
     - Known
   * - Detailed Description
     - .. raw:: html

          <div>
           Optional Return & ErrorOr Support for Result.
            <br><br>
            Related SWS: <br>
            [SWS_CORE_00868] [SWS_CORE_00869] [SWS_CORE_00773] [SWS_CORE_00864]
            <br>
          </div>
   * - Problem Context
     - Missing Implementation
   * - Impact
     - None
   * - Workaround
     - Nothing
   * - Fix planned for
     - PI_2023-III

*********************
Permanent Limitations
*********************
* None
