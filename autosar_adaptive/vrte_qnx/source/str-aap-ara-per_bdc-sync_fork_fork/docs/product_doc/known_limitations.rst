#################
Known Limitations
#################

*********************
Parameter Constraints
*********************

The Persistency library adds the following parameter constraints over and above those described within the AUTOSAR specification:

- Disk artifacts (Storages or Elements) are limited in size by the underlying disk capacity;
- The number of files, simultaneously open file handles etc. are limited by the underlying filesystem implementation;
- Open Key Value Storages are limited in size by available RAM (since each KVS is loaded into RAM when opened);
- Values read from Environment variables are limited to less than 4096 bytes, including the following:
  - ``PROCESSIDENTIFIER``
  - ``EXECUTABLE_VERSION``
- ``maximumAllowedSizePersistencyDeployment.maximumAllowedSize`` described in the Manifest is limited to 2\ :sup:`64`\ -1 (unsigned 64-bit value)
- CRC algorithm family ``CRC_16ARC`` is not yet supported.
- Internally, all container type objects use the ``ara::core::pmr::polymorhpic_allocator`` so when the fixed size memory pool runs out of memory
  the library will call ``ara::core::Abort`` and terminate the program.
  - The memory pool was calculated assuming a configuration with 50 FileStorages each with 50 Files.

*************
Known Defects
*************

InstanceSpecifier is accepted as a shortname, rather than shortname path
========================================================================
- **ID**: 50251
- **Status**: known
- **Detailed Description**: InstanceSpecifier is accepted as shortname only, not the full path
- **Related SWS Items**: SWS_CORE_10200
- **Problem Context**: InstanceSpecifier
- **Impact**: Users have to specify instance specifier incorrectly with the shortname only
- **Possible Workarounds**: Use storage shortname for specifying InstanceSpecifier
- **Fix planned for**: not planned

File Recovery Fails if recovery would shrink the file
=====================================================
- **ID**: 73128
- **Status**: New
- **Intended Function**: When recovering from file corruption, the resulting file should exactly match the recovered data (for example, from the initial data).
- **Error Description**: If the file corruption results in a file increasing in size, then remnants of the corruption can still be found after the recovered data, e.g. the length of the file is not reduced correctly.
- **Affected Configurations**: All
- **Impact on System**: Extra data may be present in the file after recovery.
- **Workaround**: Write new data into file to trigger sync.
- **Fix planned for**: PI_2024-IV

Closure of SharedHandle
=======================
- **ID**: 73434
- **Status**: New
- **Related SWS Items**: SWS_PER_00425
- **Intended Function**: When a File Storage is closed, because all related ``ara::per::SharedHandle`` s are destroyed, any files which are still open are closed.
- **Error Description**: The files are not closed when the last ``SharedHandle`` for that storage is destroyed.
- **Detailed Description**: Files are not closed when the last ``SharedHandle`` belonging to that storage is destroyed. Files are only closed when the ``UniqueHandle`` for that file is destroyed.
- **Impact**:
   - If an accessor is used after its ``SharedHandle`` is destroyed and the program terminates before the accessor is destroyed, the data will not be written to the file.
   - Opening a ``SharedHandle`` while keeping an accessor after the last ``SharedHandle`` is destroyed, and then creating another ``SharedHandle`` and accessor for the same file will results in undefined behaviour.
- **Workarounds**: None
- **Fix planned for**: not planned

**************************
Incomplete Functionalities
**************************

Encryption of Files or KVS Not Currently Supported
==================================================
- **ID**: 1450
- **Status**: known
- **Detailed Description**: All encryption-related requirements are currently unimplemented. Related APIs will therefore never return ``PerErrc::kEncryptionFailed``.
- **Related SWS Items**: All encryption-related requirements, including error returns from APIs.
- **Problem Context**: General usage
- **Impact**: It is not possible to store data securely
- **Possible Workarounds**: None.
- **Fix planned for**: not planned

Argument To Update Callback Always Empty (KVS and File)
=======================================================
- **ID**: 4163
- **Status**: known
- **Detailed Description**: If an update callback has been registered using ``RegisterRecoveryReportCallback()`` the registered callback will always be passed an empty ``reportedInstances`` argument.
- **Related SWS Items**: SWS_PER_00432, SWS_PER_00433, SWS_PER_00481, SWS_PER_00483, SWS_PER_00485, SWS_PER_00487, SWS_PER_00488
- **Problem Context**: RegisterRecoveryReportCallback
- **Impact**: Functionality is not available
- **Possible Workarounds**: None
- **Fix planned for**: not planned

Persistency APIs are compliant with AR21-11 release, but the implementation is still according to AR20-11
=========================================================================================================
- **ID**: 8154
- **Status**: known
- **Detailed Description**: Current implementation is implemented within derived class and the keyword ``final`` was commented out in the base class.
- **Related SWS Items**: All API related.
- **Problem Context**: Deviation to AR specification
- **Impact**: None
- **Possible Workarounds**: None
- **Fix planned for**: not planned

Argument To Recovery Report Callback Always Empty
=================================================
- **ID**: 34079
- **Status**: known
- **Detailed Description**: reportedInstances argument in callback is always empty
- **Related SWS Items**: SWS_PER_00482, SWS_PER_00484, SWS_PER_00486, SWS_PER_00489, SWS_PER_00490
- **Problem Context**: RecoveryReportCallback
- **Impact**: Functionality is not available
- **Possible Workarounds**: None
- **Fix planned for**: not planned

Installation of complex data types
==================================
- **ID**: 37746
- **Status**: known
- **Detailed Description**: Serialization of complex data types to file or KVS is currently not supported, only ``Vector<uint8_t>`` is supported. All other complex types are treated as ``Vector<uint8_t>``. Initial values are supported only in design time configuration. Deployment time configuration is not handled.
- **Related SWS Items**: SWS_PER_00304
- **Problem Context**: Serialization and initialisation of complex data.
- **Impact**: Serialization of complex data types apart from ``Vector<uint8_t>`` are not supported
- **Possible Workarounds**: Not available
- **Fix planned for**: PI_2024-IV

SetFileSize is not implemented
==============================
- **ID**: 70252
- **Status**: known
- **Detailed Description**: The function ``SetFileSize()`` is not implemented.
- **Related SWS Items**: SWS_PER_00428, SWS_PER_00532
- **Problem Context**: Manipulation of file size.
- **Impact**: File cannot be *simply* reduced in size.
- **Possible Workarounds**: Open the file, seek to the required position, write a dummy byte and call ``SyncToFile()`` and/or close the file.
- **Fix planned for**: PI_2024-V

*********************
Permanent Limitations
*********************

Recovery of Individual Key/Value Pairs is Not Supported
=======================================================
- **Detailed Description**: The current implementation of KVS means that detection and recovery of individual Key-Value pairs is not supported.
- **Related SWS Items**: SWS_PER_00427, SWS_PER_00453, SWS_PER_00483, SWS_PER_00484, SWS_PER_00485, SWS_PER_00486, SWS_PER_00487
- **Problem Context**: Recovery of individual KV-pairs.
- **Impact**: Functionality is not available
- **Possible Workarounds**: None

IsEof() Behaviour
=================
- **Detailed Description**: ``IsEof()`` will return ``true`` if called on an empty file rather than the described '0' since the return is a boolean.
- **Related SWS Items**: SWS_PER_00518
- **Problem Context**: Invocation of ``IsEof()``
- **Impact**: None
- **Possible Workarounds**: none

FileExists() Behaviour
======================
- **Detailed Description**: ``FileExists()`` never returns the errors ``PerErrc::kIntegrityCorrupted`` and ``PerErrc::kValidationFailed``
- **Related SWS Items**: SWS_PER_00112
- **Problem Context**: Invocation of ``FileExists()``
- **Impact**: None
- **Possible Workarounds**: none

GetAllFileNames() Behaviour
===========================
- **Detailed Description**: ``GetAllFileNames()`` never returns the errors ``PerErrc::kIntegrityCorrupted`` and ``PerErrc::kValidationFailed``
- **Related SWS Items**: SWS_PER_00110
- **Problem Context**: Invocation of ``GetAllFileNames()``
- **Impact**: None
- **Possible Workarounds**: none

OpenFileStorage() Behaviour
===========================
- **Detailed Description**: ``OpenFileStorage()`` never returns the errors ``PerErrc::kIntegrityCorrupted`` and ``PerErrc::kValidationFailed``
- **Related SWS Items**: SWS_PER_00116
- **Problem Context**: Invocation of ``OpenFileStorage()``
- **Impact**: Since redundancy is currently configured on a per-file basis, it is only necessary to perform integrity checks when opening individual files
- **Possible Workarounds**: none

Storage size behaviour
======================
- **Detailed Description**: The size occupied by a storage may temporarily be larger than expected during file writes
- **Related SWS Items**: SWS_PER_00518
- **Problem Context**: When KVS/FS files are modified, transient copies of the files are made to provide transaction safety in case of unexpected power loss or restarts.
- **Impact**: File writes may cause the maximum storage size to be temporarily exceeded if extra space is not reserved.
- **Possible Workarounds**: Allocate extra space on filesystem (at least 2 times the largest file's size)
