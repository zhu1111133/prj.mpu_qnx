.. test_spec:: BtSetPosition
   :id: TS_BINARY_SET_POSITION
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00163, SWS_PER_00515, SWS_PER_00472, SB_LIB_RB_PER,
           PER_TPS_MANI_01020, PER_TPS_MANI_01067, PER_TPS_MANI_01150, PER_TPS_MANI_01206,
           PER_TPS_MANI_01149, PER_TPS_MANI_01142, PER_TPS_MANI_01205, PER_TPS_MANI_01321, PER_TPS_MANI_01322,
           PER_TPS_MANI_01139, PER_TPS_MANI_01140
   :satisfied_by: TR_BINARY_SET_POSITION
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``SetPosition(n)`` called on an empty file
      - Scenario 2: ``SetPosition(n)`` called with n set to the current position
      - Scenario 3: ``SetPosition(n)`` called with n equal to the file size
      - Scenario 4: ``SetPosition(n)`` called with n exceeding the file size
      - Scenario 5: ``SetPosition(n)`` move position to the middle of the file and read contents
      - Scenario 6: ``SetPosition(n)`` moved to a position, then moved back to the beginning for reading
      - Scenario 7: ``SetPosition(n)`` called with an invalid position then with a valid position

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

                   Path: ``/opt/vrte/apps/BtSetPosition/var/fs1``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-only

                   ========  ================================================  ===============
                   Filename  Initial content file path                         Initial content
                   ========  ================================================  ===============
                   File1     /opt/vrte/apps/BtSetPosition/per/initFiles/init1
                   File2     /opt/vrte/apps/BtSetPosition/per/initFiles/init2  0123456789
                   ========  ================================================  ===============

                   The content of the initial files shall be written to the files in the test preparation before the manifest is installed.


           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtSetPosition/var``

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


      - Scenario 1: ``SetPosition(n)`` called on an empty file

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

        #. Call SetPosition(n)

           **Description**

              Call ``SetPosition(1)``

           **Expected Result**

              Function returns error ``kInvalidPosition``


      - Scenario 2: ``SetPosition(n)`` called with n set to the current position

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

        #. Call SetPosition(n) at the current position

           **Description**

              Call ``SetPosition(0)``

           **Expected Result**

              Function is successful


      - Scenario 3: ``SetPosition(n)`` called with n equal to the file size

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

        #. Call SetPosition(n)

           **Description**

              Call ``SetPosition(10)``

           **Expected Result**

              Function is successful


      - Scenario 4: ``SetPosition(n)`` called with n exceeding the file size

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

        #. Call SetPosition(n)

           **Description**

              Call ``SetPosition(64)``

           **Expected Result**

              Function returns error ``kInvalidPosition``

        #. Check that position has not been modified

           **Description**

              Call ``GetPosition()``

           **Expected Result**

              Function returns ``0``


      - Scenario 5: ``SetPosition(n)`` move position to the middle of the file and read contents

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

        #. Call SetPosition(5) to move to the middle of the file

           **Description**

              Call ``SetPosition(5)``

           **Expected Result**

              Function is successful

        #. Check if file contents can still be read

           **Description**

              Call ``ReadText()``

           **Expected Result**

              Function returns an ara::core::String object containing ``67890``



      - Scenario 6: ``SetPosition(n)`` move position to the middle of the file, then move back to the beginning for reading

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

        #. Call SetPosition(5) to move to the middle of the file

           **Description**

              Call ``SetPosition(5)``

           **Expected Result**

              Function is successful

        #. Call SetPosition(0) to move to the beginning of the file

           **Description**

              Call ``SetPosition(0)``

           **Expected Result**

              Function is successful

        #. Check if file contents can still be read

           **Description**

              Call ``ReadText()``

           **Expected Result**

              Function returns an ara::core::String object containing ``1234567890``


      - Scenario 7: ``SetPosition(n)`` called with an invalid position then with a valid position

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

        #. Call SetPosition(n)

           **Description**

              Call ``SetPosition(64)``

           **Expected Result**

              Function returns error ``kInvalidPosition``

        #. Check that position has not been modified

           **Description**

              Call ``GetPosition()``

           **Expected Result**

              Function returns ``0``

        #. Call SetPosition(5) to move to the middle of the file

           **Description**

              Call ``SetPosition(5)``

           **Expected Result**

              Function is successful

        #. Check that position has been modified

           **Description**

              Call ``GetPosition()``

           **Expected Result**

              Function returns ``5``


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtSetPosition`` and execute ``BtSetPosition``

         **Expected Result**

            - Output: ``Execution of the binary './BtSetPosition' with filter '*' was successful``
            - File ``BtSetPosition.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtSetPosition_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 7 tests.``
