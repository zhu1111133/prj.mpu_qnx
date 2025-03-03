.. test_spec:: BtMovePosition
   :id: TS_BINARY_MOVE_POSITION
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00164, SWS_PER_00472, SWS_PER_00516, SB_LIB_RB_PER,
           PER_TPS_MANI_01019, PER_TPS_MANI_01020, PER_TPS_MANI_01067, PER_TPS_MANI_01139, PER_TPS_MANI_01140,
           PER_TPS_MANI_01150, PER_TPS_MANI_01149, PER_TPS_MANI_01142, PER_TPS_MANI_01205, PER_TPS_MANI_01206,
           PER_TPS_MANI_01321, PER_TPS_MANI_01322
   :satisfied_by: TR_BINARY_MOVE_POSITION
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test verifies that the ``MovePosition()`` function behaves as expected.

      In addition to ``MovePosition()``, the enum ``ara::per::Origin`` is also under test in this binary test.

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``MovePosition(x, n)`` called on an empty file
      - Scenario 2: ``MovePosition(x, n)`` called with x = kBeginning and n = 0
      - Scenario 3: ``MovePosition(x, n)`` called with x = kBeginning and n < 0
      - Scenario 4: ``MovePosition(x, n)`` called with x = kBeginning and n > 0 (and not exceeding file size)
      - Scenario 5: ``MovePosition(x, n)`` called with x = kBeginning and n > 0 (and equaling file size)
      - Scenario 6: ``MovePosition(x, n)`` called with x = kBeginning and n > 0 (and exceeding file size)
      - Scenario 7: ``MovePosition(x, n)`` called with x = kCurrent and n = 0
      - Scenario 8: ``MovePosition(x, n)`` called with x = kCurrent and n < 0 (and not exceeding distance to beginning of file)
      - Scenario 9: ``MovePosition(x, n)`` called with x = kCurrent and n < 0 (and equaling distance to beginning of file)
      - Scenario 10: ``MovePosition(x, n)`` called with x = kCurrent and n < 0 (and exceeding distance to beginning of file)
      - Scenario 11: ``MovePosition(x, n)`` called with x = kCurrent and n > 0 (and not exceeding distance to end of file)
      - Scenario 12: ``MovePosition(x, n)`` called with x = kCurrent and n > 0 (and equaling distance to end of file)
      - Scenario 13: ``MovePosition(x, n)`` called with x = kCurrent and n > 0 (and exceeding distance to end of file)
      - Scenario 14: ``MovePosition(x, n)`` called with x = kEnd and n = 0
      - Scenario 15: ``MovePosition(x, n)`` called with x = kEnd and n < 0 (and not exceeding file size)
      - Scenario 16: ``MovePosition(x, n)`` called with x = kEnd and n < 0 (and equaling file size)
      - Scenario 17: ``MovePosition(x, n)`` called with x = kEnd and n < 0 (and exceeding file size)
      - Scenario 18: ``MovePosition(x, n)`` called with x = kEnd and n > 0

      The content of the files to be read shall not be written using ara::per functionality to test the functions under test in isolation from other functionality.

      Used Methods to determine the test content:

      - Requirement based Test
      - Interface test
      - Scenario testing

      This test is written differently to the other tests, as all of the test scenarios are very similar in implementation. In order
      to reduce complexity and duplication, the test scenarios are executed as parameterised tests. The parameterised values are listed
      in the test scenario's description. These are then referenced in the text with ``{{param.<name>}}``.


   **Test Details**

      - Test Preparation: Create the manifest
        This "Scenario" handles the preparation that is identical for all other scenarios.

        #. Preparation

           **Description**

              Create manifest with following content:

              - FS

                - Name: FileStorage1

                   Path: ``/opt/vrte/apps/BtMovePosition/var/fs1``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-only

                   ========  =================================================  ===============
                   Filename  Initial content file path                          Initial content
                   ========  =================================================  ===============
                   File1     /opt/vrte/apps/BtMovePosition/per/initFiles/init1
                   File2     /opt/vrte/apps/BtMovePosition/per/initFiles/init2  0123456789
                   ========  =================================================  ===============

                   The content of the initial files shall be written to the files in the test preparation before the manifest is installed.


           **Expected Result**

              Manifest exists


        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtMovePosition/var``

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


      - Test scenarios

        The following scenario must be run multiple times with the given parameters:

        ===========  ========  ==========  ======  =============
        Scenario     FileName  Origin      Offset  ExpectSuccess
        ===========  ========  ==========  ======  =============
        Scenario 1   File1     kBeginning  5       false
        Scenario 2   File2     kBeginning  0       true
        Scenario 3   File2     kBeginning  -1      false
        Scenario 4   File2     kBeginning  5       true
        Scenario 5   File2     kBeginning  10      true
        Scenario 6   File2     kBeginning  15      false
        Scenario 7   File2     kCurrent    0       true
        Scenario 8   File2     kCurrent    -1      true
        Scenario 9   File2     kCurrent    -5      true
        Scenario 10  File2     kCurrent    -10     false
        Scenario 11  File2     kCurrent    1       true
        Scenario 12  File2     kCurrent    5       true
        Scenario 13  File2     kCurrent    10      false
        Scenario 14  File2     kEnd        0       true
        Scenario 15  File2     kEnd        -5      true
        Scenario 16  File2     kEnd        -10     true
        Scenario 17  File2     kEnd        -15     false
        Scenario 18  File2     kEnd        1       false
        ===========  ========  ==========  ======  =============

        - {{param.Scenario}} ``MovePosition(x, n)`` is called with x = {{param.Origin}} & n = {{param.Offset}}

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open File for read only

           **Description**

              Call ``OpenFileReadOnly({{param.FileName}})``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

        #. For test scenarios with {{param.Origin}} == kCurrent, set the current position to the middle of the file

           This is done so that we can test ``MovePosition()`` with both positive and negative offsets

           **Description**

              Call ``SetPosition(5)``

           **Expected Result**

              Valid ``ReadAccessor`` object is returned

         #. Call MovePosition

           **Description**

              Call ``ReadLine({{param.Origin}}, {{param.Offset}})``

           **Expected Result**

              {{param.ExpectSuccess}} == true: function is successful

              {{param.ExpectSuccess}} == false: function returns error kInvalidPosition


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtMovePosition`` and execute ``BtMovePosition``

         **Expected Result**

            - Output: ``Execution of the binary './BtMovePosition' with filter '*' was successful``
            - File ``BtMovePosition.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtMovePosition_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 18 tests.``
