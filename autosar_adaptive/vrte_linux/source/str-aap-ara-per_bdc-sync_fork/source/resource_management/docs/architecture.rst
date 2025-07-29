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

   This component was created to maintain maximum size limit specified with each storages.

.. des_dec:: Definition of size 
   :id: DD_DEFINITION_OF_SIZE
   :status: accepted
   :relates_to: SC_PER_RESOURCE_MANAGEMENT

   SizeObserver treats not size on disk but size of a file or a directory.

.. des_dec:: Minimum size management
   :id: DD_MINIMUM_SIZE_MANAGEMENT
   :status: accepted
   :relates_to: SC_PER_RESOURCE_MANAGEMENT

   Minimum size management logic is dierted from SizeObserver.
   SizeObserver adjusts with fill file if a file size is less than ensured minimum size.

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
   
