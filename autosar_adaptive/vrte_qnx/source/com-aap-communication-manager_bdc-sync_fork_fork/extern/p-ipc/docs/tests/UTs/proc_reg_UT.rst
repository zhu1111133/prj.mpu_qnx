proc_reg_UT
***********

Test Specifications
-------------------

.. include:: common_test_preparation_test_environment.rst

**Test Design**
    The main scope of this test is to check normal functionality of prog_reg. We test the Client/Server architecture of prog_reg for supporting the registration
    and unregistration of processes. The server receives an ID string from the client as well as the client process' UID through OS-specific mechanisms.
    Linux support is tested via UDS sockets and QNX support is tested via QNX Message Passing.

**Test techniques rationale:**
    - **equivalence classes testing** is applicable. Different equivalence classes are being tested in most of the tests.
    - **boundary testing**  is not applicable, no boundary testing in scope of this UT.
    - **requirement based testing** is not applicable. The requirements are tested in COM.
    - **interface testing** is applicable. Different private and public methods of Client and Server are tested.

**For more detailed test techniques rationale please see below in the doxygengroups, the extended rationale**

.. doxygengroup:: Linux_Server_UT_Test
    :project: PIPC

.. doxygengroup:: Linux_Client_UT_Test
    :project: PIPC

.. doxygengroup:: QNX_Server_UT_Test
    :project: PIPC

.. doxygengroup:: QNX_Client_UT_Test
    :project: PIPC

Test Results
------------

.. test-file:: proc_reg_UT Results
     :file: _test_reports/_ut_reports/proc_reg_UT_report.xml
     :id: proc_reg_UT_Results
     :auto_suites:
     :auto_cases:

