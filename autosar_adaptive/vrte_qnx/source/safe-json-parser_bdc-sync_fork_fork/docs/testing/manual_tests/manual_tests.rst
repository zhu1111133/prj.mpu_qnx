############
Manual Tests
############

.. needtable::
   :types: test_spec
   :style: table
   :columns: id;title;status;tests;satisfied_by
   :filter: section_name == "Manual Tests"


.. test_spec:: Perform Design Review
   :id: TS_MANUAL_SAFE-JSON-PARSER
   :status: accepted
   :tests: SWS_VRTE_SAFEJSONPARSER_217651, SWS_VRTE_SAFEJSONPARSER_217649, SWS_VRTE_SAFEJSONPARSER_217650, SWS_VRTE_SAFEJSONPARSER_217652
   :satisfied_by: MT_SAFE_JSON_PARSER


   **Test Design**

      This test checks the design of safe-json-parser via manual design review.

      The following usage scenarios have been identified and will be tested:

         - Scenario 1: Verify that C++ exception handling is not used.
         - Scenario 2: Verify that no dynamic memory allocation is used.
         - Scenario 3: Verify that the nesting level for :term:`JSON` elements is configurable.
         - Scenario 4: Verify that the implementation is done within the namespace bosch::vrte::json.

      Used methods to determine the test content:

         - Requirement based testing
         - Manual design review


   **Test Details**

      - Scenario 1: Verify that C++ exception handling is not used.

        #. Design review

           **Description**

              Review the design of safe-json-parser to verify that C++ exception handling is not used.

           **Expected Result:**

               C++ exception handling is not used.


      - Scenario 2: Verify that no dynamic memory allocation is used.

        #. Design review

           **Description**

              Review the design of safe-json-parser to verify that no dynamic memory allocation is used.

           **Expected Result:**

              No dynamic memory allocation is used.


      - Scenario 3: Verify that the nesting level for :term:`JSON` elements is configurable.

        #. Design review

           **Description**

              Review the design of safe-json-parser to verify that the nesting level for :term:`JSON` elements is configurable.

           **Expected Result:**

              The nesting level for :term:`JSON` elements is configurable.


      - Scenario 4: Verify that the implementation is done within the namespace bosch::vrte::json.

        #. Design review

           **Description**

              Review the design of safe-json-parser to verify that the implementation is done within the namespace bosch::vrte::json.

           **Expected Result:**

              The implementation is done within the namespace bosch::vrte::json.

