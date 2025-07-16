.. test_spec:: SctPersistency
   :id: TS_COMPONENT_PERSISTENCY
   :status: accepted
   :tests: SC_PER_PERSISTENCY, DD_3_LEVEL_CLASSH_PERSISTENCY_STORAGES, DD_PERSISTENCY_FACTORY, DD_SINGLETON_CONTAINER,
           DD_3_DIFFERENT_GET_FUNCTIONS, DD_CONSTRUCTION_SUCCESS_CHECK, DD_STORAGE_LOCKS, DD_PERSISTENCY_BACKUP_HANDLING
   :satisfied_by: TR_COMPONENT_PERSISTENCY
   :tags: test_interface, test_equi_class, test_fault_inj

   **Test Scope**

      This component test focuses on the ``persistency`` software component. It tests any design decisions directly related
      to the component.

   **Test Design**

      The ``persistency`` software component is used without modification.

      The following software components are mocked with gmock to verify the behaviour of ``persistency``:

      - config
      - file_storage
      - key_value_storage
      - pipeline
      - update_and_install
      - utils

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: Verify the 3 level class hierarchy for persistency storages
      - Scenario 2: Call ``persistency::make_FileStorage()`` factory method with a valid configuration to construct a FileStorage
      - Scenario 3: Call ``persistency::make_KvsStorage()`` factory method with a valid configuration to construct a KeyValueStorage
      - Scenario 4: Test the 3 lookup methods for FileStorages using name, specifier, and configuration
      - Scenario 5: Test the 3 lookup methods for KeyValueStorages using name, specifier, and configuration
      - Scenario 6: Verify if ``persistency::PersistencyContainer`` is a singleton
      - Scenario 7: Test the behavior of the ``PersistencyFileStorage::valid()`` function returning true
      - Scenario 8: Test the behavior of the ``PersistencyFileStorage::valid()`` function returning false
      - Scenario 9: Test the behavior of the ``PersistencyKeyValueStorage::valid()`` function returning true
      - Scenario 10: Test the behavior of the ``PersistencyKeyValueStorage::valid()`` function returning false
      - Scenario 11: Test locking on FileStorages, ensuring that no concurrent lock requiring operations are running on the same FileStorage
      - Scenario 12: Test locking on KeyValueStorages, ensuring that no concurrent lock requiring operations are running on the same KeyValueStorage
      - Scenario 13: Update called with manifest and stored versions being equal, removeBackup() called
      - Scenario 14: Update called with manifest version higher than the stored version, createBackup() called
      - Scenario 15: Update called with manifest version lower than the stored version, restoreBackup() called
      - Scenario 16: Update called with no stored version, storage installed


      Used Methods to determine the test content

      - Interface test

   **Test Details**

      - Scenario 1: Verify the 3 level class hierarchy for persistency storages

      The intention of this test is to verify that there is a 3 level class hierarchy for persistency storages:
      Verify that the base class of persistency::IPersistencyFileStorage and persistency::IPersistencyKvsStorage is abstract.
      Verify that the base class of persistency::PersistencyFileStorage is abstract.
      Verify that the base class of persistency::PersistencyKvsStorage is abstract.
      This test scenario covers the design decision `DD_3_LEVEL_CLASSH_PERSISTENCY_STORAGES`.

        #. Verify that the base class of persistency::IPersistencyFileStorage and persistency::IPersistencyKvsStorage is abstract

           **Description**

              Call ``std::is_abstract<persistency::IPersistencyStorage>()``
              Call ``std::is_base_of<persistency::IPersistencyStorage, persistency::IPersistencyFileStorage>::value``
              Call ``std::is_base_of<persistency::IPersistencyStorage, persistency::IPersistencyKvsStorage>::value``

           **Expected Result**

              Both operations return ``true``

        #. Verify that the base class of persistency::PersistencyFileStorage is abstract

           **Description**

              Call ``std::is_abstract<persistency::IPersistencyFileStorage>()``
              Call ``std::is_base_of<persistency::IPersistencyFileStorage, persistency::PersistencyFileStorage>::value``

           **Expected Result**

              Both operations return ``true``

        #. Verify that the base class of persistency::PersistencyKvsStorage is abstract

           **Description**

              Call ``std::is_abstract<persistency::IPersistencyKvsStorage>()``
              Call ``std::is_base_of<persistency::IPersistencyKvsStorage, persistency::PersistencyKvsStorage>::value``

           **Expected Result**

              Both operations return ``true``


      - Scenario 2: Call ``persistency::make_FileStorage()`` factory method with a valid configuration to construct a FileStorage

      The intention of this test is to verify that a factory method can be used to easily construct a FileStorage.
      This test scenario covers the design decision `DD_PERSISTENCY_FACTORY` for FileStorages.

        #. Create a valid FileStorage

           **Description**

              Call ``persistency::make_FileStorage()`` with valid configuration

           **Expected Result**

              Operation is successful and a valid FileStorage is created


      - Scenario 3: Call ``persistency::make_KvsStorage()`` factory method with a valid configuration to construct a KeyValueStorage

      The intention of this test is to verify that a factory method can be used to easily construct a KeyValueStorage.
      This test scenario covers the design decision `DD_PERSISTENCY_FACTORY` for KeyValueStorages.

        #. Create a valid KeyValueStorage

           **Description**

              Call ``persistency::make_KvsStorage()`` with valid configuration

           **Expected Result**

              Operation is successful and a valid KeyValueStorage is created


      - Scenario 4: Test the 3 lookup methods for FileStorages using name, specifier, and configuration

      The intention of this test is to verify that the 3 lookup methods for FileStorages taking name, specifier, and
      configuration as input parameters are working as expected.
      This test scenario covers the design decisions `DD_SINGLETON_CONTAINER`, and `DD_3_DIFFERENT_GET_FUNCTIONS` for FileStorages.

        #. Check that the FileStorage map in the storage container is empty

           **Description**

              Call ``persistency::PersistencyContainer::getFsMap().empty()``

           **Expected Result**

              The operation returns ``true``

        #. Verify that the 3 lookup methods return ``ara::core::nullopt`` if they are called when the FileStorage map
           in the storage container is empty

           **Description**

              Call ``persistency::PersistencyContainer::getFs(fsConfig)``
              Call ``persistency::PersistencyContainer::getFs(name)``
              Call ``persistency::PersistencyContainer::getFs(specifier)``

           **Expected Result**

              Both operations return ``ara::core::nullopt``

        #. Create a valid FileStorage

           **Description**

              Call ``perFs = persistency::make_FileStorage()``

           **Expected Result**

              Operation is successful and a valid FileStorage is created

        #. Add the created FileStorage to the FileStorage map in the storage container

           **Description**

              Call ``persistency::PersistencyContainer::setFs(fsConfig, perFs)``

           **Expected Result**

              Operation is successful and the created FileStorage is added to the FileStorage map in the storage container

        #. Check if the created FileStorage is added to the FileStorage map in the storage container

           **Description**

              Call ``persistency::PersistencyContainer::getFsMap()``

           **Expected Result**

              The operation returns ``persistency::PersistencyContainer::FsMapT {{name, perFs}}``

        #. Verify that the 3 lookup methods return a pointer to the created FileStorage if they are called when the file
           storage map in the storage container contains the created FileStorage

           **Description**

              Call ``persistency::PersistencyContainer::getFs(fsConfig)``
              Call ``persistency::PersistencyContainer::getFs(name)``
              Call ``persistency::PersistencyContainer::getFs(specifier)``

           **Expected Result**

              Both operations return ``perFs``

        #. Clear the contents of the storage container

           **Description**

              Call ``persistency::PersistencyContainer::clear()``

           **Expected Result**

              Operation is successful and the contents of the storage container are cleared


      - Scenario 5: Test the 3 lookup methods for KeyValueStorages using name, specifier, and configuration

      The intention of this test is to verify that the 3 lookup methods for KeyValueStorages taking name, specifier, and
      configuration as input parameters are working as expected.
      This test scenario covers the design decisions `DD_SINGLETON_CONTAINER`, and `DD_3_DIFFERENT_GET_FUNCTIONS` for KeyValueStorages.

        #. Check that the KeyValueStorage map in the storage container is empty

           **Description**

              Call ``persistency::PersistencyContainer::getKvsMap().empty()``

           **Expected Result**

              The operation returns ``true``

        #. Verify that the 3 lookup methods return ``ara::core::nullopt`` if they are called when the KeyValueStorage map
           in the storage container is empty

           **Description**

              Call ``persistency::PersistencyContainer::getKvs(kvsConfig)``
              Call ``persistency::PersistencyContainer::getKvs(name)``
              Call ``persistency::PersistencyContainer::getKvs(specifier)``

           **Expected Result**

              Both operations return ``ara::core::nullopt``

        #. Create a valid KeyValueStorage

           **Description**

              Call ``perKvs = persistency::make_KvsStorage()``

           **Expected Result**

              Operation is successful and a valid KeyValueStorage is created

        #. Add the created KeyValueStorage to the KeyValueStorage map in the storage container

           **Description**

              Call ``persistency::PersistencyContainer::setKvs(kvsConfig, perKvs)``

           **Expected Result**

              Operation is successful and the created KeyValueStorage is added to the KeyValueStorage map in the storage container

        #. Check if the created KeyValueStorage is added to the KeyValueStorage map in the storage container

           **Description**

              Call ``persistency::PersistencyContainer::getKvsMap()``

           **Expected Result**

              The operation returns ``persistency::PersistencyContainer::KvsMapT {{name, perKvs}}``

        #. Verify that the 3 lookup methods return a pointer to the created KeyValueStorage if they are called when the key/value
           storage map in the storage container contains the created KeyValueStorage

           **Description**

              Call ``persistency::PersistencyContainer::getKvs(kvsConfig)``
              Call ``persistency::PersistencyContainer::getKvs(name)``
              Call ``persistency::PersistencyContainer::getKvs(specifier)``

           **Expected Result**

              Both operations return ``perKvs``

        #. Clear the contents of the storage container

           **Description**

              Call ``persistency::PersistencyContainer::clear()``

           **Expected Result**

              Operation is successful and the contents of the storage container are cleared


      - Scenario 6: Verify if ``persistency::PersistencyContainer`` is a singleton

      The intention of this test is to verify that the storage container class is a singleton.
      This test scenario covers the design decision `DD_SINGLETON_CONTAINER`.

        #. Check that the type of the storage container is empty

           **Description**

              Call ``std::is_empty<persistency::PersistencyContainer>::value``

           **Expected Result**

              The operation returns ``true``


      - Scenario 7: Test the behavior of the ``PersistencyFileStorage::valid()`` function returning true

      The intention of this test is to verify that the ``PersistencyFileStorage::valid()`` function returns the valid
      state of the FileStorage correctly, indicating that the construction was successful.
      This test scenario covers the design decision `DD_CONSTRUCTION_SUCCESS_CHECK` for FileStorages.

        #. Set expectations for valid FileStorage construction

           **Description**

              Call ``StringView dummyUri { "dummyUri" };``
              Call ``EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&dummyUri, 1)));``
              Call ``EXPECT_CALL(*mockFileStateInfoPtr, isValid()).WillOnce(Return(true));``
              Call ``EXPECT_CALL(*mockFileStoragePtr, valid()).WillOnce(Return(Result<void>::FromValue()));``

           **Expected Result**

              The operations are successful

        #. Create a FileStorage using the constructor of the class ``persistency::PersistencyFileStorage``

           **Description**

              Call ``persistency::PersistencyFileStorage perFs { config::FileStorage(utils::mocked) }``

           **Expected Result**

              The operation is successful

        #. Check if the FileStorage is valid using the ``valid()`` function

           **Description**

              Call ``perFs.valid()``

           **Expected Result**

              The operation returns ``true``


      - Scenario 8: Test the behavior of the ``PersistencyFileStorage::valid()`` function returning false

      The intention of this test is to verify that the ``PersistencyFileStorage::valid()`` function returns the valid
      state of the FileStorage correctly, indicating that the construction was not successful.
      This test scenario covers the design decision `DD_CONSTRUCTION_SUCCESS_CHECK` for FileStorages.

        #. Set expectations for valid FileStorage construction

           **Description**

              Call ``EXPECT_CALL(*mockConfigFileStoragePtr, deploymentUris()).WillOnce(Return(Span<const StringView>(&m_dummyUri, 1)));``
              Call ``EXPECT_CALL(*mockFileStateInfoPtr, isValid()).WillOnce(Return(false));``

           **Expected Result**

              The operations are successful

        #. Create a FileStorage using the constructor of the class ``persistency::PersistencyFileStorage``

           **Description**

              Call ``persistency::PersistencyFileStorage perFs { config::FileStorage(utils::mocked) }``

           **Expected Result**

              The operation is completed but the construction is not successful

        #. Check if the FileStorage is valid using the ``valid()`` function

           **Description**

              Call ``perFs.valid()``

           **Expected Result**

              The operation returns ``false``


      - Scenario 9: Test the behavior of the ``PersistencyKeyValueStorage::valid()`` function returning true

      The intention of this test is to verify that the ``PersistencyKeyValueStorage::valid()`` function returns the valid
      state of the KeyValueStorage correctly, indicating that the construction was successful.
      This test scenario covers the design decision `DD_CONSTRUCTION_SUCCESS_CHECK` for KeyValueStorages.

        #. Set expectations for valid KeyValueStorage construction

           **Description**

              Call ``EXPECT_CALL(*mockPipeFactoryPtr, createKvsPipe(_)).WillOnce(Return(ByMove(std::make_unique<MockCIPipe>())));``
              Call ``EXPECT_CALL(*mockKvsImplPtr, valid()).WillOnce(Return(Result<void>::FromValue()));``
              Call ``EXPECT_CALL(*mockKvsImplPtr, connectPipe(_)).WillOnce(Return(Result<void>::FromValue()));``

           **Expected Result**

              The operations are successful

        #. Create a KeyValueStorage using the constructor of the class ``persistency::PersistencyKvsStorage``

           **Description**

              Call ``persistency::PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) }``

           **Expected Result**

              The operation is successful

        #. Check if the KeyValueStorage is valid using the ``valid()`` function

           **Description**

              Call ``perKvs.valid()``

           **Expected Result**

              The operation returns ``true``


      - Scenario 10: Test the behavior of the ``PersistencyKeyValueStorage::valid()`` function returning false

      The intention of this test is to verify that the ``PersistencyKeyValueStorage::valid()`` function returns the valid
      state of the KeyValueStorage correctly, indicating that the construction was not successful.
      This test scenario covers the design decision `DD_CONSTRUCTION_SUCCESS_CHECK` for KeyValueStorages.

        #. Set expectations for valid KeyValueStorage construction

           **Description**

              Call ``EXPECT_CALL(*mockPipeFactoryPtr, createKvsPipe(_)).WillOnce(Return(ByMove(std::make_unique<MockCIPipe>())));``
              Call ``EXPECT_CALL(*mockKvsImplPtr, valid()).WillOnce(Return(Result<void>::FromError(ara::per::PerErrc::kExtInternal)));``

           **Expected Result**

              The operations are successful

        #. Create a KeyValueStorage using the constructor of the class ``persistency::PersistencyKvsStorage``

           **Description**

              Call ``persistency::PersistencyKvsStorage perKvs { config::KeyValueStorage(utils::mocked) }``

           **Expected Result**

              The operation is completed but the construction is not successful

        #. Check if the KeyValueStorage is valid using the ``valid()`` function

           **Description**

              Call ``perKvs.valid()``

           **Expected Result**

              The operation returns ``false``


      - Scenario 11: Test locking on FileStorages, ensuring that no concurrent lock requiring operations are running on the same FileStorage

      The intention of this test is to verify that no lock requiring operations can be performed on a locked FileStorage, but
      they can be performed on an unlocked FileStorage.
      This test scenario covers the design decision `DD_STORAGE_LOCKS` for FileStorages.

        #. Create a valid FileStorage

           **Description**

              Call ``perFs = persistency::make_FileStorage()``

           **Expected Result**

              Operation is successful and a valid FileStorage is created

        #. Acquire a normal lock

           **Description**

              Call ``perFs->acquireLock(persistency::PersistencyFileStorage::ELockRequestType::normal)``

           **Expected Result**

              The operation returns ``true``

        #. Check if no lock requiring operations can be performed on a locked FileStorage

           **Description**

              Call ``perFs->recover()``

           **Expected Result**

              Operation is not successful and the returned error is ``ara::per::PerErrc::kResourceBusy``

        #. Release lock

           **Description**

              Call ``perFs->releaseLock()``

           **Expected Result**

              Operation is successful and the lock is released

        #. Check if lock requiring operations can be performed on an unlocked FileStorage

           **Description**

              Call ``perFs->recover()``

           **Expected Result**

              Operation is successful


      - Scenario 12: Test locking on KeyValueStorages, ensuring that no concurrent lock requiring operations are running on the same KeyValueStorage

      The intention of this test is to verify that no lock requiring operations can be performed on a locked KeyValueStorage, but
      they can be performed on an unlocked KeyValueStorage.
      This test scenario covers the design decision `DD_STORAGE_LOCKS` for KeyValueStorages.

        #. Create a valid KeyValueStorage

           **Description**

              Call ``perKvs = persistency::make_KvsStorage()``

           **Expected Result**

              Operation is successful and a valid KeyValueStorage is created

        #. Acquire a normal lock

           **Description**

              Call ``perKvs->acquireLock(persistency::PersistencyKvsStorage::ELockRequestType::normal)``

           **Expected Result**

              The operation returns ``true``

        #. Check if no lock requiring operations can be performed on a locked KeyValueStorage

           **Description**

              Call ``perKvs->recover()``

           **Expected Result**

              Operation is not successful and the returned error is ``ara::per::PerErrc::kResourceBusy``

        #. Release lock

           **Description**

              Call ``perKvs->releaseLock()``

           **Expected Result**

              Operation is successful and the lock is released

        #. Check if lock requiring operations can be performed on an unlocked KeyValueStorage

           **Description**

              Call ``perKvs->recover()``

           **Expected Result**

              Operation is successful


      - Scenario 13: Update called with manifest and stored versions being equal, removeBackup() called

      The intention of this test is to verify that when ``persistency::IPersistencyStorage::update()`` is called and
      the manifest version and stored version in ``persistency::PersistencyStorageInfo`` are equal,
      ``update_and_install::UpdateStrategyStorage::removeBackup()`` gets called. This test scenario partially covers
      the design decision `DD_PERSISTENCY_BACKUP_HANDLING`.

        #. Create a valid KeyValueStorage

           **Description**

              Call ``perKvs = persistency::make_KvsStorage()``

           **Expected Result**

              Operation is successful and a valid KeyValueStorage is created

        #. Add storage list info with the version number 1.0.0-0

           **Description**

              Call ``auto storageListHandleRes = persistency::PersistencyStorageInfo::getStorageListHandle()``
              Call ``auto storageListHandleResValue()->setStorageInfo(mockKvsConfig, "1.0.0-0", "1.0.0-0");``

           **Expected Result**

              Operation is successful

        #. Set the mock manifest config to return the version 1.0.0-0

           **Description**

              Call ``EXPECT_CALL(*mockConfigKeyValueStoragePtr, version()).WillRepeatedly(Return(StringView("1.0.0-0")));``

           **Expected Result**

              Operation is successful

        #. Call persistency::IPersistencyStorage::update()

           **Description**

              Call ``perKvs->update()``

           **Expected Result**

              Operation is successful, and ``update_and_install::UpdateStrategyStorage::removeBackup()`` was called


      - Scenario 14: Update called with manifest version higher than the stored version, createBackup() called

      The intention of this test is to verify that when ``persistency::IPersistencyStorage::update()`` is called and
      the manifest version is higher than the version stored in ``persistency::PersistencyStorageInfo``,
      ``update_and_install::UpdateStrategyStorage::createBackup()`` gets called. This test scenario partially covers
      the design decision `DD_PERSISTENCY_BACKUP_HANDLING`.

        #. Create a valid KeyValueStorage

           **Description**

              Call ``perKvs = persistency::make_KvsStorage()``

           **Expected Result**

              Operation is successful and a valid KeyValueStorage is created

        #. Add storage list info with the version number 1.0.0-0

           **Description**

              Call ``auto storageListHandleRes = persistency::PersistencyStorageInfo::getStorageListHandle()``
              Call ``auto storageListHandleResValue()->setStorageInfo(mockKvsConfig, "1.0.0-0", "1.0.0-0");``

           **Expected Result**

              Operation is successful

        #. Set the mock manifest config to return the version 1.0.1-0

           **Description**

              Call ``EXPECT_CALL(*mockConfigKeyValueStoragePtr, version()).WillRepeatedly(Return(StringView("1.0.1-0")));``

           **Expected Result**

              Operation is successful

        #. Call persistency::IPersistencyStorage::update()

           **Description**

              Call ``perKvs->update()``

           **Expected Result**

              Operation is successful, and ``update_and_install::UpdateStrategyStorage::createBackup()`` was called


      - Scenario 15: Update called with manifest version lower than the stored version, restoreBackup() called

      The intention of this test is to verify that when ``persistency::IPersistencyStorage::update()`` is called and
      the manifest version is lower than the version stored in ``persistency::PersistencyStorageInfo``,
      ``update_and_install::UpdateStrategyStorage::restoreBackup()`` gets called. This test scenario partially covers
      the design decision `DD_PERSISTENCY_BACKUP_HANDLING`.

        #. Create a valid KeyValueStorage

           **Description**

              Call ``perKvs = persistency::make_KvsStorage()``

           **Expected Result**

              Operation is successful and a valid KeyValueStorage is created

        #. Add storage list info with the version number 1.0.1-0

           **Description**

              Call ``auto storageListHandleRes = persistency::PersistencyStorageInfo::getStorageListHandle()``
              Call ``auto storageListHandleResValue()->setStorageInfo(mockKvsConfig, "1.0.1-0", "1.0.1-0");``

           **Expected Result**

              Operation is successful

        #. Set the mock manifest config to return the version 1.0.0-0

           **Description**

              Call ``EXPECT_CALL(*mockConfigKeyValueStoragePtr, version()).WillRepeatedly(Return(StringView("1.0.0-0")));``

           **Expected Result**

              Operation is successful

        #. Call persistency::IPersistencyStorage::update()

           **Description**

              Call ``perKvs->update()``

           **Expected Result**

              Operation is successful, and ``update_and_install::UpdateStrategyStorage::restoreBackup()`` was called


      - Scenario 16: Update called with no stored version, storage installed

      The intention of this test is to verify that when ``persistency::IPersistencyStorage::update()`` is called and
      there is no version stored in ``persistency::PersistencyStorageInfo``, the storage gets installed. This test
      scenario partially covers the design decision `DD_PERSISTENCY_BACKUP_HANDLING`.

        #. Create a valid KeyValueStorage

           **Description**

              Call ``perKvs = persistency::make_KvsStorage()``

           **Expected Result**

              Operation is successful and a valid KeyValueStorage is created

        #. Ensure that persistency::PersistencyStorageInfo does not have this storage's data installed

           **Description**

              Call ``auto storageListHandleRes = persistency::PersistencyStorageInfo::getStorageListHandle()``
              Call ``auto storageListHandleResValue()->remove("dummy/specifier");``

           **Expected Result**

              Operation is successful

        #. Set the mock manifest config to return the version 1.0.0-0

           **Description**

              Call ``EXPECT_CALL(*mockConfigKeyValueStoragePtr, version()).WillRepeatedly(Return(StringView("1.0.0-0")));``

           **Expected Result**

              Operation is successful

        #. Call persistency::IPersistencyStorage::update()

           **Description**

              Call ``perKvs->update()``

           **Expected Result**

              Operation is successful, and ``utils::PerElementHelper::setup()`` was called


   **Test Execution**

      #. **Description**

            Prepare the environment for running the test.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

         Change into the test folder ``/opt/vrte/VRTE_CT/SctPersistency`` and execute the binary ``SctPersistency``.

         **Expected Result**

            - Output: ``Execution of the binary './SctPersistency' with filter '*' was successful``
            - File ``SctPersistency.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``SctPersistency_stdout.log`` was created and contains the line ``[  PASSED  ] 16 tests.``
