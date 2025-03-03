.. test_spec:: BtAbort
   :id: TS_BINARY_ABORT
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00410, SB_LIB_RB_PER,
           PER_TPS_MANI_01019, PER_TPS_MANI_01020, PER_TPS_MANI_01065,
           PER_TPS_MANI_01067, PER_TPS_MANI_01068, PER_TPS_MANI_01079, PER_TPS_MANI_01138, PER_TPS_MANI_01160,
           PER_TPS_MANI_01150, PER_TPS_MANI_01149, PER_TPS_MANI_01142, PER_TPS_MANI_01139, PER_TPS_MANI_01140,
           PER_TPS_MANI_01205, PER_TPS_MANI_01321, PER_TPS_MANI_01322
   :satisfied_by: TR_BINARY_ABORT_FS, TR_BINARY_ABORT_KVS, TR_BINARY_ABORT_STANDALONE,TR_BINARY_ABORT_READ_ACCESSOR, TR_BINARY_ABORT_READ_WRITE_ACCESSOR
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      Validate that all functions of Persistency and all methods of its classes shall call ara::core::Abort when they are called after static initialization but before ara::core::Initialize was called or after ara::core::Deinitialize was called.

      The following API's usage scenarios have been identified and will be tested

      ============  ==================================================  ========  ===========
      Scenario      FunctionName                                        PreInit   PostDeInit
      ============  ==================================================  ========  ===========
      Scenario 1    OpenKeyValueStorage(InstanceSpecifier)              X         X
      Scenario 2    ResetKeyValueStorage(InstanceSpecifier)             X         X
      Scenario 3    GetCurrentFileStorageSize(InstanceSpecifier)        X         X
      Scenario 4    OpenFileStorage(InstanceSpecifier)                  X         X
      Scenario 5    ResetAllFiles(InstanceSpecifier)                    X         X
      Scenario 6    RecoverAllFiles(InstanceSpecifier)                  X         X
      Scenario 7    GetCurrentKeyValueStorageSize(InstanceSpecifier)    X         X
      Scenario 8    RecoverKeyValueStorage(InstanceSpecifier)           X         X
      Scenario 9    UpdatePersistency()                                 X         X
      Scenario 10   ResetPersistency()                                  X         X
      Scenario 11   GetValue<T>(StringView)                                       X
      Scenario 12   SetValue<T>(StringView, T const)                              X
      Scenario 13   GetAllKeys(StringView)                                        X
      Scenario 14   KeyExists(StringView)                                         X
      Scenario 15   RemoveKey()                                                   X
      Scenario 16   RemoveAllKeys()                                               X
      Scenario 17   SyncToStorage()                                               X
      Scenario 18   DiscardPendingChanges()                                       X
      Scenario 19   ResetKey(StringView)                                          X
      Scenario 20   OpenFileReadWrite(StringView)                                 X
      Scenario 21   OpenFileReadOnly(StringView)                                  X
      Scenario 22   OpenFileWriteOnly(StringView)                                 X
      Scenario 23   GetAllFileNames()                                             X
      Scenario 24   DeleteFile(StringView)                                        X
      Scenario 25   FileExists(StringView)                                        X
      Scenario 26   RecoverFile(StringView)                                       X
      Scenario 27   ResetFile(StringView)                                         X
      Scenario 28   GetCurrentFileSize(StringView)                                X
      Scenario 29   OpenFileReadWrite(StringView, OpenMode)                       X
      Scenario 30   OpenFileReadOnly(StringView, OpenMode)                        X
      Scenario 31   OpenFileWriteOnly(StringView, OpenMode)                       X
      Scenario 32   PeekChar()                                                    X
      Scenario 33   PeekByte()                                                    X
      Scenario 34   GetChar()                                                     X
      Scenario 35   GetByte()                                                     X
      Scenario 36   ReadText()                                                    X
      Scenario 37   ReadText(uint64_t)                                            X
      Scenario 38   ReadBinary()                                                  X
      Scenario 39   ReadBinary(uint64_t)                                          X
      Scenario 40   ReadLine(char)                                                X
      Scenario 41   GetPosition()                                                 X
      Scenario 42   SetPosition(uint64_t)                                         X
      Scenario 43   MovePosition(Origin, int64_t)                                 X
      Scenario 44   IsEof()                                                       X
      Scenario 45   GetSize()                                                     X
      Scenario 46   SyncToFile()                                                  X
      Scenario 47   SetFileSize(uint64_t)                                         X
      Scenario 48   WriteText(StringView)                                         X
      Scenario 49   WriteBinary(Span<const Byte>)                                 X
      ============  ==================================================  ========  ===========

      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing

      This test is written differently to the other tests, as all of the test scenarios are very similar in implementation. In order
      to reduce complexity and duplication, the test scenarios are executed as parameterised tests. The parameterised values are listed
      in the test scenario's description. These are then referenced in the text with ``{{param.<name>}}``.

   **Test Details**

      - Test Preparation for stand alone functions: Create the manifest

        This "Scenario" handles the preparation that is identical for all other scenarios.

        #. Preparation

           **Description**

              Create manifest with following content:

              - KVS

                - Name: KeyValueStorage1

                   UpdateStrategy: KEEP_EXISTING

                   ============  ================  ==============
                   Name          Value             UpdateStrategy
                   ============  ================  ==============
                   Key1_i8       -127              KEEP_EXISTING
                   ============  ================  ==============

              - FS

                - Name: FileStorage1

                   UpdateStrategy: KEEP_EXISTING

                   =========  =======================================================  ==============
                   FileName   Initial content                                          UpdateStrategy
                   =========  =======================================================  ==============
                   File1       /opt/vrte/apps/BtAbort/per/initFiles/init1              OVERWRITE
                   =========  =======================================================  ==============

                   The initial content of the files "init1" shall be ``Initial content in file1``

           **Expected Result**

              Manifest exists

        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtAbort/var``

           **Expected Result**

              No data is stored for the application

        #. Create instance specifier

           **Description**

              Create the required instance specifiers with the following function:

              -  ``insKvs1 = InstanceSpecifier::Create("KeyValueStorage1")``
              -  ``insFs1 = InstanceSpecifier::Create("FileStorage1")``

           **Expected Result**

              Operation is successful


      - Test scenarios for stand alone functions

        The following scenario must be run multiple times with function listed below:

        ===========  =========================================
        Scenario     FunctionName
        ===========  =========================================
        Scenario 1   OpenKeyValueStorage(insKvs1)
        Scenario 2   ResetKeyValueStorage(insKvs1)
        Scenario 3   GetCurrentFileStorageSize(insKvs1)
        Scenario 4   OpenFileStorage(insFs1)
        Scenario 5   ResetAllFiles(insFs1)
        Scenario 6   RecoverAllFiles(insFs1)
        Scenario 7   GetCurrentKeyValueStorageSize(insKvs1)
        Scenario 8   RecoverKeyValueStorage(InstanceSpecifier)
        Scenario 9   UpdatePersistency()
        Scenario 10  ResetPersistency()
        ===========  =========================================

        - {{param.Scenario}} {{param.FunctionName}} called

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation for stand alone functions" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Verify that {{param.FunctionName}} aborts before Initialize is called

           **Description**

              Call ``{{param.FunctionName}}``

           **Expected Result**

              Function ``{{param.FunctionName}}`` aborts

        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful

        #. Deinitialize

           **Description**

              Call ``ara::core::Deinitialize()``

           **Expected Result**

              Operation is successful

        #. Verify that {{param.FunctionName}} aborts after Deinitialize is called

           **Description**

              Call ``{{param.FunctionName}}``

           **Expected Result**

              Function ``{{param.FunctionName}}`` aborts


      - Test Preparation for key value storage API's: Create the manifest

        This "Scenario" handles the preparation that is identical for all other scenarios.

        #. Preparation

           **Description**

              Create manifest with following content:

              - KVS

                - Name: KeyValueStorage1

                   UpdateStrategy: KEEP_EXISTING

                   ============  ================  ==============
                   Name          Value             UpdateStrategy
                   ============  ================  ==============
                   Key1_i8       -127              KEEP_EXISTING
                   ============  ================  ==============

              - FS

                - Name: FileStorage1

                   UpdateStrategy: KEEP_EXISTING

                   =========  =======================================================  ==============
                   FileName   Initial content                                          UpdateStrategy
                   =========  =======================================================  ==============
                   File1       /opt/vrte/apps/BtAbort/per/initFiles/init1              OVERWRITE
                   =========  =======================================================  ==============

                   The initial content of the files "init1" shall be ``Initial content in file1``

           **Expected Result**

              Manifest exists

        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtAbort/var``

           **Expected Result**

              No data is stored for the application

        #. Create instance specifier

           **Description**

              Create key value storage instance specifier with the following function:

              -  ``insKvs1 = InstanceSpecifier::Create("KeyValueStorage1")``

           **Expected Result**

              Operation is successful

        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful

        #. Create key value storage shared handle

            **Description**

              Create the required shared handle with the following function:

              -  ``kvs = OpenKeyValueStorage(insKvs1)``

           **Expected Result**

              Operation is successful

        #. Deinitialize

           **Description**

              Call ``ara::core::Deinitialize()``

           **Expected Result**

              Operation is successful


      - Test scenarios for key value storage API's

        The following API's cannot be called without ``ara::core::Initialize()`` since valid key value storage shared handle is required to call the API's listed below. Hence the API listed below cannot be tested before ``ara::core::Initialize()``.
        The following scenario must be run multiple times with function listed below:

        ===========  =======================================
        Scenario     FunctionName
        ===========  =======================================
        Scenario 1   GetValue<int8_t>("Key1_i8")
        Scenario 2   SetValue("Key1_i8", 0)
        Scenario 3   GetAllKeys()
        Scenario 4   KeyExists("key1")
        Scenario 5   RemoveKey("key1")
        Scenario 6   RemoveAllKeys()
        Scenario 7   SyncToStorage()
        Scenario 8   DiscardPendingChanges()
        Scenario 9   ResetKey("key1")
        ===========  =======================================

        - {{param.Scenario}} ``kvs->functionName`` is called with functionName = {{param.FunctionName}}

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation for key value storage API's" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Verify that ``kvs->{{param.FunctionName}}`` aborts when called after Deinitialize

           **Description**

              Call ``{{param.FunctionName}}``

           **Expected Result**

              Function ``{{param.FunctionName}}`` aborts


      - Test Preparation for file storage API's: Create the manifest

        This "Scenario" handles the preparation that is identical for all other scenarios.

        #. Preparation

           **Description**

              Create manifest with following content:

              - KVS

                - Name: KeyValueStorage1

                   UpdateStrategy: KEEP_EXISTING

                   ============  ================  ==============
                   Name          Value             UpdateStrategy
                   ============  ================  ==============
                   Key1_i8       -127              KEEP_EXISTING
                   ============  ================  ==============

              - FS

                - Name: FileStorage1

                   UpdateStrategy: KEEP_EXISTING

                   =========  =======================================================  ==============
                   FileName   Initial content                                          UpdateStrategy
                   =========  =======================================================  ==============
                   File1       /opt/vrte/apps/BtAbort/per/initFiles/init1              OVERWRITE
                   =========  =======================================================  ==============

                   The initial content of the files "init1" shall be ``Initial content in file1``

           **Expected Result**

              Manifest exists

        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtAbort/var``

           **Expected Result**

              No data is stored for the application

        #. Create instance specifier

           **Description**

              Create the file storage instance specifier with the following function:

              -  ``insFs1 = InstanceSpecifier::Create("FileStorage1")``

           **Expected Result**

              Operation is successful

        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful

        #. Create file storage shared handle

            **Description**

              Create the required shared handle with the following function:

              -  ``fs = OpenFileStorage(insFs1)``

           **Expected Result**

              Operation is successful

        #. Deinitialize

           **Description**

              Call ``ara::core::Deinitialize()``

           **Expected Result**

              Operation is successful


      - Test scenarios for file storage API's

        The following API's cannot be called without ara::core::Initialize() since valid file storage shared handle is required to call the API's listed below. Hence the API listed below cannot be tested before ``ara::core::Initialize()``.
        The following scenario must be run multiple times with function listed below:

        ===========  ======================================================
        Scenario     FunctionName
        ===========  ======================================================
        Scenario 1   OpenFileReadWrite<int8_t>("File1")
        Scenario 2   OpenFileReadOnly("File1")
        Scenario 3   OpenFileWriteOnly(File1)
        Scenario 4   GetAllFileNames()
        Scenario 5   DeleteFile("File1")
        Scenario 6   FileExists("File1")
        Scenario 7   RecoverFile("File1")
        Scenario 8   ResetFile("File1")
        Scenario 9   GetCurrentFileSize("File1")
        Scenario 10  OpenFileReadWrite("File1", OpenMode::kAtTheBeginning)
        Scenario 11  OpenFileReadOnly("File1", OpenMode::kAtTheBeginning)
        Scenario 12  OpenFileWriteOnly("File1", OpenMode::kAtTheBeginning)
        ===========  ======================================================

        - {{param.Scenario}} ``fs->functionName`` is called with functionName = {{param.FunctionName}}

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation for key value storage API's" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Verify that ``fs->{{param.FunctionName}}`` aborts when called after Deinitialize

           **Description**

              Call ``{{param.FunctionName}}``

           **Expected Result**

              Function ``{{param.FunctionName}}`` aborts


      - Test Preparation for ReadAccessor API's: Create the manifest

        This "Scenario" handles the preparation that is identical for all other scenarios.

        #. Preparation

           **Description**

              Create manifest with following content:

              - KVS

                - Name: KeyValueStorage1

                   UpdateStrategy: KEEP_EXISTING

                   ============  ================  ==============
                   Name          Value             UpdateStrategy
                   ============  ================  ==============
                   Key1_i8       -127              KEEP_EXISTING
                   ============  ================  ==============

              - FS

                - Name: FileStorage1

                   UpdateStrategy: KEEP_EXISTING

                   =========  =======================================================  ==============
                   FileName   Initial content                                          UpdateStrategy
                   =========  =======================================================  ==============
                   File1       /opt/vrte/apps/BtAbort/per/initFiles/init1              OVERWRITE
                   =========  =======================================================  ==============

                   The initial content of the files "init1" shall be ``Initial content in file1``

           **Expected Result**

              Manifest exists

        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtAbort/var``

           **Expected Result**

              No data is stored for the application

        #. Create instance specifier

           **Description**

              Create the file storage instance specifier with the following function:

              -  ``insFs1 = InstanceSpecifier::Create("FileStorage1")``

           **Expected Result**

              Operation is successful

        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful

        #. Create file storage shared handle

            **Description**

              Create the required shared handle with the following function:

              -  ``fs = OpenFileStorage(insFs1)``

           **Expected Result**

              Operation is successful

        #. Create read accessor unique handle

            **Description**

              Create the required read accessor unique handle with the following function:

              -  ``fileReadAccessor = fs->OpenFileReadOnly("File1")``

           **Expected Result**

              Operation is successful

        #. Deinitialize

           **Description**

              Call ``ara::core::Deinitialize()``

           **Expected Result**

              Operation is successful


      - Test scenarios for ReadAccessor API's

        The following API's cannot be called without ara::core::Initialize() since valid read accessor unique handle is required to call the API's listed below. Hence the API listed below cannot be tested before ``ara::core::Initialize()``.
        The following scenario must be run multiple times with function listed below:

        ===========  =======================================
        Scenario     FunctionName
        ===========  =======================================
        Scenario 1   PeekChar()
        Scenario 2   PeekByte()
        Scenario 3   GetChar()
        Scenario 4   GetByte()
        Scenario 5   ReadText()
        Scenario 6   ReadText(5)
        Scenario 7   ReadBinary()
        Scenario 8   ReadBinary(5)
        Scenario 9   ReadLine('\n')
        Scenario 10  GetPosition()
        Scenario 11  SetPosition(4)
        Scenario 12  MovePosition(Origin::kBeginning, 5)
        Scenario 13  IsEof()
        Scenario 14  GetSize()
        ===========  =======================================

        - {{param.Scenario}} ``fileReadAccessor->functionName`` is called with functionName = {{param.FunctionName}}

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation for ReadAccessor API's" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Verify that ``fileReadAccessor->{{param.FunctionName}}`` aborts when called after Deinitialize

           **Description**

              Call ``{{param.FunctionName}}``

           **Expected Result**

              Function ``{{param.FunctionName}}`` aborts


      - Test Preparation for ReadWriteAccessor API's: Create the manifest

        This "Scenario" handles the preparation that is identical for all other scenarios.

        #. Preparation

           **Description**

              Create manifest with following content:

              - KVS

                - Name: KeyValueStorage1

                   UpdateStrategy: KEEP_EXISTING

                   ============  ================  ==============
                   Name          Value             UpdateStrategy
                   ============  ================  ==============
                   Key1_i8       -127              KEEP_EXISTING
                   ============  ================  ==============

              - FS

                - Name: FileStorage1

                   UpdateStrategy: KEEP_EXISTING

                   =========  =======================================================  ==============
                   FileName   Initial content                                          UpdateStrategy
                   =========  =======================================================  ==============
                   File1       /opt/vrte/apps/BtAbort/per/initFiles/init1              OVERWRITE
                   =========  =======================================================  ==============

                   The initial content of the files "init1" shall be ``Initial content in file1``

           **Expected Result**

              Manifest exists

        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtAbort/var``

           **Expected Result**

              No data is stored for the application

        #. Create instance specifier

           **Description**

              Create the file storage instance specifier with the following function:

              -  ``insFs1 = InstanceSpecifier::Create("FileStorage1")``

           **Expected Result**

              Operation is successful

        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful

        #. Create file storage shared handle

            **Description**

              Create the required shared handle with the following function:

              -  ``fs = OpenFileStorage(insFs1)``

           **Expected Result**

              Operation is successful

        #. Create read write accessor unique handle

            **Description**

              Create the required read write accessor unique handle with the following function:

              -  ``fileReadWriteAccessor = fs->OpenFileReadWrite("File1")``

           **Expected Result**

              Operation is successful

        #. Deinitialize

           **Description**

              Call ``ara::core::Deinitialize()``

           **Expected Result**

              Operation is successful


      - Test scenarios for ReadWriteAccessor API's

        The following API's cannot be called without ara::core::Initialize() since valid read write accessor unique handle is required to call the API's listed below. Hence the API listed below cannot be tested before ``ara::core::Initialize()``.
        The following scenario must be run multiple times with function listed below:

        ===========  ================================================
        Scenario     FunctionName
        ===========  ================================================
        Scenario 1   SyncToFile()
        Scenario 2   SetFileSize(10)
        Scenario 3   WriteText("test string")
        Scenario 4   WriteBinary(Span<Byte>(buffer, sizeof(buffer)))
        ===========  ================================================

        - {{param.Scenario}} ``fileReadWriteAccessor->functionName`` is called with functionName = {{param.FunctionName}}

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation for ReadWriteAccessor API's" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Verify that ``fileReadWriteAccessor->{{param.FunctionName}}`` aborts when called after Deinitialize

           **Description**

              Call ``{{param.FunctionName}}``

           **Expected Result**

              Function ``{{param.FunctionName}}`` aborts


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtAbort`` and execute ``run.sh``

         **Expected Result**

            - Execution of the binary 'BtAbort' with filter 'StandAlone' was successful
            - Execution of the binary 'BtAbort' with filter 'KVS' was successful
            - Execution of the binary 'BtAbort' with filter 'FS' was successful
            - Execution of the binary 'BtAbort' with filter 'ReadAccessor' was successful
            - Execution of the binary 'BtAbort' with filter 'ReadWriteAccessor' was successful
            - File ``BtAbort_StandAlone.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtAbort_KVS.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtAbort_FS.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtAbort_ReadAccessor.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtAbort_ReadWriteAccessor.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtAbort_StandAlone_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 10 tests.``
            - File ``BtAbort_KVS_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 9 tests.``
            - File ``BtAbort_FS_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 12 tests.``
            - File ``BtAbort_ReadAccessor_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 14 tests.``
            - File ``BtAbort_ReadWriteAccessor_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 4 tests.``
