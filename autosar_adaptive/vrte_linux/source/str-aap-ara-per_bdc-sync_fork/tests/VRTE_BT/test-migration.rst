Status of the QT/BTs
********************

As this table is normally looked at in the source, it was split into several parts to have a better overview.

Open
====

   Last actions to be done:
   - Check linked requirements' status and update accordingly
   - Cleanup Backlog: 18224, 18228, 18230, 21391

   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+--------+
   | BT-Path (VRTE_BT/)                 | QT-Path (VRTE_QT/)                       | LOC-Spec | LOC-Src    | Reqs | Comment                                             | Effort | State | Sprint |
   +====================================+==========================================+==========+============+======+=====================================================+========+=======+========+
   | Installation                       | installation_install_QT                  | 273      | 480        |  11  | - Check if more reqs are tested (deployment, order) |  2 SP  | TODO  |        |
   |                                    |                                          |          |            |      | - Complete OpenXStorage is tested, not only install |        |       |        |
   |                                    |                                          |          |            |      | - Fix disabled code parts                           |        |       |        |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+--------+
   | KvsBestEffortRecovery              | ???                                      | 444      |            |   1  | No implementation found                             |   ?    | TODO  |        |
   |                                    |                                          |          |            |      |                                                     |        |       |        |
   |                                    |                                          |          |            |      | - Ambiguous wording of the test steps               |        |       |        |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+--------+
   | KvsIntegrity                       | kvs_integrity_QT                         | 229      | 105        |   4  | Rewrite needed                                      |  3 SP  | TODO  |        |
   |                                    |                                          |          |            |      |                                                     |        |       |        |
   |                                    |                                          |          |            |      | - It is not clear what the test is testing at all   |        |       |        |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+--------+
   | MultipleApplicationTest            | multiple_application_QT                  | 444      | 383        |   0  | Rework needed                                       | 1? SP  | TODO  |        |
   |                                    |                                          |          |            |      |                                                     |        |       |        |
   |                                    |                                          |          |            |      | - What shall be tested? (No req linked!)            |        |       |        |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+--------+


Skipped
=======

   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+--------+
   | BT-Path (VRTE_BT/)                 | QT-Path (VRTE_QT/)                       | LOC-Spec | LOC-Src    | Reqs | Comment                                             | Effort | State | Sprint |
   +====================================+==========================================+==========+============+======+=====================================================+========+=======+========+
   | ConfigPreference                   | installation_cfg_preference_QT           | 1173     | 765        |   5  | skip for now -> 24752                               |   \-   | skip  |   \-   |
   |                                    |                                          |          |            |      |                                                     |        |       |        |
   |                                    |                                          |          |            |      | - Requirements changed with r21-11                  |        |       |        |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+--------+
   | FsConcurrentAccess                 | fs_concurrent_access_QT                  | 248      | 619+147    |  10  | skip for now -> 24663                               |   \-   | skip  |   \-   |
   |                                    |                                          |          |            |      |                                                     |        |       |        |
   |                                    |                                          |          |            |      | - Problem for rewrite exists                        |        |       |        |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+--------+
   | InitializeDeinitialize             | initialize_deinitialize_QT               | 776      | 738        |   3  | ar21-11 needs rewrite (kNotInit -> abort()) -> skip |   \-   | skip  |   \-   |
   |                                    |                                          |          |            |      |                                                     |        |       |        |
   |                                    |                                          |          |            |      | - Check requirements, seems there are more tested!  |        |       |        |
   |                                    |                                          |          |            |      | - Rewrite logic: put copy in run.sh (no self call)  |        |       |        |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+--------+
   | KvsConcurrentAccess                | kvs_concurrent_access_QT                 | 354      | 682+147    |   9  | similar to FsConcurrentAccess                       |   \-   | skip  |   \-   |
   |                                    |                                          |          |            |      |                                                     |        |       |        |
   |                                    |                                          |          |            |      | - rewrite needed after 24663 was done      |        |        |       |        |
   |                                    |                                          |          |            |      | - estimation only possible after 24663              |        |       |        |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+--------+
   | MinimumSustainedSize               | ???                                      | 813      |            |   1  | Not yet implemented                                 |  2 SP  | skip  | DENSO  |
   |                                    |                                          |          |            |      |                                                     |        |       |        |
   |                                    |                                          |          |            |      | - Ambiguous wording of the test steps               |        |       |        |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+--------+
   | RedundancyRecovery                 | redundancy_recovery_QT                   | 1101     | 1801       |   5  | skip for now                                        |   \-   | skip  |   \-   |
   |                                    |                                          |          |            |      |                                                     |        |       |        |
   |                                    |                                          |          |            |      | - Multiple tested requirements changed in ar21-11   |        |       |        |
   |                                    |                                          |          |            |      | - test implementation is very complex -> simplify   |        |       |        |
   |                                    |                                          |          |            |      | - Get rid of RandomData-class as actually no random |        |       |        |
   |                                    |                                          |          |            |      |   data is needed                                    |        |       |        |
   |                                    |                                          |          |            |      |   (either it is don't care or should be specified)  |        |       |        |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+--------+
   | Update                             | installation_update_QT                   | 576      | 454        |  13  | skip for now -> 24752                               |   \-   | skip  |   \-   |
   |                                    |                                          |          |            |      |                                                     |        |       |        |
   |                                    |                                          |          |            |      | - Update changed with ar21-11                       |        |       |        |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+--------+
   | UpdateBackupOperations             | update_backup_operations_QT              | 806      | 524        |   4  | skip for now -> 24756                               |   \-   | skip  |   \-   |
   |                                    |                                          |          |            |      |                                                     |        |       |        |
   |                                    |                                          |          |            |      | - Changes in ar21-11 (SWC.version was renamed)      |        |       |        |
   |                                    |                                          |          |            |      |                                                     |        |       |        |
   |                                    |                                          |          |            |      | Rework required                                     |        |       |        |
   |                                    |                                          |          |            |      |                                                     |        |       |        |
   |                                    |                                          |          |            |      | - Scenario description needs checking               |        |       |        |
   |                                    |                                          |          |            |      | - Scenario combination of 4-6 is strange            |        |       |        |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+--------+
   | UpdateCallback                     | installation_callback_QT                 | 315      | 467        |   4  | skip for now -> 24756                               |   \-   | skip  |   \-   |
   |                                    |                                          |          |            |      |                                                     |        |       |        |
   |                                    |                                          |          |            |      | - API changed in ar21-11                            |        |       |        |
   |                                    |                                          |          |            |      | - Update needed as SWC.version was renamed          |        |       |        |
   |                                    |                                          |          |            |      | - Setting Exec.version is not described clearly     |        |       |        |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+--------+


Planned
=======

   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+--------+
   | BT-Path (VRTE_BT)                  | QT-Path (VRTE_QT)                        | LOC-Spec | LOC-Src    | Reqs | Comment                                             | Effort | State | Sprint |
   +====================================+==========================================+==========+============+======+=====================================================+========+=======+========+
   | BtPersistentDataLocalToOneProcess  | persistent_data_local_to_one_process_QT  | 499      | 171        |   1  | Complete rewrite needed (see also 18228)            |  4 SP  | TODO  | Ranjith|
   |                                    |                                          |          |            |      |                                                     |        |       |        |
   |                                    |                                          |          |            |      | - RQM takeover, no update back then                 |        |       |        |
   |                                    |                                          |          |            |      | - Spec: Complete rewrite needed                     |        |       |        |
   |                                    |                                          |          |            |      | - Implementation in run.sh                          |        |       |        |
   |                                    |                                          |          |            |      | - Tests tooling - CANNOT BE RUN ON TARGET!!!        |        |       |        |
   |                                    |                                          |          |            |      |                                                     |        |       |        |
   |                                    |                                          |          |            |      | Is it meaningful to have this test in ara-per?      |        |       |        |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+--------+


Done
====

   .. warning:: *Done* does not mean that they are completely done, Problems and Defects might exist that affect them!

   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+
   | BT-Path (VRTE_BT)                  | QT-Path (VRTE_QT)                        | LOC-Spec | LOC-Src    | Reqs | Comment                                             | Effort | State |
   +====================================+==========================================+==========+============+======+=====================================================+========+=======+
   | BtGetCurrentFileSize               | \-                                       | 434      | 302        |   1  | Although it seemed ok,                              |  1 SP  | DONE  |
   |                                    |                                          |          |            |      | multiple issues were found -> 26608 -> 27027        |        |       |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+
   | BtGetCurrentKeyValueStorageSize    | get_size_of_storages_QT                  | 605      | 495        |   5  | new test - possibly only minor updates needed       |  2 SP  | DONE  |
   | BtGetCurrentFileStorageSize        |                                          |          |            |      |                                                     |        |       |
   |                                    |                                          |          |            |      | - Split into 2 tests (FS and KVS)                   |        |       |
   |                                    |                                          |          |            |      | - Manifest description shall be harmonized          |        |       |
   |                                    |                                          |          |            |      | - Check if rewrite without restart is possible      |        |       |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+
   | BtRecoverAllFiles                  | fs_recover_QT                            | 1519     | 743        |   2  | - multiple issues found -> 35552 -> 35382 -> 29307  |  4 SP  | DONE  |
   | BtRecoverFile                      |                                          | 1983     | 883        |   2  | - required almost complete rewrite                  |  5 SP  | DONE  |
   |                                    |                                          |          |            |      | - harmonization of spec and implementation          |        |       |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+
   | BtResetAllFiles                    | fs_reset_all_files_QT                    | 272      | 245        |   1  | Harmonization of spec and implementation            |  1 SP  | DONE  |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+
   | BtResetFile                        | fs_reset_QT                              | 356      | 260        |   1  | Harmonization of spec and implementation            |  1 SP  | DONE  |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+
   | BtResetKeyValueStorage             | reset_keyvaluestorage_QT                 | 397      | 278        |   1  | Harmonization of spec and implementation            |  1 SP  | DONE  |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+
   | BtResetPersistency                 | reset_persistency_QT                     | 343      | 236        |   2  | Rework needed                                       |  1 SP  | DONE  |
   |                                    |                                          |          |            |      |                                                     |        |       |
   |                                    |                                          |          |            |      | - SWS_PER_00397 is obsolete                         |        |       |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+
   | BtSharedHandle                     | \-                                       | 225      | 160        |  10  | done already                                        |  0 SP  | DONE  |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+
   | BtUniqueHandle                     | \-                                       | 183      | 142        |   8  | done already                                        |  0 SP  | DONE  |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+
   | BtResetKeyValueStorage             | reset_keyvaluestorage_QT                 | 397      | 278        |   1  | Harmonization of spec and implementation            |  1 SP  | DONE  |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+
   | BtFsOperations                     | fs_functionality_QT                      | 2751     | 1323       |  30  | Complete rewrite needed                             | > 5 SP | DONE  |
   |                                    |                                          |          |            |      |                                                     |        |       |
   |                                    |                                          |          |            |      | - Split into multiple tests                         |        |       |
   |                                    |                                          |          |            |      | - Fix disabled tests                                |        |       |
   |                                    |                                          |          |            |      | - Fix disabled code parts                           |        |       |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+
   | BtFsReadOperations                 | fs_read_QT                               | 909      | 568        |   6  | Update needed                                       |  2 SP  | DONE  |
   |                                    |                                          |          |            |      |                                                     |        |       |
   |                                    |                                          |          |            |      | - spec: Code in steps is not good (memset, ...)     |        |       |
   |                                    |                                          |          |            |      | - src: Typos and cleanup                            |        |       |
   |                                    |                                          |          |            |      | - probably: split into multiple tests (SCT like?)   |        |       |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+
   | BtGetCurrentKeyValueStorageSize    | get_size_of_storages_QT                  | 605      | 495        |   5  | new test - possibly only minor updates needed       |  2 SP  | DONE  |
   | BtGetCurrentFileStorageSize        |                                          |          |            |      |                                                     |        |       |
   |                                    |                                          |          |            |      | - Split into 2 tests (FS and KVS)                   |        |       |
   |                                    |                                          |          |            |      | - Manifest description shall be harmonized          |        |       |
   |                                    |                                          |          |            |      | - Check if rewrite without restart is possible      |        |       |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+
   | BtUpdateRemoveStorage              | cleanup_persistency_QT                   | 225      | 86         |   2  | Complete rewrite needed                             |  5 SP  | DONE  |
   |                                    |                                          |          |            |      |                                                     |        |       |
   |                                    |                                          |          |            |      | - RQM takeover, no update back then                 |        |       |
   |                                    |                                          |          |            |      | - Split into 2 tests (1 per req)                    |        |       |
   |                                    |                                          |          |            |      | - See also 14020 regarding UpdateStrategy           |        |       |
   +------------------------------------+------------------------------------------+----------+------------+------+-----------------------------------------------------+--------+-------+


General points that need to be updated
**************************************

- Move to VRTE_BT
- Rename test (cpp and TEST_*-names!)

  - Use class-name as test name where feasible
  - Use Pascal-Case notation for folder and files

- Update PROCESS_IDENTIFIER

  - use Test name

- Adapt path to storages & other needed resources 
  (https://docs.platform.ara.bosch-cloudia.com/develop-vrte/VRTE-SystemArchitecture/vrte-sw-subsystem-joint-platform/docs/sw-subsystem-arc/07_deployment_view/target_filesystem_layout/target_filesystem_layout.html#r22-01)

  - Config:    ``` /opt/vrte/apps/<name_of_the_test>/etc/<configfile> ```
  - initfiles: ```/opt/vrte/apps/<name_of_the_test>/per/initFiles/<initfile>```
  - Storages:  ```/opt/vrte/apps/<name_of_the_test>/var/<storage>```

- Add mapping between code and test specification
- Harmonize layout of the tests
- Update "Automation" section
- Add satisfied_by IDs (and respective needs)
- Check run.sh: Delete what is created and not delete what might be there

- Check machine_manifest.arxml: There seem to be way to many Log-Sinks and not the right one is used (one generic one for test is enough)
  (-> See ResetFile manifests for a lean version of the manifests)

  - Updating 21-11 manifests can be done by converting 20-11 to 21-11:

    .. code::

      # If not yet in conan environment:
      . ./activate.sh

      # Run converter - make sure to use version 4.0.0:
      vrte_fs -b <base folder of project> -fp **.arxml convertAR2011toAR2111 -o <OutputPathDirectory>

- init/deinit
  - if it is required in multiple test scenarios, then the scenarios have to be called from run.sh
  - if it is not required multiple times, then the test step shall read as:
    
    .. code::
      
      #. Prepare test environment

        **Description**

          Execute Scenario "Test Preparation" if it was not yet executed in a preceding scenario.

        **Expected Result**

          Scenario was executed successfully

- add test results in docs/testresults.rst
