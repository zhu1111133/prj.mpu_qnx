############
Test Results
############

.. note::

    Due to the nature of the data-type classes implemented in core-types, the following points are to be noted -

    1. The UTs for the data-types also act as Binary Tests, since a unit here = data-type class having Requirements for all its members & methods

    2. Since the templated classes are provided to users as header files, the link to a Software Binary element would not apply

    3. For SWE6 conformance, a test_spec is added for each TEST() macro in the UTs

    4. Each test-case only contains the Expected Result when behaving as a BT, since Test Setup/Design is the same for all cases and defined once in the test-group

    5. Since the GoogleTest Framework is used, for SWE6 traceability, the linkage to the respective test_case is automatically done by sphinx

.. toctree::
   :maxdepth: 1

   ut_results.rst
   ct_results.rst
   bt_results.rst
