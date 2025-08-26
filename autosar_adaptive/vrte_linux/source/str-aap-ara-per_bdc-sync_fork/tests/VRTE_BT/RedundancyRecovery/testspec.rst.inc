.. SWS_PER_00221 specifies "on accessing stored data" - this may mean that also on read of a file a check is required

.. test_spec:: RedundancyRecovery
   :id: TS_BINARY_REDUNDANCY_RECOVERY
   :tags: needs_rework
   :status: accepted
   :tests: SWS_PER_00221, SWS_PER_00317, SWS_PER_00318, SWS_PER_00319, SB_LIB_RB_PER
   :satisfied_by: TR_BINARY_REDUNDANCY_RECOVERY_I1, TR_BINARY_REDUNDANCY_RECOVERY_I2, TR_BINARY_REDUNDANCY_RECOVERY_I3_1,
                  TR_BINARY_REDUNDANCY_RECOVERY_I3_2, TR_BINARY_REDUNDANCY_RECOVERY_I3_3, TR_BINARY_REDUNDANCY_RECOVERY_I3_4,
                  TR_BINARY_REDUNDANCY_RECOVERY_I4_1, TR_BINARY_REDUNDANCY_RECOVERY_I4_2, TR_BINARY_REDUNDANCY_RECOVERY_I4_3,
                  TR_BINARY_REDUNDANCY_RECOVERY_I4_4, TR_BINARY_REDUNDANCY_RECOVERY_I5_1, TR_BINARY_REDUNDANCY_RECOVERY_I5_2,
                  TR_BINARY_REDUNDANCY_RECOVERY_I5_3, TR_BINARY_REDUNDANCY_RECOVERY_I5_4, TR_BINARY_REDUNDANCY_RECOVERY_I5_5,
                  TR_BINARY_REDUNDANCY_RECOVERY_I5_6


   **Test Design**

      This tests checks if redundancy and recovery are working for FS and KVS as specified.

      The following combinations of redundancy-types will be tested for the storages:

      - KVS with M out of N
      - KVS with CRC
      - KVS with M out of N and CRC
      - File Storage with M out of N
      - File Storage with CRC
      - File Storage with M out of N and CRC

      Identified scenarios:

      #. Scenario 1: M out of N: Corrupted redundant copies

         - KVS

            - M valid copies available -> recoverable
            - Less than M valid copies available -> detected, unrecoverable

         - File Storage

            - M valid copies available -> recoverable
            - Less than M valid copies available -> detected, unrecoverable

      #. Scenario 2: CRC: Corrupted metadata file

         - KVS

            - Only CRC configured -> detected, unrecoverable
            - CRC and MoN configured -> recoverable

         - File Storage

            - Only CRC configured -> detected, unrecoverable
            - CRC and MoN configured -> recoverable

      #. Scenario 3: Corrupted Master file

         - KVS

            - Only CRC configured -> detected, unrecoverable
            - MoN configured -> recoverable

         - File Storage

            - Only CRC configured -> detected, unrecoverable
            - MoN configured -> recoverable

      #. Scenario 4: M out of N: missing redundant copies

         - KVS

            - M valid copies available -> recoverable
            - Less than M valid copies available -> detected, unrecoverable

         - FS

            - M valid copies available -> recoverable
            - Less than M valid copies available -> detected, unrecoverable

      #. Scenario 5: CRC: missing metadata file

         - KVS

            - detected, unrecoverable

         - FS

            - detected, unrecoverable

      #. Scenario 6: missing Master file

         - KVS

            - M valid copies available -> recoverable
            - Less than M valid copies available -> detected, unrecoverable

         - FS

            - M valid copies available -> recoverable
            - Less than M valid copies available -> detected, unrecoverable


      Used Methods to determine the test content:

      - Requirement based Test
      - Scenario testing
      - Fault injection test


   **Test Details**

      - Test setup

         #. Manifest creation

            **Description**

               Create manifest file with the following settings:

               Base path for location: ``/opt/vrte/dynamic/str-test-dbfiles/``

               +-----------------------------+-----------------------------------------+-------------------+
               | Port Short Name             | Redundancy Configuration                | Location          |
               +=============================+=========================================+===================+
               | portPR_STR_Test_Kvs_MoN     | M out of N (M = 2, N = 3)               | TestKvsMoN        |
               +-----------------------------+-----------------------------------------+-------------------+
               | portPR_STR_Test_Kvs_Crc     | CRC_ETHERNET                            | TestKvsCrc        |
               +-----------------------------+-----------------------------------------+-------------------+
               | portPR_STR_Test_Kvs_MoNCrc  | M out of N (M = 2, N = 3), CRC_ETHERNET | TestKvsMoNCrc     |
               +-----------------------------+-----------------------------------------+-------------------+
               | portPR_STR_Test_File_MoN    | M out of N (M = 2, N = 3)               | TestFileMoN       |
               +-----------------------------+-----------------------------------------+-------------------+
               | portPR_STR_Test_File_Crc    | CRC_ETHERNET                            | TestFileCrc       |
               +-----------------------------+-----------------------------------------+-------------------+
               | portPR_STR_Test_File_MoNCrc | M out of N (M = 2, N = 3), CRC_ETHERNET | TestFileMoNCrc    |
               +-----------------------------+-----------------------------------------+-------------------+

            **Expected Result**

               Manifest file is created


         #. Delete application data

            **Description**

               Delete any data stored for the application by removing all content in the folder ``/opt/vrte/dynamic/str-test-dbfiles/``

            **Expected Result**

               No data is stored for the application


         #. Initialize the Key Value Storages

            **Description**

               #. Open the key value storages with ``OpenKeyValueStorage()``
               #. Empty the KVS using ``RemoveAllKeys()``
               #. Add 10 keys with random string of length 16 bytes with ``SetValue()``
               #. Persist the changes using ``SyncToStorage()``

            **Expected Result**

               KVS are initialized


         #. Initialize the File Storages

            **Description**

               #. Open the file storages with ``OpenFileStorage()``
               #. Open the write only file using ``OpenFileWriteOnly()`` with file name as *TestFile*
               #. Write 10 lines of string of length 128 bytes with ``WriteText()``
               #. Persist the changes using ``SyncToFile()``

            **Expected Result**

               FS are initialized


         #. Check the content of the KVS and FS

            **Description**

               Check the content of Master and Meta N DBs for the KVS and FS configured with MoN.

            **Expected Result**

               The following files exist and within one storage master, 1, 2 and 3 are identical

               - KVS:

                  - portPR_STR_Test_Kvs_MoN

                     - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoN/master
                     - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoN/1
                     - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoN/2
                     - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoN/3

                  - portPR_STR_Test_Kvs_Crc

                     - /opt/vrte/dynamic/str-test-dbfiles/TestKvsCrc/master
                     - /opt/vrte/dynamic/str-test-dbfiles/TestKvsCrc/crc

                  - portPR_STR_Test_Kvs_MoNCrc

                     - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoNCrc/master
                     - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoNCrc/1
                     - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoNCrc/2
                     - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoNCrc/3
                     - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoNCrc/crc

               - FS:

                  - portPR_STR_Test_File_MoN

                     - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoN/TestFile/master
                     - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoN/TestFile/1
                     - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoN/TestFile/2
                     - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoN/TestFile/3

                  - portPR_STR_Test_File_Crc

                     - /opt/vrte/dynamic/str-test-dbfiles/TestFileCrc/TestFile/master
                     - /opt/vrte/dynamic/str-test-dbfiles/TestFileCrc/TestFile/crc

                  - portPR_STR_Test_File_MoNCrc

                     -  /opt/vrte/dynamic/str-test-dbfiles/TestFileMoNCrc/TestFile/master
                     -  /opt/vrte/dynamic/str-test-dbfiles/TestFileMoNCrc/TestFile/1
                     -  /opt/vrte/dynamic/str-test-dbfiles/TestFileMoNCrc/TestFile/2
                     -  /opt/vrte/dynamic/str-test-dbfiles/TestFileMoNCrc/TestFile/3
                     -  /opt/vrte/dynamic/str-test-dbfiles/TestFileMoNCrc/TestFile/crc


      - Scenario 1: M out of N: Corrupted redundant copies

         #. Setup test

            Execute all steps described under "Test setup"


         #. Corrupt one of the redundant copies of the KVS

            **Description**

               Change the content of the following files:

               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoN/1
               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoNCrc/2

               Open both KVS using ``OpenKeyValueStorage("portPR_STR_Test_Kvs_MoN")``
               and ``OpenKeyValueStorage("portPR_STR_Test_Kvs_MoNCrc")``

            **Expected Result**

               Both KVS can be opened successfully


         #. Corrupt one of the redundant copies of the FS

            **Description**

               Change the content of the following files:

               - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoN/TestFile/3
               - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoNCrc/TestFile/1

               Open both FS using ``OpenFileStorage("portPR_STR_Test_File_MoN")``
               and ``OpenFileStorage("portPR_STR_Test_File_MoNCrc")``

               For each FS open the file ``TestFile`` readonly using ``OpenFileReadOnly()``

               Read the content of the opened files using ``ReadText()``

            **Expected Result**

               All operations shall be successful


         #. Corrupt all of the redundant copies of the KVS

            **Description**

               Change the content of the following files:

               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoN/1
               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoN/2
               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoN/3
               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoNCrc/1
               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoNCrc/2
               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoNCrc/3

               Open both KVS using ``OpenKeyValueStorage("portPR_STR_Test_Kvs_MoN")``
               and ``OpenKeyValueStorage("portPR_STR_Test_Kvs_MoNCrc")``

            **Expected Result**

               Both KVS cannot be opened. ``OpenKeyValueStorage()`` shall return ``ara::per::PerErrc::kValidationFailed``


         #. Corrupt all of the redundant copies of the FS

            **Description**

               Change the content of the following files:

               - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoN/TestFile/1
               - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoN/TestFile/2
               - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoN/TestFile/3
               - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoNCrc/TestFile/1
               - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoNCrc/TestFile/2
               - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoNCrc/TestFile/3

               Open both FS using ``OpenFileStorage("portPR_STR_Test_File_MoN")``
               and ``OpenFileStorage("portPR_STR_Test_File_MoNCrc")``

               For each FS open the file ``TestFile`` readonly using ``OpenFileReadOnly()``

               Read the content of the opened files using ``ReadText()``

            **Expected Result**

               Reading the file ``TestFile`` shall fail both times with ``ara::per::PerErrc::kValidationFailed``


      - Scenario 2: CRC: Corrupted metadata file

         #. Setup test

            Execute all steps described under "Test setup"


         #. Corrupt the CRC metadata file of the KVS

            **Description**

               Change the content of the following files:

               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsCrc/crc
               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoNCrc/crc

               Open both KVS using ``OpenKeyValueStorage("portPR_STR_Test_Kvs_Crc")``
               and ``OpenKeyValueStorage("portPR_STR_Test_Kvs_MoNCrc")``

            **Expected Result**

               Both KVS cannot be opened. ``OpenKeyValueStorage()`` shall return ``ara::per::PerErrc::kValidationFailed``


         #. Corrupt the CRC metadata file of the FS

            **Description**

               Change the content of the following files:

               - /opt/vrte/dynamic/str-test-dbfiles/TestFileCrc/TestFile/crc
               - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoNCrc/TestFile/crc

               Open both FS using ``OpenFileStorage("portPR_STR_Test_File_Crc")``
               and ``OpenFileStorage("portPR_STR_Test_File_MoNCrc")``

               For each FS open the file ``TestFile`` readonly using ``OpenFileReadOnly()``

               Read the content of the opened files using ``ReadText()``

            **Expected Result**

               Reading the file ``TestFile`` shall both times fail with ``ara::per::PerErrc::kValidationFailed``


      - Scenario 3: Corrupted Master file

         #. Setup test

            Execute all steps described under "Test setup"


         #. Corrupt the Master file of the KVS with only CRC

            **Description**

               Change the content of the following files:

               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsCrc/master

               Open the KVS using ``OpenKeyValueStorage("portPR_STR_Test_Kvs_Crc")``

            **Expected Result**

               The KVS cannot be opened. ``OpenKeyValueStorage()`` shall return ``ara::per::PerErrc::kValidationFailed``


         #. Corrupt the Master file of the KVS with MoN

            **Description**

               Change the content of the following files:

               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoN/master
               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoNCrc/master

               Open both KVS using ``OpenKeyValueStorage("portPR_STR_Test_Kvs_MoN")``
               and ``OpenKeyValueStorage("portPR_STR_Test_Kvs_MoNCrc")``

            **Expected Result**

               Both KVS can be opened successfully


         #. Corrupt the Master file of the FS with only CRC

            **Description**

               Change the content of the following files:

               - /opt/vrte/dynamic/str-test-dbfiles/TestFileCrc/TestFile/master

               Open the FS using ``OpenFileStorage("portPR_STR_Test_File_Crc")``

               Open the file ``TestFile`` readonly using ``OpenFileReadOnly()``

               Read the content of the opened file using ``ReadText()``

            **Expected Result**

               Reading the file ``TestFile`` shall fail with ``ara::per::PerErrc::kValidationFailed``


         #. Corrupt the Master file of the FS with MoN

            **Description**

               Change the content of the following files:

               - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoN/TestFile/master
               - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoNCrc/TestFile/master

               Open both FS using ``OpenFileStorage("portPR_STR_Test_File_MoN")``
               and ``OpenFileStorage("portPR_STR_Test_File_MoNCrc")``

               For each FS open the file ``TestFile`` readonly using ``OpenFileReadOnly()``

               Read the content of the opened files using ``ReadText()``

            **Expected Result**

               All operations shall be successful


      - Scenario 4: M out of N: missing redundant copies

         #. Setup test

            Execute all steps described under "Test setup"


         #. Delete one of the redundant copies of the KVS

            **Description**

               Delete the following files:

               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoN/2
               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoNCrc/3

               Open both KVS using ``OpenKeyValueStorage("portPR_STR_Test_Kvs_MoN")``
               and ``OpenKeyValueStorage("portPR_STR_Test_Kvs_MoNCrc")``

            **Expected Result**

               Both KVS can be opened successfully


         #. Delete one of the redundant copies of the FS

            **Description**

               Delete the following files:

               - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoN/TestFile/1
               - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoNCrc/TestFile/2

               Open both FS using ``OpenFileStorage("portPR_STR_Test_File_MoN")``
               and ``OpenFileStorage("portPR_STR_Test_File_MoNCrc")``

               For each FS open the file ``TestFile`` readonly using ``OpenFileReadOnly()``

               Read the content of the opened files using ``ReadText()``

            **Expected Result**

               All operations shall be successful


         #. Delete all of the redundant copies of the KVS

            **Description**

               Delete the following files:

               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoN/1
               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoN/2
               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoN/3
               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoNCrc/1
               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoNCrc/2
               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoNCrc/3

               Open both KVS using ``OpenKeyValueStorage("portPR_STR_Test_Kvs_MoN")``
               and ``OpenKeyValueStorage("portPR_STR_Test_Kvs_MoNCrc")``

            **Expected Result**

               Both KVS cannot be opened. ``OpenKeyValueStorage()`` shall return ``ara::per::PerErrc::kIntegrityCorrupted``


         #. Delete all of the redundant copies of the FS

            **Description**

               Delete the following files:

               - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoN/TestFile/1
               - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoN/TestFile/2
               - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoN/TestFile/3
               - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoNCrc/TestFile/1
               - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoNCrc/TestFile/2
               - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoNCrc/TestFile/3

               Open both FS using ``OpenFileStorage("portPR_STR_Test_File_MoN")``
               and ``OpenFileStorage("portPR_STR_Test_File_MoNCrc")``

               For each FS open the file ``TestFile`` readonly using ``OpenFileReadOnly()``

               Read the content of the opened files using ``ReadText()``

            **Expected Result**

               Reading the file ``TestFile`` shall fail both times with ``ara::per::PerErrc::kIntegrityCorrupted``


      - Scenario 5: CRC: missing metadata file

         #. Setup test

            Execute all steps described under "Test setup"


         #. Delete the CRC metadata file of the KVS

            **Description**

               Delete the following files:

               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsCrc/crc
               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoNCrc/crc

               Open both KVS using ``OpenKeyValueStorage("portPR_STR_Test_Kvs_Crc")``
               and ``OpenKeyValueStorage("portPR_STR_Test_Kvs_MoNCrc")``

            **Expected Result**

               Both KVS cannot be opened. ``OpenKeyValueStorage()`` shall return ``ara::per::PerErrc::kIntegrityCorrupted``


         #. Delete the CRC metadata file of the FS

            **Description**

               Delete the following files:

               - /opt/vrte/dynamic/str-test-dbfiles/TestFileCrc/TestFile/crc
               - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoNCrc/TestFile/crc

               Open both FS using ``OpenFileStorage("portPR_STR_Test_File_Crc")``
               and ``OpenFileStorage("portPR_STR_Test_File_MoNCrc")``

               For each FS open the file ``TestFile`` readonly using ``OpenFileReadOnly()``

               Read the content of the opened files using ``ReadText()``

            **Expected Result**

               Reading the file ``TestFile`` shall both times fail with ``ara::per::PerErrc::kIntegrityCorrupted``


      - Scenario 6: missing Master file

         #. Setup test

            Execute all steps described under "Test setup"


         #. Delete the Master file of the KVS with MoN

            **Description**

               Delete the following files:

               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoN/master
               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsMoNCrc/master

               Open both KVS using ``OpenKeyValueStorage("portPR_STR_Test_Kvs_MoN")``
               and  ``OpenKeyValueStorage("portPR_STR_Test_Kvs_MoNCrc")``

            **Expected Result**

               Both KVS can be opened successfully


         #. Delete the Master file of the FS with MoN

            **Description**

               Delete the following files:

               - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoN/TestFile/master
               - /opt/vrte/dynamic/str-test-dbfiles/TestFileMoNCrc/TestFile/master

               Open both FS using ``OpenFileStorage("portPR_STR_Test_File_MoN")``
               and ``OpenFileStorage("portPR_STR_Test_File_MoNCrc")``

               For each FS open the file ``TestFile`` readonly using ``OpenFileReadOnly()``

               Read the content of the opened files using ``ReadText()``

            **Expected Result**

               All operations shall be successful


         #. Delete the Master file of the KVS with only CRC

            **Description**

               Change the content of the following files:

               - /opt/vrte/dynamic/str-test-dbfiles/TestKvsCrc/master

               Open the KVS using ``OpenKeyValueStorage("portPR_STR_Test_Kvs_Crc")``

            **Expected Result**

               The KVS cannot be opened. ``OpenKeyValueStorage()`` shall return ``ara::per::PerErrc::kIntegrityCorrupted``


         #. Delete the Master file of the FS with only CRC

            **Description**

               Delete the following files:

               - /opt/vrte/dynamic/str-test-dbfiles/TestFileCrc/TestFile/master

               Open the FS using ``OpenFileStorage("portPR_STR_Test_File_Crc")``

               Open the file ``TestFile`` readonly using ``OpenFileReadOnly()``

               Read the content of the opened file using ``ReadText()``

            **Expected Result**

               Reading the file ``TestFile`` shall fail with ``ara::per::PerErrc::kIntegrityCorrupted``


   **Test Execution**

      .. note:: The test scenarios are splitted into group of iterations, due to the restriction in deleting files

      #. Create folder ``/test/qt/RedundancyRecovery_QT`` on the target
      #. Copy the node structure from

         ``/_dep_QNX_x86_64/etc/config/ar-20-11/STR_nodeStructure.ecucfg`` to the target into the folder

         ``opt/vrte/etc/config/ar-20-11/STR_nodeStructure.ecucfg`` and

         the generated node data ecucfg from

         ``/_build_qnx_x86_64/tests/VRTE_QT/RedundancyRecovery_QT/gen/swcl_1/STR_proc_StrTestApp__SWCL_1_nodeData.ecucfg``

         to the target into the folder

         ``/opt/vrte/apps/proc_StrTestApp/etc/ecu-cfg/ar-20-11/STR_proc_StrTestApp__SWCL_1_nodeData.ecucfg``

      #. Copy the test binary from ``/_build_qnx_x86_64/tests/VRTE_QT/RedundancyRecovery_QT/RedundancyRecovery_QT``
         to the target into the folder ``/test/qt/RedundancyRecovery_QT``
      #. Set the environment variable ``PROCESSIDENTIFIER`` to ``proc_StrTestApp`` on the target
      #. Run the tests with initialization (Scenario 1) and corruption (Scenario 2, 3 & 4)

         **Description**

            Execute the test with ``/test/qt/RedundancyRecovery_QT/RedundancyRecovery_QT -i 1``

         **Expected Result**

            Output of the test (runtime varies)

            .. code-block:: none

               Note: Google Test filter = *.Iter1_*
               [==========] Running 24 tests from 1 test case.
               [----------] Global test environment set-up.
               [----------] 24 tests from RedundancyRecovery_QT
               [ RUN      ] RedundancyRecovery_QT.Iter1_KvsMoNCheckRedundancy
               [       OK ] RedundancyRecovery_QT.Iter1_KvsMoNCheckRedundancy (13 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter1_KvsMoNRedundantCopyCorruptRecover
               [       OK ] RedundancyRecovery_QT.Iter1_KvsMoNRedundantCopyCorruptRecover (25 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter1_KvsMoNAllRedundantCopiesCorruptDetect
               [       OK ] RedundancyRecovery_QT.Iter1_KvsMoNAllRedundantCopiesCorruptDetect (42 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter1_KvsMoNMasterCorruptRecover
               [       OK ] RedundancyRecovery_QT.Iter1_KvsMoNMasterCorruptRecover (17 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter1_KvsCrcMasterCorruptDetect
               [       OK ] RedundancyRecovery_QT.Iter1_KvsCrcMasterCorruptDetect (18 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter1_KvsCrcMetaCorruptDetect
               [       OK ] RedundancyRecovery_QT.Iter1_KvsCrcMetaCorruptDetect (20 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter1_KvsMoNCRCCheckRedundancy
               [       OK ] RedundancyRecovery_QT.Iter1_KvsMoNCRCCheckRedundancy (15 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter1_KvsMoNCRCMetaRedundantCopyCorruptRecover
               [       OK ] RedundancyRecovery_QT.Iter1_KvsMoNCRCMetaRedundantCopyCorruptRecover (19 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter1_KvsMoNCRCMetaAllRedundantCopiesCorruptRecover
               [       OK ] RedundancyRecovery_QT.Iter1_KvsMoNCRCMetaAllRedundantCopiesCorruptRecover (32 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter1_KvsMoNCRCMasterCorruptRecover
               [       OK ] RedundancyRecovery_QT.Iter1_KvsMoNCRCMasterCorruptRecover (23 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter1_KvsMoNCRCMasterAndMetaAllRedundantCopiesCorruptDetect
               [       OK ] RedundancyRecovery_QT.Iter1_KvsMoNCRCMasterAndMetaAllRedundantCopiesCorruptDetect (48 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter1_KvsMoNCRCMetaCrcCorruptRecover
               [       OK ] RedundancyRecovery_QT.Iter1_KvsMoNCRCMetaCrcCorruptRecover (21 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter1_KvsMoNCRCMetaAllRedundantCopiesAndCrcCorruptDetect
               [       OK ] RedundancyRecovery_QT.Iter1_KvsMoNCRCMetaAllRedundantCopiesAndCrcCorruptDetect (48 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter1_FileArrMoNCheckRedundancy
               [       OK ] RedundancyRecovery_QT.Iter1_FileArrMoNCheckRedundancy (10 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter1_FileArrMoNMetaCorruptRecover
               [       OK ] RedundancyRecovery_QT.Iter1_FileArrMoNMetaCorruptRecover (67 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter1_FileArrMoNMasterCorruptRecover
               [       OK ] RedundancyRecovery_QT.Iter1_FileArrMoNMasterCorruptRecover (59 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter1_FileArrMoNAllRedundantCopiesCorruptDetect
               [       OK ] RedundancyRecovery_QT.Iter1_FileArrMoNAllRedundantCopiesCorruptDetect (82 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter1_FileArrCrcMasterCorruptDetect
               [       OK ] RedundancyRecovery_QT.Iter1_FileArrCrcMasterCorruptDetect (50 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter1_FileArrCrcMetaCorruptDetect
               [       OK ] RedundancyRecovery_QT.Iter1_FileArrCrcMetaCorruptDetect (49 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter1_FileArrMoNCRCCheckRedundancy
               [       OK ] RedundancyRecovery_QT.Iter1_FileArrMoNCRCCheckRedundancy (12 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter1_FileArrMoNCRCMetaNCorruptRecover
               [       OK ] RedundancyRecovery_QT.Iter1_FileArrMoNCRCMetaNCorruptRecover (58 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter1_FileArrMoNCRCMasterCorruptRecover
               [       OK ] RedundancyRecovery_QT.Iter1_FileArrMoNCRCMasterCorruptRecover
               [ RUN      ] RedundancyRecovery_QT.Iter1_FileArrMoNCRCMetaCrcCorruptRecover
               [       OK ] RedundancyRecovery_QT.Iter1_FileArrMoNCRCMetaCrcCorruptRecover (63 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter1_FileArrMoNCRCMasterAndAllMetaNCRCCorruptDetect
               [       OK ] RedundancyRecovery_QT.Iter1_FileArrMoNCRCMasterAndAllMetaNCRCCorruptDetect
               [----------] 24 tests from RedundancyRecovery_QT (995 ms total)

               [----------] Global test environment tear-down
               [==========] 24 tests from 1 test case ran. (1000 ms total)
               [  PASSED  ] 24 tests.


      #. Run the tests with deletion of redundant copies in KVS and FS -> recoverable (Scenario 5 section 1)

         **Description**

            Execute the test with ``/test/qt/RedundancyRecovery_QT/RedundancyRecovery_QT -i 2``

         **Expected Result**

            Output of the test (runtime varies)

            .. code-block:: none

               Note: Google Test filter = *.Iter2_*
               [==========] Running 4 tests from 1 test case.
               [----------] Global test environment set-up.
               [----------] 4 tests from RedundancyRecovery_QT
               [ RUN      ] RedundancyRecovery_QT.Iter2_KvsMoNDeleteRedundantCopiesRecover
               [       OK ] RedundancyRecovery_QT.Iter2_KvsMoNDeleteRedundantCopiesRecover (204 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter2_KvsMoNCRCDeleteRedundantCopiesRecover
               [       OK ] RedundancyRecovery_QT.Iter2_KvsMoNCRCDeleteRedundantCopiesRecover (9 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter2_FileArrMoNDeleteRedundantCopiesRecover
               [       OK ] RedundancyRecovery_QT.Iter2_FileArrMoNDeleteRedundantCopiesRecover (38 ms)
               [ RUN      ] RedundancyRecovery_QT.Iter2_FileArrMoNCRCDeleteRedundantCopiesRecover
               [       OK ] RedundancyRecovery_QT.Iter2_FileArrMoNCRCDeleteRedundantCopiesRecover (30 ms)
               [----------] 4 tests from RedundancyRecovery_QT (287 ms total)

               [----------] Global test environment tear-down
               [==========] 4 tests from 1 test case ran. (292 ms total)
               [  PASSED  ] 4 tests.


      #. Run the tests with deletion of redundant copies in KVS -> unrecoverable, FS -> unrecoverable (Scenario 5 section 2)

         #. **Description**

               Execute the test with ``/test/qt/RedundancyRecovery_QT/RedundancyRecovery_QT -i 3.1``

            **Expected Result**

               Output of the test (runtime varies)

               .. code-block:: none

                  Note: Google Test filter = *.Iter3sub1_*
                  [==========] Running 1 test from 1 test case.
                  [----------] Global test environment set-up.
                  [----------] 1 test from RedundancyRecovery_QT
                  [ RUN      ] RedundancyRecovery_QT.Iter3sub1_KvsMoNDeleteRedundantCopiesFail
                  [       OK ] RedundancyRecovery_QT.Iter3sub1_KvsMoNDeleteRedundantCopiesFail (82 ms)
                  [----------] 1 test from RedundancyRecovery_QT (84 ms total)
                  [----------] Global test environment tear-down
                  [==========] 1 test from 1 test case ran. (92 ms total)
                  [  PASSED  ] 1 test.


         #. **Description**

               Execute the test with ``/test/qt/RedundancyRecovery_QT/RedundancyRecovery_QT -i 3.2``

            **Expected Result**

               Output of the test (runtime varies)

               .. code-block:: none

                  Note: Google Test filter = *.Iter3sub2_*
                  [==========] Running 1 test from 1 test case.
                  [----------] Global test environment set-up.
                  [----------] 1 test from RedundancyRecovery_QT
                  [ RUN      ] RedundancyRecovery_QT.Iter3sub2_KvsMoNCRCDeleteRedundantCopiesFail
                  [       OK ] RedundancyRecovery_QT.Iter3sub2_KvsMoNCRCDeleteRedundantCopiesFail (109 ms)
                  [----------] 1 test from RedundancyRecovery_QT (110 ms total)
                  [----------] Global test environment tear-down
                  [==========] 1 test from 1 test case ran. (116 ms total)
                  [  PASSED  ] 1 test.


         #. **Description**

               Execute the test with ``/test/qt/RedundancyRecovery_QT/RedundancyRecovery_QT -i 3.3``

            **Expected Result**

               Output of the test (runtime varies)

               .. code-block:: none

                  Note: Google Test filter = *.Iter3sub3_*
                  [==========] Running 1 test from 1 test case.
                  [----------] Global test environment set-up.
                  [----------] 1 test from RedundancyRecovery_QT
                  [ RUN      ] RedundancyRecovery_QT.Iter3sub3_FileArrMoNDeleteRedundantCopiesRecoverFail
                  [       OK ] RedundancyRecovery_QT.Iter3sub3_FileArrMoNDeleteRedundantCopiesRecoverFail (179 ms)
                  [----------] 1 test from RedundancyRecovery_QT (181 ms total)
                  [----------] Global test environment tear-down
                  [==========] 1 test from 1 test case ran. (187 ms total)
                  [  PASSED  ] 1 test.


         #. **Description**

               Execute the test with ``/test/qt/RedundancyRecovery_QT/RedundancyRecovery_QT -i 3.4``

            **Expected Result**

               Output of the test (runtime varies)

               .. code-block:: none

                  Note: Google Test filter = *.Iter3sub4_*
                  [==========] Running 1 test from 1 test case.
                  [----------] Global test environment set-up.
                  [----------] 1 test from RedundancyRecovery_QT
                  [ RUN      ] RedundancyRecovery_QT.Iter3sub4_FileArrMoNCRCDeleteRedundantCopiesRecoverFail
                  [       OK ] RedundancyRecovery_QT.Iter3sub4_FileArrMoNCRCDeleteRedundantCopiesRecoverFail (178 ms)
                  [----------] 1 test from RedundancyRecovery_QT (179 ms total)
                  [----------] Global test environment tear-down
                  [==========] 1 test from 1 tes


      #. Run the tests with deletion of CRC metadata file in KVS -> unrecoverable, FS -> unrecoverable (Scenario 6)

         #. **Description**

               Execute the test with ``/test/qt/RedundancyRecovery_QT/RedundancyRecovery_QT -i 4.1``

            **Expected Result**

               Output of the test (runtime varies)

               .. code-block:: none

                  Note: Google Test filter = *.Iter4sub1_*
                  [==========] Running 1 test from 1 test case.
                  [----------] Global test environment set-up.
                  [----------] 1 test from RedundancyRecovery_QT
                  [ RUN      ] RedundancyRecovery_QT.Iter4sub1_KvsCrcDeleteMetaCrcFail
                  [       OK ] RedundancyRecovery_QT.Iter4sub1_KvsCrcDeleteMetaCrcFail (28 ms)
                  [----------] 1 test from RedundancyRecovery_QT (29 ms total)
                  [----------] Global test environment tear-down
                  [==========] 1 test from 1 test case ran. (37 ms total)
                  [  PASSED  ] 1 test.


         #. **Description**

               Execute the test with ``/test/qt/RedundancyRecovery_QT/RedundancyRecovery_QT -i 4.2``

            **Expected Result**

               Output of the test (runtime varies)

               .. code-block:: none

                  Note: Google Test filter = *.Iter4sub2_*
                  [==========] Running 1 test from 1 test case.
                  [----------] Global test environment set-up.
                  [----------] 1 test from RedundancyRecovery_QT
                  [ RUN      ] RedundancyRecovery_QT.Iter4sub2_KvsMoNCRCDeleteMetaCrcFail
                  [       OK ] RedundancyRecovery_QT.Iter4sub2_KvsMoNCRCDeleteMetaCrcFail (102 ms)
                  [----------] 1 test from RedundancyRecovery_QT (104 ms total)
                  [----------] Global test environment tear-down
                  [==========] 1 test from 1 test case ran. (109 ms total)
                  [  PASSED  ] 1 test.


         #. **Description**

               Execute the test with ``/test/qt/RedundancyRecovery_QT/RedundancyRecovery_QT -i 4.3``

            **Expected Result**

               Output of the test (runtime varies)

               .. code-block:: none

                  Note: Google Test filter = *.Iter4sub3_*
                  [==========] Running 1 test from 1 test case.
                  [----------] Global test environment set-up.
                  [----------] 1 test from RedundancyRecovery_QT
                  [ RUN      ] RedundancyRecovery_QT.Iter4sub3_FileArrCrDeleteMetaRecoverFail
                  [       OK ] RedundancyRecovery_QT.Iter4sub3_FileArrCrDeleteMetaRecoverFail (181 ms)
                  [----------] 1 test from RedundancyRecovery_QT (183 ms total)
                  [----------] Global test environment tear-down
                  [==========] 1 test from 1 test case ran. (188 ms total)
                  [  PASSED  ] 1 test.


         #. **Description**

               Execute the test with ``/test/qt/RedundancyRecovery_QT/RedundancyRecovery_QT -i 4.4``

            **Expected Result**

               Output of the test (runtime varies)

               .. code-block:: none

                  Note: Google Test filter = *.Iter4sub4_*
                  [==========] Running 1 test from 1 test case.
                  [----------] Global test environment set-up.
                  [----------] 1 test from RedundancyRecovery_QT
                  [ RUN      ] RedundancyRecovery_QT.Iter4sub4_FileArrMoNCRCDeleteMetaCrcRecoverFail
                  [       OK ] RedundancyRecovery_QT.Iter4sub4_FileArrMoNCRCDeleteMetaCrcRecoverFail (194 ms)
                  [----------] 1 test from RedundancyRecovery_QT (196 ms total)
                  [----------] Global test environment tear-down
                  [==========] 1 test from 1 test case ran. (200 ms total)
                  [  PASSED  ] 1 test.


      #. Run the tests with deletion of Master file in KVS -> recoverable(Scenario 7 section 1)

         #. **Description**

               Execute the test with ``/test/qt/RedundancyRecovery_QT/RedundancyRecovery_QT -i 5.1``

            **Expected Result**

               Output of the test (runtime varies)

               .. code-block:: none

                  Note: Google Test filter = *.Iter5sub1_*
                  [==========] Running 1 test from 1 test case.
                  [----------] Global test environment set-up.
                  [----------] 1 test from RedundancyRecovery_QT
                  [ RUN      ] RedundancyRecovery_QT.Iter5sub1_KvsMoNDeleteMasterRecover
                  [       OK ] RedundancyRecovery_QT.Iter5sub1_KvsMoNDeleteMasterRecover (200 ms)
                  [----------] 1 test from RedundancyRecovery_QT (201 ms total)

                  [----------] Global test environment tear-down
                  [==========] 1 test from 1 test case ran. (208 ms total)
                  [  PASSED  ] 1 test.


         #. **Description**

               Execute the test with ``/test/qt/RedundancyRecovery_QT/RedundancyRecovery_QT -i 5.3``

            **Expected Result**

               Output of the test (runtime varies)

               .. code-block:: none

                  Note: Google Test filter = *.Iter5sub3_*
                  [==========] Running 1 test from 1 test case.
                  [----------] Global test environment set-up.
                  [----------] 1 test from RedundancyRecovery_QT
                  [ RUN      ] RedundancyRecovery_QT.Iter5sub3_KvsMoNCRCDeleteMasterRecover
                  [       OK ] RedundancyRecovery_QT.Iter5sub3_KvsMoNCRCDeleteMasterRecover (176 ms)
                  [----------] 1 test from RedundancyRecovery_QT (178 ms total)

                  [----------] Global test environment tear-down
                  [==========] 1 test from 1 test case ran. (181 ms total)
                  [  PASSED  ] 1 test.


      #. Run the tests with deletion of Master file in KVS -> unrecoverable (Scenario 7 section 2)

         #. **Description**

               Execute the test with ``/test/qt/RedundancyRecovery_QT/RedundancyRecovery_QT -i 5.2``

            **Expected Result**

               Output of the test (runtime varies)

               .. code-block:: none

                  Note: Google Test filter = *.Iter5sub2_*
                  [==========] Running 1 test from 1 test case.
                  [----------] Global test environment set-up.
                  [----------] 1 test from RedundancyRecovery_QT
                  [ RUN      ] RedundancyRecovery_QT.Iter5sub2_KvsCrcDeleteMasterFail
                  [       OK ] RedundancyRecovery_QT.Iter5sub2_KvsCrcDeleteMasterFail (17 ms)
                  [----------] 1 test from RedundancyRecovery_QT (18 ms total)

                  [----------] Global test environment tear-down
                  [==========] 1 test from 1 test case ran. (23 ms total)
                  [  PASSED  ] 1 test.


      #. Run the tests with deletion of Master file in FS -> recoverable (Scenario 7 section 1)

         #. **Description**

               Execute the test with ``/test/qt/RedundancyRecovery_QT/RedundancyRecovery_QT -i 5.4``

            **Expected Result**

               Output of the test (runtime varies)

               .. code-block:: none

                  Note: Google Test filter = *.Iter5sub4_*
                  [==========] Running 1 test from 1 test case.
                  [----------] Global test environment set-up.
                  [----------] 1 test from RedundancyRecovery_QT
                  [ RUN      ] RedundancyRecovery_QT.Iter5sub4_FileArrMoNDeleteMasterRecover
                  [       OK ] RedundancyRecovery_QT.Iter5sub4_FileArrMoNDeleteMasterRecover (199 ms)
                  [----------] 1 test from RedundancyRecovery_QT (202 ms total)
                  [----------] Global test environment tear-down
                  [==========] 1 test from 1 test case ran. (207 ms total)
                  [  PASSED  ] 1 test.


         #. **Description**

               Execute the test with ``/test/qt/RedundancyRecovery_QT/RedundancyRecovery_QT -i 5.6``

            **Expected Result**

               Output of the test (runtime varies)

               .. code-block:: none

                  Note: Google Test filter = *.Iter5sub6_*
                  [==========] Running 1 test from 1 test case.
                  [----------] Global test environment set-up.
                  [----------] 1 test from RedundancyRecovery_QT
                  [ RUN      ] RedundancyRecovery_QT.Iter5sub6_FileArrMoNCRCDeleteMasterRecover
                  [       OK ] RedundancyRecovery_QT.Iter5sub6_FileArrMoNCRCDeleteMasterRecover (170 ms)
                  [----------] 1 test from RedundancyRecovery_QT (172 ms total)
                  [----------] Global test environment tear-down
                  [==========] 1 test from 1 test case ran. (176 ms total)
                  [  PASSED  ] 1 test.


      #. Run the tests with deletion of Master file in FS -> unrecoverable (Scenario 7 section 2)

         #. **Description**

               Execute the test with ``/test/qt/RedundancyRecovery_QT/RedundancyRecovery_QT -i 5.5``

            **Expected Result**

               Output of the test (runtime varies)

               .. code-block:: none

                  Note: Google Test filter = *.Iter5sub5_*
                  [==========] Running 1 test from 1 test case.
                  [----------] Global test environment set-up.
                  [----------] 1 test from RedundancyRecovery_QT
                  [ RUN      ] RedundancyRecovery_QT.Iter5sub5_FileArrCrDeleteMasterRecoverFail
                  [       OK ] RedundancyRecovery_QT.Iter5sub5_FileArrCrDeleteMasterRecoverFail (155 ms)
                  [----------] 1 test from RedundancyRecovery_QT (157 ms total)
                  [----------] Global test environment tear-down
                  [==========] 1 test from 1 test case ran. (162 ms total)
                  [  PASSED  ] 1 test.
