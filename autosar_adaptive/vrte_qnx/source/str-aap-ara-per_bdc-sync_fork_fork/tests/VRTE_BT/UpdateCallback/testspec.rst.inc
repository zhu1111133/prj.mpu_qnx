.. test_spec:: UpdateCallback
   :id: TS_BINARY_UPDATE_CALLBACK
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00356, SWS_PER_00357, SWS_PER_00378, SWS_PER_00387
   :satisfied_by: TR_BINARY_UPDATE_CALLBACK_UC1_P1,
                  TR_BINARY_UPDATE_CALLBACK_UC1_P2,
                  TR_BINARY_UPDATE_CALLBACK_UC1_P3,
                  TR_BINARY_UPDATE_CALLBACK_UC1_P4,
                  TR_BINARY_UPDATE_CALLBACK_UC2_P1,
                  TR_BINARY_UPDATE_CALLBACK_UC2_P2,
                  TR_BINARY_UPDATE_CALLBACK_UC2_P3,
                  TR_BINARY_UPDATE_CALLBACK_UC2_P4,
                  TR_BINARY_UPDATE_CALLBACK_UC3_P1,
                  TR_BINARY_UPDATE_CALLBACK_UC3_P2,
                  TR_BINARY_UPDATE_CALLBACK_UC3_P3,
                  TR_BINARY_UPDATE_CALLBACK_UC3_P4,
                  TR_BINARY_UPDATE_CALLBACK_UC4_P1,
                  TR_BINARY_UPDATE_CALLBACK_UC4_P2,
                  TR_BINARY_UPDATE_CALLBACK_UC4_P3,
                  TR_BINARY_UPDATE_CALLBACK_UC4_P4
   :tags: needs_rework, test_req_based, test_interface, test_equi_class

   **Test Design**

      This test checks if the UpdateCallback is called during update when a newer Executable.version in the manifest is found.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: UpdateCallback is called when Executable.version of the executable is higher than the stored one
      - Scenario 2: UpdateCallback is not called when Executable.version of the executable is equal to the stored one
      - Scenario 3: UpdateCallback is not called when Executable.version of the executable is lower than the stored one
      - Scenario 4: Application does not crash if no UpdateCallback is registered and the Executable.version of the executable is higher than the stored one

      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing


   **Test Details**

      - Scenario 1: UpdateCallback is called when Executable.version of the executable is higher than the stored one

         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         |                                Description                                 |                           Expected Result                           |
         +============================================================================+=====================================================================+
         | Create Manifest file with Storage.version = 1.0.0-0                        | Manifest is available for use                                       |
         |                                                                            |                                                                     |
         | Add a FileStorage with some files and a KVS with some entries              |                                                                     |
         | (Content is not relevant for this test except Storage.version).            |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Set the Executable.version given by the ExM to the application to 1.0.0-0  |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Delete any installed KVS/FS of the test application                        | No configuration for the test application exists in the test system |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Register the UpdateCallback                                                |                                                                     |
         | (using ``RegisterApplicationDataUpdateCallback()``)                        |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Call ``OpenKeyValueStorage()``                                             | The registered callback is not called (install phase)               |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Close the application.                                                     |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Check whether Executable.version is stored in the filesystem               | The Executable.version is stored as 1.0.0-0                         |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Check whether Storage.version is stored in the filesystem                  | The Storage.version is stored as 1.0.0-0                            |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Create Manifest file with Storage.version = 1.5.0-0                        | Manifest is available for use                                       |
         |                                                                            |                                                                     |
         | Add a FileStorage with some files and a KVS with some entries              |                                                                     |
         | (Content is not relevant for this test except Storage.version).            |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Set the Executable.version given by the ExM to the application to 1.5.0-0. |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Call ``OpenKeyValueStorage()``                                             | The registered callback is called                                   |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Close the application.                                                     |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Check whether Executable.version is stored in the filesystem               | The Executable.version is stored as 1.5.0-0                         |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Check whether Storage.version is stored in the filesystem                  | The Storage.version is stored as 1.5.0-0                            |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Register the UpdateCallback                                                |                                                                     |
         | (using ``RegisterApplicationDataUpdateCallback()``)                        |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Create Manifest file with Storage.version = 1.7.0-0                        | Manifest is available for use                                       |
         |                                                                            |                                                                     |
         | Add a FileStorage with some files and a KVS with some entries              |                                                                     |
         | (Content is not relevant for this test except Storage.version).            |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Set the Executable.version given by the ExM to the application to 1.7.0-0. |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Call ``OpenFileStorage()``                                                 | The registered callback is called                                   |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Close the application.                                                     |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Check whether Executable.version is stored in the filesystem               | The Executable.version is stored as 1.7.0-0                         |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Check whether Storage.version is stored in the filesystem                  | The Storage.version is stored as 1.7.0-0                            |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Create Manifest file with Storage.version = 2.0.0-0                        | Manifest is available for use                                       |
         |                                                                            |                                                                     |
         | Add a FileStorage with some files and a KVS with some entries              |                                                                     |
         | (Content is not relevant for this test except Storage.version).            |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Set the Executable.version given by the ExM to the application to 2.0.0-0. |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Register the UpdateCallback                                                |                                                                     |
         | (using ``RegisterApplicationDataUpdateCallback()``)                        |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Call ``UpdatePersistency()``                                               | The registered callback is called                                   |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Check whether Executable.version is stored in the filesystem               | The Executable.version is stored as 2.0.0-0                         |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Check whether Storage.version is stored in the filesystem                  | The Storage.version is stored as 2.0.0-0                            |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+


      - Scenario 2: UpdateCallback is not called when Executable.version of the executable is equal to the stored one

         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         |                                Description                                 |                           Expected Result                           |
         +============================================================================+=====================================================================+
         | Create Manifest file with Storage.version = 1.0.0-0                        | Manifest is available for use                                       |
         |                                                                            |                                                                     |
         | Add a FileStorage with some files and a KVS with some entries              |                                                                     |
         | (Content is not relevant for this test except Storage.version).            |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Set the Executable.version given by the ExM to the application to 1.0.0-0  |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Register the UpdateCallback                                                |                                                                     |
         | (using ``RegisterApplicationDataUpdateCallback()``)                        |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Delete any installed KVS/FS of the test application                        | No configuration for the test application exists in the test system |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Call ``UpdatePersistency()``                                               | The registered callback is not called (Installation phase)          |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Check whether Executable.version is stored in the filesystem               | The Executable.version is stored as 1.0.0-0                         |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Check whether Storage.version is stored in the filesystem                  | The Storage.version is stored as 1.0.0-0                            |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Call ``OpenKeyValueStorage()``                                             | The registered callback is not called                               |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Call ``OpenFileStorage()``                                                 | The registered callback is not called                               |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Call ``UpdatePersistency()``                                               | The registered callback is not called                               |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+


      - Scenario 3: UpdateCallback is not called when Executable.version of the executable is lower than the stored one

         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         |                                Description                                 |                           Expected Result                           |
         +============================================================================+=====================================================================+
         | Create Manifest file with Storage.version = 5.0.0-0                        | Manifest is available for use                                       |
         |                                                                            |                                                                     |
         | Add a FileStorage with some files and a KVS with some entries              |                                                                     |
         | (Content is not relevant for this test except Storage.version).            |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Set the Executable.version given by the ExM to the application to 5.0.0-0  |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Register the UpdateCallback                                                |                                                                     |
         | (using ``RegisterApplicationDataUpdateCallback()``)                        |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Delete any installed KVS/FS of the test application                        | No configuration for the test application exists in the test system |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Call ``UpdatePersistency()``                                               | The registered callback is not called (Installation phase)          |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Check whether Executable.version is stored in the filesystem               | The Executable.version is stored as 5.0.0-0                         |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Check whether Storage.version is stored in the filesystem                  | The Storage.version is stored as 5.0.0-0                            |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Create Manifest file with Storage.version = 4.0.0-0                        | Manifest is available for use                                       |
         |                                                                            |                                                                     |
         | Add a FileStorage with some files and a KVS with some entries              |                                                                     |
         | (Content is not relevant for this test except Storage.version).            |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Set the Executable.version given by the ExM to the application to 4.0.0-0  |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Register the UpdateCallback                                                |                                                                     |
         | (using ``RegisterApplicationDataUpdateCallback()``)                        |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Call ``OpenKeyValueStorage()``                                             | The registered callback is not called                               |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Call ``OpenFileStorage()``                                                 | The registered callback is not called                               |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Call ``UpdatePersistency()``                                               | The registered callback is not called                               |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+


      - Scenario 4: Application does not crash if no UpdateCallback is registered and the Executable.version of the executable is higher than the stored one

         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         |                                Description                                 |                           Expected Result                           |
         +============================================================================+=====================================================================+
         | Create Manifest file with Storage.version = 1.0.0-0                        | Manifest is available for use                                       |
         |                                                                            |                                                                     |
         | Add a FileStorage with some files and a KVS with some entries              |                                                                     |
         | (Content is not relevant for this test except Storage.version).            |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Set the Executable.version given by the ExM to the application to 1.0.0-0  |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Delete any installed KVS/FS of the test application                        | No configuration for the test application exists in the test system |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Call ``OpenKeyValueStorage()``                                             | No callback is called and the application does not crash            |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Close the opened KVS                                                       |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Check whether Executable.version is stored in the filesystem               | The Executable.version is stored as 1.0.0-0                         |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Check whether Storage.version is stored in the filesystem                  | The Storage.version is stored as 1.0.0-0                            |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Create Manifest file with Storage.version = 1.5.0-0                        | Manifest is available for use                                       |
         |                                                                            |                                                                     |
         | Add a FileStorage with some files and a KVS with some entries              |                                                                     |
         | (Content is not relevant for this test except Storage.version).            |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Set the Executable.version given by the ExM to the application to 1.5.0-0  |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Call ``OpenKeyValueStorage()``                                             | No callback is called and the application does not crash            |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Close the opened KVS                                                       |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Delete any installed KVS/FS of the test application                        | No configuration for the test application exists in the test system |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Create Manifest file with Storage.version = 1.7.0-0                        | Manifest is available for use                                       |
         |                                                                            |                                                                     |
         | Add a FileStorage with some files and a KVS with some entries              |                                                                     |
         | (Content is not relevant for this test except Storage.version).            |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Set the Executable.version given by the ExM to the application to 1.7.0-0  |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Call ``OpenFileStorage()``                                                 | No callback is called and the application does not crash            |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Check whether Executable.version is stored in the filesystem               | The Executable.version is stored as 1.7.0-0                         |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Check whether Storage.version is stored in the filesystem                  | The Storage.version is stored as 1.7.0-0                            |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Close the opened FS                                                        |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Create Manifest file with Storage.version = 2.0.0-0                        | Manifest is available for use                                       |
         |                                                                            |                                                                     |
         | Add a FileStorage with some files and a KVS with some entries              |                                                                     |
         | (Content is not relevant for this test except Storage.version).            |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Set the Executable.version given by the ExM to the application to 2.0.0-0  |                                                                     |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Call ``UpdatePersistency()``                                               | No callback is called and the application does not crash            |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Check whether Executable.version is stored in the filesystem               | The Executable.version is stored as 2.0.0-0                         |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+
         | Check whether Storage.version is stored in the filesystem                  | The Storage.version is stored as 2.0.0-0                            |
         +----------------------------------------------------------------------------+---------------------------------------------------------------------+


   **Test Execution**

      #. **Description**

            Create folder ``/test/qt/installation_callback_QT`` on the target

         **Expected Result**

            Folder exists

      #. **Description**

             Prepare test environment as described globally.

          **Expected Result**

             Test environment is up and running.

      #. **Description**

            Copy the test binary from ``/_build_qnx_x86_64/tests/VRTE_QT/installation_callback_QT/``
            to the target into the folder ``/test/qt/installation_callback_QT``

         **Expected Result**

            Binary available


      #. **Description**

            Set the environment variable ``PROCESSIDENTIFIER`` to ``persistency_demo`` on the target

         **Expected Result**

            environment variable is set


      #. **Description**

            Execute the test with ``/test/qt/installation_callback_QT/installation_callback_QT``

         **Expected Result**

            .. code::

               Test Case:   Installation_callback_QT_UC1.Part1  Passed
               Test Case:   Installation_callback_QT_UC1.Part2  Passed
               Test Case:   Installation_callback_QT_UC1.Part3  Passed
               Test Case:   Installation_callback_QT_UC1.Part4  Passed
               Test Case:   Installation_callback_QT_UC2.Part1  Passed
               Test Case:   Installation_callback_QT_UC2.Part2  Passed
               Test Case:   Installation_callback_QT_UC2.Part3  Passed
               Test Case:   Installation_callback_QT_UC2.Part4  Passed
               Test Case:   Installation_callback_QT_UC3.Part1  Passed
               Test Case:   Installation_callback_QT_UC3.Part2  Passed
               Test Case:   Installation_callback_QT_UC3.Part3  Passed
               Test Case:   Installation_callback_QT_UC3.Part4  Passed
               Test Case:   Installation_callback_QT_UC4.Part1  Passed
               Test Case:   Installation_callback_QT_UC4.Part2  Passed
               Test Case:   Installation_callback_QT_UC4.Part3  Passed
               Test Case:   Installation_callback_QT_UC4.Part4  Passed
