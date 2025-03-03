#####################
Software Architecture
#####################

.. needflow:: Package overview
    :filter: is_need and (type == "package" or type == "sw_bin" or type == "pub_if")
    :link_types: includes
    :show_link_names:
    :scale: 80%
    :config: lefttoright

*************
Build Package
*************

per-lib
=======

.. package:: AraPer
    :id: BP_ARA_PER
    :status: accepted
    :includes: SB_LIB_RB_PER

      ``per-lib`` Conan Package.

      Here are the provided binaries:

      .. needflow::
         :filter: ('BP_ARA_PER' in id) or ('BP_ARA_PER' in includes_back)
         :link_types: includes
         :show_link_names:
         :scale: 80%
         :config: lefttoright

********
Binaries
********

librb-per.so
============

.. sw_bin:: librb-per.so
   :id: SB_LIB_RB_PER
   :status: accepted
   :includes:  SC_PER_ARA_PER,
               SC_PER_PERSISTENCY,
               SC_PER_KEY_VALUE_STORAGE,
               SC_PER_FILE_STORAGE,
               SC_PER_CONFIG,
               SC_PER_PIPELINE,
               SC_PER_RESOURCE_MANAGEMENT,
               SC_PER_UPDATE_INSTALL,
               SC_PER_UTILS
   :bin_type: shared_lib
   :safety_level: ASIL-B

   Persistency library enables adaptive application to access the underlying filesystem by exposing the ara::per interface.

   |
   | ** Overview

   .. uml:: sw-components-overview-perlib.puml
      :align: center
      :scale: 80%

   |
   | **Provided Interfaces:**

   .. needflow::
       :filter: (('SB_LIB_RB_PER' in id) or ('SB_LIB_RB_PER' in includes_back)) and (type == "sw_bin" or type == "pub_if")
       :link_types: includes
       :show_link_names:
       :scale: 80%
       :config: lefttoright


   |
   | **Composition:**

   .. needflow::
       :filter: (('SB_LIB_RB_PER' in id) or ('SB_LIB_RB_PER' in includes_back)) and (type == "sw_bin" or type == "sw_comp")
       :link_types: includes
       :show_link_names:
       :scale: 80%
       :config: lefttoright

   |
   | **Binary Dependencies:**

   .. uml:: binary-dependencies-perlib.puml
       :align: center
       :scale: 80%

*****************
Public Interfaces
*****************

.. pub_if:: AraPer
   :id: PUB_ARA_PER
   :status: accepted
   :realized_by: SC_PER_ARA_PER


*************
Configuration
*************

.. config:: str_<processName>__<SWCL>_flatcfg.bin
    :id: CFG_PER_LIB
    :status: draft
    :cfg_type: file

    Persistency library configuration specifying storages and parameters for a single software cluster, based on the definitions of AUTOSAR TPS_ManifestSpecification.
    A configuration file is generated for every SoftwareCluster that uses Persistency.


Shared Library
==============

.. needflow:: Architecture of ara-per library
   :filter: is_need and (type == "sw_bin" or type == "pub_if" or type == "sw_comp")
   :link_types: includes, realized_by
   :show_link_names:


*******************
Software Components
*******************

.. uml:: sw-components-overview-perlib.puml

.. toctree::
   :maxdepth: 1

   ../../source/ara/per/docs/architecture.rst
   ../../source/config/docs/architecture.rst
   ../../source/file_storage/docs/architecture.rst
   ../../source/key_value_storage/docs/architecture.rst
   ../../source/persistency/docs/architecture.rst
   ../../source/pipeline/docs/architecture.rst
   ../../source/resource_management/docs/architecture.rst
   ../../source/update_and_install/docs/architecture.rst
   ../../source/utils/docs/architecture.rst

*****************
Design  Decisions
*****************

.. des_dec:: Get Size of Storage
   :id: DD_SIZE_OF_STORAGE
   :status: accepted
   :relates_to: SC_PER_PERSISTENCY

      A KVS or FS object is implemented at a number of directories. The directories contains the overhead
      that results from MoutofN and CRC and also backups. The total storage size of these should be returned.

      - Approach 1 : Use the already existing SizeObserverDriver to get the values. This has the
        advantage that the size of the objects can be calculated without any disk access.
        Another advantage is that the calculation is in the pipeline, so it is easier to held
        this in sync with the block driver implementation.
        The disadvantage is that this driver is blocked by concurrency prevention in the KVS and FS
        implementation. But this is required.
        Also the backup size cannot be calculated with this approach

      - Approach 2 : Use a helper function in FileSystemHelper to calculate the size.
        The disadvantage is that this is not part of the pipeline, so changes in the block driver
        can result in necessary changes here.
        The advantage is that this function also works if the object is in use because it is not
        blocked by the concurrency prevention of KVS and FS to fullfill the requirements.

      **Decision**

        - Approach 2 is taken because with approach 1 the requirement cannot be fullfilled completely


.. des_dec:: Data recovery
   :id: DD_RECOVERY
   :status: accepted
   :relates_to: SC_PER_PERSISTENCY

      There shall be two different kinds of *data recovery* : **implicit** and **best effort**. The differences are the following:

      +------------------------------+-----------------------------+
      |       **implicit**           |       **best effort**       |
      +==============================+=============================+
      |       fast                   |       accurate              |
      +------------------------------+-----------------------------+
      |       call on open           |       explicit call         |
      +------------------------------+-----------------------------+
      |       relies only on CRC     |       uses M out of N       |
      +------------------------------+-----------------------------+
      |       check only             |     repair and rewrite      |
      +------------------------------+-----------------------------+
      |       last data returned     |    can be last or initial   |
      +------------------------------+-----------------------------+
      |       can fail               |    if fail, take initial    |
      +------------------------------+-----------------------------+

      - Approach for **implicit recovery** on block level : Try to read the copy **0** for this block and check it with the CRC.
        If the CRC of this block does not fit, continue with the next copy and try to read and check it with CRC. Try all copies until
        CRC is correct or return an error if no copy build up the right CRC value. Write corrected data at the next sync call.

      - Approach for **implicit recovery** on file level : both *KeyValueStorage* and *FileStorage* need complete all blocks, in other case
        the *implicit* recovery fails.

      - Approach for **best effort recovery** on block level : build up the CRC of each copy of a block and count equal CRCs. Take also
        the CRC from the CRC file and count up the appearance of this CRC also up. Take the block content with the most number of appearances.
        Write corrected data immediately after reading.

      - Approach for **best effort recovery** on file level, it depends on the file type if a file that is only partially read can be replaced partly
        by the initial version (*KeyValueStorage*) or must be replaced completely by the initial version (*FileStorage*).


.. des_dec:: File structure
   :id: DD_FILE_STRUCTURE
   :status: accepted
   :relates_to: SC_PER_PERSISTENCY

      Internal files and metadata files are located as follows in the file system:

      ::

          /metadata_path/
          ├── storages.csv
          ├── backups.csv
          └── work_transaction/
              ├── storages.csv_backup
              └── storages.csv_temp
          /storage_path/
          ├── file_state_info.csv
          ├── filler
          ├── user_data/
          │   ├── file1/
          │   │   ├── master
          │   │   └── crc
          │   └── file2/
          │       ├── master
          │       └── crc
          ├── backup/
          │   └── user_data/
          │       ├── file1/
          │       │   ├── master
          │       │   └── crc
          │       └── file2/
          │           ├── master
          │           └── crc
          └── work_transaction/
              ├── file_state_info.csv_backup
              ├── file_state_info.csv_temp
              └── user_data/
                  ├── file1_backup/
                  │   ├── master
                  │   └── crc
                  └── file1_temp/
                      ├── master
                      └── crc


      The ``metadata_path`` and ``storage_path`` directory paths are configurable by the application.

      - ``metadata_path``

        - Path pointing to a directory in the filesystem where metadata related to all storages is stored

        - Configured with ``ProcessToMachineMapping.persistencyCentralStorageURI`` in the machine manifest

      - ``storage_path``

        - Path pointing to a directory in the filesystem where an individual storage (FS or KVS) is stored

        - Each File Storage or Key-Value Storage is configured separately in the application design manifest

          - ``PersistencyFileStorage.uri`` configures the path for a File Storage

          - ``PersistencyKeyValueStorage.uri`` configures the path for a Key-Value Storage

      - ``worktransaction/`` (:cpp:class:`utils::WorkTransaction`)

        - Directory containing temporary copies of files to ensure transaction safety for file writes

      The files held in the ``metadata_path`` directory are:

      - ``storages.csv`` (:cpp:class:`persistency::PersistencyStorageInfo`)

        - Holds information about the storages configured by an application

      - ``backups.csv`` (:cpp:class:`update_and_install::BackupInfo`)

        - Holds information about storage backups made during an update

      The files and directories held in a storage are:

      - ``file_state_info.csv`` (:cpp:class:`file_storage::FileStateInfo`)

        - Holds metadata regarding file access and modification times

        - FileStorage only

      - ``filler`` (:cpp:class:`resource_management::SizeObserver`)

        - A filler file whose size is adjusted based on the configured minimum sustained size for the storage, and the currently occupied size of the storage and its administrative data.

      - ``user_data/``

        - Directory containing the user data. In FileStorage case, contains the file directories configured for the storage. In KeyValueStorage case, contains the storage directory.

      - ``backup/``

        - Directory containing backup copies of the storage made during an update

      - ``work_transaction/`` (:cpp:class:`utils::WorkTransaction`)

        - Directory containing temporary copies of files to ensure transaction safety for file writes


*************
FMEA Analysis
*************

.. note:: FMEA for AUTOSAR safety requirements

:download:`../safety/PER_SafetyAnalysis.xlsx`
