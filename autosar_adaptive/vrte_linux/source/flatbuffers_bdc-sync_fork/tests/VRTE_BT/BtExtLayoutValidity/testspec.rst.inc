.. test_spec:: Verify that enabling VRTE extensions enforces root_type layout
   :id: TS_BINARY_EXT_LAYOUT_VALIDITY
   :status: accepted
   :tests: SWS_FLATBUFFERS_EXT_00016
   :satisfied_by: TR_BINARY_EXT_LAYOUT_VALIDITY

   **Test Design**

      These tests check if the :term:`flatc` executable successfully rejects schemas missing required extension fields
      in the root type, or if the fields have incorrect type or id. These tests can only run on the host machine.

      The following usage scenarios have been identified:

      - Scenario 1: Root type is missing functionCluster field.
      - Scenario 2: Root type is missing versionMajor field.
      - Scenario 3: Root type is missing versionMinor field.
      - Scenario 4: Root type field functionCluster has incorrect type.
      - Scenario 5: Root type field versionMajor has incorrect type.
      - Scenario 6: Root type field versionMinor has incorrect type.
      - Scenario 7: Root type field functionCluster has incorrect id.
      - Scenario 8: Root type field versionMajor has incorrect id.
      - Scenario 9: Root type field versionMinor has incorrect id.

      Used methods to determine the test content:

      - Requirement based testing
      - Interface testing
      - Scenario testing


   **Test Details**

      - Scenario 1: Root type is missing functionCluster field.

        #. Preparation

           **Description**

              Create an otherwise valid schema file, but with no field named ``functionCluster`` in the root type.

           **Expected Result**

              No field named ``functionCluster`` exists in the root type.

        #. Execute flatc with the schema file

           **Description**

              Execute ``flatc --cpp --vrte-extension missing_functionCluster.fbs``.

           **Expected Result**

              Execution fails (non-zero exit code) and output contains:
              "vrte-extension error: root type must contain field 'functionCluster'".

      - Scenario 2: Root type is missing versionMajor field.

        #. Preparation

           **Description**

              Create an otherwise valid schema file, but with no field named ``versionMajor`` in the root type.

           **Expected Result**

              No field named ``versionMajor`` exists in the root type.

        #. Execute flatc with the schema file

           **Description**

              Execute ``flatc --cpp --vrte-extension missing_versionMajor.fbs``.

           **Expected Result**

              Execution fails (non-zero exit code) and output contains:
              "vrte-extension error: root type must contain field 'versionMajor'".


      - Scenario 3: Root type is missing versionMinor field.

        #. Preparation

           **Description**

              Create an otherwise valid schema file, but with no field named ``versionMinor`` in the root type.

           **Expected Result**

              No field named ``versionMinor`` exists in the root type.

        #. Execute flatc with the schema file

           **Description**

              Execute ``flatc --cpp --vrte-extension missing_versionMinor.fbs``.

           **Expected Result**

              Execution fails (non-zero exit code) and output contains:
              "vrte-extension error: root type must contain field 'versionMinor'".


      - Scenario 4: Root type field functionCluster has incorrect type.

        #. Preparation

           **Description**

              Create an otherwise valid schema file, with the ``functionCluster`` field in the root type's type being
              changed to ``float``.

           **Expected Result**

              The field ``functionCluster`` in the root type has the type ``float``.

        #. Execute flatc with the schema file

           **Description**

              Execute ``flatc --cpp --vrte-extension bad_type_functionCluster.fbs``.

           **Expected Result**

              Execution fails (non-zero exit code) and output contains:
              "vrte-extension error: root type field 'functionCluster' must have type: 'string' (current base type: 'float')".


      - Scenario 5: Root type field versionMajor has incorrect type.

        #. Preparation

           **Description**

              Create an otherwise valid schema file, with the ``versionMajor`` field in the root type's type being
              changed to ``uint``.

           **Expected Result**

              The field ``versionMajor`` in the root type has the type ``uint``.

        #. Execute flatc with the schema file

           **Description**

              Execute ``flatc --cpp --vrte-extension bad_type_versionMajor.fbs``.

           **Expected Result**

              Execution fails (non-zero exit code) and output contains:
              "vrte-extension error: root type field 'versionMajor' must have type: 'int' (current base type: 'uint')".


      - Scenario 6: Root type field versionMinor has incorrect type.

        #. Preparation

           **Description**

              Create an otherwise valid schema file, with the ``versionMinor`` field in the root type's type being
              changed to ``string``.

           **Expected Result**

              The field ``versionMinor`` in the root type has the type ``string``.

        #. Execute flatc with the schema file

           **Description**

              Execute ``flatc --cpp --vrte-extension bad_type_versionMinor.fbs``.

           **Expected Result**

              Execution fails (non-zero exit code) and output contains:
              "vrte-extension error: root type field 'versionMinor' must have type: 'uint' (current base type: 'string')".


      - Scenario 7: Root type field functionCluster has incorrect id.

        #. Preparation

           **Description**

              Create an otherwise valid schema file, with the ``functionCluster`` field moved to be the field directly
              after the ``versionMinor`` field, and in its original place is the field ``foo: bool`` in the root type.

           **Expected Result**

              The first field in the root type is ``foo``, and the fourth field is ``functionCluster``.

        #. Execute flatc with the schema file

           **Description**

              Execute ``flatc --cpp --vrte-extension bad_id_functionCluster.fbs``.

           **Expected Result**

              Execution fails (non-zero exit code) and output contains:
              "vrte-extension error: root type field 'functionCluster' must have id: '0' (current id: '3')".


      - Scenario 8: Root type field versionMajor has incorrect id.

        #. Preparation

           **Description**

              Create an otherwise valid schema file, with the ``versionMajor`` field moved to be the field directly
              after the ``versionMinor`` field, and in its original place is the field ``foo: bool`` in the root type.

           **Expected Result**

              The second field in the root type is ``foo``, and the fourth field is ``versionMajor``.

        #. Execute flatc with the schema file

           **Description**

              Execute ``flatc --cpp --vrte-extension bad_id_versionMajor.fbs``.

           **Expected Result**

              Execution fails (non-zero exit code) and output contains:
              "vrte-extension error: root type field 'versionMajor' must have id: '1' (current id: '3')".


      - Scenario 9: Root type field versionMinor has incorrect id.

        #. Preparation

           **Description**

              Create an otherwise valid schema file, with the field ``foo: bool`` inserted between the ``versionMajor``
              and ``versionMinor`` fields in the root type.

           **Expected Result**

              The third field in the root type is ``foo``, and the fourth field is ``versionMinor``.

        #. Execute flatc with the schema file

           **Description**

              Execute ``flatc --cpp --vrte-extension bad_id_versionMinor.fbs``.

           **Expected Result**

              Execution fails (non-zero exit code) and output contains:
              "vrte-extension error: root type field 'versionMinor' must have id: '2' (current id: '3')".


   **Test Execution**

      #. **Description**

            Prepare test cases as described above.

            Execute ``run_on_host.sh`` to collect the test results through ``run.py`` script.

         **Expected Result**

            File ``BtExtLayoutValidity.xml`` was created and contains no error reports (``testsuites [...] errors="0"``)
