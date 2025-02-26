.. test_spec:: BtPersistentDataLocalToOneProcess
   :id: TS_BINARY_PERSISTENT_DATA_LOCAL_TO_ONE_PROCESS
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00309,
           PER_TPS_MANI_01019, PER_TPS_MANI_01020, PER_TPS_MANI_01065, PER_TPS_MANI_01067, PER_TPS_MANI_01068, PER_TPS_MANI_01079,
           PER_TPS_MANI_01139, PER_TPS_MANI_01140, PER_TPS_MANI_01142, PER_TPS_MANI_01144, PER_TPS_MANI_01146, PER_TPS_MANI_01149, PER_TPS_MANI_01150,
           PER_TPS_MANI_01205,
           PER_TPS_MANI_01321, PER_TPS_MANI_01322,
           PER_CONSTR_10035
   :satisfied_by: TR_BINARY_PERSISTENT_DATA_LOCAL_TO_ONE_PROCESS
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   .. glossary::

      P
         Process

      E
         Executable

      KVS
         Key Value Storage

      FS
         File Storage

      vrte_fs
         The Adaptive Studio command line interface

   **Test Design**

      These tests checks if the persistent data is local to one process. These tests can run only on the host machine.
      Since ara::per is not able check this requirement at run time, the :term:`vrte_fs` is used to verify the requirements.
      The :term:`vrte_fs` has to throw error for each one of the use cases.

      The following usage scenarios have been identified and will be tested:

      - URI Sharing within the application
         - Scenario 1: :term:`KVS` of two processes share the same URI
         - Scenario 2: :term:`FS` of two processes share the same URI
         - Scenario 3: :term:`FS` of a process shares the URI root path of another process of :term:`FS`
         - Scenario 4: :term:`KVS` of a process and :term:`FS` of another process within same application share the same URI path

      - URI Sharing between applications
         - Scenario 5: :term:`KVS` of one :term:`Executable<E>` and :term:`KVS` of another :term:`Executable<E>` share the same URI
         - Scenario 6: :term:`FS` of one :term:`Executable<E>` and :term:`FS` of another :term:`Executable<E>` share the same URI
         - Scenario 7: :term:`FS` of one :term:`Executable<E>` and :term:`FS` of another :term:`Executable<E>` share the same URI root path
         - Scenario 8: :term:`KVS` of one :term:`Executable<E>` and :term:`FS` of another :term:`Executable<E>` share the same URI path

      - Port Sharing between application
         - Scenario 9: Two different :term:`executables<E>` of two different :term:`Processes<P>` share same :term:`KVS` mapping
         - Scenario 10: Two :term:`executables<E>` of two different :term:`Processes<P>` share same :term:`FS` mapping

      - Port Sharing within application
         - Scenario 11: Two :term:`Processes<P>` of same :term:`Executable<E>` share :term:`KVS` port mapping
         - Scenario 12: Two :term:`Processes<P>` of same :term:`Executable<E>` share :term:`FS` port mapping

   **Test Details**

      - URI Sharing within the application

         - Scenario 1: :term:`KVS` of two processes share the same URI

           #. Preparation

              **Description**

                 Create manifest with following content:

                 - :term:`KVS1<KVS>`
                     - Name: iKeyValueStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/key_value_storage

                 - :term:`KVS2<KVS>`
                     - Name: iKeyValueStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/key_value_storage

                 Run the :term:`vrte_fs` with the above manifests and redirect its output to the log file

              **Expected Result**

                 Check if the log file contains VRTE_AS_157_2 error and return test failed if the log file doen't contain the errors

         - Scenario 2: :term:`FS` of two processes share the same URI

           #. Preparation

              **Description**

                 Create manifest with following content:

                 - :term:`FS1<FS>`
                     - Name: iFileStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/FileStorage/File

                 - :term:`FS2<FS>`
                     - Name: iFileStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/FileStorage/File

                 Run the :term:`vrte_fs` with the above manifests and redirect its output to the log file

              **Expected Result**

                 Check if the log file contains VRTE_AS_157_2 error and return test failed if the log file doen't contain the errors

         - Scenario 3: :term:`FS` of a process shares the URI root path of another process of :term:`FS`

           #. Preparation

              **Description**

                 Create manifest with following content:

                 - :term:`FS1<FS>`
                     - Name: iFileStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/common_path

                 - :term:`FS2<FS>`
                     - Name: iKeyValueStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/common_path/file_storage

                 Run the :term:`vrte_fs` with the above manifests and redirect its output to the log file

              **Expected Result**

                 Check if the log file contains VRTE_AS_157_2 error and return test failed if the log file doen't contain the errors

         - Scenario 4: :term:`FS` of a process and :term:`KVS` of another process within same application share the same URI path

           #. Preparation

              **Description**

                 Create manifest with following content:

                 - :term:`FS`
                     - Name: iFileStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/common_path

                 - :term:`KVS`
                     - Name: iKeyValueStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/common_path

                 Run the :term:`vrte_fs` with the above manifests and redirect its output to the log file

              **Expected Result**

                 Check if the log file contains VRTE_AS_157_2 error and return test failed if the log file doen't contain the errors

      - URI Sharing between applications

         - Scenario 5: :term:`KVS` of one application and :term:`KVS` of another application share the same URI

           #. Preparation

              **Description**

                 Create manifest with following content:

                 - :term:`KVS1<KVS>`
                     - Name: iKeyValueStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/key_value_storage

                 - :term:`KVS2<KVS>`
                     - Name: iKeyValueStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/key_value_storage

                 Run the :term:`vrte_fs` with the above manifests and redirect its output to the log file

              **Expected Result**

                 Check if the log file contains VRTE_AS_157_2 error and return test failed if the log file doen't contain the errors

         - Scenario 6: :term:`FS` of one application and :term:`FS` of another application share the same URI

           #. Preparation

              **Description**

                 Create manifest with following content:

                 - :term:`FS1<FS>`
                     - Name: iFileStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/file_storage

                 - :term:`FS2<FS>`
                     - Name: iFileStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/file_storage

                 Run the :term:`vrte_fs` with the above manifests and redirect its output to the log file

              **Expected Result**

                 Check if the log file contains VRTE_AS_157_2 error and return test failed if the log file doen't contain the errors

         - Scenario 7: :term:`FS` of one application and :term:`FS` of another application share the same URI root path

           #. Preparation

              **Description**

                 Create manifest with following content:

                 - :term:`FS1<FS>`
                     - Name: iFileStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/file_storage/location

                 - :term:`FS2<FS>`
                     - Name: iFileStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/file_storage

                 Run the :term:`vrte_fs` with the above manifests and redirect its output to the log file

              **Expected Result**

                 Check if the log file contains VRTE_AS_157_2 error and return test failed if the log file doen't contain the errors

         - Scenario 8: :term:`FS` of one application and :term:`KVS` of another application share the same URI path

           #. Preparation

              **Description**

                 Create manifest with following content:

                 - :term:`FS`
                     - Name: iFileStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/common_path

                 - :term:`KVS`
                     - Name: iKeyValueStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/common_path

                 Run the :term:`vrte_fs` with the above manifests and redirect its output to the log file

              **Expected Result**

                 Check if the log file contains VRTE_AS_157_2 error and return test failed if the log file doen't contain the errors

      - Port Sharing between applications

         - Scenario 9: Two applications of two different process share same :term:`KVS` mapping

           #. Preparation

              **Description**

                 Create manifest with following content:

                 - :term:`FS1<FS>`
                     - Name: iFileStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/file_storage1

                 - :term:`FS2<FS>`
                     - Name: iFileStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/file_storage2

                 Run the :term:`vrte_fs` with the above manifests and redirect its output to the log file

              **Expected Result**

                 Check if the log file contains VRTE_AS_069 and VRTE_AS_060 errors and return test failed if the log file doen't contain the errors

         - Scenario 10: Two applications of two different process share same :term:`KVS` mapping

           #. Preparation

              **Description**

                 Create manifest with following content:

                 - :term:`KVS1<KVS>`
                     - Name: iKeyValueStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/key_value_storage1

                 - :term:`KVS2<KVS>`
                     - Name: iKeyValueStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/key_value_storage2

                 Run the :term:`vrte_fs` with the above manifests and redirect its output to the log file

              **Expected Result**

                 Check if the log file contains VRTE_AS_059 and VRTE_AS_060 errors and return test failed if the log file doen't contain the errors

      - Port Sharing within application

         - Scenario 11: Two processes of an application share same :term:`FS` mapping

           #. Preparation

              **Description**

                 Create manifest with following content:

                 - :term:`FS1<FS>`
                     - Name: iFileStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/file_storage1

                 - :term:`FS2<FS>`
                     - Name: iFileStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/file_storage2

                 Run the :term:`vrte_fs` with the above manifests and redirect its output to the log file and return test failed if the log file doen't contain the errors

              **Expected Result**

                 Check if the log file contains VRTE_AS_069 and VRTE_AS_060 error and return test failed if the log file doen't contain the errors

         - Scenario 12: Two processes of an application share same :term:`KVS` mapping

           #. Preparation

              **Description**

                 Create manifest with following content:

                 - :term:`KVS1<KVS>`
                     - Name: iKeyValueStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/key_value_storage1

                 - :term:`KVS2<KVS>`
                     - Name: iKeyValueStorage
                     - UpdateStrategy: KEEP_EXISTING
                     - URI Path: /opt/vrte/apps/BtPersistentDataLocalToOneProcess/var/key_value_storage2

                 Run the :term:`vrte_fs` with the above manifests and redirect its output to the log file and return test failed if the log file doen't contain the errors

              **Expected Result**

                 Check if the log file contains VRTE_AS_059 and VRTE_AS_060 error and return test failed if the log file doen't contain the errors

   **Test Execution**

      #. **Description**

            Prepare test cases as described above.

            Execute ``run_on_host.sh`` to collect the test results through ``setup.py`` script

         **Expected Result**

            - Output:

              .. code::

                 Running test 'S1_same_appln_different_process_kvs_share_same_uri' ... passed
                 Running test 'S2_same_appln_different_process_fs_share_same_uri' ... passed
                 Running test 'S3_same_appln_different_process_fs_share_same_uri_root_path' ... passed
                 Running test 'S4_same_appln_different_process_kvs_and_fs_share_same_uri_path' ... passed
                 Running test 'S5_different_appln_different_process_kvs_share_same_uri' ... passed
                 Running test 'S6_different_appln_different_process_fs_share_same_uri' ... passed
                 Running test 'S7_different_appln_different_process_fs_share_same_uri_root_path' ... passed
                 Running test 'S8_different_appln_different_process_kvs_and_fs_share_same_uri' ... passed
                 Running test 'S9_multiple_port_references_between_appln_two_application_share_kvs_mapping' ... passed
                 Running test 'S10_multiple_port_references_between_appln_two_application_share_fs_mapping' ... passed
                 Running test 'S11_multiple_port_references_within_appln_two_process_within_application_share_kvs_mapping' ... passed
                 Running test 'S12_multiple_port_references_within_appln_two_process_within_application_share_fs_mapping' ... passed

            - File ``BtPersistentDataLocalToOneProcess.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
