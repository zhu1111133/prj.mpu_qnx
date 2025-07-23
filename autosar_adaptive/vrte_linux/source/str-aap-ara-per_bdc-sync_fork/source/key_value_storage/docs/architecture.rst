###############
KeyValueStorage
###############

.. sw_comp:: SW component KeyValueStorage
   :id: SC_PER_KEY_VALUE_STORAGE
   :status: accepted
   
   Contains the functionality for KeyValueStorage.
   
   **Detailed Design**: :doc:`detailed_design`
   

*****************
Design  Decisions
*****************

.. des_dec:: Create KeyValueStorage component
   :id: DD_CREATE_SC_PER_KEY_VALUE_STORAGE
   :status: accepted
   :relates_to: SC_PER_KEY_VALUE_STORAGE

   ara-per consists of KVS and FS - thus the creation of a component KeyValueStorage was only logical.

.. des_dec:: Key Value Storage Recovery
   :id: DD_RECOVER_KEY_VALUE_STORAGE
   :status: accepted
   :relates_to: SC_PER_KEY_VALUE_STORAGE

   Recovery of a key value can be implemented using the following approaches
   
     - Approach 1 **recover data until stream is corrupted** read the data stream 
       with ``recover(block,blockId)`` until the data is broken.

       After all read the default values and insert all values that are not set before.
         
     - Approach 2 **recover data from magics in blocks** read the data block per block with
       ``recover(block,blockId)``. If the data block is readable then find the magic in data stream
       that marks the beginning of a key value.
       Check if the current block contains the complete data of the key and reconstruct the key. If the key value
       is continued in the next data block, check if this block is readable also and reconstruct the key
       in this case.
       If the block is not readable than skip the block, try to read the next one. If this is readable, search
       for the next magic in the data stream.
     
       After all read the default values and insert all values that are not set before.

       **Decision**

            - Approach 2 : **recover data from magics in blocks** was considured because it is stronger than
              Approach 1, but cannot be taken currently because it has problems:
              In the current implementation the magic can also be part of the payload, so it is not possible to
              find a 100% valid entry point for each key. Another problem is the the length of each entry
              is not secured by a checksum, so it can result into unpredictable results.
        
              A solution might be to secure the length with an additional checksum and by reading over it and check if
              a magic with a validate offset will point to the next magic to check that the first magic point to
              a valid header.
              
              A story will be created to add the additional checksum into the file format 
              and then the **Approach 2** can be implemented.

.. des_dec:: internal format of KVS structure mapped to blocks
   :id: DD_KVS_STRUCT_INTERNAL_FORMAT
   :status: accepted
   :relates_to: SC_PER_KEY_VALUE_STORAGE

      The "MetaData" needs its own CRC, because this can be used to seek from
      one "KeyValue" to the next without reading the payload but with validated offsets.

      - Approach 1 : The first proposal of the internal struct has separated key an value data
        with its own CRCs. 

        .. uml:: kvs_struct.puml

      - Approach 2 : The second proposal has a view only to "MetaData" and "Payload" with
        one CRC for both of it.

        .. uml:: kvs_struct_compact.puml

      **Decision**
      
          - Approach 1 is taken because the key can be read with CRC validation without reading the value. This can be useful in
            some future use cases.

.. des_dec:: block format of KVS or File storage
   :id: DD_BLOCK_INTERNAL_FORMAT
   :status: accepted
   :relates_to: SC_PER_KEY_VALUE_STORAGE
   
      A file (the KVS is only a special file in this case) is parted into different blocks.
      The block format of ara::per must support 2 features that makes the data security and the data recovery
      possible. Data security is done via CRC over blocks. For this CRC there are two approaches:
      
      - Approach 1 : The CRC for each block are hold as separate file. The advantage is that the copy of the files are plain readable because
        the data is not disturbed with additional CRC data. The disadvantage is that if the CRC file is corrupted,
        CRC is gone completely.

        .. uml:: crc_moon_struct.puml
        
      - Approach 2 : The CRC for each block is integrated into each file block of the data. The advantage is that the CRC support is
        only lost if all data blocks are corrupted. The disadvantage is that there exists no clean data in the file system.

        .. uml:: moon_struct.puml

      **Decision**
      
          - Approach 1 is taken because the file format of the copy does not change if the CRC feature is disabled by the user and
            it represents more the M out of N character if it is done this way. For recovering scenarios the separate CRC file can also
            play the role of copy number *n+1*. 

.. des_dec:: KeyValueStorage::SyncToStorage behaviour
   :id: DD_SYNCTOSTORAGEBEHAVIOUR
   :status: accepted
   :relates_to: SC_PER_KEY_VALUE_STORAGE

      The behaviour of KeyValueStorage::SyncToStorage is ambiguous within the AUTOSAR specification as to whether the synchronisation is synchronous or asynchronous.

      **Decision**

      Customer expectation is that the behaviour shall be synchronous, e.g. when the call completes, data shall be synced to disk.


.. des_dec:: GetCurrentKeyValueStorageSize() size calculation
   :id: DD_GET_CURRENT_Key_VALUE_STORAGE_SIZE_CALCULATION
   :status: accepted
   :relates_to: SC_PER_KEY_VALUE_STORAGE

   For the calculation of the current key-value storage size, the following are taken into account:
   - KVS directory, including its contents (master file, redundant copies, crc file)

   - Update backups stored in the backup directory

   - Filler file (if minimumSustainedSize is configured)

   As per requirement SWS_PER_00491, the metadata in the central storage is not counted towards the size.

   WorkTransaction copies are not counted towards this size, because the requirement states that the size is only
   accurate if no other operation on the storage takes place at the same time.


**********************
Satisfies Requirements
**********************

.. needtable::
   :filter: type == "sw_req" and "SC_PER_KEY_VALUE_STORAGE" in satisfied_by
   :style: table
   :columns: id;status,title


***************
Tested by (SCT)
***************

.. needtable::
   :filter: type == "test_spec" and "SC_PER_KEY_VALUE_STORAGE" in tests
   :style: table
   :columns: id;status
   
