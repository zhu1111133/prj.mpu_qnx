.. test_spec:: WorkTransaction_Folder
   :id: TS_COMPONENT_WORK_TRANSACTION_FOLDER
   :status: accepted
   :tests: SC_PER_UTILS, SWS_AUTOSAR_PERSISTENCY_EXT_00006
   :satisfied_by: TR_COMPONENT_WORKTRANSACTION
   :tags: test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test checks if the WorkTransaction is working as expected (Protect a folder from data corruption on power-loss).

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: Start -> Modify -> Commit
      - Scenario 2: Start -> Modify -> Abort
      - Scenario 3: Start -> Modify -> Flush -> Modify -> Commit
      - Scenario 4: Start -> Modify -> Flush -> Modify -> Abort
      - Scenario 5: Start -> Modify -> Crash -> Start
      - Scenario 6: Start -> Modify -> Flush -> Crash -> Start
      - Scenario 7: Start -> Modify -> Crash -> RecoverFailed

      Used Methods to determine the test content:

      - Requirement based test
      - Interface test
      - Scenario testing

   **Test Details**

      Info: The folders in this test script uses absolute-path notation but it is also allowed to run the test in a subfolder.

      - Scenario 1: Start -> Modify -> Commit

        #. Initialize the testfolder

           **Description**

              Create the following folders:

              - ``/testFolder/``
              - ``/testFolder/dir1/``
              - ``/testFolder/dir2/``

              Create the files and fill them with data:

              - ``/testFolder/1`` with the content 1023 times ``'1'``
              - ``/testFolder/2`` with the content 1023 times ``'2'``
              - ``/testFolder/3`` with the content 1023 times ``'3'``
              - ``/testFolder/dir1/4`` with the content 1023 times ``'4'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'5'``
              - ``/testFolder/dir2/6`` with the content 1023 times ``'6'``

           **Expected Result**

              Files and folders have been created


        #. Start the transaction

           **Description**

              Create the transaction object: ``WorkTransaction transaction("/testFolder");``

              Start the transaction: ``transaction.Start();``

           **Expected Result**

              ``Start()`` returns ``true``


        #. Modify the testfolder

           **Description**

              Modify the content of the files:

              - ``/testFolder/2`` with the content 1023 times ``'3'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'6'``

              Create the files and fill them with data:

              - ``/testFolder/dir2/7`` with the content 1023 times ``'7'``
              - ``/testFolder/8`` with the content 1023 times ``'8'``

              Delete the files:

              - ``/testFolder/1``

           **Expected Result**

              Changes have been made


        #. Commit the transaction

           **Description**
              Commit the transaction: ``transaction.Commit();``

           **Expected Result**

              ``Commit()`` returns ``true``


        #. Check the contents of the testfolder

           **Description**

              Check the contents of the testfolder

           **Expected Result**

              The following files/folders exist with the mentioned content:

              - ``/testFolder/2`` with the content 1023 times ``'3'``
              - ``/testFolder/3`` with the content 1023 times ``'3'``
              - ``/testFolder/8`` with the content 1023 times ``'8'``
              - ``/testFolder/dir1/4`` with the content 1023 times ``'4'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'6'``
              - ``/testFolder/dir2/6`` with the content 1023 times ``'6'``
              - ``/testFolder/dir2/7`` with the content 1023 times ``'7'``

              ``/testFolder/1`` does not exist


      - Scenario 2: Start -> Modify -> Abort

        #. Initialize the testfolder

           **Description**

              Create the following folders:

              - ``/testFolder/``
              - ``/testFolder/dir1/``
              - ``/testFolder/dir2/``

              Create the files and fill them with data:

              - ``/testFolder/1`` with the content 1023 times ``'1'``
              - ``/testFolder/2`` with the content 1023 times ``'2'``
              - ``/testFolder/3`` with the content 1023 times ``'3'``
              - ``/testFolder/dir1/4`` with the content 1023 times ``'4'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'5'``
              - ``/testFolder/dir2/6`` with the content 1023 times ``'6'``

           **Expected Result**

              Files and folders have been created


        #. Start the transaction

           **Description**

              Create the transaction object: ``WorkTransaction transaction("/testFolder");``

              Start the transaction: ``transaction.Start();``

           **Expected Result**

              ``Start()`` returns ``true``


        #. Modify the testfolder

           **Description**

              Modify the content of the files:

              - ``/testFolder/2`` with the content 1023 times ``'3'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'6'``

              Create the files and fill them with data:

              - ``/testFolder/dir2/7`` with the content 1023 times ``'7'``
              - ``/testFolder/8`` with the content 1023 times ``'8'``

              Delete the files:

              - ``/testFolder/1``

           **Expected Result**

              Changes have been made


        #. Abort the transaction

           **Description**

              Do a rollback of the transaction: ``transaction.Rollback();``

           **Expected Result**

              ``Rollback()`` returns ``true``


        #. Check the contents of the testfolder

           **Description**

              Check the contents of the testfolder

           **Expected Result**

              The following files/folders exist with the mentioned content (= no modification to the initial content):

              - ``/testFolder/1`` with the content 1023 times ``'1'``
              - ``/testFolder/2`` with the content 1023 times ``'2'``
              - ``/testFolder/3`` with the content 1023 times ``'3'``
              - ``/testFolder/dir1/4`` with the content 1023 times ``'4'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'5'``
              - ``/testFolder/dir2/6`` with the content 1023 times ``'6'``


      - Scenario 3: Start -> Modify -> Flush -> Modify -> Commit

        #. Initialize the testfolder

           **Description**

              Create the following folders:

              - ``/testFolder/``
              - ``/testFolder/dir1/``
              - ``/testFolder/dir2/``

              Create the files and fill them with data:

              - ``/testFolder/1`` with the content 1023 times ``'1'``
              - ``/testFolder/2`` with the content 1023 times ``'2'``
              - ``/testFolder/3`` with the content 1023 times ``'3'``
              - ``/testFolder/dir1/4`` with the content 1023 times ``'4'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'5'``
              - ``/testFolder/dir2/6`` with the content 1023 times ``'6'``

           **Expected Result**

              Files and folders have been created


        #. Start the transaction

           **Description**

              Create the transaction object: ``WorkTransaction transaction("/testFolder");``

              Start the transaction: ``transaction.Start();``

           **Expected Result**

              ``Start()`` returns ``true``


        #. Modify the testfolder

           **Description**

              Modify the content of the files:

              - ``/testFolder/2`` with the content 1023 times ``'3'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'6'``

              Create the files and fill them with data:

              - ``/testFolder/dir2/7`` with the content 1023 times ``'7'``
              - ``/testFolder/8`` with the content 1023 times ``'8'``

              Delete the files:

              - ``/testFolder/1``

           **Expected Result**

              Changes have been made


        #. Flush the transaction

           **Description**

              Flush the transaction: ``transaction.Flush();``

           **Expected Result**

              ``Flush()`` returns ``true``


        #. Check the contents of the testfolder

           **Description**

              Check the contents of the testfolder

           **Expected Result**

              The following files/folders exist with the mentioned content:

              - ``/testFolder/2`` with the content 1023 times ``'3'``
              - ``/testFolder/3`` with the content 1023 times ``'3'``
              - ``/testFolder/8`` with the content 1023 times ``'8'``
              - ``/testFolder/dir1/4`` with the content 1023 times ``'4'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'6'``
              - ``/testFolder/dir2/6`` with the content 1023 times ``'6'``
              - ``/testFolder/dir2/7`` with the content 1023 times ``'7'``

              ``/testFolder/1`` does not exist


        #. Modify the testfolder

           **Description**

              Modify the content of the files:

              - ``/testFolder/3`` with the content 1023 times ``'4'``

              Create the files and fill them with data:

              - ``/testFolder/dir2/A`` with the content 1023 times ``'A'``
              - ``/testFolder/9`` with the content 1023 times ``'9'``

           **Expected Result**

              Changes have been made


        #. Commit the transaction

           **Description**

              Commit the transaction: ``transaction.Commit();``

           **Expected Result**

              ``Commit()`` returns ``true``


        #. Check the contents of the testfolder

           **Description**

              Check the contents of the testfolder

           **Expected Result**

              The following files/folders exist with the mentioned content:

              - ``/testFolder/2`` with the content 1023 times ``'3'``
              - ``/testFolder/3`` with the content 1023 times ``'4'``
              - ``/testFolder/8`` with the content 1023 times ``'8'``
              - ``/testFolder/9`` with the content 1023 times ``'9'``
              - ``/testFolder/dir1/4`` with the content 1023 times ``'4'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'6'``
              - ``/testFolder/dir2/6`` with the content 1023 times ``'6'``
              - ``/testFolder/dir2/7`` with the content 1023 times ``'7'``
              - ``/testFolder/dir2/A`` with the content 1023 times ``'A'``

              ``/testFolder/1`` does not exist


      - Scenario 4: Start -> Modify -> Flush -> Modify -> Abort

        #. Initialize the testfolder

           **Description**

              Create the following folders:

              - ``/testFolder/``
              - ``/testFolder/dir1/``
              - ``/testFolder/dir2/``

              Create the files and fill them with data:

              - ``/testFolder/1`` with the content 1023 times ``'1'``
              - ``/testFolder/2`` with the content 1023 times ``'2'``
              - ``/testFolder/3`` with the content 1023 times ``'3'``
              - ``/testFolder/dir1/4`` with the content 1023 times ``'4'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'5'``
              - ``/testFolder/dir2/6`` with the content 1023 times ``'6'``

           **Expected Result**

              Files and folders have been created


        #. Start the transaction

           **Description**

              Create the transaction object: ``WorkTransaction transaction("/testFolder");``

              Start the transaction: ``transaction.Start();``

           **Expected Result**

              ``Start()`` returns ``true``


        #. Modify the testfolder

           **Description**

              Modify the content of the files:

              - ``/testFolder/2`` with the content 1023 times ``'3'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'6'``

              Create the files and fill them with data:

              - ``/testFolder/dir2/7 with the content 1023 times ``'7'``
              - ``/testFolder/8 with the content 1023 times ``'8'``

              Delete the files:

              - ``/testFolder/1``

           **Expected Result**

              Changes have been made


        #. Flush the transaction

           **Description**

              Flush the transaction: ``transaction.Flush();``

           **Expected Result**

              ``Flush()`` returns ``true``


        #. Check the contents of the testfolder

           **Description**

              Check the contents of the testfolder

           **Expected Result**

              The following files/folders exist with the mentioned content:

              - ``/testFolder/2`` with the content 1023 times ``'3'``
              - ``/testFolder/3`` with the content 1023 times ``'3'``
              - ``/testFolder/8`` with the content 1023 times ``'8'``
              - ``/testFolder/dir1/4`` with the content 1023 times ``'4'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'6'``
              - ``/testFolder/dir2/6`` with the content 1023 times ``'6'``
              - ``/testFolder/dir2/7`` with the content 1023 times ``'7'``

              ``/testFolder/1`` does not exist


        #. Modify the testfolder

           **Description**

              Modify the content of the files:

                 ``/testFolder/3`` with the content 1023 times ``'4'``

              Create the files and fill them with data:

                 ``/testFolder/dir2/A`` with the content 1023 times ``'A'``
                 ``/testFolder/9`` with the content 1023 times ``'9'``

           **Expected Result**

              Changes have been made


        #. Abort the transaction

           **Description**

              Do a rollback of the transaction: ``transaction.Rollback();``

           **Expected Result**

              ``Rollback()`` returns ``true``


        #. Check the contents of the testfolder

           **Description**

              Check the contents of the testfolder

           **Expected Result**

              The following files/folders exist with the mentioned content (contents shall be the same as after Flush()):

              - ``/testFolder/2`` with the content 1023 times ``'3'``
              - ``/testFolder/3`` with the content 1023 times ``'3'``
              - ``/testFolder/8`` with the content 1023 times ``'8'``
              - ``/testFolder/dir1/4`` with the content 1023 times ``'4'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'6'``
              - ``/testFolder/dir2/6`` with the content 1023 times ``'6'``
              - ``/testFolder/dir2/7`` with the content 1023 times ``'7'``

              ``/testFolder/1`` does not exist


      - Scenario 5: Start -> Modify -> Crash -> Start

        #. Initialize the testfolder

           **Description**

              Create the following folders:

              - ``/testFolder/``
              - ``/testFolder/dir1/``
              - ``/testFolder/dir2/``

              Create the files and fill them with data:

              - ``/testFolder/1`` with the content 1023 times ``'1'``
              - ``/testFolder/2`` with the content 1023 times ``'2'``
              - ``/testFolder/3`` with the content 1023 times ``'3'``
              - ``/testFolder/dir1/4`` with the content 1023 times ``'4'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'5'``
              - ``/testFolder/dir2/6`` with the content 1023 times ``'6'``

           **Expected Result**

              Files and folders have been created


        #. Start the transaction

           **Description**

              Create the transaction object: ``WorkTransaction transaction("/testFolder");``

              Start the transaction: ``transaction.Start();``

           **Expected Result**

              ``Start()`` returns ``true``


        #. Modify the testfolder

           **Description**

              Modify the content of the files:

              - ``/testFolder/2`` with the content 1023 times ``'3'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'6'``

              Create the files and fill them with data:

              - ``/testFolder/dir2/7`` with the content 1023 times ``'7'``
              - ``/testFolder/8`` with the content 1023 times ``'8'``

              Delete the files:

              - ``/testFolder/1``

           **Expected Result**

              Changes have been made


        #. Crash the test application

           **Description**

              Crash the test application to break the transaction. (Can be done by sending a SIGKILL/SIGTERM from internal (raise) or external, or by accessing a nullptr)

           **Expected Result**

              Application is terminated


        #. Start the transaction

           **Description**

              Create the transaction object: ``WorkTransaction transaction("/testFolder");``

              Start the transaction: ``transaction.Start();``

              *Background:* ``Start()`` shall detect the exisiting transaction and do a rollback.

           **Expected Result**

              ``Start()`` returns ``true``


        #. Check the contents of the testfolder

           **Description**

              Check the contents of the testfolder

           **Expected Result**

              The following files/folders exist with the mentioned content (= no modification to the initial content):

              - ``/testFolder/1`` with the content 1023 times ``'1'``
              - ``/testFolder/2`` with the content 1023 times ``'2'``
              - ``/testFolder/3`` with the content 1023 times ``'3'``
              - ``/testFolder/dir1/4`` with the content 1023 times ``'4'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'5'``
              - ``/testFolder/dir2/6`` with the content 1023 times ``'6'``


      - Scenario 6: Start -> Modify -> Flush -> Crash -> Start

        #. Initialize the testfolder

           **Description**

              Create the following folders:

              - ``/testFolder/``
              - ``/testFolder/dir1/``
              - ``/testFolder/dir2/``

              Create the files and fill them with data:

              - ``/testFolder/1`` with the content 1023 times ``'1'``
              - ``/testFolder/2`` with the content 1023 times ``'2'``
              - ``/testFolder/3`` with the content 1023 times ``'3'``
              - ``/testFolder/dir1/4`` with the content 1023 times ``'4'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'5'``
              - ``/testFolder/dir2/6`` with the content 1023 times ``'6'``

           **Expected Result**

              Files and folders have been created


        #. Start the transaction

           **Description**

              Create the transaction object: ``WorkTransaction transaction("/testFolder");``

              Start the transaction: ``transaction.Start();``

           **Expected Result**

              ``Start()`` returns ``true``


        #. Modify the testfolder

           **Description**

              Modify the content of the files:

              - ``/testFolder/2`` with the content 1023 times ``'3'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'6'``

              Create the files and fill them with data:

              - ``/testFolder/dir2/7`` with the content 1023 times ``'7'``
              - ``/testFolder/8`` with the content 1023 times ``'8'``

              Delete the files:

              - ``/testFolder/1``

           **Expected Result**

              Changes have been made


        #. Flush the transaction

           **Description**

              Flush the transaction: ``transaction.Flush();``


           **Expected Result**

              ``Flush()`` returns ``true``


        #. Crash the test application

           **Description**

              Crash the test application to break the transaction. (Can be done by sending a SIGKILL/SIGTERM from internal (raise) or external, or by accessing a nullptr)

           **Expected Result**

              Application is terminated


        #. Start the transaction

           **Description**

              Create the transaction object: ``WorkTransaction transaction("/testFolder");``

              Start the transaction: ``transaction.Start();``

           **Expected Result**

              ``Start()`` returns ``true``


        #. Check the contents of the testfolder

           **Description**

              Check the contents of the testfolder

           **Expected Result**

              The following files/folders exist with the mentioned content (Start() did not do any modification to the folder):

              - ``/testFolder/2`` with the content 1023 times ``'3'``
              - ``/testFolder/3`` with the content 1023 times ``'3'``
              - ``/testFolder/8`` with the content 1023 times ``'8'``
              - ``/testFolder/dir1/4`` with the content 1023 times ``'4'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'6'``
              - ``/testFolder/dir2/6`` with the content 1023 times ``'6'``
              - ``/testFolder/dir2/7`` with the content 1023 times ``'7'``

              ``/testFolder/1`` does not exist


      - Scenario 7: Start -> Modify -> Crash -> RecoverFailed

        #. Initialize the testfolder

           **Description**

              Create the following folders:

              - ``/testFolder/``
              - ``/testFolder/dir1/``
              - ``/testFolder/dir2/``

              Create the files and fill them with data:

              - ``/testFolder/1`` with the content 1023 times ``'1'``
              - ``/testFolder/2`` with the content 1023 times ``'2'``
              - ``/testFolder/3`` with the content 1023 times ``'3'``
              - ``/testFolder/dir1/4`` with the content 1023 times ``'4'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'5'``
              - ``/testFolder/dir2/6`` with the content 1023 times ``'6'``

           **Expected Result**

              Files and folders have been created


        #. Call RecoverFailed()

           **Description**

              Create the transaction object: ``WorkTransaction transaction("/testFolder");``

              Try to recover a failed transaction (none exists!) with ``transaction.RecoverFailed()``

           **Expected Result**

              ``RecoverFailed()`` returns ``true``


        #. Check the contents of the testfolder

           **Description**

              Check the contents of the testfolder

           **Expected Result**

              The following files/folders exist with the mentioned content (= no modification to the initial content):

              - ``/testFolder/1`` with the content 1023 times ``'1'``
              - ``/testFolder/2`` with the content 1023 times ``'2'``
              - ``/testFolder/3`` with the content 1023 times ``'3'``
              - ``/testFolder/dir1/4`` with the content 1023 times ``'4'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'5'``
              - ``/testFolder/dir2/6`` with the content 1023 times ``'6'``


        #. Start the transaction

           **Description**

              Start the transaction: ``transaction.Start();``

           **Expected Result**

              ``Start()`` returns ``true``


        #. Modify the testfolder

           **Description**

              Modify the content of the files:

              - ``/testFolder/2`` with the content 1023 times ``'3'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'6'``

              Create the files and fill them with data:

              - ``/testFolder/dir2/7`` with the content 1023 times ``'7'``
              - ``/testFolder/8`` with the content 1023 times ``'8'``

              Delete the files:

              - ``/testFolder/1``

           **Expected Result**

              Changes have been made


        #. Crash the test application

           **Description**

              Crash the test application to break the transaction. (Can be done by sending a SIGKILL/SIGTERM from internal (raise) or external, or by accessing a nullptr)

           **Expected Result**

              Application is terminated


        #. Call RecoverFailed()

           **Description**

              Create the transaction object: ``WorkTransaction transaction("/testFolder");``

              Try to recover the failed transaction with ``transaction.RecoverFailed()``

           **Expected Result**

              ``RecoverFailed()`` returns ``true``


        #. Check the contents of the testfolder

           **Description**

              Check the contents of the testfolder

           **Expected Result**

              The following files/folders exist with the mentioned content (= no modification to the initial content):

              - ``/testFolder/1`` with the content 1023 times ``'1'``
              - ``/testFolder/2`` with the content 1023 times ``'2'``
              - ``/testFolder/3`` with the content 1023 times ``'3'``
              - ``/testFolder/dir1/4`` with the content 1023 times ``'4'``
              - ``/testFolder/dir1/5`` with the content 1023 times ``'5'``
              - ``/testFolder/dir2/6`` with the content 1023 times ``'6'``


   **Test Execution**

      #. **Description**

            Create folder ``/test/sct/WorkTransaction`` on the target.

         **Expected Result**

            Folder exists on target.


      #. **Description**

            Copy the helper script from ``tests/VRTE_CT/WorkTransaction/run.sh`` to ``/test/sct/WorkTransaction`` on the target.

         **Expected Result**

            Script available on the target.


      #. **Description**

            Copy the test binary from ``_build_qnx_x86_64/tests/VRTE_CT/WorkTransaction/WorkTransaction`` to ``/test/sct/WorkTransaction`` on the target.

         **Expected Result**

            Binary is available on the target.


      #. **Description**

            Login to the target and change to ``/test/sct/WorkTransaction``.

         **Expected Result**

            Shell is open and current folder is ``/test/sct/WorkTransaction``. ls shows the script and the binary.


      #. **Description**

            Execute the script ``./run.sh``.

         **Expected Result**

            Script is running and outputs multiple lines and the last line is:

            .. code::

               All tests were executed successfully!


      #. **Description**

            Check that ``test1`` was executed successfully.

            Detailed information of the tested Use Case can be found in Scenario 1.

         **Expected Result**

            Output of the script executed in Step 5 contains:

            .. code::

               ================
               Running Folder::Usecase1
               Step: Initialize [OK]
               Step: Transaction: Start [OK]
               Step: Modify data [OK]
               Step: Transaction: Commit [OK]
               Step: Check data [OK]
               ================
               Folder::Usecase1 [SUCCESS]


      #. **Description**

            Check that ``test2`` was executed successfully.

            Detailed information of the tested Use Case can be found in Scenario 2.

         **Expected Result**

            Output of the script executed in Step 5 contains:

            .. code::

               ================
               Running Folder::Usecase2
               Step: Initialize [OK]
               Step: Transaction: Start [OK]
               Step: Modify data [OK]
               Step: Transaction: Rollback [OK]
               Step: Check data is unmodified [OK]
               ================
               Folder::Usecase2 [SUCCESS]


      #. **Description**

            Check that ``test3`` was executed successfully.

            Detailed information of the tested Use Case can be found in Scenario 3.

         **Expected Result**

            Output of the script executed in Step 5 contains:

            .. code::

               ================
               Running Folder::Usecase3
               Step: Initialize [OK]
               Step: Transaction: Start [OK]
               Step: Modify data [OK]
               Step: Transaction: Flush [OK]
               Step: Check that data was persisted correctly [OK]
               Step: Modify data [OK]
               Step: Transaction: Commit [OK]
               Step: Check data is modified [OK]
               ================
               Folder::Usecase3 [SUCCESS]


      #. **Description**

            Check that ``test4`` was executed successfully.

            Detailed information of the tested Use Case can be found in Scenario 4.

         **Expected Result**

            Output of the script executed in Step 5 contains:

            .. code::

               ================
               Running Folder::Usecase4
               Step: Initialize [OK]
               Step: Transaction: Start [OK]
               Step: Modify data [OK]
               Step: Transaction: Flush [OK]
               Step: Check that data was persisted correctly [OK]
               Step: Modify data [OK]
               Step: Transaction: Rollback [OK]
               Step: Check data is same as after first modification [OK]
               ================
               Folder::Usecase4 [SUCCESS]


      #. **Description**

            Check that ``test6`` was executed successfully.

            Detailed information of the tested Use Case can be found in Scenario 5.

         **Expected Result**

            Output of the script executed in Step 5 contains:

            .. code::

               ================
               Running Folder::Usecase5a
               Step: Initialize [OK]
               Step: Transaction: Start [OK]
               Step: Modify data [OK]
               Step: Crashing the application - please run again with 'test5b' ... Terminated
               ================
               Running Folder::Usecase5b
               Step: Transaction: Start [OK]
               Step: Check data unmodified [OK]
               ================
               Folder::Usecase5b [SUCCESS]
               ================


      #. **Description**

            Check that ``test6`` was executed successfully.

            Detailed information of the tested Use Case can be found in Scenario 6.

         **Expected Result**

            Output of the script executed in Step 5 contains:

            .. code::

               ================
               Running Folder::Usecase6a
               Step: Initialize [OK]
               Step: Transaction: Start [OK]
               Step: Modify data [OK]
               Step: Transaction: Flush [OK]
               Step: Crashing the application - please run again with 'test6b' ... Terminated
               ================
               Running Folder::Usecase6b
               Step: Transaction: Start [OK]
               Step: Check data is modified [OK]
               ================
               Folder::Usecase6b [SUCCESS]


      #. **Description**

            Check that ``test7`` was executed successfully.

            Detailed information of the tested Use Case can be found in Scenario 7.

         **Expected Result**

            Output of the script executed in Step 5 contains:

            .. code::

               ================
               Running Folder::Usecase7a
               Step: Initialize [OK]
               Step: Transaction: RecoverFailed [OK]
               Step: Check data unmodified [OK]
               Step: Transaction: Start [OK]
               Step: Modify data [OK]
               Step: Crashing the application - please run again with 'test7b' ... Terminated
               ================
               Running Folder::Usecase7b
               Step: Transaction: RecoverFailed [OK]
               Step: Check data unmodified [OK]
               ================
               Folder::Usecase7b  [SUCCESS]
