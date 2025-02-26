.. test_spec:: Verify that VRTE extensions adding FC information in the schema with comments are checked for validity by flatc
   :id: TS_BINARY_EXT_COMMENT_VALIDITY
   :status: accepted
   :tests: SWS_FLATBUFFERS_EXT_00011, SWS_FLATBUFFERS_EXT_00012
   :satisfied_by: TR_BINARY_EXT_COMMENT_VALIDITY

   **Test Design**

      These tests check if the :term:`flatc` executable successfully rejects schemas with invalid or multiple
      :term:`ExtensionComment`s. These tests can only run on the host machine.

      The following usage scenarios have been identified:

      - Scenario 1: Extension comment contains major version with value exceeding INT32_MAX.
      - Scenario 2: Extension comment contains minor version with value exceeding INT32_MAX.
      - Scenario 3: Extension comment contains major version with negative value.
      - Scenario 4: Extension comment contains minor version with negative value.
      - Scenario 5: Schema contains two extension comments.
      - Scenario 6: Schema contains zero extension comments.

      Used methods to determine the test content:

      - Requirement based testing
      - Interface testing
      - Scenario testing


   **Test Details**

      - Scenario 1: Extension comment contains major version with value exceeding INT32_MAX.

        #. Preparation

           **Description**

              Create an otherwise valid schema file, with the following :term:`ExtensionComment`:

              ``// MAJOR version 2147483648.5``

           **Expected Result**

              The major version in the :term:`ExtensionComment` exceeds ``INT32_MAX``.

        #. Execute flatc with the schema file

           **Description**

              Execute ``flatc --cpp --vrte-extension major_overflow.fbs``.

           **Expected Result**

              Execution fails (non-zero exit code) and provides the following diagnostic output:
              "vrte-extension error: major version value out of non-negative range representable by int32_t type".


      - Scenario 2: Extension comment contains minor version with value exceeding INT32_MAX.

        #. Preparation

           **Description**

              Create an otherwise valid schema file, with the following :term:`ExtensionComment`:

              ``// MINOR version 5.2147483648``

           **Expected Result**

              The minor version in the :term:`ExtensionComment` exceeds ``INT32_MAX``.

        #. Execute flatc with the schema file

           **Description**

              Execute ``flatc --cpp --vrte-extension minor_overflow.fbs``.

           **Expected Result**

              Execution fails (non-zero exit code) and provides the following diagnostic output:
              "vrte-extension error: minor version value out of non-negative range representable by int32_t type".


      - Scenario 3: Extension comment contains major version with negative value.

        #. Preparation

           **Description**

              Create an otherwise valid schema file, with the following :term:`ExtensionComment`:

              ``// MAJOR version -1.5``

           **Expected Result**

              The major version in the :term:`ExtensionComment` is negative.

        #. Execute flatc with the schema file

           **Description**

              Execute ``flatc --cpp --vrte-extension major_negative.fbs``.

           **Expected Result**

              Execution fails (non-zero exit code) and provides diagnostic output containing all of the following
              strings:

              - "vrte-extension error: "
              - "vrte-extension comment invalid or missing from"
              - "major_negative.fbs file. add a comment of the format"
              - "or disable --vrte-extension option"


      - Scenario 4: Extension comment contains minor version with negative value.

        #. Preparation

           **Description**

              Create an otherwise valid schema file, with the following :term:`ExtensionComment`:

              ``// MINOR version 5.-1``

           **Expected Result**

              The minor version in the :term:`ExtensionComment` is negative.

        #. Execute flatc with the schema file

           **Description**

              Execute ``flatc --cpp --vrte-extension minor_negative.fbs``.

           **Expected Result**

              Execution fails (non-zero exit code) and provides diagnostic output containing all of the following
              strings:

              - "vrte-extension error: "
              - "vrte-extension comment invalid or missing from"
              - "minor_negative.fbs file. add a comment of the format"
              - "or disable --vrte-extension option"


      - Scenario 5: Schema contains two extension comments.

        #. Preparation

           **Description**

              Create an otherwise valid schema file, with the following :term:`ExtensionComment`s:

              ``// ABC version 1.2``

              ``// DEF version 3.4``

           **Expected Result**

              There are two :term:`ExtensionComment`s in the schema file.

        #. Execute flatc with the schema file

           **Description**

              Execute ``flatc --cpp --vrte-extension two_comments.fbs``.

           **Expected Result**

              Execution fails (non-zero exit code) and provides the following diagnostic output:
              "vrte-extension error: multiple vrte-extension comments are not allowed".


      - Scenario 6: Schema contains zero extension comments.

        #. Preparation

           **Description**

              Create an otherwise valid schema file, with zero :term:`ExtensionComment`s.

           **Expected Result**

              There are no :term:`ExtensionComment`s in the schema file.

        #. Execute flatc with the schema file

           **Description**

              Execute ``flatc --cpp --vrte-extension zero_comments.fbs``.

           **Expected Result**

              Execution fails (non-zero exit code) and provides diagnostic output containing all of the following
              strings:

              - "vrte-extension error: "
              - "vrte-extension comment invalid or missing from"
              - "zero_comments.fbs file. add a comment of the format"
              - "or disable --vrte-extension option"


   **Test Execution**

      #. **Description**

            Prepare test cases as described above.

            Execute ``run_on_host.sh`` to collect the test results through ``run.py`` script.

         **Expected Result**

            File ``BtExtCommentValidity.xml`` was created and contains no error reports (``testsuites [...] errors="0"``)
