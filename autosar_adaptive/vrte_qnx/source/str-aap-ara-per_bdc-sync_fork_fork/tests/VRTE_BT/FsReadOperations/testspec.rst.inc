.. test_spec:: FsReadOperations
   :id: TS_BINARY_FS_READ_OPERATIONS
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00420, SWS_PER_00163, SWS_PER_00164, SWS_PER_00165, SWS_PER_00421, SWS_PER_00422
   :satisfied_by: TR_BINARY_FS_READ_OPERATIONS
   :tags: needs_rework, test_req_based, test_interface, test_equi_class

   **Test Design**

      This test checks if the Read operations of FileStorage is working as specified.

      The following scenarios have been identified and will be tested:

      - Scenario 1: ``ReadText()``    is called on a Empty File
      - Scenario 2: ``ReadText()``    is called on a File with multiple lines
      - Scenario 3: ``ReadText()``    is called on a File with Valid Data
      - Scenario 4: ``ReadText(n)``   is called on a File where n doesn't exceed the file size
      - Scenario 5: ``ReadText(n)``   is called on a File where n exceeds the file size
      - Scenario 6: ``ReadBinary()``  is called on a File with Valid Data
      - Scenario 7: ``ReadBinary(n)`` is called on a File where n doesn't exceed the file size
      - Scenario 8: ``ReadBinary(n)`` is called on a File where n exceeds the file size
      - Scenario 9: Read/Modify/Write/Verify without reopening file
      - Scenario 10: ``ReadBinary()`` is called on a file which contains line end characters

      Used Methods to determine the test content:

      - Requirement based test
      - Interface test
      - Scenario testing


   **Test Details**

      - Test Preparation: Create the manifest
         This "Scenario" handles the preparation that is identical for all other scenarios.

         #. Preparation

            **Description**

               Create manifest with following content

               - AppDesign

                  - FS

                     Name: FS_R_Port1

                     Path: ``/opt/vrte/share/demo/str-aap-ara-per/update-install/fs1``

                     Port type: Read-write

            **Expected Result**

               Manifest exists


         #. Delete application data

            **Description**

               Delete any data stored for the application by removing all content in the folder ``/opt/vrte/share/demo/str-aap-ara-per/update-install/fs1``

            **Expected Result**

               No data is stored for the application


         #. Install manifest/Open FS

            **Description**

               Call ``OpenFileStorage("FS_R_Port1")``

            **Expected Result**

               valid FileStorage object is returned


      - Scenario 1: Create and read from a Empty file

         #. Prepare test environment

            **Description**

               Execute Scenario Test Preparation.

            **Expected Result**

               Scenario was executed successfully


         #. Create an empty file

            **Description**

               Call ``OpenFileWriteOnly(testfile)``

            **Expected Result**

               valid Writeaccessor object is returned

         #. Open File for read only

            **Description**

               Call ``OpenFileReadOnly(testfile)``

            **Expected Result**

               valid Readaccessor object is returned


         #. Call ReadText

            **Description**

               Call ``ReadText()``

            **Expected Result**

               Function returns ``kIsEof``


      - Scenario 2: Create, write multiple lines and read text from the file

         #. Prepare test environment

            **Description**

               Execute Scenario Test Preparation.

            **Expected Result**

               Scenario was executed successfully


         #. Open File and write string into the file

            **Description**

               Call ``writeFileContent(fs,file1Name,"Random Data for File1\nTo be read till end")``

            **Expected Result**

               file(file1Name) with data "Random Data for File1\nTo be read till end" is created


         #. Open File for read only

            **Description**

               Call ``OpenFileReadOnly(file1Name)``

            **Expected Result**

               valid Readaccessor object is returned


         #. Call ReadText

            **Description**

               Call ``ReadText()``

            **Expected Result**

               Function returns ``Random Data for File1\nTo be read till end``


      - Scenario 3: Create, write and read text from the file after the set position

         #. Prepare test environment

            **Description**

               Execute Scenario Test Preparation.

            **Expected Result**

               Scenario was executed successfully


         #. Open File and write string into the file

            **Description**

               Call ``writeFileContent(fs,file1Name,"Random Data for File1 To be read till end")``

            **Expected Result**

               file(file1Name) with data "Random Data for File1 To be read till end" is created


         #. Verify the written content

            **Description**

               Call ``readAndVerifyFileContent(fs, file1Name, "Random Data for File1 To be read till end")``

            **Expected Result**

               data "Random Data for File1 To be read till end" is verified


         #. Open File for read only

            **Description**

               Call ``OpenFileReadOnly(file1Name)``

            **Expected Result**

               valid Readaccessor object is returned


         #. Set position to read from

            **Description**

               Call ``SetPosition(16);``

            **Expected Result**

               position is set to 16


         #. Call ReadText

            **Description**

               Call ``ReadText()``

            **Expected Result**

               Function returns ``File1 To be read till end``


         #. Call ReadText Again

            **Description**

               Call ``ReadText()``

            **Expected Result**

               Function returns ``kIsEof``


      - Scenario 4: Create, write and read n characters from the file, for n not exceeding file size

         #. Prepare test environment

            **Description**

               Execute Scenario Test Preparation.

            **Expected Result**

               Scenario was executed successfully


         #. Open File and write string into the file

            **Description**

               Call ``writeFileContent(fs,testFile,"Data To be read from a testFile")``

            **Expected Result**

               file(testFile) with data "Data To be read from a testFile" is created


         #. Open File for read only

            **Description**

               Call ``OpenFileReadOnly(testFile)``

            **Expected Result**

               valid Readaccessor object is returned


         #. Call ReadText(n)

            **Description**

               Call ``ReadText(15)``

            **Expected Result**

               Function returns ``Data To be read``


         #. Check current position after read

            **Description**

               Call ``GetPosition()``

            **Expected Result**

               Function returns ``15``


         #. Check if file reached eof

            **Description**

               Call ``IsEof()``

            **Expected Result**

               Function returns ``false``


      - Scenario 5: Create, write and read n characters from the file, for n exceeding file size

         #. Prepare test environment

            **Description**

               Execute Scenario Test Preparation.

            **Expected Result**

               Scenario was executed successfully


         #. Open File and write string into the file

            **Description**

               Call ``writeFileContent(fs,testFile,"Data To be read from a testFile")``

            **Expected Result**

               file(testFile) with data "Data To be read from a testFile" is created


         #. Open File for read only

            **Description**

               Call ``OpenFileReadOnly(testFile)``

            **Expected Result**

               valid Readaccessor object is returned


         #. Call ReadText(n)

            **Description**

               Call ``ReadText(34)``

            **Expected Result**

               Function returns ``Data To be read from a testFile``


         #. Check if file reached eof

            **Description**

               Call ``IsEof()``

            **Expected Result**

               Function returns ``false``


      - Scenario 6: Create, write and read bytes from the file

         #. Prepare test environment

            **Description**

               Execute Scenario Test Preparation.

            **Expected Result**

               Scenario was executed successfully


         #. Create a buffer of bytes to be written in file

            **Description**

               ara::core::Byte bufferToWrite[31];
               std::memset(bufferToWrite, 0x1, 31);
               ::memcpy(&bufferToWrite[31], "Data To be read from a testFile", 31);

            **Expected Result**

               buffer of bytes is successfully created


         #. Open File for write only

            **Description**

               Call ``OpenFileWriteOnly(testfile)``

            **Expected Result**

               valid Writeaccessor object is returned


         #. Write the bytes buffer into file

            **Description**

               Call ``WriteBinary(bytesSpan)``

            **Expected Result**

               bytes are written in file


         #. Sync the the buffered data to storage

            **Description**

               Call ``SyncToFile()``

            **Expected Result**

               buffer is successfully sync to storage


         #. Open File for read only

            **Description**

               Call ``OpenFileReadOnly(testFile)``

            **Expected Result**

               valid Readaccessor object is returned


         #. Call ReadBinary

            **Description**

               Call ``ReadBinary()``

            **Expected Result**

               Vector of Bytes returned


         #. Validate the read Data

            **Description**

               Compare received vector of bytes to written buffer of bytes written

            **Expected Result**

               Vector of Bytes returned is equal to buffer of bytes written


         #. Check if file reached eof

            **Description**

               Call ``IsEof()``

            **Expected Result**

               Function returns ``true``


      - Scenario 7: Create, write and read n bytes from the file, n not exceeding the file size

         #. Prepare test environment

            **Description**

               Execute Scenario Test Preparation.

            **Expected Result**

               Scenario was executed successfully


         #. Create a buffer of bytes to be written in file

            **Description**

               ara::core::Byte bufferToWrite[31];
               std::memset(bufferToWrite, 0x1, 31);
               ::memcpy(&bufferToWrite[31], "Data To be read from a testFile", 31);

            **Expected Result**

               buffer of bytes is successfully created


         #. Open File for write only

            **Description**

               Call ``OpenFileWriteOnly(testfile)``

            **Expected Result**

               valid Writeaccessor object is returned


         #. Write the bytes buffer into file

            **Description**

               Call ``WriteBinary(bytesSpan)``

            **Expected Result**

               bytes are written in file


         #. Sync the the buffered data to storage

            **Description**

               Call ``SyncToFile()``

            **Expected Result**

               buffer is successfully sync to storage


         #. Open File for read only

            **Description**

               Call ``OpenFileReadOnly(testFile)``

            **Expected Result**

               valid Readaccessor object is returned


         #. Call ReadBinary

            **Description**

               Call ``ReadBinary(15)``

            **Expected Result**

               Written a vector of 15 bytes


         #. Check the read data

            **Description**

               Call ``std::memcmp(&bufferToWrite[0], readVecByte.data(), 15)``

            **Expected Result**

               memcmp return 0


         #. Check current position after read

            **Description**

               Call ``GetPosition()``

            **Expected Result**

               Function returns ``15``


         #. Check if file reached eof

            **Description**

               Call ``IsEof()``

            **Expected Result**

               Function returns ``false``


      - Scenario 8: Create, write and read n bytes from the file, n exceeding the file size

         #. Prepare test environment

            **Description**

               Execute Scenario Test Preparation.

            **Expected Result**

               Scenario was executed successfully


         #. Create a buffer of bytes to be written in file

            **Description**

               ara::core::Byte bufferToWrite[31];
               std::memset(bufferToWrite, 0x1, 31);
               ::memcpy(&bufferToWrite[31], "Data To be read from a testFile", 31);

            **Expected Result**

               buffer of bytes is successfully created


         #. Open File for write only

            **Description**

               Call ``OpenFileWriteOnly(testfile)``

            **Expected Result**

               valid Writeaccessor object is returned


         #. Write the bytes buffer into file

            **Description**

               Call ``WriteBinary(bytesSpan)``

            **Expected Result**

               bytes are written in file


         #. Sync the the buffered data to storage

            **Description**

               Call ``SyncToFile()``

            **Expected Result**

               buffer is successfully sync to storage


         #. Open File for read only

            **Description**

               Call ``OpenFileReadOnly(testFile)``

            **Expected Result**

               valid Readaccessor object is returned


         #. Call ReadBinary

            **Description**

               Call ``ReadBinary(34)``

            **Expected Result**

               Function is successful


         #. Check the read data

            **Description**

               Call ``std::memcmp(&bufferToWrite[0], readVecByte.data(), 31)``

            **Expected Result**

               memcmp return 0


         #. Check if file reached eof

            **Description**

               Call ``IsEof()``

            **Expected Result**

               Function returns ``true``


         #. Call ReadBinary(n) again

            **Description**

               Call ``ReadBinary(3)``

            **Expected Result**

               Function returns ``kIsEof``


      - Scenario 9: Read/Modify/Write/Verify scenario without reopening of the file

         #. Prepare test environment

            **Description**

               Execute Scenario Test Preparation.

            **Expected Result**

               Scenario was executed successfully


         #. Open storage and file as read-write

            **Description**

               - ``OpenFileStorage("FS_R_Port1")``
               - ``OpenFileReadWrite("File2")``

            **Expected Result**

               File is opened (Valid unique handle)


         #. Read and verify content from the of installed file

            **Description**

               - Read content of file using ``ReadBinary()``
               - Compare result with "Installed content for initial content File 2"

            **Expected Result**

               Read succeeded and installed file has expected content


         #. Set cursor to the beginning of the file

            **Description**

               Call ``SetPosition(0)``

            **Expected Result**

               Operation succeeded


         #. Write new content

            **Description**

               Call ``WriteBinary("New content written during runtime. This text must be longer as initial content, because setFileSize is not yet implemented.")``

            **Expected Result**

               Operation succeeded


         #. Move cursor to the beginning of the file

            **Description**

               Call ``MovePosition(ara::per::Origin::kBeginning, 0)``

            **Expected Result**

               Operation succeeded


         #. Read and verify content of the file

            **Description**

               - Read content of file using ``ReadBinary()``
               - Compare result with "New content written during runtime. This text must be longer as initial content, because setFileSize is not yet implemented."

            **Expected Result**

               Read succeeded and file has expected content


      - Scenario 10: ``ReadBinary()`` is called on a file which contains line end characters

         # Prepare test environment

            **Description**

              Execute Scenario Test Preparation.

            **Expected Result**

              Scenario was executed successfully


         #. Create various buffers of bytes terminated with line end character and write them to the single file

            **Description**

               - ara::core::Byte buffer1 = {0x1,  0x2,  0x3,  0xa};
               - ara::core::Byte buffer2 = {0x11, 0x12, 0x13, 0xd, 0xa};
               - ara::core::Byte buffer3 = {0x21, 0x22, 0x23, 0xd};
               - ara::core::Byte buffer4 = {0x31, 0x32, 0x33, 0x15};

            **Expected Result**

               buffers of bytes are created


         #. Open storage and file

            **Description**

               - ``OpenFileStorage("FS_R_Port1")``
               - ``OpenFileReadWrite("BinFileWithEOL")``

            **Expected Result**

               File is opened (Valid unique handle)


         #. Write the buffers into file

            **Description**

               - Call ``WriteBinary(buffer1)``
               - Call ``WriteBinary(buffer2)``
               - Call ``WriteBinary(buffer3)``
               - Call ``WriteBinary(buffer4)``

            **Expected Result**

               All write operation have succeeded


         #. Sync the buffered data to storage

            **Description**

               Call ``SyncToFile()``

            **Expected Result**

               Operation succeeded


         #. Set cursor to the beginning of the file

             **Description**

                Call ``SetPosition(0)``

             **Expected Result**

                Operation succeeded


         #. Read and verify content of the file

            **Description**

               - Read content of file using ``ReadBinary()``
               - Compare result with expected content: {0x1,  0x2,  0x3,  0xa, 0x11, 0x12, 0x13, 0xd, 0xa, 0x21, 0x22, 0x23, 0xd, 0x31, 0x32, 0x33, 0x15 }

            **Expected Result**

               Read succeeded and file has expected content


   **Test Execution**

      **Description**

      Execute the test ``tests/VRTE_QT/fs_read_QT/fs_read_QT`` manually or in pipeline and verify results

      **Expected Result**

      .. code::

         [==========] Running 9 tests from 1 test suite.
         [----------] Global test environment set-up.
         [----------] 9 tests from fs_read_QT
         [ RUN      ] fs_read_QT.ReadText_ReadEmptyfile
         [       OK ] fs_read_QT.ReadText_ReadEmptyfile (76 ms)
         [ RUN      ] fs_read_QT.ReadText_ReadMultipleLine
         [       OK ] fs_read_QT.ReadText_ReadMultipleLine (19 ms)
         [ RUN      ] fs_read_QT.ReadText_Working
         [       OK ] fs_read_QT.ReadText_Working (22 ms)
         [ RUN      ] fs_read_QT.Read_n_Text_notExceeding_FileSize
         [       OK ] fs_read_QT.Read_n_Text_notExceeding_FileSize (19 ms)
         [ RUN      ] fs_read_QT.Read_n_Text_Exceeding_FileSize
         [       OK ] fs_read_QT.Read_n_Text_Exceeding_FileSize (19 ms)
         [ RUN      ] fs_read_QT.ReadBinary
         [       OK ] fs_read_QT.ReadBinary (27 ms)
         [ RUN      ] fs_read_QT.Read_n_Binary_notExceeding_FileSize
         [       OK ] fs_read_QT.Read_n_Binary_notExceeding_FileSize (28 ms)
         [ RUN      ] fs_read_QT.Read_n_Binary_Exceeding_FileSize
         [       OK ] fs_read_QT.Read_n_Binary_Exceeding_FileSize (29 ms)
         [ RUN      ] fs_read_QT.Read_Modify_Write
         [       OK ] fs_read_QT.Read_Modify_Write (19 ms)
         [ RUN      ] fs_read_QT.ReadBinary_EOL
         [       OK ] fs_read_QT.ReadBinary_EOL (29 ms)
         [----------] 10 tests from fs_read_QT (299 ms total)
         [----------] Global test environment tear-down
         [==========] 10 tests from 1 test suite ran. (299 ms total)
         [  PASSED  ]  tests.
