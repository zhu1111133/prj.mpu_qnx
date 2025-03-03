.. test_spec:: FsOperations
   :id: TS_BINARY_FS_OPERATIONS
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00340, SWS_PER_00116, SWS_PER_00110, SWS_PER_00111, SWS_PER_00112, SWS_PER_00375,
           SWS_PER_00113, SWS_PER_00376, SWS_PER_00114, SWS_PER_00377, SWS_PER_00115, SWS_PER_00146,
           SWS_PER_00342, SWS_PER_00413, SWS_PER_00414, SWS_PER_00167, SWS_PER_00418, SWS_PER_00168,
           SWS_PER_00419, SWS_PER_00119, SWS_PER_00162, SWS_PER_00163, SWS_PER_00164, SWS_PER_00107,
           SWS_PER_00343, SWS_PER_00122, SWS_PER_00166, SWS_PER_00423, SWS_PER_00125,
           SWS_AUTOSAR_PERSISTENCY_EXT_00001
   :satisfied_by: TR_BINARY_FS_OPERATIONS
   :tags: needs_rework, test_req_based, test_interface, test_equi_class, test_fault_inj

   **Test Design**

      This test checks if the operations on FileStorage is working as specified.

      This includes:

      - Create and delete file
      - Read from a file
      - Write to a file
      - Get the cursor position
      - Positioning of cursor using absolute offset
      - Positioning of cursor using relative offset

      The following scenarios have been identified and will be tested:

      - Scenario 1: Read and Write Test
      - Scenario 2: Try to Read from Write only file                --Currently disabled test case
      - Scenario 3: Try to Write to Read only file
      - Scenario 4: Read using ReadLine() and GetChar()
      - Scenario 5: Create and Delete files, check its existence    --Currently disabled test case
      - Scenario 6: Seek from beginning                             --Currently disabled test case
      - Scenario 7: Seek from current position                      --Currently disabled test case
      - Scenario 8: Seek from end position                          --Currently disabled test case
      - Scenario 9: Open, read/write, close a file multiple times to check if it works correctly and check strange behaviour detected during operation
      - Scenario 10: Read all the bytes until EOF using PeekByte() and GetByte()
      - Scenario 11: Read a byte at the current position of the file
      - Scenario 12: Read all the characters until EOF using PeekChar() and GetChar()
      - Scenario 13: Read a character at the current position of the file
      - Scenario 14: Write Binary operation with zero bytes


      Used Methods to determine the test content:

      - Requirement based test
      - Interface test
      - Scenario testing


   **Test Details**

      - Initial Preparation

         #. Manifest

            **Description**

               Create manifest file with the following settings:

               - FS

                  Name: FS_R_Port

                  Redundancy: disabled

                  Path: ``/opt/vrte/share/demo/str-aap-ara-per/dbfiles/fileaccesstest``

                  Port type: Read-write

                  No initial content is defined

               - KVS

                  Name: DB1_R_PORT

                  UpdateStrategy: DELETE

                  Port type: Read-only

                  No initial content is defined

            **Expected Result**

               Manifest file is created


         #. Delete application data

            **Description**

               Delete any data stored for the application by removing all content in the folder ``/opt/vrte/share/demo/str-aap-ara-per/dbfiles/fileaccesstest``

            **Expected Result**

               No data is stored for the application


      - Scenario 1: Create, read and write into a file using WriteBinary()/WriteText() and ReadBinary()/ReadText APIs then delete it

         #. Open file to write only

            **Description**

               Call ``OpenFileWriteOnly()`` to create and open a file

            **Expected Result**

               Valid writeaccessor to a file is returned


         #. Write a span of Bytes

            **Description**

               Call ``WriteBinary()`` to write a Span of Bytes (of size 1024 and contains all bytes = 0x1) to the file

            **Expected Result**

               ara::core::Result of value type void is returned


         #. Save file content

            **Description**

               Call ``SyncToFile()`` to save current file content to disk

            **Expected Result**

               ara::core::Result of value type void is returned


         #. Direct file read using ifstream

            **Description**

               Verify if the file was written correctly to disk without using ara-per-mechanisms (eg.read using ifstream)

            **Expected Result**

               Read buffer value is equal to 1 (of size 1024)


         #. Append data to file

            **Description**

               Call ``WriteText()`` to write a string "\nHello World!\nThis is the last line\n" to the file

            **Expected Result**

               ara::core::Result of value type void is returned


         #. Direct file read using ifstream

            **Description**

               Verify if the file was written correctly to disk without using ara-per-mechanisms (eg.read using ifstream)

            **Expected Result**

               First 1024 bytes of read buffer value is equal to 0x1 and the rest is "\nHello World!\nThis is the last line\n"


         #. Reopen the file to read

            **Description**

               Call ``OpenFileReadOnly()`` to open the file

            **Expected Result**

               ara::core::Result of value type UniqueHandle for file is returned


         #. Read using ReadBinary()

            **Description**

               Call ``ReadBinary()`` to read bytes into vector of bytes

            **Expected Result**

               ara::core::Result of value type vector<byte> is returned (vector contains first 1024 bytes of value is equal to 0x1 and the rest is "\nHello World!\nThis is the last line\n")


         #. Read a section of file Test-1

            **Description**

               Call ``ReadBinary()`` requesting 1025 characters to read

            **Expected Result**

               ara::core::Result of value type vector<byte> is returned (vector contains a value 0x1 until first 1024 bytes and last byte is 0x10(ASCII value of new line))


         #. Read a section of file Test-2

            **Description**

               Call ``ReadText()`` again requesting 13 characters to read

            **Expected Result**

               ara::core::Result of value type string("Hello World!\n") is returned


         #. Read a section of file Test-3

            **Description**

               Call ``ReadText()`` again requesting 22 characters to read

            **Expected Result**

               ara::core::Result of value type string("This is the last line\n") is returned


         #. Delete the file

            **Description**

               Call ``DeleteFile()`` to delete the file

            **Expected Result**

               ara::core::Result of value type void is returned


      - Scenario 2: Try to read from Write only file -- Currently Disabled Test Case

         #. Open file in write only

            **Description**

               Call ``OpenFileWriteOnly("fileB")`` to create file "fileB"

            **Expected Result**

               ara::core::Result of value type UniqueHandle to file is returned


         #. Read file with ReadLine()

            **Description**

               call ``ReadLine()`` to read data

            **Expected Result**

               Operation shall fail (Alternatively: Software is not compilable)


         #. Read file with ReadText()

            **Description**

               Call ``ReadText()`` to read data

            **Expected Result**

               Operation shall fail (Alternatively: Software is not compilable)


         #. Read file with ReadBinary()

            **Description**

               Call ``ReadBinary()`` to read data

            **Expected Result**

               Operation shall fail (Alternatively: Software is not compilable)


      - Scenario 3: Try to Write to Read only file

         #. Open file in Read only

            **Description**

               Call ``OpenFileReadOnly()`` to open the file

            **Expected Result**

               ara::core::Result of value type UniqueHandle for file is returned


         #. Write file with text data using WriteText()

            **Description**

               call ``WriteText()`` to try to write data

            **Expected Result**

               Operation shall fail (Alternatively: Software is not compilable)


         #. Write file with text data using WriteBinary()

            **Description**

               Call ``WriteBinary()`` to try to write binary data

            **Expected Result**

               Operation shall fail (Alternatively: Software is not compilable)


      - Scenario 4: Read using ReadLine() and GetChar()

         #. Open file to write

            **Description**

               Call ``OpenFileReadWrite()`` to open file

            **Expected Result**

               ara::core::Result of value type UniqueHandle to file is returned


         #. Write file

            **Description**

               Call ``WriteText()`` to write "Hello World!\n to the file

            **Expected Result**

               ara::core::Result of value type void is returned


         #. Append file

            **Description**

               Call ``WriteText()`` to write "This is the last line\n" to the file

            **Expected Result**

               ara::core::Result of value type void is returned


         #. Save file content

            **Description**

               Call ``SyncToFile()`` to save current file content to disk

            **Expected Result**

               ara::core::Result of value type void is returned


         #. Verify data written correctly using ifstream

            **Description**

               Check if the file was written correctly to disk (eg. direct access to the file)

            **Expected Result**

               The content of the file is Hello World!\nThis is the last line\n


         #. Read line

            **Description**

               Call ``ReadLine()`` to read the line up to the delimiter "!"

            **Expected Result**

               ReadLine() returns ara::core::Result of value type string "Hello World!"


         #. Get Char

            **Description**

               Call ``GetChar()`` to read one character from the file

            **Expected Result**

               GetChar() returns \n


         #. Peek Char

            **Description**

               Call MovePosition before end of line and call ``PeekChar()`` to read one byte from the file

            **Expected Result**

               PeekChar() returns 0x10


         #. Read remaining data using ReadLine()

            **Description**

               Call ``ReadLine()`` to read the remaining file without given delimiter

            **Expected Result**

               ReadLine() returns ara::core::Result of value type string "This is the last line\n"


         #. Delete file

            **Description**

               Call ``DeleteFile()`` to delete the file

            **Expected Result**

               ara::core::Result of value type void returned


      - Scenario 5: Create and Delete files, check its existence -- Currently Disabled Test Case

         #. Try to create and open the non existing file with OpenFileReadOnly()

            **Description**

               Call ``OpenFileReadOnly("fileA")`` to create file "fileA"

            **Expected Result**

               Error kFileNotFound is returned and the file is not created.


         #. Try to create and open the non existing file with OpenFileWriteOnly()

            **Description**

               Call ``OpenFileWriteOnly("fileB")`` to create file "fileB"

            **Expected Result**

               ara::core::Result of value type UniqueHandle to file is returned


         #. Repeat file "fileC" with OpenFileWriteOnly()

            **Description**

               Call ``OpenFileWriteOnly("fileC")`` to create file "fileC"

            **Expected Result**

               ara::core::Result of value type UniqueHandle to file is returned


         #. Create file with OpenFileReadWrite()

            **Description**

               Call ``OpenFileReadWrite("fileD")`` to Create file "fileD"

            **Expected Result**

               ara::core::Result of value type UniqueHandle to file is returned


         #. Create file "fileE" with OpenFileReadWrite()

            **Description**

               Call ``OpenFileReadWrite("fileE")`` to create file "fileE"

            **Expected Result**

               ara::core::Result of value type UniqueHandle to file is returned


         #. FileExists

            **Description**

               Call FileExists(<filename>) to check the existence of the files

            **Expected Result**

               ``FileExists("fileA")`` returns ara::core::Result of value type (bool) false

               ``FileExists("fileB")`` returns ara::core::Result of value type (bool) true

               ``FileExists("fileC")`` returns ara::core::Result of value type (bool) true

               ``FileExists("fileD")`` returns ara::core::Result of value type (bool) true

               ``FileExists("fileE")`` returns ara::core::Result of value type (bool) true


         #. Delete fileB

            **Description**

               call ``DeleteFile("fileB")`` to delete file "fileB"

            **Expected Result**

               ara::core::Result of value type void is returned


         #. Delete fileD

            **Description**

               call ``DeleteFile("fileD")`` to delete file "fileD"

            **Expected Result**

               ara::core::Result of value type void is returned


         #. Delete file which is already opened

            **Description**

                call ``DeleteFile("fileE")`` to delete file "fileE" which is already opened

            **Expected Result**

               ara::core::Result of error type kResourceBusyError is returned


         #. FileExists

            **Description**

               Check the existence of the files with FileExists(<filename>)

            **Expected Result**

               ``FileExists("fileA")`` returns ara::core::Result of value type (bool) false

               ``FileExists("fileB")`` returns ara::core::Result of value type (bool) false

               ``FileExists("fileC")`` returns ara::core::Result of value type (bool) true

               ``FileExists("fileD")`` returns ara::core::Result of value type (bool) false

               ``FileExists("fileE")`` returns ara::core::Result of value type (bool) true


      - Scenario 6: Seek from beginning -- Currently Disabled Test Case

         #. Prepare file

            **Description**

               Call ``OpenFileReadWrite()`` to create and open a file

               Write the lower case alphabet (a-z) 472 times + a-o (15 letters) to the file (in total 12287 character)

            **Expected Result**

               Both operations are successful and a 12k file exists


         #. Prepare memory mirror

            **Description**

               Create a 12k memory block (memBlock) containing the same data as the file

            **Expected Result**

               Operation successful and a 12k memory block with the same content as the file exists


         #. Write the lower case alphabet (a-z) 472 times + a-o (15 letters) to the memory block

            **Description**

               Write the lower case alphabet (a-z) 472 times + a-o (15 letters) to the memory block

            **Expected Result**

               The contents of the memBlock and the file are identical


         #. Go to position -42

            **Description**

               Call ``MovePosition(Origin::kBeginning), -42)`` to go to position -42

            **Expected Result**

               ara::core::Result of error type PerErrc::kInvalidPosition is returned


         #. Clear the error

            **Description**

               Call ``clear()`` to clear the error

            **Expected Result**

               ``GetPosition()`` returns 12287


         #. Go to position 0

            **Description**

               Call ``MovePosition(Origin::kBeginning, 0)`` to go to position 0

            **Expected Result**

               ``GetPosition()`` returns 0


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and Call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation is successful


         #. Go to position 42

            **Description**

               Call ``MovePosition(Origin::kBeginning, 42)`` to go to position 42

            **Expected Result**

               ``GetPosition()`` returns 42


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and Call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation is successful


         #. Go to position 568

            **Description**

               Call ``MovePosition(Origin::kBeginning, 568)`` to go to position 568

            **Expected Result**

               ``GetPosition()`` returns 568


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and Call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation is successful


         #. Go to position 2697

            **Description**

               Call ``MovePosition(Origin::kBeginning, 2697)`` to go to position 2697

            **Expected Result**

               ``GetPosition()`` returns 2697


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and Call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation is successful


         #. Go to position 4091

            **Description**

               Call ``MovePosition(Origin::kBeginning, 4091)`` to go to position 4091

            **Expected Result**

               ``GetPosition()`` returns 4091


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and Call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation is successful


         #. Go to position 4092

            **Description**

               Call ``MovePosition(Origin::kBeginning, 4092)`` to go to position 4092

            **Expected Result**

               ``GetPosition()`` returns 4092


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and Call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation is successful


         #. Go to position 8191

            **Description**

               Call ``MovePosition(Origin::kBeginning, 8191)`` to go to position 8191

            **Expected Result**

               ``GetPosition()`` returns 8191


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and Call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation is successful


         #. Go to position 8192

            **Description**

               Call ``MovePosition(Origin::kBeginning, 8192)`` to go to position 8192

            **Expected Result**

               ``GetPosition()`` returns 8192


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and Call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation is successful


         #. Go to position 12286

            **Description**

               Call ``MovePosition(Origin::kBeginning, 12286)`` to go to position 12286

            **Expected Result**

               ``GetPosition()`` returns 12286


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and Call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation is successful


         #. Go to position 12287

            **Description**

               Call ``MovePosition(Origin::kBeginning, 12287)`` to go to position 12287

            **Expected Result**

               ara::core::Result of error type PerErrc::kInvalidPosition is returned


         #. Go to position 12330

            **Description**

               Call ``MovePosition(Origin::kBeginning, 12330)`` to go to position 12330

            **Expected Result**

               ara::core::Result of error type PerErrc::kInvalidPosition is returned


         #. Compare file with the contents to memBlock

            **Description**

               Read the complete file and compare the contents to memBlock

            **Expected Result**

               The content of the file are identical to the content of memBlock


      - Scenario 7: Seek from current position -- Currently Disabled Test Case

         #. Prepare file

            **Description**

               Call ``OpenFileReadWrite()`` to create and open a file

               Write the lower case alphabet (a-z) 472 times + a-o (15 letters) to the file (in total 12287 character)

            **Expected Result**

               Both operations are successful and a 12k file exists


         #. Prepare memory mirror

            **Description**

               Create a 12k memory block (memBlock) containing the same data as the file

            **Expected Result**

               Operation successful and a 12k memory block with the same content as the file exists


         #. Write the lower case alphabet (a-z) 472 times + a-o (15 letters) to the memory block

            **Description**

               Write the lower case alphabet (a-z) 472 times + a-o (15 letters) to the memory block

            **Expected Result**

               The contents of the memBlock and the file are identical


         #. Go to position 3939

            **Description**

               Call ``MovePosition(Origin::kBeginning, 3939)`` to go to position 3939

            **Expected Result**

               ``GetPosition()`` returns 3939


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and Call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation is successful


         #. Go to position 2659

            **Description**

               Call ``MovePosition(Origin::kCurrent, -1281)`` to go to position 2659

            **Expected Result**

               ``GetPosition()`` returns 2659


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and Call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation is successful


         #. Go to position 6901

            **Description**

               Call ``MovePosition(Origin::kCurrent, 4241)`` to go to position 2659 Go to position 6901 using seek(4241, kCurrent)

            **Expected Result**

               ``GetPosition()`` returns 6901


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and Call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation is successful


         #. Go to position 768

            **Description**

               Call ``MovePosition(Origin::kCurrent, -6134)`` to go to position 768

            **Expected Result**

               ``GetPosition()`` returns 768


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and Call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation is successful


         #. Go to position -8

            **Description**

               Call ``MovePosition(Origin::kCurrent, -777)`` to Go to position -8

            **Expected Result**

               ara::core::Result of error type PerErrc::kInvalidPosition is returned


         #. Clear the error

            **Description**

               Call ``clear()`` to clear the error

            **Expected Result**

               ``GetPosition()`` returns 768


         #. Go to position 6144

            **Description**

               Call ``MovePosition(Origin::kCurrent, 5375)`` to go to position 6144

            **Expected Result**

               ``GetPosition()`` returns 6144


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and Call and Call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation is successful


         #. Go to position 12330

            **Description**

               Call ``MovePosition(6185, kCurrent)`` to go to position 12330

            **Expected Result**

               ara::core::Result of error type PerErrc::kInvalidPosition is returned


         #. Clear the error

            **Description**

               Call ``clear()`` to clear the error

            **Expected Result**

               ``GetPosition()`` returns 6144


         #. Go to position 10430

            **Description**

               Call ``MovePosition(Origin::kCurrent, 4285)`` to go to position 10430

            **Expected Result**

               ``GetPosition()`` returns 10430


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and Call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation is successful


         #. Compare file with the contents to memBlock

            **Description**

               Read the complete file and compare the contents to memBlock

            **Expected Result**

               The content of the file are identical to the content of memBlock


      - Scenario 8: Seek from end of file -- Currently Disabled Test Case

         #. Prepare file

            **Description**

               Call ``OpenFileReadWrite()`` to create and open a file

               Write the lower case alphabet (a-z) 472 times + a-o (15 letters) to the file (in total 12287 character)

            **Expected Result**

               Both operations are successful and a 12k file exists


         #. Prepare memory mirror

            **Description**

               Create a 12k memory block (memBlock) containing the same data as the file

            **Expected Result**

               Operation successful and a 12k memory block with the same content as the file exists


         #. Write the lower case alphabet (a-z) to the memory

            **Description**

               Write the lower case alphabet (a-z) 472 times + a-o (15 letters) to the memory

            **Expected Result**

               The contents of the memBlock and the file are identical


         #. Seek from end to invalid position 12329

            **Description**

               Call ``MovePosition(Origin::kEnd, -42)`` to go to position 12329

            **Expected Result**

               ara::core::Result of error type PerErrc::kInvalidPosition is returned


         #. Clear the error

            **Description**

               Call ``clear()`` to clear the error

            **Expected Result**

               ``GetPosition()`` returns 12287


         #. Go to last position 12287

            **Description**

               Call ``MovePosition(Origin::kEnd, 0)`` to go to position 12287

            **Expected Result**

               ``GetPosition()`` returns 12287


         #. Read char

            **Description**

               Call ``PeekChar()`` to read the character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read Byte

            **Description**

               Move one position back and call and call ``PeekByte()`` to read the byte at the current position

            **Expected Result**

               The byte read matches the character at the same location in memBlock


         #. Write respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation is successful


         #. Go to position 12245

            **Description**

               Call ``MovePosition(Origin::kEnd, -42)`` to go to position 12245

            **Expected Result**

               ``GetPosition()`` returns 12245


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and call and call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation is successful


         #. Go to position 11719

            **Description**

               Call ``MovePosition(Origin::kEnd, -568)`` to go to position 11719

            **Expected Result**

               ``GetPosition()`` returns 11719


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and call and call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation is successful


         #. Go to position 9590

            **Description**

               Call ``MovePosition(Origin::kEnd, -2697)`` to go to position 9590

            **Expected Result**

               ``GetPosition()`` returns 9590


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and call and call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation successful


         #. Go to position 8196

            **Description**

               Call ``MovePosition(Origin::kEnd, -4091)`` to go to position 8196

            **Expected Result**

               ``GetPosition()`` returns 8196


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and call and call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation successful


         #. Go to position 8195

            **Description**

               Call ``MovePosition(Origin::kEnd, -4092)`` to go to position 8195

            **Expected Result**

               ``GetPosition()`` returns 8195


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and call and call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation successful


         #. Go to position 4096

            **Description**

               Call ``MovePosition(Origin::kEnd, -8191)`` to go to position 4096

            **Expected Result**

               ``GetPosition()`` returns 4096


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and call and call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation successful


         #. Go to position 4095

            **Description**

               Call ``MovePosition(Origin::kEnd, -8192)`` to go to position 8195

            **Expected Result**

               ``GetPosition()`` returns 4095


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and call and call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation successful


         #. Go to position 0

            **Description**

               Call ``MovePosition(Origin::kEnd, -12287)`` to go to position 0

            **Expected Result**

               ``GetPosition()`` returns 0


         #. Read char

            **Description**

               Call ``PeekChar()`` to read character at the current position

            **Expected Result**

               The character read matches the character at the same location in memBlock


         #. Read byte

            **Description**

               Move one position back and call and call ``PeekByte()`` to read byte at the current position

            **Expected Result**

               The byte read matches the byte at the same location in memBlock


         #. Write the respective uppercase character (a->A, b->B, ...)

            **Description**

               Write the respective uppercase character (a->A, b->B, ...) to this position in the file and memBlock

            **Expected Result**

               Operation successful


         #. Go to position -1

            **Description**

               Call ``MovePosition(Origin::kEnd, -12288)`` to go to position -1

            **Expected Result**

               returns bool value true


         #. Clear the error

            **Description**

               Call clear() to clear the error

            **Expected Result**

               ``GetPosition()`` returns 0


         #. Go to position -43

            **Description**

               Call ``MovePosition(Origin::kEnd, -12330)`` to go to position -43

            **Expected Result**

               returns bool value true


         #. Clear the error

            **Description**

               Call ``clear()`` to clear the error

            **Expected Result**

               ``GetPosition()`` returns 0


         #. Compare file with the contents to memBlock

            **Description**

               Read the complete file and compare the contents to memBlock

            **Expected Result**

               The content of the file are identical to the content of memBlock


      - Scenario 9: Open, read/write, close a file multiple times to check if it works correctly and check strange behaviour detected during operation

         #. Open a file to read and write

            **Description**

               Call ``OpenFileReadWrite()`` to create and open a file

            **Expected Result**

               ara::core::Result of value type UniqueHandle for file is returned


         #. Write data to the file

            **Description**

               Write the lower case alphabet (a-z) to the file

            **Expected Result**

               Operation is successful


         #. First loop - Open the file and write data for 254 times

            **Description**

               Call ``OpenFileReadWrite()`` and ``OpenFileWriteOnly()`` to write data alternatively once each executing after three times in a loop of 254 iterations

            **Expected Result**

               Operation is successful


         #. Second loop - Open the file and read data for 255 times

            **Description**

               Call ``OpenFileReadWrite()`` and ``OpenFileReadOnly()`` to read data alternatively once each executing three times in a loop of 255 iterations

            **Expected Result**

               lower case alphabet from a to z is read(26 chars)


         #. Check that end of file is reached

            **Description**

               Check that end of file is reached

            **Expected Result**

               Return bool value true


         #. Delete the file

            **Description**

               Call ``DeleteFile()`` to delete the file

            **Expected Result**

               Operation is successful


      - Scenario 10: Read all the bytes until EOF using PeekByte() and GetByte()

         #. Preparation

            **Description**

               Call ``WriteBinary()`` to write the ASCII set(0x00 to 0x7F) into a file

            **Expected Result**

               File is written successfully with ASCII set


         #. PeekByte from the file

            **Description**

               Call ``PeekByte()`` in a loop to read all the bytes until EOF and store it in a buffer

            **Expected Result**

               Each time ara::core::Result of value type ara::core::Byte is returned


         #. GetByte from the file

            **Description**

               Call ``GetByte()`` in a loop to read all the bytes until EOF and store it in a buffer

            **Expected Result**

               Each time ara::core::Result of value type ara::core::Byte is returned


         #. Verify read

            **Description**

               Compare the read buffer from ``PeekByte()`` and ``GetByte()`` with the ASCII set(0x00 to 0x7F)

            **Expected Result**

               Comparison is success


         #. Delete the file

            **Description**

               Call ``DeleteFile()`` to delete the file

            **Expected Result**

               Operation is successful


      - Scenario 11: Read a byte from the current position

         #. Preparation

            **Description**

               Call ``WriteBinary()`` to write the ASCII set(0x00 to 0x7F) into file

            **Expected Result**

               File is written successfully with ASCII set


         #. Go to position 0

            **Description**

               Call ``SetPosition(0)`` to go to position 0

            **Expected Result**

               ``GetPosition()`` returns 0


         #. PeekByte from the file

            **Description**

               Call ``PeekByte()`` to read a byte at the current position

            **Expected Result**

               ara::core::Result of value type ara::core::Byte is returned and ``GetPosition()`` returns 0


         #. GetByte from the file

            **Description**

               Call ``GetByte()`` to read a byte at the current position

            **Expected Result**

               ara::core::Result of value type ara::core::Byte is returned and ``GetPosition()`` returns 1


         #. Verify read

            **Description**

               Compare the read value from ``PeekByte()`` and ``GetByte()`` is equal to 0x00

            **Expected Result**

               Comparison is success


         #. Go to position 31

            **Description**

               Call ``SetPosition(31)`` to go to position 31

            **Expected Result**

               ``GetPosition()`` returns 31


         #. PeekByte from the file

            **Description**

               Call ``PeekByte()`` to read a byte at the current position

            **Expected Result**

               ara::core::Result of value type ara::core::Byte is returned and ``GetPosition()`` returns 31


         #. GetByte from the file

            **Description**

               Call ``GetByte()`` to read a byte at the current position

            **Expected Result**

               ara::core::Result of value type ara::core::Byte is returned and ``GetPosition()`` returns 32


         #. Verify read

            **Description**

               Compare the read value from ``PeekByte()`` and ``GetByte()`` is equal to 0x1f

            **Expected Result**

               Comparison is success


         #. Go to position 63

            **Description**

               Call ``SetPosition(63)`` to go to position 63

            **Expected Result**

               ``GetPosition()`` returns 63


         #. PeekByte from the file

            **Description**

               Call ``PeekByte()`` to read a byte at the current position

            **Expected Result**

               ara::core::Result of value type ara::core::Byte is returned and ``GetPosition()`` returns 63


         #. GetByte from the file

            **Description**

               Call ``GetByte()`` to read a byte at the current position

            **Expected Result**

               ara::core::Result of value type ara::core::Byte is returned and ``GetPosition()`` returns 64


         #. Verify read

            **Description**

               Compare the read value from ``PeekByte()`` and ``GetByte()`` is equal to 0x3f

            **Expected Result**

               Comparison is success


         #. Go to position 95

            **Description**

               Call ``SetPosition(95)`` to go to position 95

            **Expected Result**

               ``GetPosition()`` returns 95


         #. PeekByte from the file

            **Description**

               Call ``PeekByte()`` to read a byte at the current position

            **Expected Result**

               ara::core::Result of value type ara::core::Byte is returned and ``GetPosition()`` returns 95


         #. GetByte from the file

            **Description**

               Call ``GetByte()`` to read a byte at the current position

            **Expected Result**

               ara::core::Result of value type ara::core::Byte is returned and ``GetPosition()`` returns 96


         #. Verify read

            **Description**

               Compare the read value from ``PeekByte()`` and ``GetByte()`` is equal to 0x5f

            **Expected Result**

               Comparison is success


         #. Go to position 127

            **Description**

               Call ``SetPosition(127)`` to go to position 127

            **Expected Result**

               ``GetPosition()`` returns 127


         #. PeekByte from the file

            **Description**

               Call ``PeekByte()`` to read a byte at the current position

            **Expected Result**

               ara::core::Result of value type ara::core::Byte is returned and ``GetPosition()`` returns 127


         #. GetByte from the file

            **Description**

               Call ``GetByte()`` to read a byte at the current position

            **Expected Result**

               ara::core::Result of value type ara::core::Byte is returned and ``GetPosition()`` returns 128


         #. Verify read

            **Description**

               Compare the read value from ``PeekByte()`` and ``GetByte()`` is equal to 0x7f

            **Expected Result**

               Comparison is success


         #. Delete the file

            **Description**

               Call ``DeleteFile()`` to delete the file

            **Expected Result**

               Operation is successful


      - Scenario 12: Read all the characters until EOF using PeekChar and GetChar()

         #. Preparation

            **Description**

               Call ``WriteText()`` to write "abcdefghijklmnopqrstuvwxyz\n" into file

            **Expected Result**

               File is written successfully with the above text data


         #. PeekChar from the file

            **Description**

               Call ``PeekChar()`` in a loop to read all the character until EOF and store it in a buffer

            **Expected Result**

               Each time ara::core::Result of value type character is returned


         #. GetChar from the file

            **Description**

               Call ``GetChar()`` to read all the character until EOF and store it in a buffer

            **Expected Result**

               Each time ara::core::Result of value type character is returned


         #. Verify read

            **Description**

               Compare the read buffer from ``PeekChar()`` and ``GetChar()`` with "abcdefghijklmnopqrstuvwxyz\n"

            **Expected Result**

               Comparison is success


         #. Delete the file

            **Description**

               Call ``DeleteFile()`` to delete the file

            **Expected Result**

               Operation is successful


      - Scenario 13: Read the character from the current position

         #. Preparation

            **Description**

               Call ``WriteText()`` to write "abcdefghijklmnopqrstuvwxyz\n" into file

            **Expected Result**

               File is written successfully with the above text data


         #. Go to position 0

            **Description**

               Call ``SetPosition(0)`` to go to position 0

            **Expected Result**

               ``GetPosition()`` returns 0


         #. PeekChar from the file

            **Description**

               Call ``PeekChar()`` to read a character at the current position

            **Expected Result**

               ara::core::Result of value type character is returned and ``GetPosition()`` returns 0


         #. GetChar from the file

            **Description**

               Call ``GetChar()`` to read a character at the current position

            **Expected Result**

               ara::core::Result of value type character is returned and ``GetPosition()`` returns 1


         #. Verify read

            **Description**

               Compare the read value from ``PeekByte()`` and ``GetByte()`` is equal to 'a'

            **Expected Result**

               Comparison is success


         #. Go to position 14

            **Description**

               Call ``SetPosition(14)`` to go to position 14

            **Expected Result**

               ``GetPosition()`` returns 14


         #. PeekChar from the file

            **Description**

               Call ``PeekChar()`` to read a character at the current position

            **Expected Result**

               ara::core::Result of value type character is returned and ``GetPosition()`` returns 14


         #. GetChar from the file

            **Description**

               Call ``GetChar()`` to read a character at the current position

            **Expected Result**

               ara::core::Result of value type character is returned and ``GetPosition()`` returns 15


         #. Verify read

            **Description**

               Compare the read value from ``PeekByte()`` and ``GetByte()`` is equal to 'o'

            **Expected Result**

               Comparison is success


         #. Go to position 25

            **Description**

               Call ``SetPosition(25)`` to go to position 25

            **Expected Result**

               ``GetPosition()`` returns 25


         #. PeekChar from the file

            **Description**

               Call ``PeekChar()`` to read a character at the current position

            **Expected Result**

               ara::core::Result of value type character is returned and ``GetPosition()`` returns 25


         #. GetChar from the file

            **Description**

               Call ``GetChar()`` to read a character at the current position

            **Expected Result**

               ara::core::Result of value type character is returned and ``GetPosition()`` returns 26


         #. Verify read

            **Description**

               Compare the read value from ``PeekByte()`` and ``GetByte()`` is equal to 'z'

            **Expected Result**

               Comparison is success


         #. Go to position 26

            **Description**

               Call ``SetPosition(26)`` to go to position 26

            **Expected Result**

               ``GetPosition()`` returns 26


         #. PeekChar from the file

            **Description**

               Call ``PeekChar()`` to read a character at the current position

            **Expected Result**

               ara::core::Result of value type character is returned and ``GetPosition()`` returns 26


         #. GetChar from the file

            **Description**

               Call ``GetChar()`` to read a character at the current position

            **Expected Result**

               ara::core::Result of value type character is returned and ``GetPosition()`` returns 27


         #. Verify read

            **Description**

               Compare the read value from ``PeekByte()`` and ``GetByte()`` is equal to '\n'

            **Expected Result**

               Comparison is success


         #. Delete the file

            **Description**

               Call ``DeleteFile()`` to delete the file

            **Expected Result**

               Operation is successful


      - Scenario 14: Write Binary operation with zero bytes

         #. Open file to write only

            **Description**

               Call ``OpenFileWriteOnly()`` to create and open a file

            **Expected Result**

               Valid write accessor to a file is returned


         #. Write a span of Bytes

            **Description**

               Call ``WriteBinary()`` to write a Span of Bytes (of size 5 and contains the bytes = 0x11, 0x22, 0x33, 0x44 and 0x55) to the file

            **Expected Result**

               ara::core::Result of value type void is returned


         #. Save file content

            **Description**

               Call ``SyncToFile()`` to save current file content to disk

            **Expected Result**

               ara::core::Result of value type void is returned


         #. Direct file read using ifstream

            **Description**

               Verify if the file was written correctly to disk without using ara-per-mechanisms (eg.read using ifstream)

            **Expected Result**

               Read buffer value is equal to 0x11, 0x22, 0x33, 0x44 and 0x55

         #. Write a span of Zero Bytes with valid address

            **Description**

               Call ``WriteBinary()`` to write a Span of Bytes (of size 0) with valid address to the file

            **Expected Result**

               ara::core::Result of value type void is returned


         #. Save file content

            **Description**

               Call ``SyncToFile()`` to save current file content to disk

            **Expected Result**

               ara::core::Result of value type void is returned


         #. Direct file read using ifstream

            **Description**

               Verify if the file was not altered in disk without using ara-per-mechanisms (eg.read using ifstream)

            **Expected Result**

               Read buffer value is equal to 0x11, 0x22, 0x33, 0x44 and 0x55


         #. Write a span of Zero Bytes with null pointer as address

            **Description**

               Call ``WriteBinary()`` to write a Span of Bytes (of size 0) with null pointer as address to the file

            **Expected Result**

               ara::core::Result of value type void is returned


         #. Save file content

            **Description**

               Call ``SyncToFile()`` to save current file content to disk

            **Expected Result**

               ara::core::Result of value type void is returned


         #. Direct file read using ifstream

            **Description**

               Verify if the file was not altered in disk without using ara-per-mechanisms (eg.read using ifstream)

            **Expected Result**

               Read buffer value is equal to 0x11, 0x22, 0x33, 0x44 and 0x55


         #. Write a span of Non Zero Bytes with null pointer as address

            **Description**

               Call ``WriteBinary()`` to write a Span of Bytes (of size 10) with null pointer as address to the file

            **Expected Result**

               ara::core::Result of Error is returned


   **Test Execution**

      #. **Description**

            Create folder ``/test/qt/fs_functionality_QT`` on the target

         **Expected Result**

            Folder exists

     #. **Description**

            Prepare test environment as described globally.

         **Expected Result**

            Test environment is up and running.

      #. **Description**

            Copy the test binary from ``/_build_qnx_x86_64/tests/VRTE_QT/fs_functionality_QT``
            to the target into the folder ``/test/qt/fs_functionality_QT``

         **Expected Result**

            Binary available


      #. **Description**

            Create folder ``/opt/vrte/share/demo/str-aap-ara-per/dbfiles`` on the target

         **Expected Result**

            Folder exists


      #. **Description**

            Set the environment variable ``PROCESSIDENTIFIER`` to ``persistency_demo`` on the target

         **Expected Result**

            environment variable is set


      #. **Description**

            Execute the test with ``/test/qt/fs_functionality_QT/fs_functionality_QT``

         **Expected Result**

            Output of the test (runtime varies)

            .. code::

               -- The following code is outdated and does expects DISABLED test cases to run,
                  and contains new test cases not mentioned. These are identified in the spec above.

               [==========] Running 14 tests from 1 test case.
               [----------] Global test environment set-up.
               [----------] 14 tests from fs_functionality_QT
               [ RUN      ] fs_functionality_QT.RWD_read_write
               [       OK ] fs_functionality_QT.RWD_read_write (112 ms)
               [ RUN      ] fs_functionality_QT.Read_from_WriteOnly
               [       OK ] fs_functionality_QT.Read_from_WriteOnly (1 ms)
               [ RUN      ] fs_functionality_QT.Read_from_WriteOnly_extended
               [       OK ] fs_functionality_QT.Read_from_WriteOnly_extended (1 ms)
               [ RUN      ] fs_functionality_QT.Write_to_ReadOnly
               Testing write operation on ReadOnly was causing compilation error.
               To retest enable the macro UNCOMMENT_READONLY_WRITE_OPERATION
               [       OK ] fs_functionality_QT.Write_to_ReadOnly (124 ms)
               [ RUN      ] fs_functionality_QT.RWD_get_readline_pipe
               [       OK ] fs_functionality_QT.RWD_get_readline_pipe (0 ms)
               [ RUN      ] fs_functionality_QT.Create_Exists_Delete
               [       OK ] fs_functionality_QT.Create_Exists_Delete (1 ms)
               [ RUN      ] fs_functionality_QT.Seek_from_start
               [       OK ] fs_functionality_QT.Seek_from_start (0 ms)
               [ RUN      ] fs_functionality_QT.Seek_from_current
               [       OK ] fs_functionality_QT.Seek_from_current (0 ms)
               [ RUN      ] fs_functionality_QT.Seek_from_end
               [       OK ] fs_functionality_QT.Seek_from_end (0 ms)
               [ RUN      ] fs_functionality_QT.multi_open_close
               [       OK ] fs_functionality_QT.multi_open_close (0 ms)
               [ RUN      ] fs_functionality_QT.peekbyte_getbyte_until_eof
               [       OK ] fs_functionality_QT.peekbyte_getbyte_until_eof (247 ms)
               [ RUN      ] fs_functionality_QT.getbyte_peekbyte_randomly
               [       OK ] fs_functionality_QT.getbyte_peekbyte_randomly (237 ms)
               [ RUN      ] fs_functionality_QT.peekchar_getchar_until_eof
               [       OK ] fs_functionality_QT.peekchar_getchar_until_eof (248 ms)
               [ RUN      ] fs_functionality_QT.getchar_peekchar_randomly
               [       OK ] fs_functionality_QT.getchar_peekchar_randomly
               [ RUN      ] fs_functionality_QT.write_binary_zero_bytes
               [       OK ] fs_functionality_QT.write_binary_zero_bytes (324 ms)
               [----------] 14 tests from fs_functionality_QT (245 ms total)
               [----------] Global test environment tear-down
               [==========] 14 tests from 1 test case ran. (251 ms total)
