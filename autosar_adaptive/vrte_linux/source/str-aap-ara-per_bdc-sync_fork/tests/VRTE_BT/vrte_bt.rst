############
Binary Tests
############

.. needtable::
   :types: test_spec
   :style: table
   :columns: id;title;status;tests;satisfied_by
   :filter: section_name == "Binary Tests"


.. Include all test specifications here
.. Unfortunately include does not support globbing, so every file has to be included separately

.. include:: BtAbort/testspec.rst.inc
.. include:: BtCentralStorageUri/testspec.rst.inc
.. include:: BtDeleteFile/testspec.rst.inc
.. include:: BtEnumerations/testspec.rst.inc
.. include:: BtErrors/testspec.rst.inc
.. include:: BtFileExists/testspec.rst.inc
.. include:: BtFileInfo/testspec.rst.inc
.. include:: BtFileStorage/testspec.rst.inc
.. include:: BtGetAllFileNames/testspec.rst.inc
.. include:: BtGetAllKeysAndRemoveAllKeys/testspec.rst.inc
.. include:: BtGetByte/testspec.rst.inc
.. include:: BtGetChar/testspec.rst.inc
.. include:: BtGetCurrentFileSize/testspec.rst.inc
.. include:: BtGetCurrentFileStorageSize/testspec.rst.inc
.. include:: BtGetCurrentKeyValueStorageSize/testspec.rst.inc
.. include:: BtGetFileInfo/testspec.rst.inc
.. include:: BtGetPosition/testspec.rst.inc
.. include:: BtGetValueAndSetValue/testspec.rst.inc
.. include:: BtInitializeDeinitialize/testspec.rst.inc
.. include:: BtIsEof/testspec.rst.inc
.. include:: BtKeyExistsAndRemoveKey/testspec.rst.inc
.. include:: BtKeyValueStorage/testspec.rst.inc
.. include:: BtKvsImplicitRecovery/testspec.rst.inc
.. include:: BtManifestValidity/testspec.rst.inc
.. include:: BtMovePosition/testspec.rst.inc
.. include:: BtNamespace/testspec.rst.inc
.. include:: BtOpenFileReadOnly/testspec.rst.inc
.. include:: BtOpenFileReadWrite/testspec.rst.inc
.. include:: BtOpenFileStorage/testspec.rst.inc
.. include:: BtOpenFileWriteOnly/testspec.rst.inc
.. include:: BtOpenKeyValueStorage/testspec.rst.inc
.. include:: BtPeekByte/testspec.rst.inc
.. include:: BtPeekChar/testspec.rst.inc
.. include:: BtPersistentDataLocalToOneProcess/testspec.rst.inc
.. include:: BtReadAccessor/testspec.rst.inc
.. include:: BtReadBinary/testspec.rst.inc
.. include:: BtReadLine/testspec.rst.inc
.. include:: BtReadText/testspec.rst.inc
.. include:: BtReadWriteAccessor/testspec.rst.inc
.. include:: BtRecoverAllFiles/testspec.rst.inc
.. include:: BtRecoverFile/testspec.rst.inc
.. include:: BtRecoverKeyValueStorage/testspec.rst.inc
.. include:: BtRegisterRecoveryReportCallback/testspec.rst.inc
.. include:: BtResetAllFiles/testspec.rst.inc
.. include:: BtResetFile/testspec.rst.inc
.. include:: BtResetKey/testspec.rst.inc
.. include:: BtResetKeyValueStorage/testspec.rst.inc
.. include:: BtResetPersistency/testspec.rst.inc
.. include:: BtResourceManagement/testspec.rst.inc
.. include:: BtSetPosition/testspec.rst.inc
.. include:: BtSharedHandle/testspec.rst.inc
.. include:: BtSyncToStorage/testspec.rst.inc
.. include:: BtUniqueHandle/testspec.rst.inc
.. include:: BtUpdatePersistency/testspec.rst.inc
.. include:: BtUpdateRemoveStorage/testspec.rst.inc
.. include:: BtWriteBinary/testspec.rst.inc
.. include:: BtWriteText/testspec.rst.inc
.. include:: CleanupPersistency/testspec.rst.inc
.. include:: ConfigPreference/testspec.rst.inc
.. include:: FsConcurrentAccess/testspec.rst.inc
.. include:: FsOperations/testspec.rst.inc
.. include:: FsReadOperations/testspec.rst.inc
.. include:: KvsBestEffortRecovery/testspec.rst.inc
.. include:: KvsConcurrentAccess/testspec.rst.inc
.. include:: KvsOperations/testspec.rst.inc
.. include:: MinimumSustainedSize/testspec.rst.inc
.. include:: RedundancyRecovery/testspec.rst.inc
.. include:: Update/testspec.rst.inc
.. include:: UpdateBackupOperations/testspec.rst.inc
.. include:: UpdateCallback/testspec.rst.inc
