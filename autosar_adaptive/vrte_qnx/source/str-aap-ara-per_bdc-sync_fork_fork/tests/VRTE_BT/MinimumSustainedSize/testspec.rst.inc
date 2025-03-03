.. test_spec:: MinimumSustainedSize
   :id: TS_BINARY_MINIMUM_SUSTAINED_SIZE
   :status: accepted
   :tests: BP_ARA_PER, SWS_PER_00320, SC_PER_PIPELINE, SC_PER_FILE_STORAGE, SB_LIB_RB_PER
   :tags: needs_rework, test_req_based, test_interface, test_equi_class

   **Test Design**

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: Open Key-Value storage
      - Scenario 2: Add several key-value pairs with total payload < MINIMUM_SUSTAINED_SIZE
      - Scenario 3: Add several key-value pairs with total payload >= MINIMUM_SUSTAINED_SIZE
      - Scenario 4: Add several key-value pairs with payload >= MINIMUM_SUSTAINED_SIZE and then remove all of them

      - Scenario 5: Open file storage
      - Scenario 6: Write into a new binary file in several iteration until MINIMUM_SUSTAINED_SIZE is written
      - Scenario 7: Append data into an existing binary file in several iteration until MINIMUM_SUSTAINED_SIZE is written
      - Scenario 8: Write into a new text file in several iteration until MINIMUM_SUSTAINED_SIZE is written
      - Scenario 9: Set different sizes of the file
      - Scenario 10: Delete an existing file with size > MINIMUM_SUSTAINED_SIZE
      - Scenario 11: Reset file to its initial content (Empty)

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

                  UpdateStrategy: KEEP_EXISTING

                  Redundancy : 5 copies, with CRC with algorithm CRC_J1850

                  ========  ====================================================  ==============
                  Filename  Initial content                                       UpdateStrategy
                  ========  ====================================================  ==============
                  File1     /opt/vrte/share/demo/str-aap-ara-per/initFiles/file1  OVERWRITE
                  ========  ====================================================  ==============

                  The initial content of the files shall be empty

                - KVS

                  Name: KVS_R_Port1

                  Redundancy : 5 copies, with CRC with algorithm CRC_J1850

                  Path: ``/opt/vrte/share/demo/str-aap-ara-per/update-install/kvs1``

                  UpdateStrategy: KEEP_EXISTING

                  ============  ================  ==============
                  Name          Value             UpdateStrategy
                  ============  ================  ==============
                  -             no entry          -
                  ============  ================  ==============


            **Expected Result:**

               Manifest exists

         #. Delete application data

            **Description**

               Delete any data stored for the application by removing all content in the folder ``/opt/vrte/dynamic/share/fs1``
               Delete any data stored for the application by removing all content in the folder ``/opt/vrte/dynamic/share/kvs1``

            **Expected Result:**

               No data is stored for the application


      - Scenario 1: Open Key-Value storage

        #. Prepare test environment

           **Description**

              Execute Scenario Test Preparation.

           **Expected Result**

              Scenario was executed successfully

        #. Install/Open KVS

           **Description**

              Call ``OpenKeyValueStorage("KVS_R_Port1")``

           **Expected Result**

              Folders and files have been created and filled with empty content

        #. Check MINIMUM_SUSTAINED_SIZE

           **Description**

              check with recursive ``stat`` calls that ``/opt/vrte/dynamic/share/kvs1``
              is >= MINIMUM_SUSTAINED_SIZE

           **Expected Result**

              true


      - Scenario 2: Add several key-value pairs with total payload < MINIMUM_SUSTAINED_SIZE

        #. Prepare test environment

           **Description**

              Execute Scenario Test Preparation.

           **Expected Result**

              Scenario was executed successfully

        #. Install/Open KVS

           **Description**

              Call ``OpenKeyValueStorage("KVS_R_Port1")``

           **Expected Result**

              Folders and files have been created and filled with empty content

        #. LOOP start

        #. create unique keys

           **Description**

              Call ``SetValueToRamtable``

              Call ``SyncToStorage``

           **Expected Result**

              Folders and files have bigger content, but filler file shrinks

        #. Check MINIMUM_SUSTAINED_SIZE

           **Description**

              check with recursive ``stat`` calls that ``/opt/vrte/dynamic/share/kvs1``
              is >= MINIMUM_SUSTAINED_SIZE

           **Expected Result**

              true

        #. goto LOOP until payload of KVS is >= MINIMUM_SUSTAINED_SIZE

        #. Check filler file is empty

           **Description**

              check with recursive ``stat`` calls that ``/opt/vrte/dynamic/share/kvs1`` size

           **Expected Result**

              zero


      - Scenario 3: Add several key-value pairs with total payload >= MINIMUM_SUSTAINED_SIZE

        #. Prepare test environment

           **Description**

              Execute Scenario Test Preparation.

           **Expected Result**

              Scenario was executed successfully

        #. LOOP1 start

        #. create unique keys

           **Description**

              Call ``SetValueToRamtable``

           **Expected Result**

              Folders and files have bigger content, but filler file shrinks

        #. goto LOOP1  until payload of KVS is >= MINIMUM_SUSTAINED_SIZE

        #. write data to disk

              Call ``SyncToStorage``

        #. Check filler file is empty

           **Description**

              check with  ``stat`` call that ``/opt/vrte/dynamic/share/kvs1/filler`` size

           **Expected Result**

              zero

        #. LOOP2 start

        #. remove unique keys

           **Description**

              Call ``RemoveKey``

              Call ``SyncToStorage``

           **Expected Result**

              Folders and files have minor content, but filler file grows

        #. Check MINIMUM_SUSTAINED_SIZE

           **Description**

              check with recursive ``stat`` calls that ``/opt/vrte/dynamic/share/kvs1``
              is >= MINIMUM_SUSTAINED_SIZE

           **Expected Result**

              true

        #. goto LOOP2  until last key deleted


      - Scenario 4: Add several key-value pairs with payload >= MINIMUM_SUSTAINED_SIZE and then remove all of them

        #. Prepare test environment

           **Description**

              Execute Scenario Test Preparation.

           **Expected Result**

              Scenario was executed successfully

        #. LOOP start

        #. create unique keys

           **Description**

              Call ``SetValueToRamtable``

           **Expected Result**

              Folders and files have bigger content, but filler file shrinks

        #. goto LOOP until payload of KVS is >= MINIMUM_SUSTAINED_SIZE

        #. save data

           Call ``SyncToStorage``

        #. discard data

           Call ``RemoveAllKeys``

        #. save data

           Call ``SyncToStorage``

        #. Check MINIMUM_SUSTAINED_SIZE

           **Description**

              check with recursive ``stat`` calls that ``/opt/vrte/dynamic/share/kvs1``
              is >= MINIMUM_SUSTAINED_SIZE

           **Expected Result**

              true


      - Scenario 5: Open file storage

        #. Prepare test environment

           **Description**

              Execute Scenario Test Preparation.

           **Expected Result**

              Scenario was executed successfully

        #. open and close file once

           **Description**

              Call ``OpenFileStorage("FS_R_Port1")``

           **Expected Result**

              no error

        #. Check MINIMUM_SUSTAINED_SIZE

           **Description**

              check with recursive ``stat`` calls that ``/opt/vrte/dynamic/share/fs1``
              is >= MINIMUM_SUSTAINED_SIZE

           **Expected Result**

              true


      - Scenario 6: ``OpenFileStorage()``, loop of ``WriteBinary`` and ``SyncToFile()`` are called on a file storage

        #. Prepare test environment

           **Description**

              Execute Scenario Test Preparation.

           **Expected Result**

              Scenario was executed successfully

        #. open file storage

           **Description**

              Call ``OpenFileStorage("FS_R_Port1")``

           **Expected Result**

              no error

        #. open file write only

           **Description**

              Call ``OpenFileWriteOnly``

           **Expected Result**

              no error

        #. LOOP start

        #. write binary content

           **Description**

              Call ``WriteBinary`` with some bytes

              Call ``SyncToFile``

           **Expected Result**

              Folders and files have bigger content, but filler file shrinks

        #. Check MINIMUM_SUSTAINED_SIZE

           **Description**

              check with recursive ``stat`` calls that ``/opt/vrte/dynamic/share/fs1``
              is >= MINIMUM_SUSTAINED_SIZE

           **Expected Result**

              true

        #. goto LOOP until payload of KVS is >= MINIMUM_SUSTAINED_SIZE

        #. Check filler file is empty

           **Description**

              check with  ``stat`` call that ``/opt/vrte/dynamic/share/kvs1/filler`` size

           **Expected Result**

              zero


      - Scenario 7: Append data into an existing binary file in several iteration until MINIMUM_SUSTAINED_SIZE is written

        #. Prepare test environment

           **Description**

              Execute Scenario Test Preparation.

           **Expected Result**

              Scenario was executed successfully

        #. open file storage

           **Description**

              Call ``OpenFileStorage("FS_R_Port1")``

           **Expected Result**

              no error

        #. open file write only

           **Description**

              Call ``OpenFileWriteOnly``

           **Expected Result**

              no error

        #. LOOP start

        #. write binary content

           **Description**

              call ``SetPosition`` to the end of the file

              Call ``WriteBinary`` with some bytes

              Call ``SyncToFile``

           **Expected Result**

              Folders and files have bigger content, but filler file shrinks

        #. check MINIMUM_SUSTAINED_SIZE

           **Description**

              check with recursive ``stat`` calls that ``/opt/vrte/dynamic/share/fs1``
              is >= MINIMUM_SUSTAINED_SIZE

           **Expected Result**

              true

        #. save state of filler

           **Description**

              save current size of the filler file

           **Expected Result**

              >= 0

        #. move and write binary content

           **Description**

              call ``SetPosition`` into existing file size area

              Call ``WriteBinary`` with some bytes that does increase file size

              Call ``SyncToFile``

        #. check state of filler

           **Description**

              check current size of the filler file with save size

           **Expected Result**

              equal

        #. goto LOOP until payload of KVS is >= MINIMUM_SUSTAINED_SIZE


      - Scenario 8: Write into a new text file in several iteration until MINIMUM_SUSTAINED_SIZE is written

        #. Prepare test environment

           **Description**

              Execute Scenario Test Preparation.

           **Expected Result**

              Scenario was executed successfully

        #. open file storage

           **Description**

              Call ``OpenFileStorage("FS_R_Port1")``

           **Expected Result**

              no error

        #. open file write only

           **Description**

              Call ``OpenFileWriteOnly``

           **Expected Result**

              no error

        #. LOOP start

        #. write binary content

           **Description**

              Call ``WriteText`` with some bytes

              Call ``SyncToFile``

           **Expected Result**

              Folders and files have bigger content, but filler file shrinks

        #. Check MINIMUM_SUSTAINED_SIZE

           **Description**

              check with recursive ``stat`` calls that ``/opt/vrte/dynamic/share/fs1``
              is >= MINIMUM_SUSTAINED_SIZE

           **Expected Result**

              true

        #. goto LOOP until payload of KVS is >= MINIMUM_SUSTAINED_SIZE

        #. Check filler file is empty

           **Description**

              check with  ``stat`` call that ``/opt/vrte/dynamic/share/kvs1/filler`` size

           **Expected Result**

              zero


      - Scenario 9: Set different sizes of the file

        #. Prepare test environment

           **Description**

              Execute Scenario Test Preparation.

           **Expected Result**

              Scenario was executed successfully

        #. open file storage

           **Description**

              Call ``OpenFileStorage("FS_R_Port1")``

           **Expected Result**

              no error

        #. open file write only

           **Description**

              Call ``OpenFileWriteOnly``

           **Expected Result**

              no error

        #. LOOP start

           **Description**

              set ``counter`` to 1

        #. increase file size

           **Description**

              Call ``SetFileSize`` with ``counter``

              Call ``SyncToFile``

           **Expected Result**

              Folders and files have bigger content, but filler file shrinks

        #. Check MINIMUM_SUSTAINED_SIZE

           **Description**

              check with recursive ``stat`` calls that ``/opt/vrte/dynamic/share/fs1``
              is >= MINIMUM_SUSTAINED_SIZE

           **Expected Result**

              true

        #. goto LOOP until payload of KVS is >= MINIMUM_SUSTAINED_SIZE

        #. Check filler file is empty

           **Description**

              check with  ``stat`` call that ``/opt/vrte/dynamic/share/kvs1/filler`` size

           **Expected Result**

              zero


      - Scenario 10: Delete an existing file with size > MINIMUM_SUSTAINED_SIZE

        #. Prepare test environment

           **Description**

              Execute Scenario Test Preparation.

           **Expected Result**

              Scenario was executed successfully

        #. open file storage

           **Description**

              Call ``OpenFileStorage("FS_R_Port1")``

           **Expected Result**

              no error

        #. open file write only

           **Description**

              Call ``OpenFileWriteOnly``

           **Expected Result**

              no error

        #. write binary data

           **Description**

              Call ``WriteBinary`` with number of bytes that does set the total payload > MINIMUM_SUSTAINED_SIZE

              Call ``SyncToFile``

           **Expected Result**

              no error

        #. Check filler file is empty

           **Description**

              check with  ``stat`` call that ``/opt/vrte/dynamic/share/kvs1/filler`` size

           **Expected Result**

              zero

        #. delete file

           **Description**

              Call ``DeleteFile``

              check payload

           **Expected Result**

              payload == 0

        #. Check MINIMUM_SUSTAINED_SIZE

           **Description**

              check with recursive ``stat`` calls that ``/opt/vrte/dynamic/share/fs1``
              is >= MINIMUM_SUSTAINED_SIZE

           **Expected Result**

              true


      - Scenario 11: Reset file to its initial content (Empty)

        #. Prepare test environment

           **Description**

              Execute Scenario Test Preparation.

           **Expected Result**

              Scenario was executed successfully

        #. open file storage

           **Description**

              Call ``OpenFileStorage("FS_R_Port1")``

           **Expected Result**

              no error

        #. open file write only

           **Description**

              Call ``OpenFileWriteOnly``

           **Expected Result**

              no error

        #. write binary data

           **Description**

              Call ``WriteBinary`` with number of bytes that does set the total payload > MINIMUM_SUSTAINED_SIZE

              Call ``SyncToFile``

           **Expected Result**

              no error

        #. Check filler file is empty

           **Description**

              check with  ``stat`` call that ``/opt/vrte/dynamic/share/kvs1/filler`` size

           **Expected Result**

              zero

        #. reset file

           **Description**

              Call ``ResetFile``

              check payload

           **Expected Result**

              payload == 0

        #. Check MINIMUM_SUSTAINED_SIZE

           **Description**

              check with recursive ``stat`` calls that ``/opt/vrte/dynamic/share/fs1``
              is >= MINIMUM_SUSTAINED_SIZE

           **Expected Result**

              true
