.. test_spec:: SctUpdateAndInstall
   :id: TS_COMPONENT_UPDATE_AND_INSTALL
   :status: accepted
   :tests: SC_PER_UPDATE_INSTALL, DD_3_LEVEL_CLASSH_UPDATE_STRATEGY, DD_UPDATE_INSTALL_CREATE_BACKUP,
           DD_UPDATE_INSTALL_RESTORE_BACKUP, DD_UPDATE_INSTALL_REMOVE_BACKUP, DD_UPDATE_INSTALL_CREATE_BACKUPINFO_FILE
   :satisfied_by: TR_COMPONENT_UPDATE_AND_INSTALL
   :tags: test_interface, test_equi_class

   **Test Scope**

      This component test focuses on the ``update_and_install`` software component. It tests any design decisions directly related
      to the component.

   **Test Design**

      The ``update_and_install`` software component is used without modification.

      The following software components are mocked with gmock to verify the behaviour of `update_and_install`:

      - utils
      - config

      The following usage scenarios have been identified and will be tested:

      - Scenario 1: Check that ``createBackup()`` creates a backup is in the correct directory for FS
      - Scenario 2: Check that ``createBackup()`` creates a backup is in the correct directory for KVS
      - Scenario 3: Check that ``restoreBackup()`` restores a backup from the correct directory for FS
      - Scenario 4: Check that ``restoreBackup()`` restores a backup from the correct directory for KVS
      - Scenario 5: Check that ``removeBackup()`` removes a backup from the correct directory for FS
      - Scenario 6: Check that ``removeBackup()`` removes a backup from the correct directory for KVS
      - Scenario 7: Check that a three-level class hierarchy is used


      Used Methods to determine the test content

      - Interface test

   **Test Details**

      - Scenario 1: Check that ``createBackup()`` creates a backup is in the correct directory for FS

      The intention of this test is to verify that a backup is created when calling ``createBackup()`` for a
      FileStorage, and that a valid backup info file is created with the correct information. This test scenario covers
      the design decisions `DD_UPDATE_INSTALL_CREATE_BACKUP` and  `DD_UPDATE_INSTALL_CREATE_BACKUPINFO_FILE` for
      FileStorages.

        #. Call ``update_and_install::UpdateStrategyFileStorage::createBackup()``

           **Description**

              Call ``update_and_install::UpdateStrategyFileStorage::createBackup()``

           **Expected Result**

              Operation is successful, ``utils::copyRecursive()`` copied the storage's user data to the backup path, and
              the correct values were written to the mocked stream for write ``backups.csv`` file.

      
      - Scenario 2: Check that ``createBackup()`` creates a backup is in the correct directory for KVS

      The intention of this test is to verify that a backup is created when calling ``createBackup()`` for a
      KeyValueStorage, and that a valid backup info file is created with the correct information. This test scenario
      covers the design decisions This test scenario covers
      the design decisions `DD_UPDATE_INSTALL_CREATE_BACKUP` and  `DD_UPDATE_INSTALL_CREATE_BACKUPINFO_FILE` for
      KeyValueStorages.

        #. Call ``update_and_install::UpdateStrategyKvs::createBackup()``

           **Description**

              Call ``update_and_install::UpdateStrategyKvs::createBackup()``

           **Expected Result**

              Operation is successful, ``utils::copyRecursive()`` copied the storage's user data to the backup path, and
              the correct values were written to the mocked stream for write ``backups.csv`` file.


      - Scenario 3: Check that ``restoreBackup()`` restores a backup from the correct directory for FS

      The intention of this test is to verify that a backup is restored when calling ``restoreBackup()`` for a
      FileStorage. This test scenario covers the design decision `DD_UPDATE_INSTALL_RESTORE_BACKUP` for FileStorages.

        #. Call ``update_and_install::UpdateStrategyFileStorage::restoreBackup()``

           **Description**

              Call ``update_and_install::UpdateStrategyFileStorage::restoreBackup()``

           **Expected Result**

              Operation is successful, ``utils::copyRecursive()`` copied the backup to the storage's user data.


      - Scenario 4: Check that ``restoreBackup()`` restores a backup from the correct directory for KVS

      The intention of this test is to verify that a backup is restored when calling ``restoreBackup()`` for a
      KeyValueStorage. This test scenario covers the design decision `DD_UPDATE_INSTALL_RESTORE_BACKUP` for KeyValueStorages.

        #. Call ``update_and_install::UpdateStrategyKvs::restoreBackup()``

           **Description**

              Call ``update_and_install::UpdateStrategyKvs::restoreBackup()``

           **Expected Result**

              Operation is successful, ``utils::copyRecursive()`` copied the backup to the storage's user data.


      - Scenario 5: Check that ``removeBackup()`` removes a backup from the correct directory for FS

      The intention of this test is to verify that a backup is removed when calling ``removeBackup()`` for a
      FileStorage. This test scenario covers the design decision `DD_UPDATE_INSTALL_REMOVE_BACKUP` for FileStorages.

        #. Call ``update_and_install::UpdateStrategyFileStorage::removeBackup()``

           **Description**

              Call ``update_and_install::UpdateStrategyFileStorage::removeBackup()``

           **Expected Result**

              Operation is successful, ``utils::removeRecursive()`` removed the backup directory.


      - Scenario 6: Check that ``removeBackup()`` removes a backup from the correct directory for KVS

      The intention of this test is to verify that a backup is removed when calling ``removeBackup()`` for a
      KeyValueStorage. This test scenario covers the design decision `DD_UPDATE_INSTALL_REMOVE_BACKUP` for KeyValueStorages.

        #. Call ``update_and_install::UpdateStrategyKvs::removeBackup()``

           **Description**

              Call ``update_and_install::UpdateStrategyKvs::removeBackup()``

           **Expected Result**

              Operation is successful, ``utils::removeRecursive()`` removed the backup directory.


      - Scenario 7: Check that a three-level class hierarchy is used

      The intention of this test is to verify that ``update_and_install`` consists of a three-level class hierarchy.
      This test scenario covers the design decision `DD_3_LEVEL_CLASSH_UPDATE_STRATEGY`.

        #. Verify that the base class update_and_install::UpdateStrategyInterface is abstract

           **Description**

              Call ``std::is_abstract<update_and_install::UpdateStrategyInterface>()``

           **Expected Result**

              Operation returns ``true``

        #. Verify that the second level class inherits from the base class

           **Description**

              Call ``std::is_base_of<update_and_install::UpdateStrategyInterface, update_and_install::UpdateStrategyStorage>::value``

           **Expected Result**

              Operation returns ``true``

        #. Verify that the third level classes inherit from the second level class

           **Description**

              Call ``std::is_base_of<update_and_install::UpdateStrategyStorage, update_and_install::UpdateStrategyFileStorage>::value``
              Call ``std::is_base_of<update_and_install::UpdateStrategyStorage, update_and_install::UpdateStrategyKvs>::value``

           **Expected Result**

              Both operations return ``true``


   **Test Execution**

      #. **Description**

            Prepare the environment for running the test.

         **Expected Result**

            Test environment is up and running.


      #. **Description**

         Change into the test folder ``/opt/vrte/VRTE_CT/SctUpdateAndInstall`` and execute the binary ``SctUpdateAndInstall``.

         **Expected Result**

            - Output: ``Execution of the binary './SctUpdateAndInstall' with filter '*' was successful``
            - File ``SctUpdateAndInstall.xml`` was created and contains no error reports (``testsuites [..] errors="0"``)
            - File ``SctUpdateAndInstall_stdout.log`` was created and contains the line ``[  PASSED  ] 7 tests.``
