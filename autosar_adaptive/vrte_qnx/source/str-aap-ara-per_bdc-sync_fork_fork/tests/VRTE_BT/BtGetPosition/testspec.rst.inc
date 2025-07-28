.. test_spec:: BtGetPosition
   :id: TS_BINARY_GET_POSITION
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00162, SWS_PER_00517, SB_LIB_RB_PER,
           PER_TPS_MANI_01019, PER_TPS_MANI_01020,
           PER_TPS_MANI_01067, PER_TPS_MANI_01150, PER_TPS_MANI_01149,
           PER_TPS_MANI_01142, PER_TPS_MANI_01205, PER_TPS_MANI_01206,
           PER_TPS_MANI_01321, PER_TPS_MANI_01322, PER_TPS_MANI_01139, PER_TPS_MANI_01140
   :satisfied_by: TR_BINARY_GET_POSITION
   :tags: test_req_based, test_interface, test_equi_class

   **Test Design**

      This test verifies that the ``GetPosition()`` function behaves as expected.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``GetPosition()`` called on an empty file
      - Scenario 2: ``GetPosition()`` called on file opened at position 0
      - Scenario 3: ``GetPosition()`` called at end of file position
      - Scenario 4: ``GetPosition()`` called after moving position with ``SetPosition()``
      - Scenario 5: ``GetPosition()`` called after moving position with ``MovePosition()``
      - Scenario 6: ``GetPosition()`` called after moving position to the beginning with ``MovePosition(Origin::kBeginning, 0)``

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

                   Path: ``/opt/vrte/apps/BtGetPosition/var/fs1``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-only

                   ========  ================================================  ===============
                   Filename  Initial content file path                         Initial content
                   ========  ================================================  ===============
                   File1     /opt/vrte/apps/BtGetPosition/per/initFiles/init1
                   File2     /opt/vrte/apps/BtGetPosition/per/initFiles/init2  0123456789
                   ========  ================================================  ===============

                   The content of the initial files shall be written to the files in the test preparation before the manifest is installed.


           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtGetPosition/var``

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


      - Scenario 1: ``GetPosition()`` called on an empty file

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

         #. Call GetPosition

           **Description**

              Call ``GetPosition()``

           **Expected Result**

              Function returns ``0``


      - Scenario 2: ``GetPosition()`` called on file opened at position 0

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

         #. Call GetPosition

           **Description**

              Call ``GetPosition()``

           **Expected Result**

              Function returns ``0``


      - Scenario 3: ``GetPosition()`` called at end of file position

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

        #. Move position to EOF

            .. note:: We have to use ReadText() to move the position because SetPosition() and MovePosition() do not allow moving to EOF

           **Description**

              Call ``ReadText(10)``

           **Expected Result**

              Function is successful

         #. Call GetPosition

           **Description**

              Call ``GetPosition()``

           **Expected Result**

              Function returns ``10``


      - Scenario 4: ``GetPosition()`` called after moving position with ``SetPosition()``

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

         #. Move position with ``SetPosition()``

           **Description**

              Call ``SetPosition(5)``

           **Expected Result**

              Function is successful

         #. Call GetPosition

           **Description**

              Call ``GetPosition()``

           **Expected Result**

              Function returns ``5``


      - Scenario 5: ``GetPosition()`` called after moving position with ``MovePosition()``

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

         #. Move position with ``MovePosition()``

           **Description**

              Call ``MovePosition(Origin::kBeginning, 2)``

           **Expected Result**

              Function is successful

         #. Call GetPosition

           **Description**

              Call ``GetPosition()``

           **Expected Result**

              Function returns ``2``


      - Scenario 6: ``GetPosition()`` called after moving position to the beginning with ``MovePosition(Origin::kBeginning, 0)``
    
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

         #. Call ``MovePosition()`` to move the cursor to the beginning

           **Description**

              Call ``MovePosition(Origin::kBeginning, 0)``

           **Expected Result**

              Function is successful

         #. Call GetPosition

           **Description**

              Call ``GetPosition()``

           **Expected Result**

              Function returns ``0``


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtGetPosition`` and execute ``BtGetPosition``

         **Expected Result**

            - Output: ``Execution of the binary './BtGetPosition' with filter '*' was successful``
            - File ``BtGetPosition.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtGetPosition_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 6 tests.``
