.. test_spec:: BtGetByte
   :id: TS_BINARY_GET_BYTE
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00419, SWS_PER_00526, SWS_PER_00472, SB_LIB_RB_PER, PER_TPS_MANI_01019,
           PER_TPS_MANI_01020, PER_TPS_MANI_01067, PER_TPS_MANI_01150, PER_TPS_MANI_01139, PER_TPS_MANI_01140,
           PER_TPS_MANI_01149, PER_TPS_MANI_01142, PER_TPS_MANI_01206, PER_TPS_MANI_01322
   :satisfied_by: TR_BINARY_GET_BYTE
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test verifies that the ``GetByte()`` function behaves as expected.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``GetByte()`` called on an empty file
      - Scenario 2: ``GetByte()`` called at position 0
      - Scenario 3: ``GetByte()`` called at end of file position
      - Scenario 4: ``GetByte()`` called on a file with a single character content
      - Scenario 5: ``GetByte()`` called after moving position with ``SetPosition()``
      - Scenario 6: ``GetByte()`` called after moving position with ``MovePosition()``
      - Scenario 7: ``GetByte()`` is called on a file where there is a CRC mismatch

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

                   Path: ``/opt/vrte/apps/BtGetByte/var/fs1``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-only

                   ========  ============================================  ================
                   Filename  Initial content file path                     Initial content
                   ========  ============================================  ================
                   File1     /opt/vrte/apps/BtGetByte/per/initFiles/init1
                   File2     /opt/vrte/apps/BtGetByte/per/initFiles/init2  0123456789
                   File3     /opt/vrte/apps/BtGetByte/per/initFiles/init3  x
                   File4     /opt/vrte/apps/BtGetByte/per/initFiles/init4  Uncorrupted data
                   ========  ============================================  ================

                   The content of the initial files shall be written to the files in the test preparation before the manifest is installed.

           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtGetByte/var``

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


      - Scenario 1: ``GetByte()`` called on an empty file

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

        #. Call GetByte

           **Description**

              Call ``GetByte()``

           **Expected Result**

              Function returns error ``kIsEof``

        #. Check that the position has not advanced

           **Description**

              Call ``GetPosition()``

           **Expected Result**

              Function returns position ``0``


      - Scenario 2: ``GetByte()`` called at position 0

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

        #. Call GetByte

           **Description**

              Call ``GetByte()``

           **Expected Result**

              Function returns ara::core::Byte value ``0``

        #. Check that the position has advanced

           **Description**

              Call ``GetPosition()``

           **Expected Result**

              Function returns position ``1``


      - Scenario 3: ``GetByte()`` called at end of file position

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

        #. Call GetByte

           **Description**

              Call ``GetByte()``

           **Expected Result**

              Function returns error ``kIsEof``

        #. Check that the position has not advanced

           **Description**

              Call ``GetPosition()``

           **Expected Result**

              Function returns position ``10``


      - Scenario 4: ``GetByte()`` called on a file with a single character content

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File3" for read only

           **Description**

              Call ``OpenFileReadOnly(File3)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

        #. Call GetByte

           **Description**

              Call ``GetByte()``

           **Expected Result**

              Function returns ara::core::Byte value ``x``

        #. Check that the position has advanced

           **Description**

              Call ``GetPosition()``

           **Expected Result**

              Function returns position ``1``


      - Scenario 5: ``GetByte()`` called after moving position with ``SetPosition()``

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

        #. Call GetByte

           **Description**

              Call ``GetByte()``

           **Expected Result**

              Function returns ara::core::Byte value ``5``

        #. Check that the position has advanced

           **Description**

              Call ``GetPosition()``

           **Expected Result**

              Function returns position ``6``


      - Scenario 6: ``GetByte()`` called after moving position with ``MovePosition()``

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

        #. Call GetByte

           **Description**

              Call ``GetByte()``

           **Expected Result**

              Function returns ara::core::Byte value ``2``

        #. Check that the position has advanced

           **Description**

              Call ``GetPosition()``

           **Expected Result**

              Function returns position ``3``


      - Scenario 7: ``GetByte()`` is called on a file where there is a CRC mismatch

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File4" for read only

           **Description**

              Call ``OpenFileReadOnly(File4)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

        #. Corrupt "File4" by writing into it with non-ara::per functionality

           **Description**

              Write over the contents of "File4" to create a mismatch with CRC using a non-ara::per function

           **Expected Result**

              "File4" content is different to the original content

        #. Call GetByte

           **Description**

              Call ``GetByte()``

           **Expected Result**

              Function returns error ``kValidationFailed``

        #. Check that the position has not advanced

           **Description**

              Call ``GetPosition()``

           **Expected Result**

              Function returns position ``0``


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtGetByte`` and execute ``BtGetByte``

         **Expected Result**

            - Output: ``Execution of the binary './BtGetByte' with filter '*' was successful``
            - File ``BtGetByte.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtGetByte_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 7 tests.``
