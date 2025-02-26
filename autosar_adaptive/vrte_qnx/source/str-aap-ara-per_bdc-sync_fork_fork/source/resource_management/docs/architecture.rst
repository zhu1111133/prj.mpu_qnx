###################
Resource_management
###################

.. sw_comp:: SW component Resource_management
   :id: SC_PER_RESOURCE_MANAGEMENT
   :status: accepted
   
   Contains the implementation for resource management functionality
   
   **Detailed Design**: :doc:`detailed_design`
   
*****************
Design  Decisions
*****************

.. des_dec:: Create Resource_management component
   :id: DD_CREATE_SC_PER_RESOURCE_MANAGEMENT
   :status: accepted
   :relates_to: SC_PER_RESOURCE_MANAGEMENT

   This component was created to maintain minimum and maximum size limits configured for individual storages.

.. des_dec:: minimumSustainedSize
   :id: DD_MINIMUM_SUSTAINED_SIZE
   :status: draft
   :relates_to: SC_PER_RESOURCE_MANAGEMENT

   - Approach 1 **minimumSustainedSize using a file mounted as a filesystem** use a file as a filesystem for all the
     required data for a storage. The file system has as initial size the `minimumSustainedSize`. If the needed size
     grows over that minimal size, the size must be adjusted.

   - Approach 2 **minimumSustainedSize using a dummy file** create a dummy file next to the copies of redundancy
     data files that has an initial size equivalent to `minimumSustainedSize`. If the content in the data files grows,
     the dummy file is resized accordingly. If the data files are bigger than `minimumSustainedSize`, the dummy size
     has to have the size of zero.

     **Decision**

        Approach 1 has the disadvantage that a POSIX system does not support a filesystem that supports
        creation on a file and resizing it in runtime.
        Approach 2 depends only on the ability of resizing of a file, which can be done with the POSIX function
        `truncate`.

        Approach 2 is the preferred solution because it uses only functions that are supported by all POSIX systems.

.. des_dec:: Definition of size 
   :id: DD_DEFINITION_OF_SIZE
   :status: accepted
   :relates_to: SC_PER_RESOURCE_MANAGEMENT

   The size reserved and maintained by SizeObserver shall be treated as:
   - For files: the size of the content of the file(s), not the full space occupied on disk
   - For directories: the occupied size of a directory on disk (i.e. 1 block size)

.. des_dec:: Minimum size management
   :id: DD_MINIMUM_SIZE_MANAGEMENT
   :status: accepted
   :relates_to: SC_PER_RESOURCE_MANAGEMENT

   The SizeObserver class manages the logic of minimum size configured with `minimumSustainedSize`. The minimum size is
   ensured by a filler file. The filler file is created when the size of a file or a directory is less than the minimum
   size. The filler file is removed when the size of a file or a directory is more than the minimum size. The size of
   the file is adjusted whenever reserved storage is confirmed.

.. des_dec:: Maximum size limitation
   :id: DD_MAXIMUN_SIZE_LIMITATION
   :status: accepted
   :relates_to: SC_PER_RESOURCE_MANAGEMENT

   Manage a file size not to be over limit size at APIs below

   - FS/KVS
      UpdatePersistency()
   - FS
      RecoverAllFiles()
      ResetAllFiles()
      FileStorage::DeleteFile()
      FileStorage::RecoverFile()
      FileStorage::ResetFile()
      ReadWriteAccessor::WriteText()
      ReadWriteAccessor::WriteBinary()
      ReadWriteAccessor::operator<<
   - KVS
      SyncToStorage()

.. des_dec:: Minimum size management in case of storage being removed via ResetPersistency
   :id: DD_MINIMUM_SIZE_MANAGEMENT_RESET_PERSISTENCY
   :status: accepted
   :relates_to: SC_PER_RESOURCE_MANAGEMENT

      ResetPersistency() is used to remove persistent data before an Adaptive Application is removed. Therefore, if ResetPersistency()
      is called, the minimum size is not maintained until the storage is installed again.

.. des_dec:: Directory size effect on size calculation
   :id: DD_SIZE_MANAGEMENT_DIR_SIZE
   :status: accepted
   :relates_to: SC_PER_RESOURCE_MANAGEMENT

      When calculating storage size, all directories directly linked to it are counted towards the full size of it. This includes for
      example the dir pointed to by the storage's uri, the backup directory and user data directory. The only exception is the work
      transaction directory and its contents, which are not counted towards the total size. This is done because the work transaction
      files are a transient resource, and the files in the directory are copied multiple times per write operation, which would cause
      an unreasonable number of adjustments to the filler file.


**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_PER_RESOURCE_MANAGEMENT" in satisfied_by
   :style: table
   :columns: id;status,title


***************
Tested by (SCT)
***************

.. needtable::
   :filter: type == "test_spec" and "SC_PER_PERSISTENCY" in tests
   :style: table
   :columns: id;status
   
