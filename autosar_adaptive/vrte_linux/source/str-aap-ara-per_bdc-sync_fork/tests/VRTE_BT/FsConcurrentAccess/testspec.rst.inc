.. test_spec:: fsConcurrentAccessQT
   :id: TS_BINARY_FS_CONCURRENT_ACCESS
   :tags: needs_rework
   :status: accepted
   :tests: SWS_PER_00110, SWS_PER_00111, SWS_PER_00112, SWS_PER_00309, SWS_PER_00337, SWS_PER_00338,
           SWS_PER_00375, SWS_PER_00376, SWS_PER_00377, SWS_PER_00407

   **Test Design**

      This test checks if concurrent access to the FS APIs is possible and has no impact on data integrity and program functionality.

      The following scenarios have been identified and will be tested:

      - Scenario 1: read/write operations on a file and recovery/reset of a file are mutually exclusive
      - Scenario 2: Concurrent creation and removal of files

      .. note::
         Several threads are required to test concurrent access the to FS.
         The exact behavior depends on many factors like scheduling policy, CPU utilization caused by programs running on the test device an so on.
         It is not possible to exactly predict the program behavior and construct the test script in order to test concurrency in a pre-defined way.

         For testing, several threads are running in parallel with the same priority.
         Preemptive scheduling (Round robin) will make sure that the tested functionality will be concurrently accessed.
         Tests cases shall be implemented in a way that they can run infinitely and duration is configurable.

      Used Methods to determine the test content:

      - Requirement based Test
      - Scenario testing


   **Test Details**

      - Scenario 1: Mutual exclusive access to FileStorage

         #. Preparation

            **Description**

               Create manifest file with the following settings:

               - FS

                  Redundancy: enabled

                  Redundancy handling: MoufOfN (M=2, N=3)

                  Path: ``/opt/vrte/share/demo/str-aap-ara-per/fs-concurrent/fs1``

                  UpdateStrategy: KEEP_EXISTING

                  ========  ====================================================  ==============
                  Filename                         Initial content                UpdateStrategy
                  ========  ====================================================  ==============
                  File1     /opt/vrte/share/demo/str-aap-ara-per/initFiles/file1  KEEP_EXISTING
                  ========  ====================================================  ==============

                  Initial file contains string "Initial Content" without line ending (File size = 15).

            **Expected Result**

               Manifest file is created


         #. Delete application data

            **Description**

               Delete any data stored for the application by removing all content in the folder ``/opt/vrte/share/demo/str-aap-ara-per/fs-concurrent``

            **Expected Result**

               No data is stored for the application


         #. Spawn threads

            **Description**

               Spawn ten threads. All threads are running at same priority. Each two threads are executing the same code.

            **Expected Result**

               All ten threads are running.


         #. Thread1 and Thread2 (Repeat until test is stopped)

            ===============================================================  ====================================================================
            Description                                                      Expected Result
            ===============================================================  ====================================================================
            Open the File1 using ``OpenFileWriteOnly(File1)``                Valid UniqueHandle to WriteAccessor or ``kResourceBusy`` is returned
            When WriteAccessor is valid. write string "live" into the file   Write operation was successful
            Close the file                                                   Close operation was successful
            ===============================================================  ====================================================================


         #. Thread3 and Thread4 (Repeat until test is stopped)

            ===============================================================  ====================================================================
            Description                                                      Expected Result
            ===============================================================  ====================================================================
            Call ``RecoverFile(File1)``                                      Recover operation was successful or ``kResourceBusy`` is returned
            ===============================================================  ====================================================================


         #. Thread5 and Thread6 (Repeat until test is stopped)

            ===============================================================  ====================================================================
            Description                                                      Expected Result
            ===============================================================  ====================================================================
            Call ``ResetFile(File1)``                                        Reset operation was successful or ``kResourceBusy`` is returned
            ===============================================================  ====================================================================


         #. Thread7 and Thread8 (Repeat until test is stopped)

            ===============================================================  ====================================================================
            Description                                                      Expected Result
            ===============================================================  ====================================================================
            Call ``GetCurrentFileSize(File1)``                               Returns file size in the range from 0 to 7
            ===============================================================  ====================================================================

            .. note::
               Results shall not be monotonic.


         #. Thread9 and Thread10 (Repeat until test is stopped):

            ===============================================================  ====================================================================
            Description                                                      Expected Result
            ===============================================================  ====================================================================
            Call ``OpenFileReadOnly(File1)``                                 Valid UniqueHandle to ReadAccessor or ``kResourceBusy`` is returned
            When ReadAccessor is valid, read content of the file             Read operation was successful and content of the file is either "initial" or "live"
            Close the file                                                   Close operation was successful
            ===============================================================  ====================================================================

            .. note::
               Results shall not be monotonic.


      - Scenario 2: Concurrent creation and removal of files

         #. Preparation

            **Description**

               Create manifest file with the following settings:

               - FS

                  Redundancy: enabled

                  Redundancy handling: MoufOfN (M=2, N=3)

                  Path: ``/opt/vrte/share/demo/str-aap-ara-per/fs-concurrent/fs1``

                  UpdateStrategy: KEEP_EXISTING

                  ========  ====================================================  ==============
                  Filename                         Initial content                UpdateStrategy
                  ========  ====================================================  ==============
                  File1     /opt/vrte/share/demo/str-aap-ara-per/initFiles/file1  KEEP_EXISTING
                  ========  ====================================================  ==============

                  Initial file is empty

            **Expected Result**

               Manifest file is created


         #. Delete application data

            **Description**

               Delete any data stored for the application by removing all content in the folder ``/opt/vrte/share/demo/str-aap-ara-per/fs-concurrent``

            **Expected Result**

               No data is stored for the application


         #. Spawn threads

            **Description**

               Spawn Thread1, Thread2 and  Thread3

            **Expected Result**

               All three threads are running


         #. Thread1 (Repeat until test is stopped)

            ===============================================================  ====================================================================
            Description                                                      Expected Result
            ===============================================================  ====================================================================
            Create empty file by calling ``OpenFileReadWrite(File1)``        Valid UniqueHandle to WriteAccessor or ``kResourceBusy`` is returned
            Close the file                                                   Close operation was successful
            ===============================================================  ====================================================================


         #. Thread2 (Repeat until test is stopped)

            ===============================================================  ====================================================================
            Description                                                      Expected Result
            ===============================================================  ====================================================================
            Check whether file exists by calling ``FileExists(File1)``       Function result valid result with values true or false
            If file exists call ``DeleteFile(File1)``                        Valid result indicating that file was deleted and folder ``/opt/vrte/share/demo/str-aap-ara-per/fs-concurrent/fs1`` is empty
            ===============================================================  ====================================================================

            .. note::
               Results shall not be monotonic.


         #. Thread3 (Repeat until test is stopped)

            ===============================================================  ====================================================================
            Description                                                      Expected Result
            ===============================================================  ====================================================================
            Call ``GetAllFileNames()``                                       Valid result with vector of size 0 or 1
            ===============================================================  ====================================================================

            .. note::
               Vector size shall not be monotonic.


   **Test Execution**

      #. **Description**

            <What shall be done in this step>

         **Expected Result**

            <What is the expected outcome>


      #. **Description**

            <What shall be done in this step>

         **Expected Result**

            <What is the expected outcome>
