###########
FileStorage
###########

.. sw_comp:: SW component FileStorage
   :id: SC_PER_FILE_STORAGE
   :status: accepted
   
   Contains the functionality for FileStorage.
   
   **Detailed Design**: :doc:`detailed_design`
   

*****************
Design  Decisions
*****************

.. des_dec:: Create FileStorage component
   :id: DD_CREATE_SC_PER_FILE_STORAGE
   :status: accepted
   :relates_to: SC_PER_FILE_STORAGE

   ara-per consists of KVS and FS - thus the creation of a component FileStorage was only logical.

.. des_dec:: FileStorage Recovery
   :id: DD_RECOVER_FILE_STORAGE
   :status: accepted
   :relates_to: SC_PER_FILE_STORAGE

   Recovery of a file can be implemented using two approaches

     - Approach 1 ``recover with Element Crc`` It will calculate element crc on each redundant file
       and if any of redundant file's crc matches with stored element crc then that copy or file will
       be considered as golden copy and data will be retrieved from it.

     - Approach 2 ``bytewise selection`` Here Recovery shall be done byte wise reading each byte 
       separately instead of whole block at a time. GetChar can be used to read byte by byte.

   If recovery is not possible with any of the approaches then recovery of further blocks shall be 
   terminated.
   In such scenario file will be set to its initial content by calling ``ResetFile``.


   New functions ``ReadAccessorImpl::RecoverData`` is implemented which returns recovered block data,
   Further ``recover(block,blockId)`` is added in pipeline which keeps recovery separate from 
   basic read operation.


   For Fs, call to ``recover()`` happens via ``CBlk2Io::RecoverData`` , RecoverData uses ``CBlk2Io::ReadText(n)``
   to recover a block of data for ``blocksize=4096`` but it separates the call to recover from read
   inside ``CBlk2Io::PipeReadFwd`` by setting its bool variable ``recovery`` to true

   .. note::
      - Approach 2 : ``bytewise selection`` was considered but this is not yet Implemented, current 
        recovery is done using Approach 1 only
      
      - Dropped Ideas: ``Shrinking window`` was also considered , here if a block is faulty
        then it is broken into further smaller blocks and redundancy check is verified on the reduced block.
        The size is keep on reducing to a predefined minimum size until faulty block is recovered.
        The idea is dropped for its complexity and being more time consuming.

   .. note::
      - To be discussed: Current approach for RecoverFile make use of a temp file to store all recovered data,
        which at the end would be written back to the original file and tempFile gets deleted.
        It might affect the performance, ``delta-update`` strategy is needed to be discussed for the solution.



.. des_dec:: GetCurrentFileSize() returns kFileNotFound if no configuration found for a FileStorage
   :id: DD_GET_CURRENT_FILE_SIZE_NO_CONFIGURATION
   :status: accepted
   :relates_to: SC_PER_FILE_STORAGE

   As there is no suitable error code to return if no configuration found for a FileStorage,
   kFileNotFound error is returned from GetCurrentFileSize()


.. des_dec:: GetCurrentFileSize() uses the master file to determine the current file size
   :id: DD_GET_CURRENT_FILE_SIZE_MASTER_FILE
   :status: accepted
   :relates_to: SC_PER_FILE_STORAGE

   The only instance of the file that is accessed as readable for the user is the master file, therefore as per
   SWS_PER_00493, the master file's size shall be returned. If the master file is missing, GetCurrentFileSize()
   returns kIntegrityCorrupted.


.. des_dec:: FileExists() and GetAllFileNames() do not handle redundancy checks
   :id: DD_FILE_CHECKS_SKIP_REDUNDANCY_CHECKS
   :status: accepted
   :relates_to: SC_PER_FILE_STORAGE

   The functions check to see that the file directory is present, and does not execute any checks on the structural
   integrity or content validity of the files.


.. des_dec:: GetCurrentFileStorageSize() size calculation
   :id: DD_GET_CURRENT_FILE_STORAGE_SIZE_CALCULATION
   :status: accepted
   :relates_to: SC_PER_FILE_STORAGE

   For the calculation of the current file storage size, the following are taken into account:
   - All file storage data

     - FS directory

     - FileStateInfo.csv file

     - File directory, including its contents (master file, redundant copies, crc file)

   - Update backups stored in the backup directory

   - Filler file (if minimumSustainedSize is configured)

   As per requirement SWS_PER_00492, the metadata in the central storage is not counted towards the size.

   WorkTransaction copies are not counted towards this size, because the requirement states that the size is only
   accurate if no other operation on the storage takes place at the same time.


.. des_dec:: RecoverFile() and RecoverAllFiles() returning PerErrc::kExtRecoveryFailed in failure cases
   :id: DD_RECOVER_FILES_RETURNING_KEXTRECOVERYFAILED
   :status: accepted
   :relates_to: SC_PER_FILE_STORAGE

   If the recovery of a file using RecoverFile() or FileStorage using RecoverAllFiles() fails due to reason that do not
   fit the other error codes, PerErrc::kExtRecoveryFailed is returned. This error code should only be returned if the
   File or FileStorage can still be reset using ResetFile or ResetAllFiles().

   This error code was added, because:
     - If the storage directory or user_data directory is missing, recovery will not be possible, but the storage can
       still be reset to its initial values with ResetAllFiles(). We return this error so that the user is aware that
       a reset is required, rather than implicitly resetting the storage.

     - If the crc file is missing when calling RecoverFile(), we cannot guarantee that the file is not corrupted, so
       we return this error code to indicate that the file should be reset.


.. des_dec:: RecoverAllFiles() behaviour with partial recoveries
   :id: DD_RECOVER_ALL_FILES_PARTIAL_RECOVERY
   :status: accepted
   :relates_to: SC_PER_FILE_STORAGE

   If ``RecoverAllFiles()`` only succeeds in recovering some of the files in the storage, the user should have a way of determining which ones of the files have
   failed recoveries.

   In order to do that, the callback registered with ``RegisterRecoveryReportCallback()`` needs to be called at the end of the ``RecoverAllFiles()`` execution. For
   successfully recovered files, a callback with ``RecoveryReportKind.kFileRecovered`` shall be called, with the recovered files listed in the ``reportedElements``
   vector, and conversely, for files where recovery has failed, ``RecoveryReportKind.kFileRecoveryFailed`` shall be used.

   If all of the files are recovered successfully, the function should return successfully. If only some files are recovered, the error code
   ``PerErrc::kExtPartialRecovery`` shall be returned. In the case that none of the files were recovered, ``PerErrc::kExtRecoveryFailed`` can be used.
   
   RecoverAllFiles() behaviour

   .. uml:: RecoverAllFilesFunctionality.puml

   RecoverFile() behaviour

   .. uml:: RecoverFileFunctionality.puml


**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_PER_FILE_STORAGE" in satisfied_by
   :style: table
   :columns: id;status,title


***************
Tested by (SCT)
***************

.. needtable::
   :filter: type == "test_spec" and "SC_PER_FILE_STORAGE" in tests
   :style: table
   :columns: id;status
   
