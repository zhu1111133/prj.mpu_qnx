.. ATTENTION
.. This test specification is "only" the RQM specification migrated to ReST.
.. It does not adhere to the standards for test specifications we have.

.. test_spec:: CleanupPersistency
   :id: TS_BINARY_CLEANUP_PERSISTENCY
   :tags: needs_rework
   :status: accepted
   :tests: SWS_PER_00389, SWS_PER_00393


   **Test Design**

      Verify that Persistency will remove all data that does not exist in new manifest after update.

      Usecases:

         - UC1: Install KVS/FS from manifest 1

            - call UpdatePersistency
            - Verify OpenKeyValueStorage and OpenFileStorage for ports installed in manifest1.
            - verify initial content from manifest 1

         - UC2: Install KVS/FS from new manifest 2

            - call UpdatePersistency
            - check if storage data of KVS/FS from manifest 1 is removed
            - Verify OpenKeyValueStorage and OpenFileStorage for ports installed in manifest2.
            - verify initial content from manifest 2

         - UC3: Install KVS/FS from manifest 1

            - call to OpenKeyValueStorage or OpenFileStorage install the initial content
            - Verify OpenKeyValueStorage and OpenFileStorage for ports installed in manifest1.
            - verify initial content from manifest 1

         - UC4: Install KVS/FS from new manifest 2

            - call to OpenKeyValueStorage or OpenFileStorage will update the persistency
            - check if storage data of KVS/FS from manifest 1 is removed
            - Verify OpenKeyValueStorage and OpenFileStorage for ports installed in manifest2.
            - verify initial content from manifest 2


      Used Methods to determine the test content:

      - Requirement based test
      - Interface tests


   **Test Details**

      - Create Manifests used for all tests scenarios

         #.  Create two manifests with the following content

            - Manifest 1

               - AppDesign

                  - KVS

                     Name: KVS_01


                     UpdateStrategy: KEEP_EXISTING

                     ============  ================  ==============
                         Name           Value        UpdateStrategy
                     ============  ================  ==============
                     Key1_i8       -128              KEEP_EXISTING
                     Key2_i16      -32767            KEEP_EXISTING
                     Key3_i32      -100000           KEEP_EXISTING
                     Key4_u8       255               DELETE
                     Key5_u16      65535             DELETE
                     Key6_u32      2147483647        DELETE
                     Key7_float    100.23456         OVERWRITE
                     Key8_double   400.345647368568  OVERWRITE
                     Key9_bool     TRUE              OVERWRITE
                     Key10_string  "First Last"
                     ============  ================  ==============


                  - FS

                     Name: FS_01

                     UpdateStrategy: OVERWRITE

                     ========  ==============================================================  ==============
                     Filename                Location of Initial File                          UpdateStrategy
                     ========  ==============================================================  ==============
                     File_01     /opt/vrte/apps/cleanup_persistency/var/initial/fs_01/file_01  KEEP_EXISTING
                     ========  ==============================================================  ==============


                  - FS

                     Name: FS_02

                     UpdateStrategy: KEEP_EXISTING

                     ========  ==============================================================  ==============
                     Filename              Location of Initial Files                           UpdateStrategy
                     ========  ==============================================================  ==============
                     File_01     /opt/vrte/apps/cleanup_persistency/var/initial/fs_02/file_01  KEEP_EXISTING
                     File_02     /opt/vrte/apps/cleanup_persistency/var/initial/fs_02/file_02  OVERWRITE
                     File_03     /opt/vrte/apps/cleanup_persistency/var/initial/fs_02/file_03
                     ========  ==============================================================  ==============


               - DeploymentData

                  - KVS

                     Name: KVS_01

                     Path: ``/opt/vrte/apps/cleanup_persistency/per/kvs_01``

                     UpdateStrategy: KEEP_EXISTING

                     ============  ================  ==============
                         Name           Value        UpdateStrategy
                     ============  ================  ==============
                     Key1_i8       -100              DELETE
                     Key2_i16      -10000            DELETE
                     Key3_i32      -1000             DELETE
                     Key4_u8       100               OVERWRITE
                     Key5_u16      1000              OVERWRITE
                     Key6_u32      10000             OVERWRITE
                     Key7_float    200.12345         KEEP_EXISTING
                     Key8_double   2000.12345678     KEEP_EXISTING
                     Key9_bool     FALSE             KEEP_EXISTING
                     Key10_string  "Piet Pietersen"
                     ============  ================  ==============


                  - FS

                     Name: FS_01

                     Path: ``/opt/vrte/apps/cleanup_persistency/per/fs_01``

                     UpdateStrategy: OVERWRITE

                     ========  ==============================================================  ==============
                     Filename               Location of Initial File                           UpdateStrategy
                     ========  ==============================================================  ==============
                     File_01     /opt/vrte/apps/cleanup_persistency/var/initial/fs_01/file_03  OVERWRITE
                     ========  ==============================================================  ==============


                  - FS

                     Name: FS_02

                     Path: ``/opt/vrte/apps/cleanup_persistency/per/fs_02``

                     UpdateStrategy: KEEP_EXISTING

                     ========  ==============================================================  ==============
                     Filename              Location of Initial Files                           UpdateStrategy
                     ========  ==============================================================  ==============
                     File_01     /opt/vrte/apps/cleanup_persistency/var/initial/fs_02/file_03  DELETE
                     File_02     /opt/vrte/apps/cleanup_persistency/var/initial/fs_02/file_04  KEEP_EXISTING
                     ========  ==============================================================  ==============


            - Manifest 2

               - AppDesign

                  - KVS

                     Name: KVS_02


                     UpdateStrategy: KEEP_EXISTING

                     ============  ================  ==============
                         Name           Value        UpdateStrategy
                     ============  ================  ==============
                     Key1_i8       -128              KEEP_EXISTING
                     Key2_i16      -32767            KEEP_EXISTING
                     Key3_i32      -100000           KEEP_EXISTING
                     Key4_u8       255               DELETE
                     Key5_u16      65535             DELETE
                     Key6_u32      2147483647        DELETE
                     Key7_float    100.23456         OVERWRITE
                     Key8_double   400.345647368568  OVERWRITE
                     Key9_bool     TRUE              OVERWRITE
                     Key10_string  "First Last"
                     ============  ================  ==============


                  - FS

                     Name: FS_01

                     UpdateStrategy: KEEP_EXISTING

                     ========  ==============================================================  ==============
                     Filename                         Initial content                          UpdateStrategy
                     ========  ==============================================================  ==============
                     File_01     /opt/vrte/apps/cleanup_persistency/var/initial/fs_01/file_01  OVERWRITE
                     ========  ==============================================================  ==============


                  - FS

                     Name: FS_03

                     UpdateStrategy: KEEP_EXISTING

                     ========  ==============================================================  ==============
                     Filename                         Initial content                          UpdateStrategy
                     ========  ==============================================================  ==============
                     File_01     /opt/vrte/apps/cleanup_persistency/var/initial/fs_03/file_01  KEEP_EXISTING
                     File_02     /opt/vrte/apps/cleanup_persistency/var/initial/fs_03/file_02  OVERWRITE
                     File_03     /opt/vrte/apps/cleanup_persistency/var/initial/fs_03/file_03
                     ========  ==============================================================  ==============


               - DeploymentData

                  - KVS

                     Name: KVS_02

                     Path: ``/opt/vrte/apps/cleanup_persistency/per/kvs_02``

                     UpdateStrategy: KEEP_EXISTING

                     ============  ================  ==============
                     Name           Value            UpdateStrategy
                     ============  ================  ==============
                     Key1_i8       -100              DELETE
                     Key2_i16      -10000            DELETE
                     Key3_i32      -1000             DELETE
                     Key4_u8       110               OVERWRITE
                     Key5_u16      1010              OVERWRITE
                     Key6_u32      10100             OVERWRITE
                     Key7_float    210.12345         KEEP_EXISTING
                     Key8_double   2100.12345678     KEEP_EXISTING
                     Key9_bool     TRUE              KEEP_EXISTING
                     Key10_string  "First Last"
                     ============  ================  ==============


                  - FS

                     Name: FS_01

                     Path: ``/opt/vrte/apps/cleanup_persistency/per/fs_01``

                     UpdateStrategy: OVERWRITE

                     ========  ==============================================================  ==============
                     Filename                         Initial content                          UpdateStrategy
                     ========  ==============================================================  ==============
                     File_01     /opt/vrte/apps/cleanup_persistency/var/initial/fs_01/file_03  OVERWRITE
                     ========  ==============================================================  ==============


                  - FS

                     Name: FS_03

                     Path: ``/opt/vrte/apps/cleanup_persistency/per/fs_03``

                     UpdateStrategy: OVERWRITE

                     ========  ==============================================================  ==============
                     Filename                         Initial content                          UpdateStrategy
                     ========  ==============================================================  ==============
                     File_01     /opt/vrte/apps/cleanup_persistency/var/initial/fs_03/file_03  DELETE
                     File_02     /opt/vrte/apps/cleanup_persistency/var/initial/fs_03/file_04  KEEP_EXISTING
                     ========  ==============================================================  ==============


      - UC1_UC2

         Test for the usecase UC1 and UC2: When Persistency is updated by calling ``UpdatePersistency()``,
         all data that does not exist in the new manifest is removed

         #. Delete application data

            **Description**

               Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/cleanup_persistency/``

            **Expected Result**

               No data is stored for the application


         #. UC1: Install KVS/FS

            #. set Executable version to "1.0.0-0"

               **Expected Result**

                  \-


            #. start the application( QT under Test ) using ecucfg file created using manifest 1

               **Expected Result**

                  application started


            #. check uri path for port KVS_01, FS_01 and FS_02

               **Description**

                  check if storageInfo.csv file contains above ports

               **Expected Result**

                  uri Path for KVS_01 (/opt/vrte/apps/cleanup_persistency/per/kvs_01) doesn't exist

                  uri Path for FS_01 (/opt/vrte/apps/cleanup_persistency/per/fs_01) doesn't exist

                  uri Path for FS_02 (/opt/vrte/apps/cleanup_persistency/per/fs_02) doesn't exist


                  Ports KVS_01, FS_01, FS_02 is not present in storageInfo file


            #. call ``UpdatePersistency()``

               **Expected Result**

                  UpdatePersistency returns true


            #. check uri path for port KVS_01, FS_01 and FS_02

               **Description**

                  check if storageInfo.csv file contains above ports

               **Expected Result**

                  uri Path for KVS_01 (/opt/vrte/apps/cleanup_persistency/per/kvs_01) exist

                  uri Path for FS_01(/opt/vrte/apps/cleanup_persistency/per/fs_01) exist

                  uri Path for FS_02(/opt/vrte/apps/cleanup_persistency/per/fs_02) exist


                  Ports KVS_01, FS_01, FS_02 is present in storageInfo file


            #. Open KVS

               **Description**

                  Call ``OpenKeyValueStorage("KVS_01")``

               **Expected Result**

                  Folders and files have been created and filled with initial content:

                  File: ``/opt/vrte/apps/cleanup_persistency/per/kvs_01/master``

                  Content of the file:

                  - Key4_u8 = 100
                  - Key5_u16 = 1000
                  - Key6_u32 = 10000
                  - Key7_float = 200.12345
                  - Key8_double = 2000.12345678
                  - Key9_bool = FALSE
                  - Key10_string = "Piet Pietersen"


            #. Open FS

               **Description**

                  Call ``OpenFileStorage ("FS_02")``

               **Expected Result**

                  Folders and files have been created and filled with initial content:

                  Folder: ``/opt/vrte/apps/cleanup_persistency/per/fs_02``

                  - ``File_02``: Content is identical to ``/opt/vrte/apps/cleanup_persistency/var/initial/fs_02/file_04``
                  - ``File_03``: Content is identical to ``/opt/vrte/apps/cleanup_persistency/var/initial/fs_02/file_03``


            #. Open FS

               **Description**

                  Call ``OpenFileStorage ("FS_01")``

               **Expected Result**

                  Folders and files have been created and filled with initial content:

                  Folder: ``/opt/vrte/share/demo/str-aap-ara-per/update-install/file-storage``

                  - ``File_01``: Content is identical to ``/opt/vrte/apps/cleanup_persistency/var/initial/fs_01/file_03``


            #. Close the FS/KVS

               **Description**

                  Close all FS/KVS by closing the application

               **Expected Result**

                  Application ended


         #. UC2: UpdatePersistency

            data not present in manifest 2 is removed


            #. set Executable Version to 1.0.1-0

               **Expected Result**

                  Executable Version is set to 1.0.1-0


            #. start the application (QT under Test) using ecucfg created from manifest2

               **Expected Result**

                  application started


            #. check uri path for port KVS_01, FS_01, FS_02, KVS_02, FS_03

               check if storageInfo.csv file contains above ports (KVS_01, FS_01 and FS_02)

               **Expected Result**

                  uri Path for KVS_01 (/opt/vrte/apps/cleanup_persistency/per/kvs_01) exists

                  uri Path for FS_01 (/opt/vrte/apps/cleanup_persistency/per/fs_01) exists

                  uri Path for FS_02 (/opt/vrte/apps/cleanup_persistency/per/fs_02) exists


                  uri Path for KVS_02 (/opt/vrte/apps/cleanup_persistency/per/kvs_02) doesn't exist

                  uri Path for FS_03 (/opt/vrte/apps/cleanup_persistency/per/fs_03) doesn't exist


                  Ports KVS_01, FS_01 and FS_02 are present in storageInfo file

                  Ports KVS_02 and FS_03 are not present in storageInfo file


            #. call ``UpdatePersistency()``

               **Expected Result**

                  UpdatePersistency returns true


            #. check uri path for port KVS_01, FS_01, FS_02, KVS_02, FS_03

               **Description**

                  check if storageInfo.csv file contains above ports (KVS_01, FS_01 and FS_02)

               **Expected Result**

                  uri Path for KVS_01 (/opt/vrte/apps/cleanup_persistency/per/kvs_01) doesn't exist

                  uri Path for FS_01(/opt/vrte/apps/cleanup_persistency/per/fs_01) doesn't exist

                  uri Path for FS_02(/opt/vrte/apps/cleanup_persistency/per/fs_02)  doesn't exist


                  uri Path for KVS_02 (/opt/vrte/apps/cleanup_persistency/per/kvs_02) exists

                  uri Path for FS_03(/opt/vrte/apps/cleanup_persistency/per/fs_03) exists


                  Ports KVS_01, FS_01 and FS_02 are not present in storageInfo file

                  Ports KVS_02 and FS_03 are present in storageInfo file


            #. Open KVS

               **Description**

                  Call ``OpenKeyValueStorage("KVS_01")``

               **Expected Result**

                  returns Error ``kStorageLocationNotFound``


            #. Open FS

               **Description**

                  Call ``OpenFileStorage("FS_02")``

               **Expected Result**

                  return error  ``kStorageLocationNotFound``


            #. Open FS

               **Description**

                  Call ``OpenFileStorage("FS_01")``

               **Expected Result**

                  Folders and files have been created and filled with initial content:

                  Folder: ``/opt/vrte/apps/cleanup_persistency/per/fs_01``

                  - ``File_01``: Content is identical to ``/opt/vrte/apps/cleanup_persistency/var/initial/fs_01/file_03``


            #. Open KVS

               **Description**

                  Call ``OpenKeyValueStorage("KVS_02")``

               **Expected Result**

                  Folders and files have been created and filled with initial content:

                  File: ``/opt/vrte/apps/cleanup_persistency/per/kvs_02/master``

                  Content of the file:

                  - Key4_u8 = 110
                  - Key5_u16 = 1010
                  - Key6_u32 = 10100
                  - Key7_float = 210.12345
                  - Key8_double = 2100.12345678
                  - Key9_bool = TRUE
                  - Key10_string = "First Last"


            #. Open FS

               **Description**

                  Call ``OpenFileStorage("FS_03")``

               **Expected Result**

                  Folders and files have been created and filled with initial content:

                  Folder: ``/opt/vrte/apps/cleanup_persistency/per/fs_03``

                  Content of the folder:

                  - ``File_02``: Content is identical to ``/opt/vrte/apps/cleanup_persistency/var/initial/fs_03/File_04``
                  - ``File_03``: Content is identical to ``/opt/vrte/apps/cleanup_persistency/var/initial/fs_03/File_03``


      - UC3_UC4

         Test for the usecases UC3 and UC4: When Persistency is updated without explicitly calling ``UpdatePersistency()``,
         all data that does not exist in the new manifest is removed

         #. Delete application data

            **Description**

               Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/cleanup_persistency/``

            **Expected Result**


         #. UC3: Install KVS/FS

            #. set Executable version to "1.0.0-0"

              **Expected Result**

                  Executable Version is set to 1.0.0-0


            #. start the application( QT under Test ) using ecucfg file created using manifest 1

               **Expected Result**

                  application started


            #. check uri path for port KVS_01, FS_01 and FS_02

               **Description**

                  check if storageInfo.csv file contains above ports

               **Expected Result**

                  uri Path for KVS_01 (/opt/vrte/apps/cleanup_persistency/per/kvs_01) doesn't exist

                  uri Path for FS_01 (/opt/vrte/apps/cleanup_persistency/per/fs_01) doesn't exist

                  uri Path for FS_02 (/opt/vrte/apps/cleanup_persistency/per/fs_02) doesn't exist


                  Ports KVS_01, FS_01, FS_02 is not present in storageInfo file


            #. Open KVS

               **Description**

                  Call ``OpenKeyValueStorage("KVS_01")``

               **Expected Result**

                  Folders and files have been created and filled with initial content:

                  File: ``/opt/vrte/apps/cleanup_persistency/per/kvs_01/master``

                  Content of the file:

                  - Key4_u8 = 100
                  - Key5_u16 = 1000
                  - Key6_u32 = 10000
                  - Key7_float = 200.12345
                  - Key8_double = 2000.12345678
                  - Key9_bool = FALSE
                  - Key10_string = "Piet Pietersen"

                  uri Path for KVS_01 (/opt/vrte/apps/cleanup_persistency/per/kvs_01) exist

                  uri Path for FS_01 (/opt/vrte/apps/cleanup_persistency/per/fs_01) exist

                  uri Path for FS_02 (/opt/vrte/apps/cleanup_persistency/per/fs_02) exist

                  Ports KVS_01, FS_01 and FS_02 are present in storageInfo file


            #. Open FS

               **Description**

                  Call ``OpenFileStorage ("FS_02")``

               **Expected Result**

                  Folders and files have been created and filled with initial content:

                  Folder: ``/opt/vrte/apps/cleanup_persistency/per/fs_02``

                  - ``File_02``: Content is identical to ``/opt/vrte/apps/cleanup_persistency/var/initial/fs_02/File_04``
                  - ``File_03``: Content is identical to ``/opt/vrte/apps/cleanup_persistency/var/initial/fs_02/File_03``


            #. Open FS

               **Description**

                  Call ``OpenFileStorage ("FS_01")``

               **Expected Result**

                  Folders and files have been created and filled with initial content:

                  Folder: ``/opt/vrte/apps/cleanup_persistency/per/fs_01``

                  - ``File_01``: Content is identical to ``/opt/vrte/apps/cleanup_persistency/var/initial/fs_01/file_03``


            #. Close the FS/KVS

               **Description**

                  Close all FS/KVS by closing the application

               **Expected Result**

                  Application ended


         #. UC4: Persistency updated  with new manifest

            data not present in manifest 2 is removed

            #. set Executable Version to 1.0.1-0

               **Expected Result**

                  Executable Version is set to 1.0.1-0


            #. start the application (QT under Test) using ecucfg created from manifest2

               **Expected Result**

                  application started


            #. check uri path for port KVS_01, FS_01, FS_02, KVS_02, FS_03

               **Description**

                  check if storageInfo.csv file contains above ports

               **Expected Result**

                  uri Path for KVS_01 (/opt/vrte/apps/cleanup_persistency/per/kvs_01) exists

                  uri Path for FS_01 (/opt/vrte/apps/cleanup_persistency/per/fs_01) exists

                  uri Path for FS_02 (/opt/vrte/apps/cleanup_persistency/per/fs_02) exists


                  uri Path for KVS_02 (/opt/vrte/apps/cleanup_persistency/per/kvs_02) doesn't exist

                  uri Path for FS_03 (/opt/vrte/apps/cleanup_persistency/per/fs_03) doesn't exist


                  Ports KVS_01, FS_01 and FS_02 are present in storageInfo file

                  Ports KVS_02 and FS_03 are not present in storageInfo file


            #. Open KVS

               **Description**

                  Call ``OpenKeyValueStorage("KVS_01")``

               **Expected Result**

                  returns Error ``kStorageLocationNotFoundError``


                  uri Path for KVS_01 (/opt/vrte/apps/cleanup_persistency/per/kvs_01)  doesn't exist

                  uri Path for FS_01 (/opt/vrte/apps/cleanup_persistency/per/fs_01) exists

                  uri Path for FS_02 (/opt/vrte/apps/cleanup_persistency/per/fs_02) doesn't exist


                  uri Path for KVS_02 (/opt/vrte/apps/cleanup_persistency/per/kvs_02) exists

                  uri Path for FS_03 (/opt/vrte/apps/cleanup_persistency/per/fs_03) exists


                  Ports KVS_02, FS_01 and FS_03 are present in storageInfo file


            #. Open FS

               **Description**

                  Call ``OpenFileStorage ("FS_02")``

               **Expected Result**

                  returns Error ``kStorageLocationNotFound``


            #. Open FS

               **Description**

                  Call ``OpenFileStorage ("FS_01")``

               **Expected Result**

                  Folders and files have been created and filled with initial content:

                  Folder: ``/opt/vrte/apps/cleanup_persistency/per/fs_01``

                  - ``File1``: Content is identical to ``/opt/vrte/apps/cleanup_persistency/var/initial/fs_01/file_03``


            #. Open KVS

               **Description**

                  Call ``OpenKeyValueStorage("KVS_02")``

               **Expected Result**

                  Folders and files have been created and filled with initial content:

                  File: ``/opt/vrte/apps/cleanup_persistency/per/kvs_02/master``

                  Content of the file:

                  - Key4_u8 = 110
                  - Key5_u16 = 1010
                  - Key6_u32 = 10100
                  - Key7_float = 210.12345
                  - Key8_double = 2100.12345678
                  - Key9_bool = TRUE
                  - Key10_string = "First Last"


            #. Open FS

               **Description**

                  Call ``OpenFileStorage ("FS_03")``

               **Expected Result**

                  Folders and files have been created and filled with initial content:

                  Folder: ``/opt/vrte/apps/cleanup_persistency/per/fs_03``

                  - ``File_02``: Content is identical to ``/opt/vrte/apps/cleanup_persistency/var/initial/fs_03/File_04``
                  - ``File_03``: Content is identical to ``/opt/vrte/apps/cleanup_persistency/var/initial/fs_03/File_03``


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

            Run the test ``/tmp/qnx_test.sh test 1 EQU clean_up_persistency_QT``

            .. code::

               Test Case:   CleanUpPersistency_QT.UC1  Passed
               Test Case:   CleanUpPersistency_QT.UC2  Passed
               Test Case:   CleanUpPersistency_QT.UC3  Passed
               Test Case:   CleanUpPersistency_QT.UC4  Passed
