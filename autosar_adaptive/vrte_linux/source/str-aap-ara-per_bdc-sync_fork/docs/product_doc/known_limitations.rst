#################
Known Limitations
#################

*************
Known Defects
*************

Remove creation of unexpected "\*_backup" folders in FS folder
==============================================================
- **ID**: 29128
- **Status**: New
- **Intended Function**: Backup files are deleted after the file is closed
- **Error Description**: Backup files are not deleted correctly.
- **Affected Configurations**: All
- **Impact on System**: More disk space is used than would be expected.
- **Workaround**: None
- **Fix planned for**: VRTE-Adaptive\2023\PI_2023-II

OpenFileReadOnly(...), OpenFileWriteOnly(...) and OpenFileReadWrite(...) never return kValidationFailed
=======================================================================================================
- **ID**: 29162
- **Status**: New
- **Intended Function**: ``kValidationFailed`` should be returned when opening an _invalid_ file
- **Error Description**: If there's a redundancy failure (e.g. CRC corruption) in the file being opened, the ``OpenFile*`` functions do not catch the redundancy error.
- **Affected Configurations**: All
- **Impact on System**: Errors are not detected on file-open, therefore may be missed.
- **Workaround**: Ensure that error returns are checked when reading or writing data as these may still return ``kValidationFailed``
- **Fix planned for**: VRTE-Adaptive\2023\PI_2023-II

Missing check for kIllegalWriteAccess for write functions in a read-only FS
===========================================================================
- **ID**: 29276
- **Status**: New
- **Intended Function**: The following FileStorage  APIs return ``PerErrc::kIllegalWriteAccess`` if the KVS is set up as read-only: ``DeleteFile``, ``OpenFileReadWrite(...)`` and ``OpenFileWriteOnly(...)``
- **Error Description**: ``OpenFileWriteOnly(...)``, ``OpenFileReadWrite(...)`` and ``DeleteFile(...)`` can be used successfully on a read-only FS
- **Affected Configurations**: All
- **Impact on System**: Illegal write actions are allowed
- **Workaround**: None
- **Fix planned for**: VRTE-Adaptive\2023\PI_2023-II

Missing check for kIllegalWriteAccess for write functions in a read-only KVS
============================================================================
- **ID**: 44983
- **Status**: New
- **Intended Function**: The following KeyValueStorage APIs return ``PerErrc::kIllegalWriteAccess`` if the KVS is set up as read-only: ``SetValue``, ``RemoveKey``, ``ResetKey``, ``RemoveAllKeys`` and ``SyncToStorage``
- **Error Description**: ``SetValue``, ``RemoveKey``, ``ResetKey``, ``RemoveAllKeys`` and ``SyncToStorage`` can be used successfully on a read-only KVS
- **Affected Configurations**: All
- **Impact on System**: Illegal write actions are allowed
- **Workaround**: None
- **Fix planned for**: VRTE-Adaptive\2023\PI_2023-II

**************************
Incomplete Functionalities
**************************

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

Deviation to the return values of RecoveryReportCallback(...)
=============================================================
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
- **Fix planned for**: PI-2023-III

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

Recovery of Single Key/Value is Not Possible
============================================
- **ID**: -
- **Status**: known
- **Detailed Description**: The current implementation of KVS means that support for failure detection of individual Key-Value pairs is not possible.
- **Related SWS Items**: SWS requirements related to KVS-pair recovery
- **Problem Context**: Recovery of individual KV-pairs.
- **Impact**: Functionality is not available
- **Possible Workarounds**: None
- **Fix planned for**: not planned

Application data update callback's version parameter is always "0.0.0-0"
========================================================================
- **ID**: 43642
- **Status**: known
- **Detailed Description**: If an update callback has been registered using ``RegisterApplicationDataUpdateCallback()`` the registered callback will always be passed ``version`` argument as "0.0.0-0".
- **Related SWS Items**: SWS_PER_00356
- **Problem Context**: RegisterApplicationDataUpdateCallback
- **Impact**: Application is unable to determine which version was the last one to access a storage
- **Possible Workarounds**: None
- **Fix planned for**: PI-2023-II

FileStateInfo file is only written in the class destructor
==========================================================
- **ID**: 46394
- **Status**: known
- **Detailed Description**: FileStateInfo class only calls SyncListToStorage() in its destructor
- **Related SWS Items**: SWS_PER_00438
- **Problem Context**: GetFileInfo
- **Impact**: GetFileInfo may not return correct modification and creation enums for files if there are disruptions between a file modification and persistency shutdown, e.g. power loss.
- **Possible Workarounds**: None
- **Fix planned for**: PI-2023-III

*********************
Permanent Limitations
*********************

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
- **Related SWS Items**: SWS_PER_00112
- **Problem Context**: Invocation of ``GetAllFileNames()``
- **Impact**: None
- **Possible Workarounds**: none

Storage size behaviour
======================
- **Detailed Description**: The size occupied by a storage may temporarily be larger than expected during file writes
- **Related SWS Items**: SWS_PER_00518
- **Problem Context**: When KVS/FS files are modified, transient copies of the files are made to provide transaction safety in case of unexpected power loss or restarts.
- **Impact**: File writes may cause the maximum storage size to be temporarily exceeded if extra space is not reserved.
- **Possible Workarounds**: Allocate extra space on filesystem (at least 2 times the largest file's size)

