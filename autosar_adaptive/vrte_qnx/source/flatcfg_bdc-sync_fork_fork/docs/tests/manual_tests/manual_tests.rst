############
Manual Tests
############

.. needtable::
   :types: test_spec
   :style: table
   :columns: id;title;status;tests;satisfied_by
   :filter: section_name == "Manual Tests"


.. test_spec:: Perform Design Review
   :id: TS_MANUAL_FLATCFG
   :status: accepted
   :tests: VRTE_SWS_FLATCFG_00002, VRTE_SWS_FLATCFG_00110, VRTE_SWS_FLATCFG_00202
   :satisfied_by: MT_FLATCFG


   **Test Design**

      This test checks the design of flatcfg via manual design review.

      The following usage scenarios have been identified and will be tested:

         - Scenario 1: `FlatCfg` shall provide the data as read only.
         - Scenario 2: `FlatCfg` shall ensure that all public APIs are multi threading safe and reentrant. (Concurrency)
         - Scenario 3: `FlatCfg` shall provide reasonable runtime performance.

      Used methods to determine the test content:

         - Requirement based testing
         - Manual design review


   **Test Details**

      - Scenario 1: `FlatCfg` shall provide the data as read only.

        #. Design review

           **Description**

              Check that no interfaces to modify the data exist.

           **Expected Result:**

               No interfaces to modify the data do exist.


      - Scenario 2: `FlatCfg` shall ensure that all public APIs are multi threading safe and reentrant. (Concurrency)

        #. Design review

           **Description**

               Manual code review, including checking forking and race conditions between threads.

           **Expected Result:**

               Both are able to access data safely at the same time.


      - Scenario 3: `FlatCfg` shall provide reasonable runtime performance.

        #. Design review

           **Description**

              Run/Call set usages of the code base and check the runtime performance.

           **Expected Result:**

              The performance falls within acceptable boundaries.