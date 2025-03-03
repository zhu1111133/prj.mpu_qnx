protocol_UT
***********

Test Specifications
-------------------

.. include:: common_test_preparation_test_environment.rst

**Test Design**
    Scope of this test is to check the behavior of following classes from protocol namespace: EndpointBase, EndpointEntry, Layer, DefaultLayer,
    Message, PtmpEndpoint and PtpEndpoint.

**Test techniques rationale**
    - **equivalence classes testing** is applicable, different type of values are used/checked, different layers are checked
    - **boundary testing** is applicable for EndpointEntry\_UT, PtmpEndpoint\_UT
    - **requirement based testing** is not applicable, no requirements are present here, but they are tested in COM
    - **interface testing** is applicable, the public functions of EndpointBase, EndpointEntry, Layer, DefaultLayer, Message, PtmpEndpoint and PtpEndpoint classes are tested

**For more detailed test techniques rationale please see below in each doxygengroup, the extended rationale**

.. doxygengroup:: EndpointBase_UT_Test
    :project: PIPC

.. doxygengroup:: EndpointEntry_UT_Tests
    :project: PIPC

.. doxygengroup:: Layer_UT_Test
    :project: PIPC

.. doxygengroup:: Protocol_Message_UT_Test
    :project: PIPC

.. doxygengroup:: Protocol_DefaultLayer_UT_Test
    :project: PIPC

.. doxygengroup:: PtmpEndpoint_UT_Test
    :project: PIPC

.. doxygengroup:: PtpEndpoint_UT_Test
    :project: PIPC

Test Results
------------

.. test-file:: protocol_UT Results
     :file: _test_reports/_ut_reports/protocol_UT_report.xml
     :id: protocol_UT_Results
     :auto_suites:
     :auto_cases:
