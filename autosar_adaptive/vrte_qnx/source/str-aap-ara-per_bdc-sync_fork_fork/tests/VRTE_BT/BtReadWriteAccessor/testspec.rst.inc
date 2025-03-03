.. test_spec:: BtReadWriteAccessor
   :id: TS_BINARY_READ_WRITE_ACCESSOR
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00125, SWS_PER_00343, SWS_PER_00457, SWS_PER_00462, SWS_PER_00530, SB_LIB_RB_PER,
           PER_TPS_MANI_01020, PER_TPS_MANI_01067, PER_TPS_MANI_01150, PER_TPS_MANI_01149,
           PER_TPS_MANI_01142, PER_TPS_MANI_01205, PER_TPS_MANI_01321, PER_TPS_MANI_01322, PER_TPS_MANI_01139, PER_TPS_MANI_01140
   :satisfied_by: TR_BINARY_READ_WRITE_ACCESSOR
   :tags: test_req_based, test_interface, test_equi_class

   **Test Design**

      This test verifies that the ``ReadWriteAccessor()`` function behaves as expected

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: ``ReadWriteAccessor()`` default constructed
      - Scenario 2: ``ReadWriteAccessor()`` operator ``<<`` called on an empty file
      - Scenario 3: ``ReadWriteAccessor()`` operator ``<<`` called on file with pre-existing content
      - Scenario 4: ``ReadWriteAccessor()`` operator ``<<`` called to partially overwrite initial text
      - Scenario 5: ``ReadWriteAccessor()`` operator ``<<`` called to append to initial text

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

                   Path: ``/opt/vrte/apps/BtReadWriteAccessor/var/fs1``

                   UpdateStrategy: KEEP_EXISTING

                   Port type: Read-write

                   ========  ======================================================  ===================
                   Filename  Initial content file path                               Initial content
                   ========  ======================================================  ===================
                   File1     /opt/vrte/apps/BtReadWriteAccessor/per/initFiles/init1
                   File2     /opt/vrte/apps/BtReadWriteAccessor/per/initFiles/init2  0123456789
                   File3     /opt/vrte/apps/BtReadWriteAccessor/per/initFiles/init3  Partial overwrite
                   File4     /opt/vrte/apps/BtReadWriteAccessor/per/initFiles/init4  Append to this
                   ========  ======================================================  ===================

                   The content of the initial files shall be written to the files in the test preparation before the manifest is installed.

           **Expected Result**

              Manifest exists

        #. Delete application data

           **Description**

              Delete any data stored for the application by removing all content in the folder ``/opt/vrte/apps/BtReadWriteAccessor/var``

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


      - Scenario 1: ``ReadWriteAccessor()`` default constructed

        #. Check that ReadWriteAccessor can not be default constructed

           **Description**

              Call ``std::is_default_constructible<ReadWriteAccessor>()``

           **Expected Result**

              Function returns ``false``


      - Scenario 2: ``ReadWriteAccessor()`` operator ``<<`` called on an empty file

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File1" for read and write

           **Description**

              Call ``fs1->OpenFileReadWrite(File1)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call ReadWriteAccessor operator <<

           **Description**

              Call ``ReadWriteAccessor << "Some text to write"``

           **Expected Result**

              Insert operation is successful

        #. Close the file

           **Description**

              Close the file by taking the ``UniqueHandle`` out of scope

           **Expected Result**

              The buffer is flushed to storage

        #. Read "File1" and check the value is the same as what was written

           **Description**

              Read the file with non-ara::per functionality and compare the values

           **Expected Result**

              Read value is equal to the one written with ``WriteText()``


      - Scenario 3: ``ReadWriteAccessor()`` operator ``<<`` called on file with pre-existing content

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File2" for read and write

           **Description**

              Call ``fs1->OpenFileReadWrite(File2)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call ReadWriteAccessor operator <<

           **Description**

              Call ``ReadWriteAccessor << "Some text to write"``

           **Expected Result**

              Insert operation is successful

        #. Close the file

           **Description**

              Close the file by taking the ``UniqueHandle`` out of scope

           **Expected Result**

              The buffer is flushed to storage

        #. Read "File2" and check the value is the same as what was written

           **Description**

              Read the file with non-ara::per functionality and compare the values

           **Expected Result**

              Read value is equal to the one written with ``WriteText()``


      - Scenario 4: ``ReadWriteAccessor()`` operator ``<<`` called to partially overwrite initial text

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File3" for read and write

           **Description**

              Call ``fs1->OpenFileReadWrite(File3)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call SetPosition

           **Description**

              Call ``SetPosition(7)``

           **Expected Result**

              Function is successful

        #. Call ReadWriteAccessor operator <<

           **Description**

              Call ``ReadWriteAccessor << "ly overwritten content"``

           **Expected Result**

              Insert operation is successful

        #. Close the file

           **Description**

              Close the file by taking the ``UniqueHandle`` out of scope

           **Expected Result**

              The buffer is flushed to storage

        #. Read "File3" and check the value is as expected

           **Description**

              Read the file with non-ara::per functionality and compare the values

           **Expected Result**

              Read value is ``Partially overwritten content``


      - Scenario 5: ``ReadWriteAccessor()`` operator ``<<`` called to append to initial text

        #. Prepare test environment

           **Description**

              Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

           **Expected Result**

              Scenario was executed successfully

        #. Open "File4" for read and write

           **Description**

              Call ``fs1->OpenFileReadWrite(File4)``

           **Expected Result**

              Valid ``ReadWriteAccessor`` object is returned

        #. Call SetPosition

           **Description**

              Call ``SetPosition(14)``

           **Expected Result**

              Function is successful

        #. Call ReadWriteAccessor operator <<

           **Description**

              Call ``ReadWriteAccessor << " successfully"``

           **Expected Result**

              Insert operation is successful

        #. Close the file

           **Description**

              Close the file by taking the ``UniqueHandle`` out of scope

           **Expected Result**

              The buffer is flushed to storage

        #. Read "File4" and check the value is as expected

           **Description**

              Read the file with non-ara::per functionality and compare the values

           **Expected Result**

              Read value is ``Append to this successfully``


   **Test Execution**

      #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

            Change into the test folder ``/opt/vrte/VRTE_BT/BtReadWriteAccessor`` and execute ``BtReadWriteAccessor``

         **Expected Result**

            - Output: ``Execution of the binary './BtReadWriteAccessor' with filter '*' was successful``
            - File ``BtReadWriteAccessor.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``BtReadWriteAccessor_stdout.log`` was created and contains, amongst other lines, ``[  PASSED  ] 5 tests.``
