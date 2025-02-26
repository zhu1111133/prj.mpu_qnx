.. test_spec:: BtManifestValidity
   :id: TS_BINARY_MANIFEST_VALIDITY
   :status: accepted
   :tests: SWS_PER_CONSTR_00003, SWS_PER_CONSTR_00004, TPS_MANI_01000, TPS_MANI_01019, TPS_MANI_01020, TPS_MANI_01065, TPS_MANI_01079, TPS_MANI_01067, TPS_MANI_01150, TPS_MANI_01149, TPS_MANI_01142
   :satisfied_by: TR_BINARY_MANIFEST_VALIDITY

   **Test Design**

      These tests checks if the :term:`vrte_fs` tool successfully rejects invalid manifests. These tests can run only on the host machine.

      The following usage scenarios where the tool should reject the manifest have been identified and will be tested:

      - Scenario 1: ``PersistencyKeyValuePair.initValue`` is defined, but ``PersistencyKeyValuePair.valueDataType`` is not
      - Scenario 2: ``PersistencyKeyValuePair.valueDataType`` is defined, but ``PersistencyKeyValuePair.initValue`` is not
      - Scenario 3: ``PersistencyDataRequiredComSpec.initValue`` is defined, but ``PersistencyDataRequiredComSpec.valueDataType`` is not
      - Scenario 4: ``PersistencyDataRequiredComSpec.valueDataType`` is defined, but ``PersistencyDataRequiredComSpec.initValue`` is not
      - Scenario 5: ``PersistencyKeyValuePair.valueDataType`` and ``PersistencyDataElement.dataElement.valueDataType`` for the same key-value pair are not the same
      - Scenario 6: ``PersistencyFileElement`` and ``PersistencyFile`` have the same file name, but different shortNames

   **Test Details**

      - Scenario 1: ``PersistencyKeyValuePair.initValue`` is defined, but ``PersistencyKeyValuePair.valueDataType`` is not

        #. Preparation

           **Description**

              Create a manifest with a KeyValueStorage named ``KeyValueStorage1``, with the following setup for a key:

              - ``PersistencyKeyValuePair.valueDataType`` is not defined
              - ``PersistencyKeyValuePair.initValue`` = ``1``

              Neither of these attributes have been set for this data element through ``PersistencyDataElement`` or ``PersistencyDataRequiredComSpec``.

           **Expected Result**

              Manifest exists

        #. Execute :term:`vrte_fs` with the created manifest

           **Description**

              Execute :term:`vrte_fs` with the above manifests and redirect its output to the log file

           **Expected Result**

              The execution fails with error VRTE_AS_089

      - Scenario 2: ``PersistencyKeyValuePair.valueDataType`` is defined, but ``PersistencyKeyValuePair.initValue`` is not

        #. Preparation

           **Description**

              Create a manifest with a KeyValueStorage named ``KeyValueStorage1``, with the following setup for a key:

              - ``PersistencyKeyValuePair.valueDataType`` = ``bool``
              - ``PersistencyKeyValuePair.initValue`` is not defined

              Neither of these attributes have been set for this data element through ``PersistencyDataElement`` or ``PersistencyDataRequiredComSpec``.

           **Expected Result**

              Manifest exists

        #. Execute :term:`vrte_fs` with the created manifest

           **Description**

              Execute :term:`vrte_fs` with the above manifests and redirect its output to the log file

           **Expected Result**

              The execution fails with error VRTE_AS_088

      - Scenario 3: ``PersistencyDataRequiredComSpec.initValue`` is defined, but ``PersistencyDataRequiredComSpec.valueDataType`` is not

        #. Preparation

           **Description**

              Create a manifest with a KeyValueStorage named ``KeyValueStorage1``, with the following setup for a key:

              - ``PersistencyDataRequiredComSpec.valueDataType`` is not defined
              - ``PersistencyDataRequiredComSpec.initValue`` = ``1``

              Neither of these attributes have been set for this data element through ``PersistencyDataElement`` or ``PersistencyKeyValuePair``.

           **Expected Result**

              Manifest exists

        #. Execute :term:`vrte_fs` with the created manifest

           **Description**

              Execute :term:`vrte_fs` with the above manifests and redirect its output to the log file

           **Expected Result**

              The execution fails with error code VRTE_AS_180

      - Scenario 4: ``PersistencyDataRequiredComSpec.valueDataType`` is defined, but ``PersistencyDataRequiredComSpec.initValue`` is not

        #. Preparation

           **Description**

              Create a manifest with a KeyValueStorage named ``KeyValueStorage1``, with the following setup for a key:

              - ``PersistencyDataRequiredComSpec.valueDataType`` = ``bool``
              - ``PersistencyDataRequiredComSpec.initValue`` is not defined

              Neither of these attributes have been set for this data element through ``PersistencyDataElement`` or ``PersistencyKeyValuePair``.

           **Expected Result**

              Manifest exists

        #. Execute :term:`vrte_fs` with the created manifest

           **Description**

              Execute :term:`vrte_fs` with the above manifests and redirect its output to the log file

           **Expected Result**

              The execution fails


      - Scenario 5: ``PersistencyKeyValuePair.valueDataType`` and ``PersistencyDataElement.dataElement.valueDataType`` for the same key-value pair are not the same

        #. Preparation

           **Description**

              Create a manifest with a KeyValueStorage named ``KeyValueStorage1``, with the following setup for a key:

              - ``PersistencyDataElement.shortName`` = ``Key_bool``
              - ``PersistencyDataElement.dataElement.valueDataType`` = ``bool``
              - ``PersistencyKeyValuePair.shortName`` = ``Key_bool``
              - ``PersistencyKeyValuePair.valueDataType`` = ``int8_t``

              None of these attributes have been set for this data element through ``PersistencyDataRequiredComSpec``.

           **Expected Result**

              Manifest exists

        #. Execute :term:`vrte_fs` with the created manifest

           **Description**

              Execute :term:`vrte_fs` with the above manifests and redirect its output to the log file

           **Expected Result**

              The execution fails with error VRTE_AS_191

      - Scenario 6: ``PersistencyFileElement`` and ``PersistencyFile`` have the same file name, but different shortNames

        #. Preparation

           **Description**

              Create a manifest with a FileStorage named ``FileStorage1``, with the following setup for a file:

              - ``PersistencyFileElement.fileName`` = ``File1``
              - ``PersistencyFileElement.shortName`` = ``File1AppDesign``
              - ``PersistencyFile.fileName`` = ``File1``
              - ``PersistencyFile.shortName`` = ``File1Deployment``

           **Expected Result**

              Manifest exists

        #. Execute :term:`vrte_fs` with the created manifest

           **Description**

              Execute :term:`vrte_fs` with the above manifests and redirect its output to the log file

           **Expected Result**

              The execution fails with error VRTE_AS_097

   **Test Execution**

      #. **Description**

            Prepare test cases as described above.

            Execute ``run_on_host.sh`` to collect the test results through ``setup.py`` script

         **Expected Result**

            - File ``BtManifestValidity.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
