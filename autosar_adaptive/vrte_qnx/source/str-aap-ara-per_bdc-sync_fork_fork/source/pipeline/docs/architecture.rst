########
Pipeline
########

.. sw_comp:: SW component Pipeline
   :id: SC_PER_PIPELINE
   :status: accepted

    Contains the handling of recovery and redundancy and the file system abstraction.

    The ``pipeline`` software component was created to allow for both types of storages (FS and KVS) to use the same
    mechanisms for read/write operations on the filesystem and for redundancy so that the same code can be used for
    both types of storage.

    FS Pipeline: 

    .. uml::

       package "ara::per" as P1{
       component FS
       }
       package pipeline{
       component CBlk2Io
       component Redundancy
       component CBlockDriver
       CBlk2Io->Redundancy
       Redundancy->CBlockDriver
       }

       FS .-> pipeline:createFsPipe


    KVS Pipeline:

    .. uml::

       package "key_value_storage" as P1{
       component KvsImpl
       }
       package pipeline{
       component CBlockDriver
       component Redundancy
       Redundancy->CBlockDriver
       }

       KvsImpl .-> pipeline:createKvsPipe

   **Detailed Design**: :doc:`detailed_design`

****************
Design Decisions
****************

.. des_dec:: Use an internal buffer for writing and reading to files in a FileStorage
   :id: DD_FS_INTERNAL_BUFFER
   :status: accepted
   :relates_to: SC_PER_PIPELINE

   The FileStorage pipeline shall use an internal buffer to accommodate buffering the write and read operations to files.
   This way users are able to write and read to files in chunks of any size, and the pipeline will handle the
   underlying file system in chunks of the size of the internal buffer. Buffering the read and write operations to files
   is necessary to avoid having to read/write to the file system for every read/write operation, which would be very
   inefficient.


.. des_dec:: The size of the internal buffer shall be equal to a block size
   :id: DD_FS_INTERNAL_BUFFER_SIZE
   :status: accepted
   :relates_to: SC_PER_PIPELINE

   The internal buffer shall be equal to the block size, which has a default value of 4096 bytes. This way, the user can
   configure a block size to control the size of the read/write operations done on the filesystem.


.. des_dec:: Use the factory pattern for creating pipelines
   :id: DD_PIPELINE_FACTORY
   :status: accepted
   :relates_to: SC_PER_PIPELINE

   The factory pattern is used to create pipelines.

   The pattern was chosen so that the pipeline can be constructed with one call instead of the caller having to 
   call multiple functions and construct several different pipes to create the pipeline. Using the factory pattern
   also allows for using more descriptive functions for constructing the pipeline, since the classes are not tied to
   either FS or KVS.


.. des_dec:: WriteBinary supports zero bytes
   :id: DD_WRITE_BINARY_ZERO_BYTES
   :status: accepted
   :relates_to: SC_PER_PIPELINE

   In the absence of any other errors, the pipeline shall not return an error when WriteBinary is called with zero bytes.
   Instead, the function shall return successfully with zero bytes written. Sized IO functions in standards usually
   elaborate on what happens if zero bytes are passed. AUTOSAR makes no distinction here, so we explicitly guarantee
   the POSIX behaviour for write (i.e. no error just because the size is zero) It was decided that an error shall not
   be returned, as it eases application development.


.. des_dec:: Use a modular approach for access to the underlying operating system
   :id: DD_MODULAR_ACCESS_TO_UNDERLYING_OS
   :status: accepted
   :relates_to: SC_PER_PIPELINE

   The pipeline shall use a modular approach for access to the underlying OS. This means that read/write/seek operations
   shall be implemented using an abstract interface class in order to allow for different implementations of the
   interface for different OSes.


.. des_dec:: GetSize() includes data in the buffer that has not yet been persisted on file
   :id: DD_GETSIZE_UNWRITTEN_DATA
   :status: accepted
   :relates_to: SC_PER_PIPELINE

   The GetSize() function shall return the size of the file, including data in the buffer that has not yet been
   persisted on file. This is to avoid confusion for the user, as otherwise the function would return the size of the
   file on disk, which does not include any of the data in the buffer that has not yet been persisted on file by the
   user.


.. des_dec:: During recovery, CRC matching takes priority over M-out-of-N matching
   :id: DD_CRC_MATCHING_PRIORITY
   :status: accepted
   :relates_to: SC_PER_PIPELINE

   If both CRC and M-out-of-N redundancy are enabled, during implicit recovery, if any of the redundant copies matches
   the cached CRC value, recovery happens from that redundant copy, even if there were M identical copies. This is done
   because we want to treat all redundant copies as equal candidates for the "golden copy", and in case M copies were
   corrupted identically, they don't take prevalence over the correct values.


**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_PER_PIPELINE" in satisfied_by
   :style: table
   :columns: id;status,title


***************
Tested by (SCT)
***************

.. needtable::
   :filter: type == "test_spec" and "SC_PER_PIPELINE" in tests
   :style: table
   :columns: id;status
