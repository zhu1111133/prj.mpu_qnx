.. When rewriting please
.. - explicitly test the "update"-part of SWS_PER_00252 and SWS_PER_00265 at the moment it is somehow tested but not clearly visible
.. - test "vector" to fullfil SWS_PER_00390 and the note there
.. - split the test in multiple parts (KVS/FS/...) to have better overview and not so many reqs on one test

.. test_spec:: Update
   :id: TS_BINARY_UPDATE
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00252, SWS_PER_00265, SWS_PER_00275, SWS_PER_00277, SWS_PER_00281, SWS_PER_00283, SWS_PER_00388,
           SWS_PER_00389, SWS_PER_00390, SWS_PER_00391, SWS_PER_00392, SWS_PER_00393, SWS_PER_00394,
           SWS_PER_00395, SWS_PER_00378
   :satisfied_by: TR_BINARY_UPDATE_QT_C_M_INIT_OPENFS_FS_R_PORT1_SUCCESS,
                  TR_BINARY_UPDATE_QT_C_M_INIT_OPENKVS_KVS_R_PORT1_SUCCESS,
                  TR_BINARY_UPDATE_QT_C_M_TEST_OPENFS_FS_R_PORT1_FAIL,
                  TR_BINARY_UPDATE_QT_C_M_TEST_OPENFS_FS_R_PORT2_SUCCESS,
                  TR_BINARY_UPDATE_QT_C_M_TEST_OPENKVS_KVS_R_PORT1_FAIL,
                  TR_BINARY_UPDATE_QT_C_M_TEST_OPENKVS_KVS_R_PORT2_SUCCESS,
                  TR_BINARY_UPDATE_QT_E_M_INIT_OPENFS_R_PORT1_SUCCESS,
                  TR_BINARY_UPDATE_QT_E_M_INIT_OPENKVS_KVS_R_PORT1_SUCCESS,
                  TR_BINARY_UPDATE_QT_E_M_TEST_OPENFS_FS_R_PORT1_SUCCESS,
                  TR_BINARY_UPDATE_QT_E_M_TEST_OPENKVS_KVS_R_PORT1_SUCCESS
   :tags: needs_rework, test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test checks if Persistency correctly updates the data when the manifest is newer than the current data.

      An update is triggered when OpenKeyValueStorage/OpenFileStorage detect that the manifest is newer than the current data (Storage.version is newer than the stored one).

      The update routine shall perform the following actions:

      - Action 1: Install KVS/FS that did not exist before (tests [:need:`SWS_PER_00388`], [:need:`SWS_PER_00392`])
      - Action 2: Extend existing KVS/FS with new content (tests [:need:`SWS_PER_00390`], [:need:`SWS_PER_00394`])
      - Action 3: Replace existing elements in the KVS/FS when UpdateStrategy is OVERWRITE (tests [:need:`SWS_PER_00275`], [:need:`SWS_PER_00281`])
      - Action 4: Delete old content when UpdateStrategy for the element is DELETE (tests [:need:`SWS_PER_00277`], [:need:`SWS_PER_00283`])
      - Action 5: Delete old content if the Key/File is not in the updated manifest and the UpdateStrategy of the KVS/FS is DELETE  (tests [:need:`SWS_PER_00391`], [:need:`SWS_PER_00395`])
      - Action 6: Delete entire KVS/FS when they are not in the updated manifest (tests [:need:`SWS_PER_00389`], [:need:`SWS_PER_00393`])

      The above mentioned actions are tested with the following scenarios:

      - Scenario 1: Install and Delete complete KVS/FS (Action 1 and Action 6)
      - Scenario 2: Extend, Replace and Delete content of the KVS/FS (Action 2, Action 3, Action 4, Action 5)

      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing


   **Test Details**

      - Scenario 1: Install and Delete complete KVS/FS

         - Install KVS/FS that did not exist before
         - Delete entire KVS/FS when they are not in the updated manifest


         #. Preparation

            **Description**

               Create manifest with following content

               - AppDesign

                  - KVS

                     Name: KVS_R_Port1

                     Path: ``/opt/vrte/share/demo/str-aap-ara-per/update-install/kvs1``

                     UpdateStrategy: KEEP_EXISTING

                     Port type: Read-only

                     Storage.version = 1.0.0-0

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
                     Key10_string  "Prenom Nom"
                     ============  ================  ==============

                  - FS

                     Name: FS_R_Port1

                     Path: ``/opt/vrte/share/demo/str-aap-ara-per/update-install/fs1``

                     UpdateStrategy: KEEP_EXISTING

                     Port type: Read-only

                     Storage.version = 1.0.0-0

                     ========  ====================================================  ==============
                     Filename                         Initial content                UpdateStrategy
                     ========  ====================================================  ==============
                     File1     /opt/vrte/share/demo/str-aap-ara-per/initFiles/file1  KEEP_EXISTING
                     File2     /opt/vrte/share/demo/str-aap-ara-per/initFiles/file2  OVERWRITE
                     File3     /opt/vrte/share/demo/str-aap-ara-per/initFiles/file3
                     ========  ====================================================  ==============

            **Expected Result**

               Manifest exists


         #. Set Executable version

            **Description**

               Set Executable.version to 1.0.0-0

            **Expected Result**

               \-


         #. Delete application data

            **Description**

               Delete any data stored for the application by removing all content in the folder ``/opt/vrte/dynamic/share/swqt-updateinstall``

            **Expected Result**

               No data is stored for the application


         #. Install KVS

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port1")``

            **Expected Result**

               Folders and files have been created and filled with initial content:

               File: ``/opt/vrte/share/demo/str-aap-ara-per/update-install/kvs1/master``

               Content of the file:

               - Key1_i8 = -128
               - Key2_i16 = -32767
               - Key3_i32 = -100000
               - Key7_float = 100.23456
               - Key8_double = 400.345647368568
               - Key9_bool = TRUE
               - Key10_string = "Prenom Nom"


         #. Install FS

            **Description**

               Call ``OpenFileStorage ("FS_R_Port1")``

            **Expected Result**

               Folders and files have been created and filled with initial content:

               Folder: ``/opt/vrte/share/demo/str-aap-ara-per/update-install/fs1``

               Content of the folder:

               - ``File1/master``: Content is identical to ``/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1``
               - ``File2/master``: Content is identical to ``/opt/vrte/share/demo/str-aap-ara-per/initFiles/file2``
               - ``File3/master``: Content is identical to ``/opt/vrte/share/demo/str-aap-ara-per/initFiles/file3``


         #. Close the FS/KVS

            **Description**

               Close all FS/KVS by closing the application

            **Expected Result**

               Application ended


         #. Update the manifest

            **Description**

               Create manifest with following content

               - AppDesign

                  - KVS

                     Name: KVS_R_Port2

                     Path: ``/opt/vrte/share/demo/str-aap-ara-per/update-install/kvs2``

                     UpdateStrategy: KEEP_EXISTING

                     Port type: Read-only

                     Storage.version = 1.0.1-0

                     ===========  ======================  ==============
                        Name              Value           UpdateStrategy
                     ===========  ======================  ==============
                     KeyA_i16     4711                    KEEP_EXISTING
                     KeyB_i32     24480                   KEEP_EXISTING
                     KeyC_u8      42                      DELETE
                     KeyD_double  3.14159265              OVERWRITE
                     KeyE_bool    FALSE                   OVERWRITE
                     KeyF_string  "Vorname Nachname"
                     ===========  ======================  ==============

                  - FS

                     Name: FS_R_Port2

                     Path: ``/opt/vrte/share/demo/str-aap-ara-per/update-install/fs2``

                     UpdateStrategy: KEEP_EXISTING

                     Port type: Read-only

                     Storage.version = 1.0.1-0

                     ========  ====================================================  ==============
                     Filename                         Initial content                UpdateStrategy
                     ========  ====================================================  ==============
                     File3     /opt/vrte/share/demo/str-aap-ara-per/initFiles/file3  KEEP_EXISTING
                     ========  ====================================================  ==============

            **Expected Result**

               New Manifest exists


         #. Update Executable version

            **Description**

               Set Executable.version to 1.0.1-0

            **Expected Result**

               \-


         #. Open deleted KVS

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port1")``

            **Expected Result**

               Function returns error code "Storage not found"


         #. Open updated KVS

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port2")``

            **Expected Result**

               Folder ``/opt/vrte/share/demo/str-aap-ara-per/update-install/kvs1/master`` and its content was deleted.

               Folder ``/opt/vrte/share/demo/str-aap-ara-per/update-install/kvs2`` has been created,
               containing the file ``master`` with the content:

               - KeyA_i16 = 4711
               - KeyB_i32 = 24480
               - KeyD_double = 3.14159265
               - KeyE_bool = FALSE
               - KeyF_string = "Vorname Nachname"


         #. Open deleted FS

            **Description**

               Call ``OpenFileStorage("FS_R_Port1")``

            **Expected Result**

               Function returns error code "Storage not found"


         #. Open updated FS

            **Description**

               Call ``OpenFileStorage("FS_R_Port2")``

            **Expected Result**

               Folder ``/opt/vrte/share/demo/str-aap-ara-per/update-install/fs1`` and its content was deleted.

               Folder ``/opt/vrte/share/demo/str-aap-ara-per/update-install/fs2`` has been created.

               Content of the folder:

               - ``File3/master``: Content is identical to ``/opt/vrte/share/demo/str-aap-ara-per/initFiles/file3``


      - Scenario 2: Extend, Replace and Delete content of the KVS/FS

         - Extend existing KVS/FS with new content
         - Replace existing elements in the KVS/FS when UpdateStrategy is OVERWRITE
         - Delete old content when updateStrategy for the element is DELETE
         - Delete old content if the Key/File is not in the updated manifest and the updateStrategy of the KVS/FS is DELETE


         #. Preparation

            **Description**

               Create manifest with following content

               - AppDesign

                  - KVS

                     Name: KVS_R_Port1

                     Path: ``/opt/vrte/share/demo/str-aap-ara-per/update-install/kvs1``

                     UpdateStrategy: KEEP_EXISTING

                     Port type: Read-only

                     Storage.version = 1.0.0-0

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
                     Key10_string  "John Doe"
                     ============  ================  ==============

                  - FS

                     Name: FS_R_Port1

                     Path: ``/opt/vrte/share/demo/str-aap-ara-per/update-install/fs1``

                     UpdateStrategy: KEEP_EXISTING

                     Port type: Read-only

                     Storage.version = 1.0.0-0

                     ========  ====================================================  ==============
                     Filename                         Initial content                UpdateStrategy
                     ========  ====================================================  ==============
                     File1     /opt/vrte/share/demo/str-aap-ara-per/initFiles/file1  KEEP_EXISTING
                     File2     /opt/vrte/share/demo/str-aap-ara-per/initFiles/file2  OVERWRITE
                     File3     /opt/vrte/share/demo/str-aap-ara-per/initFiles/file3
                     File4     /opt/vrte/share/demo/str-aap-ara-per/initFiles/file4
                     ========  ====================================================  ==============

            **Expected Result**

               Manifest exists


         #. Set Executable version

            **Description**

               Set Executable.version to 1.0.0-0

            **Expected Result**

               \-


         #. Delete application data

            **Description**

               Delete any data stored for the application by removing all content in the folder ``/opt/vrte/dynamic/share/swqt-updateinstall``

            **Expected Result**

               No data is stored for the application


         #. Install KVS

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port1")``

            **Expected Result**

               Folders and files have been created and filled with initial content:

               File: ``/opt/vrte/share/demo/str-aap-ara-per/update-install/kvs1/master``

               Content of the file:

               - Key1_i8 = -128
               - Key2_i16 = -32767
               - Key3_i32 = -100000
               - Key7_float = 100.23456
               - Key8_double = 400.345647368568
               - Key9_bool = TRUE
               - Key10_string = "John Doe"


         #. Install FS

            **Description**

               Call ``OpenFileStorage ("FS_R_Port1")``

            **Expected Result**
               Folders and files have been created and filled with initial content:

               Folder: ``/opt/vrte/share/demo/str-aap-ara-per/update-install/fs1``

               Content of the folder:

               - ``File1/master``: Content is identical to ``/opt/vrte/share/demo/str-aap-ara-per/initFiles/file1``
               - ``File2/master``: Content is identical to ``/opt/vrte/share/demo/str-aap-ara-per/initFiles/file2``
               - ``File3/master``: Content is identical to ``/opt/vrte/share/demo/str-aap-ara-per/initFiles/file3``
               - ``File4/master``: Content is identical to ``/opt/vrte/share/demo/str-aap-ara-per/initFiles/file4``


         #. Close the FS/KVS

            **Description**

               Close all FS/KVS by closing the application

            **Expected Result**

               Application ended


         #. Update the manifest

            **Description**

               Update manifest with following content

               - AppDesign

                  - KVS

                     Name: KVS_R_Port1

                     Path: ``/opt/vrte/share/demo/str-aap-ara-per/update-install/kvs1``

                     UpdateStrategy: DELETE

                     Port type: Read-only

                     Storage.version = 1.0.1-0

                     ============  ======================  ==============
                        Name               Value           UpdateStrategy
                     ============  ======================  ==============
                     Key1_i8       42                      KEEP_EXISTING
                     Key6_u32      0                       DELETE
                     Key7_float    16.2015                 OVERWRITE
                     Key8_double   11.20212021             OVERWRITE
                     Key9_bool     FALSE                   OVERWRITE
                     Key11_string  "Joe Farnarkle"         OVERWRITE
                     Key12_u16     1701                    KEEP_EXISTING
                     ============  ======================  ==============

                  - FS

                     Name: FS_R_Port1

                     Path: ``/opt/vrte/share/demo/str-aap-ara-per/update-install/fs1``

                     UpdateStrategy: DELETE

                     Port type: Read-only

                     Storage.version = 1.0.1-0

                     ========  ====================================================  ==============
                     Filename                         Initial content                UpdateStrategy
                     ========  ====================================================  ==============
                     File1     /opt/vrte/share/demo/str-aap-ara-per/initFiles/file1  KEEP_EXISTING
                     File2     /opt/vrte/share/demo/str-aap-ara-per/initFiles/file3  OVERWRITE
                     File3     /opt/vrte/share/demo/str-aap-ara-per/initFiles/file3  DELETE
                     File5     /opt/vrte/share/demo/str-aap-ara-per/initFiles/file5  OVERWRITE
                     ========  ====================================================  ==============

            **Expected Result**

               New Manifest exists


         #. Update Executable version

            **Description**

               Set Executable.version to 1.0.1-0

            **Expected Result**

               \-


         #. Open updated KVS

            **Description**

               Call ``OpenKeyValueStorage("KVS_R_Port1")``

            **Expected Result**

               File: ``/opt/vrte/share/demo/str-aap-ara-per/update-install/kvs1/master`` contains:

               - Key1_i8 = -128
               - Key7_float = 16.2015
               - Key8_double = 11.20212021
               - Key9_bool = FALSE
               - Key11_string = "Joe Farnarkle"
               - Key12_u16=1701


         #. Open updated FS

            **Description**

               Call ``OpenFileStorage("FS_R_Port1")``

            **Expected Result**

               Folder: /opt/vrte/share/demo/str-aap-ara-per/update-install/fs1 contains:

               - File1/master: Content is identical to /opt/vrte/share/demo/str-aap-ara-per/initFiles/file1
               - File2/master: Content is identical to /opt/vrte/share/demo/str-aap-ara-per/initFiles/file3
               - File5/master: Content is identical to /opt/vrte/share/demo/str-aap-ara-per/initFiles/file5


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

            Run the test ``/tmp/qnx_test.sh test 1 EQU update_SWQT``

         **Expected Result**

            .. code::

               Test Case:   C_M_Init_OpenKvs_KVS_R_Port1__Success   Passed
               Test Case:   C_M_Init_OpenFs_FS_R_Port1__Success     Passed
               Test Case:   C_M_Test_OpenKvs_KVS_R_Port1__Fail      Passed
               Test Case:   C_M_Test_OpenKvs_KVS_R_Port2_Success    Passed
               Test Case:   C_M_Test_OpenFS_FS_R_Port1__Fail        Passed
               Test Case:   C_M_Test_OpenFS_FS_R_Port2__Success     Passed
               Test Case:   E_M_Init_OpenKvs_KVS_R_Port1_Success    Passed
               Test Case:   E_M_Init_OpenFS_FS_R_Port1_Success      Passed
               Test Case:   E_M_Test_OpenKvs_KVS_R_Port1_Success    Passed
               Test Case:   E_M_Test_OpenFS_FS_R_Port1_Success      Passed
