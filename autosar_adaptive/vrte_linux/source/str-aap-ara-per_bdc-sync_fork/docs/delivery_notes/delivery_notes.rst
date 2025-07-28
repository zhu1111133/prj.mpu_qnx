##############
Delivery Notes
##############

*****
5.3.1
*****

- New features:

   - None

- Defect fix:

   - Corrected reset and recovery APIs where crc file has been lost
   - `RecoverKeyValueStorage` and `RecoverAllFiles` now return `kExtRecoveryFailed` if the storage directory is missing
   - `ResetKeyValueStorage` is now able to reset the storage if the storage directory is missing

- Minor:

   - None

*****
5.3.0
*****

- New features:

   - Restructured internal data structure on the filesystem, which has an effect on storage sizes

- Defect fix:

   - Fixed incorrect filler file calculation
   - Fixed incorrect size calculation for storages

- Minor:

   - Refactored 'config' internal software component
   - Added BtWriteText and BtResetKey to the deployed package
   - Updated pipeline template
   - Updated parsing of version field (now uses PersistencyDeployment.version) to conform with AR21-11
   - Improved code quality by clearing SCA warnings
   - Re-enabled BtGetCurrentKeyValueStorageSize and BtGetCurrentFileStorageSize test scenarios

*****
5.2.1
*****

- New features:

   - None

- Defect fix:

   - Updated BT and QT manifests to meet mandatory criteria

- Minor:

   - None

*****
5.2.0
*****

- New features:

   - Support configuring centralStorageUri via `ProcessToMachineMapping.persistencyCentralStorageURI` value from input manifest

- Defect fix:

   - None

- Minor:

   - Removed unused utils::Deserializer member functions.
   - Addressed 'Fix me' comments in Serializer and Deserializer classes

*****
5.1.1
*****

- New features:

   - None

- Defect fix:

   - Make CMake config idempotent so that consumer can call find_package multiple times

- Minor:

   - Further reduction of Extended SCA warnings

*****
5.1.0
*****

- New features:

   - CMake additionally exports target ara::per
   - Library binary is versioned (librb-per.so -> librb-per.so.X -> librb-per.so.X.Y.Z)
   - Library binary SONAME is set to librb-per.so.X (i.e. what the runtime linker will look for)

- Defect fix:

   - None

- Minor:

   - Internal documentation changes
   - Further reduction of Extended SCA warnings
   - Add support for Ninja CMake generator
   - Add support for building with Makefile

*****
5.0.3
*****

- New features:

   - None

- Defect fix:

   - None

- Minor:

   - Updated BT and SCT manifests so that vrte_fs does not raise errors

*****
5.0.2
*****

- New features:

   - Extended DSL to capture `ProcessToMachineMapping.persistencyCentralStorageURI` from the input manifest.

- Defect fix:

   - Added documentation to dismiss defect related to KVS dynamic memory allocation (#41380)

- Minor:

   - Improved documentation of KVS behaviour.
   - Removed unused utils::Deserializer member functions.

*****
5.0.1
*****

- New features:

   - None

- Defect fix:

   - GetCurrentFileSize() not returning kIntegrityCorrupted correctly (#27027)
   - Missing error handling in GetAllFileNames() (#29122)
   - FileExists() never returns any errors (#29091)

- Minor:

   - Internal documentation changes
   - Further reduction of Extended SCA warnings

*****
5.0.0
*****

- New features:

   - Use updated Log, EXM and Flatcfg libraries

- Defect fix:

   - None

- Minor:

   - Preliminary reduction of Extended SCA warnings

*****
4.1.5
*****

- New features:

   - Implementation of CRC Algorithms ``CRC_8H2F`` and ``CRC_32P4``

- Defect fix:

   - Implicit recovery does not recover deleted files (#40264)

- Minor:

   - Template updates
   - Updated documentation of redundancy operation
   - Corrected order of call to update callback.

*****
4.1.2
*****

- New features:

   - None

- Defect fix:

   - ReadText(ULLONG_MAX) returns garbage data (#37903)
   - ReadText may incorrectly return kIsEof(#34727)

- Minor:

   - Build template improvements.
   - Test added for Implicit Recovery
   - Added System-level tracing to Extended requirement document.
   - Refactor and cleanup of size-monitor.

*****
4.1.0
*****

- New features:

   - None

- Defect fix:

   - Key-value pairs are not installed correctly on OpenKeyValueStorage call (#36588)
   - GetCurrentFileStorageSize(...) and GetCurrentKeyValueStorageSize(...) install the storages (#27774)

- Minor:

   - Re-enabled Scenario 1 of BtOpenKeyValueStorage.
   - DSL update - internal type of initial values changed.

*****
4.0.1
*****

- New features:

   - None

- Defect fix:

   - Corrected test setup script.

- Minor:

   - None


*****
4.0.0
*****

- New features:

   - OpenFile with mode kAtTheEnd is now supported
   - Consolidation of Error codes within ``perErrc`` enumeration

- Defect fix:

   - Corrected behaviour of OpenFile with mode kAtTheEnd (#28846)
   - Corrected behaviour of IsEof (#35851)
   - Known Limitations document updated to reflect currently open defects/problems

- Minor:

   - Improvements and rework of Binary Tests
   - Cleanup of test infrastructure
   - Improved internal testing of DSL

*****
3.2.2
*****

- New features:

   - None

- Defect fix:

   - None

- Minor:

   - Updated build pipeline reference

*****
3.2.0
*****

- New features:

   - None

- Defect fix:

   - Corrected behaviour of GetByte() and GetChar() when encountering kIsEof error (#29204)

- Minor:

   - Improvements and rework of Binary Tests
   - Removed newly-reported SCA violations
   - Updated build pipeline reference

*****
3.1.0
*****

- New features:

   - Changed SyncToStorage API to be a synchronous call

- Defect fix:

   - Fixed broken tests

- Minor:

   - Improvements and rework of Binary Tests

*****
3.0.0
*****

- New features:

   - Added RecoverKeyValueStorage API
   - Added RestoreKeyValueStorage API
   - Added FileStorage::GetFileInfo API
   - Added RegisterRecoveryReportCallback API
   - Use updated Log Framework (v2.1) and EXM (v3.0)

- Defect fix:

   - Corrected DSL definition (removed vrte_portIdentifier) (#31686)
   - Implemented datatype checking in KeyValueStorage::SetValue (#33660)

- Minor:

   - Improvements and rework of Unit Tests
   - Cleanup of internal file handling

*******************************
R22-11 release (AUTOSAR R21-11)
*******************************

- New features:

   - Configuration is now performed using the flatcfg tool (ecucfg tool is retired)
   - APIs call ara::core::abort instead of returning kNotInitialized when called before ara has been initialised (in line with R21-11 specification)

- Defect fix:

   - operator| for OpenMode not defined correctly (#30082)
   - kInvalidOpenMode not returned from APIs when using incorrect OpenMode combinations (#30234)
   - ResetPersistency can't be called consecutively (#27648)
   - GetAllFileNames returning too many files (#25868)
   - Calling ReadText() and ReadBinary() after move from kEnd didn't return from function call ((#28842))

- Minor:

   - Improvements and rework of binary tests

*******************************
R22-08 release (AUTOSAR R21-11)
*******************************

- New features:

   - KVS support for Vector of Bytes (#14109)

- Minor:

   - Improvements and rework of binary tests
   - SCT automation in Azure pipeline

*******************************
R22-06 release (AUTOSAR R21-11)
*******************************

- New features:

   - None

- Defect fix:

   - Array access out of bounds (#24932)

- Minor:

   - Migration to AR21-11 (APIs and Methodology)
   - BT automation in Azure pipeline

*******************************
R22-04 release (AUTOSAR R20-11)
*******************************

- New features:

   - Resource management for Key-Value and File storage:

        - Get size of storages
        - MinimumSustainedSize working prototype with feature toggle

- Defect fix:

   - SyncToStorage not working for Key-Value Storage (#18495)
   - Stream status is not cleared during seek operation (#20498)
   - ReadBinary() replaces EOL with whitespace (#21431)
   - Wrong order of the array elements after installation (#22496)

- Minor:

   - Migrate to Google Test version 1.11.0
   - Cmake: Separate targets for library and tests
   - UT Results included in DocAsCode
   - Binary test rework: Manifest files and test execution


*******************************
R22-01 release (AUTOSAR R20-11)
*******************************

- New features:

   - SoftwareCluster.Version defined in manifest is used instead of hardcoded value. (#13161)
   - Create, restore and remove of update backup. SoftwareCluster.Version is mandatory for this functionality. (#1449)
   - Installation/update of Key-value pairs of type Vector. For limitation see [:need:`SWS_PER_00390`] (#13706)

- Defect fix:

   - Possible to "write" an empty span of bytes (#14288)
   - Best effort recovery is independent on redundancy handling CRC (#15072)
   - Both AR19-11 and AR20-11 format of SoftwareCluster.Version are supported (#17478)
   - Fixed SyncToStorage behaviour (#18496)

- Minor:

   - More validation checks for persistency configuration
   - DSL Language is used for generation of the persistency configuration
   - All MISRA level 9 and compiler warnings removed


*******************************
R21-10 release (AUTOSAR R20-11)
*******************************

- New features:

   - Reset to default for KVS (#652)
   - Functionality for getting the file size (#1982)
   - Roll-out of AR20-11 Configuration (#8762)
   - Implicit and best effort recovery of FileStorages (#1438)

- Defect fix:

   - Removed unnecessary write operation (#11579)
   - kIntegrityError is returned when essential files are missing (#4946)

- Minor:

   - Improved test coverage:
      - UnitTest 97% / 98 %
      - BinaryTest 34 %
   - Architecture chapter added to Doc-As-Code


*******************************
R21-08 release (AUTOSAR R20-11)
*******************************

- New features:

   - Ara::per API Migration to AR20-11 (#1437)
   - Initialise/Finalise using ara::core (#620)
   - Ara::per Refactoring/Redesign (#3755)

      - Removal of persistency daemon, ara::per is deployed as library only.
      - Binary data format for key-value storage (\*.csv before)

   - Support of QNX 7.1 (#4653)
   - Support Linux build (#4745)

- Defect fix:

   - OpenFileReadOnly not returning kFileNotFoundError (#6281)
   - Add check for interrupted transaction when opening file/folder as read only (#8307)
   - Assure only apllication specific configuration is being used (#8411)
   - Reset CstreamBuffer when removeAllKeys() is called (#8517)
   - Fix memory out of bound access in CRC pipe (#8942)
   - Recursively read CRC data from the metadata file (#9078)
   - Adapt the checks in cblock driver and persistency element verification to account for redundant copies (#9505)

- Minor:

   - Rollout of Doc-As-Code
   - Dependency to boost removed
   - Performance improvements


*******************************
R21-06 release (AUTOSAR R19-11)
*******************************

- New features:

   - Concurrent access to Key-Value and File Storage

- Defect fix:

   - Check for KVS Integrity during update() and open() calls (#4680)

- Minor:

   - Quality improvements for MVP2020 (UT, QT & SCA)


*******************************
R21-03 release (AUTOSAR R19-11)
*******************************

- New features:

   - Installation and update of persistent data.
   - Recovery of file storage.

- Minor:

   - SCA Removal of level 9 warnings
   - Performance optimisations
   - Improve QT Coverage
