.. test_spec:: update_and_install
   :id: TS_COMPONENT_UPDATE_AND_INSTALL
   :status: accepted
   :tests: SC_PER_UPDATE_INSTALL

   .. Test execution currently disabled (fixed with #29168)
   .. :satisfied_by: SCT_UPDATE_AND_INSTALL_TESTFILE

   **Test Scope**

      This component test is focussing update_and_install component.
      The public interfaces of the component are tested.

      Public interface:

      - comparePersistencyVersion
      - updatePersistencyStorageInfo
      - savePersistencyStorageInfo
      - cleanUpPersistencyStorageInfo
      - compareBackupVersion
      - createBackup
      - restoreBackup


   **Test Design**

      The following Software component tests are used without modification

      - update_and_install

      The following software components are mocked with GMOCK to check the update_and_install behavior

      - utils
      - persistency
      - key_value_storage
      - file_storage
      - config

      Used Methods to determine the test content

      - Requirement based test
      - Interface test

   **Test Details**

      +---------------------------+--------------------------------------------------------------------------------+-----------------+
      | comparePersistencyVersion | check  ``update_and_install::comparePersistencyVersion(instance)`` for success | returns success |
      +---------------------------+--------------------------------------------------------------------------------+-----------------+
      | createBackup              | check ``createBackup()`` for success                                           | returns success |
      +---------------------------+--------------------------------------------------------------------------------+-----------------+
      | restoreBackup             | check ``restoreBackup()`` for success                                          | returns success |
      +---------------------------+--------------------------------------------------------------------------------+-----------------+
      | compareBackupVersion      | check ``compareBackupVersion()`` for success                                   | returns success |
      +---------------------------+--------------------------------------------------------------------------------+-----------------+
      | getCurrentVersions        | check ``getCurrentSWCVersions`` and  ``getCurrentExecVersions`` for success    | returns success |
      +---------------------------+--------------------------------------------------------------------------------+-----------------+

   **Test Execution**

      #. **Description**

            Prepare the environment for running the test.

            Run from root folder of the git repo ``str-aap-ara-per``:

            - Windows: ``.\tools\vvc_ws\docker-str-run.bat``
            - Linux: ``.\tools\vvc_ws\docker-str-run.sh``

         **Expected Result**

            The docker is started with the required files preloaded into the image.


      #. **Description**

            Connect to the QNX image through SSH using ``ssh root@localhost -p 2210``

         **Expected Result**

            Connection is established and a shell inside the QNX-Image is open


      #. **Description**

            execute the test with ``/shared/host/build/tests/VRTE_SCT/update_and_install/update_and_install``

            .. code::

               [==========] Running 5 tests from 1 test case.
               [----------] Global test environment set-up.
               [----------] 5 tests from UpdaAndInstall_SCT
               [ RUN      ] UpdaAndInstall_SCT.comparePersistencyVersion
               [       OK ] UpdaAndInstall_SCT.comparePersistencyVersion (22 ms)
               [ RUN      ] UpdaAndInstall_SCT.createBackup
               [       OK ] UpdaAndInstall_SCT.createBackup (20 ms)
               [ RUN      ] UpdaAndInstall_SCT.restoreBackup
               [       OK ] UpdaAndInstall_SCT.restoreBackup (1 ms)
               [ RUN      ] UpdaAndInstall_SCT.compareBackupVersion
               [       OK ] UpdaAndInstall_SCT.compareBackupVersion (3 ms)
               [ RUN      ] UpdaAndInstall_SCT.getCurrentVersions
               [       OK ] UpdaAndInstall_SCT.getCurrentVersions (3 ms)
               [----------] 5 tests from UpdaAndInstall_SCT (55 ms total)

               [----------] Global test environment tear-down
               [==========] 5 tests from 1 test case ran. (71 ms total)
               [  PASSED  ] 5 tests.

               All tests were executed successfully!
