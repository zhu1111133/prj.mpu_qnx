##############
Delivery Notes
##############

*****
6.4.4
*****

- New Features

   - None

- Defect fix:

   - Closed Defect #10310, Allow all unsigned char to write to FileStorage

- Minor:

   - add safety option to conan recipe
   - update version requirements for googletest-vrte and ctc

*****
6.4.3
*****

- New Features

   - None

- Defect fix:

   - Fixing missing binary test results.

- Minor:

   - None

*****
6.4.2
*****

- New Features

   - None

- Defect fix:

   - ``OpenFileReadOnly()``, ``OpenFileWriteOnly()`` and ``OpenFileReadWrite()`` APIs perform validation check and return kValidationFailed upon validation error (#73934)

- Minor:

   - Fixed potential memory safety issue caused by a dangling reference.
   - Improved documentation by adding class diagrams for each software component in the detailed design page.

*****
6.4.1
*****

- New Features

   - None

- Defect fix:
   - ``SyncToFile()`` is performed only if there is a change in the related file (#71566)
   - ``ReadLine()`` calls without a delimiter in the file instance are able to trigger implicit recovery (#72116)
   - ``SetPosition()`` and ``MovePosition()`` can successfully set file position to EOF (#73116)
   - ``SetValue()`` now retains key size, removing errors with non null-terminated strings (#73383)

- Minor:

   - Updated status of SWS_PER_00530 and SWS_PER_00533.
   - Memory resources & allocators have been added, and the following containers now use the ``ara::core::pmr::polymorphic_allocator``:
       - ``ara::core::String``
       - ``ara::core::Map``
       - ``ara::core::Vector``
   - Updated status of SWS_PER_00457.
   - Updated memory allocation notes in the API descriptions.
   - Updated status of SWS_PER_00472.
   - Update build pipeline to use swe-aap-template v11.
   - Added missing ``SetFileSize()`` API to known limitations list.

******
6.3.20
******

- New Features

   - None

- Defect fix:

   - None

- Minor:

   - Updated build pipeline template (10.2.0)

******
6.3.19
******

- New Features

   - None

- Defect fix:

   - None

- Minor:

   - Updated build pipeline template (10.1.1)

******
6.3.18
******

- New Features

   - None

- Defect fix:

   - None

- Minor:

   - Remove conditional Conan dependency that was already disabled on the pipeline.

******
6.3.17
******

- New Features

   - None

- Defect fix:

   - None

- Minor:

   - Updated product documentation to make note of which APIs perform dynamic allocations, and why.
   - Updated requirement statuses to reflect current implementation.

******
6.3.16
******

- Note:

   - There is no package or binary release for this version.

- New Features

   - None

- Defect fix:

   - None

- Minor:

   - Include directory no longer has the ar-21-11 directory. This does not affect include paths used in source code.
   - Reduced Astree warnings to zero as baseline
   - Removed stringstream related heap allocations when using a KVS

******
6.3.15
******

- New Features

   - None

- Defect fix:

   - Changed cursor position upon the destruction of temporary files to remove sync failures. Also adjusted file not found log severity in work_transaction and blockdriver. (#68267)

- Minor:

   - Improved detailed design for ``config`` component
   - Updated limitations of implementation within *known limitations* section of product documentation.
   - Update of core-types dependency to 4.0.0

******
6.3.14
******

- New Features

   - None

- Defect fix:

   - Re-closing defect #62515, implementation was completed in version 6.3.9, but defect was re-opened due to a failing test case. The test case has been fixed and defect fix is verified.
   - ``ReadText()`` and ``ReadBinary()`` return kValidationFailed on a file opened with OpenFileReadWrite in case there is a validation failure (#63233)

- Minor:

   - Updated test runner for Component Testing to use Pytatoo 4
   - Updated Test ARXML files to remove warnings from vrte_fs

******
6.3.13
******

- New Features

   - None

- Defect fix:

   - KVS Ram DB is cleared after the user has destructed the last SharedHandle<T> referring to the KVS, and RecoverKeyValueStorage is working well with a CRC only KVS which has its CRC file removed (#59291)

- Minor:

   - Changed internal handling of the redundancy handling configuration - no adaptations required from user.
   - Updated SCA Comments.
   - ReadWriteAccessor::operator<< calls ReadWriteAccessor::WriteText() directly instead of duplicating code.
   - Changed corruption function in BtRegisterRecoveryReportCallback and BtResourceManagement, corruption fills the whole content of the files with random data.
   - Changes made to Binary Tests to be compatible with Yocto-4 update (Kirkstone).
   - Updated test runners to use Pytatoo 4.

******
6.3.12
******

- New Features

   - None

- Defect fix:

   - None

- Minor:

   - Corrected configuration of test dependencies.

******
6.3.11
******

- New Features

   - None

- Defect fix:

   - Reopened defect #62515 due to new failing test case.

- Minor:

   - Finalised testing of SWS_PER_00321

******
6.3.10
******

- New features:

   - None

- Defect fix:

   - Calling ``SyncToFile()`` or ``SyncToStorage()`` now writes implicitly recovered files into physical storage, as well as when a ``ReadAccessor``, ``ReadWriteAccessor`` or ``KeyValueStorage`` handle is closed. (#63232)

- Minor:

   - Bumped Conan Base Package version
   - Updated Known Limitations

*****
6.3.9
*****

- New features:

   - None

- Defect fix:

   - Recovery now checks crc match for redundant copies before recovering file from M copies (#62515)

- Minor:

   - Enabled further DSL Validations for the persistency component

*****
6.3.8
*****

- New features:

   - None

- Defect fix:

   - None

- Minor:

   - Cleaned up DSL tests.

*****
6.3.7
*****

- New features:

   - None

- Defect fix:

   - Fixed ``MovePosition()`` to match its specification. Now it doesn't allow the file position to be set to the end of the file (#59124)
   - Fixed ``BtRecoverKeyValueStorage`` to check to content of the recovered key/value storage correctly (#58506)

- Minor:

   - Fix issue where some logs were erroneously printed at warning level instead of debug (#60743)
   - Cleaned up DSL tests.
   - Updated execution manifests used in testing to remove warning from vrte_fs.
   - Updated Pytatoo framework to 3.4
   - Fixed sequence of storage reservation when creating new files with ``OpenFileReadWrite()`` to avoid overfilling ``maximumSustainedSize`` value
   - Updated FMEA tracking spreadsheet
   - Added test-type tags to Binary and Component test specifications.

*****
6.3.5
*****

- New features:

   - None

- Defect fix:

   - Reverted a change made to ``ResetFile()`` in version 6.3.0. It now correctly deletes a file if the updateStrategy is set to ``DELETE`` (#59636)

- Minor:

   - Update build template
   - Changed incorrect log level of internal messages (error -> warning)
   - Added SBOM license line to conanfile.
   - The ``ProcessToMachineMapping.persistencyCentralStorageURI`` check was removed from configuration DSL and moved to STUDIO's domain
   - Added URI string validation for Config parser, File Storage parser and Key/Value Storage parser

*****
6.3.4
*****

- New features:

   - None

- Defect fix:

   - 3 test cases were added to BtOpenFileReadWrite to check that the following defect was already fixed : calling ``OpenFileReadWrite()``
     with ``OpenMode::kAtTheEnd`` after calling ``OpenFileReadOnly()`` with ``OpenMode::kAtTheBeginning`` returned an error (#48168).
     The defect was also removed from the known limitations list.
   - ``RecoverAllFiles()`` and ``RecoverKeyValueStorage()`` now return ``PerErrc::kExtRecoveryFailed`` if the storage can be reset after a failed recovery (#57500)
   - ``RecoverAllFiles()`` now calls the recovery callback function to indicate which files were successfully recovered, and also returns ``PerErrc::kExtPartialRecovery`` if only some files were recovered (#58137)
   - ``RecoverFile()`` now returns ``PerErrc::kExtRecoveryFailed`` if it attempts to reset from initial content, but the file being recovered has no initial content configured (#58242)
   - ``RecoverAllFiles()``, ``RecoverFile()`` and ``RecoverKeyValueStorage()`` now successfully perform recovery if the CRC file is missing (#57502)
   - 2 test cases were added to BtOpenFileReadWrite to check that the following defect was already fixed : calling ``OpenFileReadWrite()``
     with ``OpenMode::kAtTheEnd``, then calling ``WriteText()`` or ``WriteBinary()`` returned ``kPhysicalStorageFailure`` (#47847).
     The defect was also removed from the known limitations list.
   - Fixed missing check for invalid combinations of ``OpenMode`` when opening File (#30234)
   - Added warning for when ``centralStorageUri`` directory does not exist, indicating that we'll be requiring the directory to exist before startup in future versions

- Minor:

   - Update pipeline to improve SCA reporting.
   - Improvement to DSL checking of ``CentralStorageUri``
   - Corrected usage of Pytatoo test framework.

*****
6.3.3
*****

- New features:

   - None

- Defect fix:

   - None

- Minor:

   - Updated reference of ara-dev test framework

*****
6.3.2
*****

- New features:

   - None

- Defect fix:

   - Addressed SCA warning about static initialization of global variables
   - Added a storage integrity check for ``OpenFileStorage()`` (including storage directory integrity check) (#57462)
   - Added a file directory integrity check for ``OpenFile*()`` APIs (#57461)
   - Functions taking an ``InstanceSpecifier`` parameter will now only install that specific storage rather than
     installing all storages configured (#50319)
   - Fixed a defect where ``GetPosition()`` returned 4096 as a result after a read operation set the position to EOF (#53828)
   - Writing to two different files simultaneously in one FS will not fail (#50105)
   - Fixed issue where ``ResetKeyValueStorage()`` incorrectly fails if it can't find the storage crc file (#57472)

- Minor:

   - Added ``vrte_fs_processor_cli`` as an explicit Conan dependency
   - Reset status of untested requirements (SWS_PER_00251, SWS_PER_00379, SWS_PER_00380) to *accepted*. These requirements
     are not tested by the current test suite and will be tested in a future release.
   - Added required *configuration* section to the architecture document.

*****
6.3.1
*****

- New features:

   - None

- Defect fix:

   - Updated ``ARA_PER_INSTALL_STUDIODIR``'s default value from ``share/studioartifacts/per-lib`` to ``studioartifacts``
     in order to match what is expected by Conan when packaging

- Minor:

   - None

*****
6.3.0
*****

- New features:

   - Made ``ProcessToMachineMapping.persistencyCentralStorageURI`` compulsory in configuration DSL
   - Updated ``core-types`` dependency to major version ``3``

- Defect fix:

   - Fixed a defect where if the underlying filesystem was mounted with certain options, the accessTime might have been
     marked for updated but not updated until the file was modified or enough time passed. In this case, the user may
     have received an outdated accessTime from ``ara::per::GetFileInfo()`` (#56858)
   - Fixed defect where ``ResetFile()`` deleted files present in the configuration with updateStrategy set to DELETE (#53248)
   - Fixed defect where ``SetPosition()`` enabled to set the position after the end of file without reporting an error (#50500)

- Minor:

   - Updated delivery location of DSL file
   - Removed all compiler warnings on Linux builds
   - Enabled "warnings as errors" compiler flag
   - Removed unused code from tests
   - Fixed issues flagged by the ``-pedantic`` compiler flag
   - Addressed warnings generated in tests by latest version of ``vrte_fs``

*****
6.2.1
*****

- New features:

   - None

- Defect fix:

   - None

- Minor:

   - Streamline DSL test pipeline.
   - Fixed missing architecture report links for ``key_value_storage``, ``resource_management`` and ``utils`` components
   - Fixed incorrectly raised compiler warnings for test builds

*****
6.2.0
*****

- New features:

   - Implemented new API ``ara::per::ReadAccessor::GetSize()``

- Defect fix:

   - Fixed defect where ``WriteBinary()`` and ``WriteText()`` on a file opened with ``OpenMode::kApppend`` caused the written content to be incorrect (#53118)

- Minor:

   - Added new SCTs for ``config`` component (``SctConfig``)
   - Added new SCTs for ``update_and_install`` component (``SctUpdateAndInstall``)
   - Added new SCTs for ``persistency`` component (``SctPersistency``)
   - Moved 8 source files which are responsible for version handling from ``update_and_install`` to ``persistency``
   - Slightly modified design decisions in ``update_and_install`` and ``persistency``

*****
6.1.1
*****

- New features:

   - None

- Defect fix:

   - Increased speed of initial data installation (#52736)

- Minor:

   - Removed obsolete test scenario from BtManifestValidity
   - Updated Interaction description in Product Documentation
   - Added test scenarios for GetPosition failing (#53828)
   - Updated known limitations list
   - Corrected file-system permissions for created directories following SEC review
   - Updated internal report
   - Updated to version 3.2.1 of Pytatoo
   - Updated Doxyfile to 1.9.6

*****
6.1.0
*****

- New features:
-
   - None

- Defect fix:

   - Replaced PerErrc::kNotInitialized with custom PerErrc error codes (#50095)
   - FileStateInfo file is written to disk everytime when there is a change made to it, so it always reflects the most up to date status (#46394)
   - Removed 'Port not configured as FS / KVS' type warning logs about non-configured ports when checking if a port is configured (#53334)

- Minor:

   - Updated old test documentation
   - Re-enabled update_and_install SCT
   - Updated tests to use Pytatoo 3.1.2
   - Updated requirement states
   - Improved code coverage of ``config`` software component with additional unit tests
   - Harmonized logging format with ``__class__.__func__`` prepended to the start of each log message
   - Corrected ``import`` lines in test hadl files.
   - Added new SctPipeline component test
   - Corrected linkage of test results
   - Updated test configurations with mandatory parameters.
   - Improved documentation for the ``pipeline`` software component
   - Improved documentation for the ``persistency`` software component
   - Improved documentation for the ``config`` software component
   - Improved documentation for the ``update and install`` software component
   - Updated type of ``maximumAllowedSize`` to match the TPS Manifest definition. Was ``uint32``, now ``uint64``
   - Updated version of DSL file due to above change of ``maximumAllowedSize`` type.
   - Added new SctPersistency component test

*****
6.0.7
*****

- New features:

   - None

- Defect fix:

   - None

- Minor:

   - Corrected googletest version in build script

*****
6.0.6
*****

- New features:

   - None

- Defect fix:

   - Fixed race condition when accessing storage from multiple threads (#50412)

- Minor:

   - Added a new BT for verifying the interaction of KVS and underlying filesystem : BtKvsUnderlyingStorage

*****
6.0.5
*****

- New features:

   - None

- Defect fix:

   - The following FileStorage APIs now correctly check for the writable attribute of the file storage
     DeleteFile, OpenFileReadWrite (all variants), OpenFileWriteOnly (all variants) (#29276)
   - Transient backup files are now removed correctly after a file has been modified (#29128)
   - Fixed a defect where initial files with read-only permissions would cause a failure in file installation (#50553)

- Minor:

   - Add xfail test result parser to correctly mark tests that are expected to fail
   - Updated test file to comply with validation of new vrte_fs version.
   - Updated process bundle templates.

*****
6.0.4
*****

- New features:

   - None

- Defect fix:

   - Corrected another problem with package_info method in ``conanfile.py``

- Minor:

   - None

*****
6.0.3
*****

- New features:

   - None

- Defect fix:

   - Corrected problem with package_info method in ``conanfile.py``

- Minor:

   - None

*****
6.0.2
*****

- New features:

   - None

- Defect fix:

   - None

- Minor:

   - Updated tests to use Pytatoo 2.0.0
   - Remove CMake variables ``per-lib_DSLS_DIR`` and ``per-lib_FTLS_DIR``
   - Remove Conan variables ``deps_user_info["per-lib"].dsls_dir`` and ``deps_user_info["per-lib"].ftls_dir``
   - Conan variables ``deps_user_info["per-lib"].dsls`` and ``deps_user_info["per-lib"].ftls`` are now unconditionally present as a (potentially empty) list of strings (absolute paths)
   - Add CMake variables ``per-lib_DSLS`` and ``per-lib_FTLS`` (lists of absolute paths)
   - Corrected file and directory creation permissions as per SEC review.

*****
6.0.1
*****

- New features:

   - None

- Defect fix:

   - None

- Minor:

   - Add complete pipeline template version

*****
6.0.0
*****

- New features:

   - Add 6 new enum values to PerErrc for errors relating to config (all labels have the prefix 'kExtConfig')
   - Removed exm-executionclient-lib as a dependency
   - The current process name is now obtained from the environment variable PROCESSIDENTIFER which must be set
   - The current executable version is now obtained from the environment variable EXECUTABLE_VERSION which must be set
   - The following changes have been made to UniqueHandle<T> and SharedHandle<T>:

      - UniqueHandle<T> and SharedHandle<T> are now constructible from nullptr_t
      - UniqueHandle<T> and SharedHandle<T> are no longer constructible from T*
      - UniqueHandle<T> is no longer (publicly) constructible from std::unique_ptr<T>
      - SharedHandle<T> is no longer (publicly) constructible from std::shared_ptr<T>
      - operator->() and operator*() will call ara::core::Abort() if the handle is nullptr

- Defect fix:

   - The following KeyValueStorage APIs now correctly check for the writable attribute of the key value storage
     SetValue, RemoveKey, ResetKey, RemoveAllKeys, SyncToStorage (#44983)

- Minor:

   - Change default log level to info
   - Improved code quality by clearing SCA warnings
   - Improved code correctness by replacing SharedHandle<T> and UniqueHandle<T> implementations

*****
5.3.0
*****

- New features:

   - Restructured internal data structure on the filesystem, which has an effect on storage sizes

- Defect fix:

   - Fixed incorrect filler file calculation
   - Fixed incorrect size calculation for storages
   - Fixed incorrect retrieval of the executable version for application update callback

- Minor:

   - Refactored 'config' internal software component
   - Added BtWriteText and BtResetKey to the deployed package
   - Updated pipeline template
   - Updated parsing of version field (now uses PersistencyDeployment.version) to conform with AR21-11
   - Improved code quality by clearing SCA warnings
   - Re-enabled BtGetCurrentKeyValueStorageSize and BtGetCurrentFileStorageSize test scenarios
   - Updated package dependencies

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
