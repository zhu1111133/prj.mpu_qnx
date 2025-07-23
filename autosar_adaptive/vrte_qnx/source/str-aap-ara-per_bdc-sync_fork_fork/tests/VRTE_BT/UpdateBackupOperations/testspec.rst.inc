.. Attention: This test is partially wrongly documented (or not doing what it is expected)
.. ex. Scenario 6 does not have a step description to check that the backup was deleted
.. thus the status was reset to draft and none of the linked reqs has been set to verified

.. Hint: SWS_PER_00446 specifies that UpdatePersistency shall not have been called since init
.. to trigger the action during Open. This has to be tested!

.. test_spec:: UpdateBackupOperations
   :id: TS_BINARY_BACKUP
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00386, SWS_PER_00396, SWS_PER_00446, SB_LIB_RB_PER
   :satisfied_by: TR_BINARY_BACKUP_UC1, TR_BINARY_BACKUP_UC2, TR_BINARY_BACKUP_UC3, TR_BINARY_BACKUP_UC4, TR_BINARY_BACKUP_UC5, TR_BINARY_BACKUP_UC6
   :tags: needs_rework, test_req_based, test_interface, test_equi_class

   **Test Design**

      Verify the scenarios for backup in persistency.

      Scenarios:

         - Scenario 1: Install KVS/FS from manifest 1

            - Verify OpenKeyValueStorage and OpenFileStorage for ports installed in manifest1.
            - verify initial content from manifest 1
            - add dynamically created files and keys for the ports installed in manifest 1

         - Scenario 2: update persistency and create backup

            - Verify OpenKeyValueStorage and OpenFileStorage for ports installed in manifest2.
            - verify initial content from manifest 2
            - verify that backup of data of manifest 1 is created

         - Scenario 3: update persistency restore backup

            - call to OpenKeyValueStorage or OpenFileStorage restore the data from backup of manifest1
            - Verify OpenKeyValueStorage and OpenFileStorage for ports installed in manifest3.
            - verify content is restored for which backup exists
            - verify content initial content of manifest 3 for port not having any backup

         scenarios for backup removal test

         - Scenario 4: Install KVS/FS from manifest 1

            - Verify OpenKeyValueStorage and OpenFileStorage for ports installed in manifest1.
            - verify initial content from manifest 1

         - Scenario 5: call persistency and create backup

            - Verify OpenKeyValueStorage and OpenFileStorage for ports installed in manifest2.
            - verify initial content from manifest 2
            - verify that backup of data of manifest 1 is created

         - Scenario 6: call persistency and remove backup

            - Verify OpenKeyValueStorage and OpenFileStorage for ports installed in manifest2.
            - verify initial content from manifest 2
            - verify that backup of data of manifest 1 is removed

      Used Methods to determine the test content:

      - Requirement based test
      - Interface test
      - Scenario testing

   **Test Details**

      #. Create Manifests used for all tests scenarios

         -  Create three manifests with the following content

            - Manifest 1

               - AppDesign

                  - KVS

                     Name: KVS_01

                     UpdateStrategy: KEEP_EXISTING

                     Port type: Read-only

                     ============  ================  ==============
                         Name           Value        UpdateStrategy
                     ============  ================  ==============
                     Key1_i8       -128              KEEP_EXISTING
                     Key2_i16      -32767            KEEP_EXISTING
                     Key3_string   Prenom Nom        KEEP_EXISTING
                     ============  ================  ==============


                  - FS

                     Name: FS_01

                     UpdateStrategy: OVERWRITE

                     Port type: Read-write

                     ========  =====================================================================  ==============
                     Filename                Location of Initial File                                 UpdateStrategy
                     ========  =====================================================================  ==============
                     File_01   ``/opt/vrte/apps/update_backup_operations/var/initial/fs_01/file_01``  KEEP_EXISTING
                     ========  =====================================================================  ==============


                     Name: FS_02

                     UpdateStrategy: OVERWRITE

                     Port type: Read-write

                     ========  ======================================================================  ==============
                     Filename                Location of Initial File                                  UpdateStrategy
                     ========  ======================================================================  ==============
                     File_01    ``/opt/vrte/apps/update_backup_operations/var/initial/fs_02/file_01``  KEEP_EXISTING
                     ========  ======================================================================  ==============


               - DeploymentData

                  - processName : update_backup_operations

                  - KVS

                     Name: KVS_01

                     Path: ``/opt/vrte/apps/update_backup_operations/per/kvs_01``

                     UpdateStrategy: KEEP_EXISTING

                     Port type: Read-only

                     Storage.version: 1.0.0-0


                  - FS

                     Name: FS_01

                     Path: ``/opt/vrte/apps/update_backup_operations/per/fs_01``

                     UpdateStrategy: OVERWRITE

                     Port type: Read-write

                     Storage.version: 1.0.0-0


                     Name: FS_02

                     Path: ``/opt/vrte/apps/update_backup_operations/per/fs_02``

                     UpdateStrategy: OVERWRITE

                     Port type: Read-write

                     Storage.version: 1.0.0-0

            - Manifest 2

               - AppDesign

                  - KVS

                     Name: KVS_01

                     UpdateStrategy: DELETE

                     Port type: Read-only

                     ============  ====================  ==============
                        Name           Value             UpdateStrategy
                     ============  ====================  ==============
                     Key1_i16      4711                  OVERWRITE
                     Key2_i32      24480                 OVERWRITE
                     Key3_string   Vorname Nachname      OVERWRITE
                     ============  ====================  ==============

                  - FS

                     Name: FS_01

                     UpdateStrategy: DELETE

                     Port type: Read-write

                     ========  =======================================================================  ==============
                     Filename                Location of Initial File                                   UpdateStrategy
                     ========  =======================================================================  ==============
                     File_01     ``/opt/vrte/apps/update_backup_operations/var/initial/fs_01/file_01``  KEEP_EXISTING
                     ========  =======================================================================  ==============

               - DeploymentData

                  - processName : update_backup_operations

                  - KVS

                     Name: KVS_01

                     Path: ``/opt/vrte/apps/update_backup_operations/per/kvs_01``

                     UpdateStrategy: DELETE

                     Port type: Read-only

                     Storage.version: 1.0.1-0


                  - FS

                     Name: FS_01

                     Path: ``/opt/vrte/apps/update_backup_operations/per/fs_01``

                     UpdateStrategy: DELETE

                     Port type: Read-write

                     Storage.version: 1.0.1-0


            - Manifest 3

               - AppDesign

                  - KVS

                     Name: KVS_01

                     UpdateStrategy: DELETE

                     Port type: Read-write

                     ============  ================  ==============
                         Name           Value        UpdateStrategy
                     ============  ================  ==============
                     Key1_i8       -108              KEEP_EXISTING
                     Key2_i16      -24354            KEEP_EXISTING
                     Key3_string   Data String       KEEP_EXISTING
                     ============  ================  ==============


                     Name: KVS_02

                     UpdateStrategy: DELETE

                     Port type: Read-only

                     =============  ================  ==============
                         Name           Value         UpdateStrategy
                     =============  ================  ==============
                     Key1_i8        -119              KEEP_EXISTING
                     Key3_string    Test String       KEEP_EXISTING
                     =============  ================  ==============


                  - FS

                     Name: FS_01

                     UpdateStrategy: DELETE

                     Port type: Read-write

                     ========  =======================================================================  ==============
                     Filename                Location of Initial File                                   UpdateStrategy
                     ========  =======================================================================  ==============
                     File_01     ``/opt/vrte/apps/update_backup_operations/var/initial/fs_01/file_01``  KEEP_EXISTING
                     ========  =======================================================================  ==============


                     Name: FS_02

                     UpdateStrategy: DELETE

                     Port type: Read-write

                     ========  =======================================================================  ==============
                     Filename                Location of Initial File                                   UpdateStrategy
                     ========  =======================================================================  ==============
                     File_03     ``/opt/vrte/apps/update_backup_operations/var/initial/fs_02/file_03``  KEEP_EXISTING
                     ========  =======================================================================  ==============

               - DeploymentData

                  - processName : update_backup_operations

                  - KVS

                     Name: KVS1

                     Path: ``/opt/vrte/apps/update_backup_operations/per/kvs_01``

                     UpdateStrategy: DELETE

                     Port type: Read-write

                     Storage.version: 1.0.0-0


                     Name: KVS2

                     Path: ``/opt/vrte/apps/update_backup_operations/per/kvs_02``

                     UpdateStrategy: DELETE

                     Port type: Read-only

                     Storage.version: 1.0.0-0


                  - FS

                     Name: FS_01

                     Path: ``/opt/vrte/apps/update_backup_operations/per/fs_01``

                     UpdateStrategy: DELETE

                     Port type: Read-write

                     Storage.version: 1.0.0-0


                     Name: FS_02

                     Path: ``/opt/vrte/apps/update_backup_operations/per/fs_02``

                     UpdateStrategy: DELETE

                     Port type: Read-write

                     Storage.version: 1.0.0-0


      #. Preparation

         **Description**

            Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/update_backup_operations/per``

         **Expected Result**

            No data is stored for the application

      #. Scenario 1 : Install KVS/FS from manifest 1

         #. Open KVS

            **Description**

               Call ``OpenKeyValueStorage("KVS_01")``

            **Expected Result**

               Folders and files have been created and filled with initial content:

               File: ``/opt/vrte/apps/update_backup_operations/per/kvs_01/master``

               Content of the file:

               - Key1_i8      = -128
               - Key2_i16     = -32767
               - Key3_string  = Prenom Nom

         #. Add a run time created key

            **Description**

               Call ``SetValue("key_dynamic","random data")``

            **Expected Result**

               key added

         #. Open FS

            **Description**

               Call ``OpenFileStorage ("FS_01")``

            **Expected Result**

               Folders and files have been created and filled with initial content:

               Folder: ``/opt/vrte/apps/update_backup_operations/per/fs_01``

               - ``File_01``: Content is identical to ``/opt/vrte/apps/update_backup_operations/var/initial/fs_01/file_01``

         #. Add a run time created file

            **Description**

               create a file ``File123`` and add content ``dynamic file`` in it

            **Expected Result**

               file ``File123`` created with content ``dynamic file``


         #. Open FS

            **Description**

               Call ``OpenFileStorage ("FS_02")``

            **Expected Result**

               Folders and files have been created and filled with initial content:

               Folder: ``/opt/vrte/apps/update_backup_operations/per/fs_02``

               - ``File_01``: Content is identical to ``/opt/vrte/apps/update_backup_operations/var/initial/fs_02/file_01``

         #. Check backup

            **Description**

               check path ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations``

            **Expected Result**

               ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations``  doesn't exist

      #. Scenario 2 : update persistency and create backup

         #. Open KVS

            **Description**

               Call ``OpenKeyValueStorage("KVS_01")``

            **Expected Result**

               Folders and files have been created and filled with initial content:

               File: ``/opt/vrte/apps/update_backup_operations/per/kvs_01/master``

               Content of the file:

               - Key1_i16    = 4711
               - Key2_i32    = 24480
               - Key3_string = "Vorname Nachname"

         #. Open FS

            **Description**

               Call ``OpenFileStorage ("FS_01")``

            **Expected Result**

               Folders and files have been created and filled with initial content:

               Folder: ``/opt/vrte/apps/update_backup_operations/per/fs_01``

               - ``File_01``: Content is identical to ``/opt/vrte/apps/update_backup_operations/var/initial/fs_01/file_01``

         #. Check backup is created for storages in manifest 1

            **Description**

               check whether below path exists :
               - ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations``
               - ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations/kvs_01``
               - ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations/fs_01``
               - ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations/fs_02``

            **Expected Result**

               ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations`` exists

               ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations/fs_01`` exists

               ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations/fs_02`` doesn't exist

               ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations/kvs_01`` exists

      #. Scenario 3 : update persistency restore backup

         #. Open KVS

            **Description**

               Call ``OpenKeyValueStorage("KVS_01")``

               check backup is restored

            **Expected Result**

               Backup is restored for KVS_01

               File: ``/opt/vrte/apps/update_backup_operations/per/kvs_01/master``

               Content of the file:

               - Key1_i8      =  -128
               - Key2_i16     = -32767
               - Key3_string  = Prenom Nom

         #. Open KVS

            **Description**

               Call ``OpenKeyValueStorage("KVS_02")``

            **Expected Result**

               Folders and files have been created and filled with initial content:

               File: ``/opt/vrte/apps/update_backup_operations/per/kvs_02/master``

               Content of the file:

               - Key1_i8     =  -119
               - Key3_string =  Test String

         #. Open FS

            **Description**

               Call ``OpenFileStorage ("FS_01")``

               check backup is restored

            **Expected Result**

               Backup is restored for FS_01

               Folder: ``/opt/vrte/apps/update_backup_operations/per/fs_01``

               - ``File_01``: Content is identical to ``/opt/vrte/apps/update_backup_operations/var/initial/fs_01/file_01``
               - ``File123``: Content is identical to ``dynamic file``

         #. Open FS

            **Description**

               Call ``OpenFileStorage ("FS_02")``

            **Expected Result**

               Folders and files have been created and filled with initial content:

               Folder: ``/opt/vrte/apps/update_backup_operations/per/fs_02``

               - ``File_03``: Content is identical to ``/opt/vrte/apps/update_backup_operations/var/initial/fs_02/file_03``

      #. Scenario 4 to Scenario 6

         #. Delete application data

            **Description**

               Delete any data stored for the application by removing all content in the below folders

               ``/opt/vrte/apps/update_backup_operations/per``

               ``/opt/vrte/str-aap-ara-per/var/update_backup_operations/storages.csv``

               ``/opt/vrte/str-aap-ara-per/var/backup``

            **Expected Result**

               No data is stored for the application

         #. Scenario 4 : Install KVS/FS from manifest 1

          #. **Description**

                 Prepare test environment as described globally.

              **Expected Result**

                 Test environment is up and running.

            #. Open KVS

               **Description**

                  Call ``OpenKeyValueStorage("KVS_01")``

               **Expected Result**

                  Folders and files have been created and filled with initial content:

                  File: ``/opt/vrte/apps/update_backup_operations/per/kvs_01/master``

                  Content of the file:

                  - Key1_i8      =  -128
                  - Key2_i16     = -32767
                  - Key3_string  = Prenom Nom

            #. Open FS

               **Description**

                  Call ``OpenFileStorage ("FS_01")``

               **Expected Result**

                  Folders and files have been created and filled with initial content:

                  Folder: ``/opt/vrte/apps/update_backup_operations/per/fs_01``

                  - ``File_01``: Content is identical to ``/opt/vrte/apps/update_backup_operations/var/initial/fs_01/file_01``


            #. Open FS

               **Description**

                  Call ``OpenFileStorage ("FS_02")``

               **Expected Result**

                  Folders and files have been created and filled with initial content:

                  Folder: ``/opt/vrte/apps/update_backup_operations/per/fs_02``

                  - ``File_01``: Content is identical to ``/opt/vrte/apps/update_backup_operations/var/initial/fs_02/file_01``

            #. Check backup

               **Description**

                  check path ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations``

               **Expected Result**

                  ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations``  doesn't exist

         #. Scenario 5 : update persistency and create backup
            #. Open KVS

               **Description**

                  Call ``OpenKeyValueStorage("KVS_01")``

               **Expected Result**

                  Folders and files have been created and filled with initial content:

                  File: ``/opt/vrte/apps/update_backup_operations/per/kvs_01/master``

                  Content of the file:

                  - Key1_i16    = 4711
			         - Key2_i32    = 24480
			         - Key3_string = "Vorname Nachname"

            #. Open FS

               **Description**

                  Call ``OpenFileStorage ("FS_01")``

               **Expected Result**

                  Folders and files have been created and filled with initial content:

                  Folder: ``/opt/vrte/apps/update_backup_operations/per/fs_01``

                  - ``File_01``: Content is identical to ``/opt/vrte/apps/update_backup_operations/var/initial/fs_01/file_01``

            #. Check backup is created for storages in manifest 1

               **Description**

                  check path ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations``
                  check path ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations/kvs_01``
                  check path ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations/fs_01``
                  check path ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations/fs_02``

               **Expected Result**

                  ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations`` exists

                  ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations/fs_01`` exists

                  ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations/fs_02`` doesn't exist

                  ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations/kvs_01`` exists

         #. Scenario 6 : call persistency and remove backup
            #. Open KVS

               **Description**

                  Call ``OpenKeyValueStorage("KVS_01")``

               **Expected Result**

                  Folders and files have been created and filled with initial content:

                  File: ``/opt/vrte/apps/update_backup_operations/per/kvs_01/master``

                  Content of the file:

                  - Key1_i16    = 4711
                  - Key2_i32    = 24480
                  - Key3_string = "Vorname Nachname"

            #. Open FS

               **Description**

                  Call ``OpenFileStorage ("FS_01")``

               **Expected Result**

                  Folders and files have been created and filled with initial content:

                  Folder: ``/opt/vrte/apps/update_backup_operations/per/fs_01``

                  - ``File_01``: Content is identical to ``/opt/vrte/apps/update_backup_operations/var/initial/fs_01/file_01``

            #. Check backup is created for storages in manifest 1

               **Description**

                  check path ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations``
                  check path ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations/kvs_01``
                  check path ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations/fs_01``

               **Expected Result**

                  ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations`` exists

                  ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations/fs_01`` doesn't exist

                  ``/opt/vrte/str-aap-ara-per/var/backup/update_backup_operations/kvs_01`` doesn't exist

   **Test Execution**

      #. **Description**

            Prepare the environment for running the test.

            Run from root folder of the git repo ``str-aap-ara-per``:

            - Windows: ``.\tools\vvc_ws\docker-str-run.bat``
            - Linux: ``.\tools\vvc_ws\docker-str-run.sh``

         **Expected Result**

            The docker is started with the required files preloaded into the image.


      #. **Description**

            Connect to the QNX image through SSH using ``ssh root@localhost -p 2210``

         **Expected Result**

            Connection is established and a shell inside the QNX-Image is open


      #. **Description**

            Run the test ``/tmp/qnx_test.sh test 1 EQU update_backup_operations``

            .. code::

               Note: Google Test filter = update_backup_operations_QT.UC1
               [==========] Running 1 test from 1 test case.
               [----------] Global test environment set-up.
               [----------] 1 test from update_backup_operations_QT
               [ RUN      ] update_backup_operations_QT.UC1
               [       OK ] update_backup_operations_QT.UC1 (815 ms)
               [----------] 1 test from update_backup_operations_QT (821 ms total)

               [----------] Global test environment tear-down
               [==========] 1 test from 1 test case ran. (827 ms total)
               [  PASSED  ] 1 test.

               Note: Google Test filter = update_backup_operations_QT.UC2
               [==========] Running 1 test from 1 test case.
               [----------] Global test environment set-up.
               [----------] 1 test from update_backup_operations_QT
               [ RUN      ] update_backup_operations_QT.UC2
               [       OK ] update_backup_operations_QT.UC2 (608 ms)
               [----------] 1 test from update_backup_operations_QT (610 ms total)

               [----------] Global test environment tear-down
               [==========] 1 test from 1 test case ran. (615 ms total)
               [  PASSED  ] 1 test.

               Note: Google Test filter = update_backup_operations_QT.UC3
               [==========] Running 1 test from 1 test case.
               [----------] Global test environment set-up.
               [----------] 1 test from update_backup_operations_QT
               [ RUN      ] update_backup_operations_QT.UC3
               [----------] 1 test from update_backup_operations_QT (722 ms total)

               [----------] Global test environment tear-down
               [==========] 1 test from 1 test case ran. (740 ms total)
               [  PASSED  ] 1 test.

               Note: Google Test filter = update_backup_operations_QT.UC4
               [==========] Running 1 test from 1 test case.
               [----------] Global test environment set-up.
               [----------] 1 test from update_backup_operations_QT
               [ RUN      ] update_backup_operations_QT.UC4
               [       OK ] update_backup_operations_QT.UC4 (707 ms)
               [----------] 1 test from update_backup_operations_QT (711 ms total)

               [----------] Global test environment tear-down
               [==========] 1 test from 1 test case ran. (717 ms total)
               [  PASSED  ] 1 test.

               Note: Google Test filter = update_backup_operations_QT.UC5
               [==========] Running 1 test from 1 test case.
               [----------] Global test environment set-up.
               [----------] 1 test from update_backup_operations_QT
               [ RUN      ] update_backup_operations_QT.UC5
               [       OK ] update_backup_operations_QT.UC5 (624 ms)
               [----------] 1 test from update_backup_operations_QT (629 ms total)

               [----------] Global test environment tear-down
               [==========] 1 test from 1 test case ran. (642 ms total)
               [  PASSED  ] 1 test.

               Note: Google Test filter = update_backup_operations_QT.UC6
               [==========] Running 1 test from 1 test case.
               [----------] Global test environment set-up.
               [----------] 1 test from update_backup_operations_QT
               [ RUN      ] update_backup_operations_QT.UC6
               [       OK ] update_backup_operations_QT.UC6 (305 ms)
               [----------] 1 test from update_backup_operations_QT (309 ms total)

               [----------] Global test environment tear-down
               [==========] 1 test from 1 test case ran. (314 ms total)
               [  PASSED  ] 1 test.
