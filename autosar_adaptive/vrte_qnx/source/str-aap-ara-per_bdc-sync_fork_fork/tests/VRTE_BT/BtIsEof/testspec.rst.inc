.. test_spec:: BtIsEof
   :id: TS_BINARY_IS_EOF
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00107, SWS_PER_00518, SB_LIB_RB_PER,
           PER_TPS_MANI_01019, PER_TPS_MANI_01020, PER_TPS_MANI_01067, PER_TPS_MANI_01139, PER_TPS_MANI_01140,
           PER_TPS_MANI_01150, PER_TPS_MANI_01149, PER_TPS_MANI_01142, PER_TPS_MANI_01205, PER_TPS_MANI_01206,
           PER_TPS_MANI_01321, PER_TPS_MANI_01322
   :satisfied_by: TR_BINARY_IS_EOF
   :tags: test_req_based, test_interface, test_equi_class

   **Test Design**

      This test verifies that the ``IsEof()`` function behaves as expected.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``IsEof()`` called on an empty file
      - Scenario 2: ``IsEof()`` called on file opened at position 0
      - Scenario 3: ``IsEof()`` called after trying to read past EOF
      - Scenario 4: ``IsEof()`` called at end of file position, before trying to read past EOF

      The content of the files to be read shall not be written using ara::per functionality to test the functions under test in isolation from other functionality.

      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing


   **Test Details**

      - Test Preparation: Create the manifest
        This "Scenario" handles the preparation that is identical for all other scenarios.

        #. Preparation

           **Description**

              Create manifest with following content:

              - FS

                - Name: FileStorage1

                   Path: ``/opt/vrte/apps/BtIsEof/var/fs1``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-only

                   ========  ==========================================  ===============
                   Filename  Initial content file path                   Initial content
                   ========  ==========================================  ===============
                   File1     /opt/vrte/apps/BtIsEof/per/initFiles/init1
                   File2     /opt/vrte/apps/BtIsEof/per/initFiles/init2  0123456789
                   ========  ==========================================  ===============

                   The content of the initial files shall be written to the files in the test preparation before the manifest is installed.

           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtIsEof/var``

           **Expected Result**

              No data is stored for the application


        #. Initialize

           **Description**

              Call ``ara::core::Initialize()``

           **Expected Result**

              Operation is successful


        #. Create instance specifier

           **Description**

              Create the required instance specifier with the following function:

              -  ``insFs1 = InstanceSpecifier::Create("FileStorage1")``

           **Expected Result**

              Function is successful


        #. Open FileStorage (Install manifest)

           **Description**

              Open the FileStorage with the following function:

              ``fs1 = OpenFileStorage(insFs1)``

           **Expected Result**

              Function is successful


      - Scenario 1: ``IsEof()`` called on an empty file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File1" for read only

           **Description**

              Call ``OpenFileReadOnly(File1)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

        #. Call IsEof

           **Description**

              Call ``IsEof()``

           **Expected Result**

              Function returns ``true``


      - Scenario 2: ``IsEof()`` called on file opened at position 0

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File2" for read only at the beginning of the file

           **Description**

              Call ``OpenFileReadOnly(File2, OpenMode::kAtTheBeginning)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

        #. Call IsEof

           **Description**

              Call ``IsEof()``

           **Expected Result**

              Function returns ``false``


      - Scenario 3: ``IsEof()`` called after trying to read past EOF

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File2" for read only

           **Description**

              Call ``OpenFileReadOnly(File2)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

        #. Call ReadText() to try to read past EOF, triggering a failed read call

            .. note:: We have to use ReadText() to move the position because SetPosition() and MovePosition() do not allow moving to EOF

           **Description**

              Call ``ReadText()``

           **Expected Result**

              Function is successful

        #. Call IsEof

           **Description**

              Call ``IsEof()``

           **Expected Result**

              Function returns ``true``


      - Scenario 4: ``IsEof()`` called at end of file position, before trying to read past EOF

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File2" for read only

           **Description**

              Call ``OpenFileReadOnly(File2)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

        #. Call ReadText(10) to move the position to EOF

            .. note:: We have to use ReadText(n) to move the position because SetPosition() and MovePosition() do not allow moving to EOF

           **Description**

              Call ``ReadText(10)``

           **Expected Result**

              Function is successful

        #. Call IsEof

           **Description**

              Call ``IsEof()``

           **Expected Result**

              Function returns ``true``

   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtIsEof`` and execute ``BtIsEof``

         **Expected Result**

            - Output: ``Execution of the binary './BtIsEof' with filter '*' was successful``
            - File ``BtIsEof.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtIsEof_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 3 tests.``
